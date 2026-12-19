#!/usr/bin/env python3
"""Capture the compiler's backend passes for ONE function (study image only).

    tools/dk.sh --study python3 tools/regcapture.py SRC.c FUNC [OUTDIR] [-I DIR ...]

Compiles SRC.c with the build's compiler and flags (config/compiler.txt; include path as
tools/mwcc_try.py: the -I dirs, SRC's directory, include/) under GDB and the pinned
mwccps2-debugger (docker/Dockerfile.study) and writes its pass snapshots of FUNC only into
OUTDIR/capture/ (default: a fresh directory under /tmp): the PCode after each backend stage
(`*.pcode.txt`, virtual registers as `gpr:rN` / `class-1:rN`, N >= 32) and one
`*after_colorgraph_assignment.json` per colouring round and register class (GPR first, then
FPR; a function that spills has more than one GPR round - the last one is final). Then it
compiles SRC.c again without GDB: both objects must be byte-identical (the debugger's own
admission rule), else the capture is refused. About 3 s per capture.

How it runs (batch 286 study, rewritten for batch 277): GDB starts wibo with the compiler; the
PE is not mapped at start, so a hardware breakpoint at the PE entry (0x401000) stops it once
the image is there; the debugger's identity check is pointed at the real mwccps2.exe (GDB's own
file is wibo, SHA-256 checked by the debugger against its b210 profile) and its image check
compares the 64 code bytes at CodeGen_Generator (0x435D90) with the file (wibo does not map the
PE header page). Only FUNC is recorded: at each CodeGen entry the function's name is read from
the frontend's gFunction record (0x636144 -> +8 -> name at +0x0A, the b210 profile).

Used by tools/regwhatif.py (that is the tool an agent runs); alone it is for looking at the
passes by hand. Exit 0 = captured and admitted.
"""
import argparse
import glob
import hashlib
import json
import os
import shlex
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from mwcc_try import cc_exe, BASE_FLAGS, DEFAULT_CC, DEFAULT_FLAGS  # noqa: E402

DEBUGGER = os.environ.get("MWCCPS2_DEBUGGER", "/opt/mwccps2-debugger")
WIBO = "/opt/tools/bin/wibo"
PE_ENTRY = 0x401000
CODEGEN_GENERATOR = 0x435D90
GFUNCTION = 0x636144

# Loaded into GDB after the debugger's snapshot command (our own code; it patches three of the
# command module's functions for wibo and the one-function filter).
HOOK = r'''
import struct
from pathlib import Path
import gdb
import __main__ as M

EXE = Path(%(exe)r)
WANT = %(func)r
M._loaded_executable = lambda: EXE

def _verify(inferior, image_base):
    d = EXE.read_bytes()
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    nsec = struct.unpack_from("<H", d, pe + 6)[0]
    opt = struct.unpack_from("<H", d, pe + 20)[0]
    rva = %(codegen)d - image_base
    for k in range(nsec):
        s = pe + 24 + opt + 40 * k
        vsize, vaddr, rawsz, raw = struct.unpack_from("<IIII", d, s + 8)
        if vaddr <= rva < vaddr + vsize:
            want = d[raw + rva - vaddr: raw + rva - vaddr + 64]
            got = bytes(inferior.read_memory(image_base + rva, 64))
            if want != got:
                raise gdb.GdbError("code at CodeGen_Generator differs from the file")
            gdb.write("image check: CodeGen_Generator bytes match the file\n")
            return
    raise gdb.GdbError("CodeGen_Generator is in no section of the file")
M._verify_preferred_image_mapping = _verify

_on = {"on": False}

def _name():
    inf = gdb.selected_inferior()
    rd = lambda a: int.from_bytes(bytes(inf.read_memory(a, 4)), "little")
    sym = rd(rd(%(gfunc)d) + 8)
    return bytes(inf.read_memory(sym + 0x0A, 128)).split(b"\0", 1)[0].decode("latin-1")

_orig = M._SnapshotRecorder.capture
def _capture(self, stage, addr):
    if stage == "codegen_entry":
        try:
            _on["on"] = (_name() == WANT)
        except Exception:
            _on["on"] = False
    if _on["on"]:
        return _orig(self, stage, addr)
M._SnapshotRecorder.capture = _capture
'''


def compiler_args(src, incs):
    exe = os.path.abspath(cc_exe(DEFAULT_CC))
    extra = ["-I" + os.path.abspath(d) for d in list(incs) + [os.path.dirname(os.path.abspath(src)),
                                                              os.path.join(ROOT, "include")]]
    return exe, BASE_FLAGS + extra + shlex.split(DEFAULT_FLAGS) + [os.path.abspath(src)]


def sha(path):
    return hashlib.sha256(open(path, "rb").read()).hexdigest() if os.path.exists(path) else None


def capture(src, func, outdir=None, incs=(), timeout=900):
    """Capture FUNC of SRC. Returns a dict: ok, why, dir, obj (the plain compile's object),
    rounds = [(class id, class label, json path, pcode path)] in capture order, final_pcode."""
    if not os.path.isdir(DEBUGGER):
        sys.exit("regcapture: no debugger at %s - run it in the study image: tools/dk.sh --study ..." % DEBUGGER)
    outdir = os.path.abspath(outdir or tempfile.mkdtemp(prefix="regcap_"))
    os.makedirs(outdir, exist_ok=True)
    capdir = os.path.join(outdir, "capture")
    for f in glob.glob(os.path.join(capdir, "*")):
        os.unlink(f)
    exe, args = compiler_args(src, incs)
    gobj, dobj = os.path.join(outdir, "gdb.o"), os.path.join(outdir, "direct.o")
    for f in (gobj, dobj):
        if os.path.exists(f):
            os.unlink(f)
    hook = os.path.join(outdir, "hook.py")
    open(hook, "w").write(HOOK % {"exe": exe, "func": func, "codegen": CODEGEN_GENERATOR, "gfunc": GFUNCTION})
    script = [
        "set pagination off", "set confirm off",
        "file " + WIBO,
        "set args " + " ".join(shlex.quote(a) for a in [exe] + args + ["-o", gobj]),
        "starti", "hbreak *%#x" % PE_ENTRY, "continue", "delete",
        "source " + os.path.join(DEBUGGER, "gdb", "mwccps2_b210_snapshot.py"),
        "source " + hook,
        "b210-snapshot start --output " + capdir,
        "continue", "quit", "",
    ]
    gscript = os.path.join(outdir, "cap.gdb")
    open(gscript, "w").write("\n".join(script))
    try:
        r = subprocess.run(["gdb", "--batch", "--nx", "-q", "-x", gscript], stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT, timeout=timeout)
        log = r.stdout
    except subprocess.TimeoutExpired as ex:
        log = ex.stdout or b""
    open(os.path.join(outdir, "gdb.log"), "wb").write(log)
    p = subprocess.run([WIBO, exe] + args + ["-o", dobj], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    res = dict(ok=False, why="", dir=outdir, obj=dobj if os.path.exists(dobj) else None, rounds=[],
               final_pcode=None)
    if p.returncode or not os.path.exists(dobj):
        res["why"] = "the file does not compile: " + p.stdout.decode("latin-1", "replace").strip()[-600:]
        return res
    if sha(gobj) != sha(dobj):
        tail = log.decode("latin-1", "replace").strip().splitlines()[-6:]
        res["why"] = ("the object compiled under GDB differs from the plain one (or is missing) - "
                      "capture refused; gdb.log ends: " + " | ".join(tail))
        return res
    for j in sorted(glob.glob(os.path.join(capdir, "*-after_colorgraph_assignment.json"))):
        d = json.load(open(j))
        c = d["register_allocation"]["class"]
        res["rounds"].append((c["id"], c["label"], j, j[:-5] + ".pcode.txt"))
    fin = sorted(glob.glob(os.path.join(capdir, "*-after_register_allocation.pcode.txt")))
    res["final_pcode"] = fin[-1] if fin else None
    if not res["rounds"] or not res["final_pcode"]:
        res["why"] = ("no snapshot of %s (a function of that name in the file? inline / not emitted?) "
                      "- gdb.log in %s" % (func, outdir))
        return res
    res["ok"] = True
    return res


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src")
    ap.add_argument("func")
    ap.add_argument("outdir", nargs="?")
    ap.add_argument("-I", dest="incs", action="append", default=[])
    a = ap.parse_args()
    r = capture(a.src, a.func, a.outdir, a.incs)
    if not r["ok"]:
        print("regcapture: " + r["why"])
        sys.exit(1)
    print("captured %s -> %s (objects identical)" % (a.func, r["dir"]))
    for cid, label, j, p in r["rounds"]:
        print("  %s  %s" % (label, os.path.relpath(j, r["dir"])))
    print("  final %s" % os.path.relpath(r["final_pcode"], r["dir"]))


if __name__ == "__main__":
    main()
