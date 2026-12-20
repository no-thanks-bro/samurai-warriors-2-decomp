#!/usr/bin/env python3
"""Compile C with MWCC for PS2 and compare functions against the game ELF.

Runs inside the toolchain container (needs wibo, pyelftools, rabbitizer):

    tools/dk.sh python3 tools/mwcc_try.py SRC.c [options]

Functions to check come from -f NAME@ADDR options or from annotation lines in
the source:   //@ NAME 0xADDR      (one per function)

Examples
    # default compiler + flags, all annotated functions in the file
    tools/dk.sh python3 tools/mwcc_try.py scratch_mwcc/s01.c
    # one function, side-by-side diff
    tools/dk.sh python3 tools/mwcc_try.py scratch_mwcc/s01.c -f get_flag@0x1905a0 --diff
    # flag matrix x several builds, 8 compiles in parallel
    tools/dk.sh python3 tools/mwcc_try.py scratch_mwcc/s01.c -c all -F "-O2" -F "-O4,p" -j 8
    tools/dk.sh python3 tools/mwcc_try.py scratch_mwcc/s01.c -c b145,b210 --matrix flags.txt

    # several versions of one function, each put in place of it in the unit's C file
    tools/dk.sh python3 tools/mwcc_try.py src/Bullet.c --variants scratch/v.c [-f func_X] [--short]

--variants FILE: FILE holds versions of ONE function, each after a line `//== NAME`.
Text before the first `//==` is put in front of every version (extra externs, helpers);
a `//@ NAME 0xADDR` line there (or -f NAME) says which function. Each version replaces
that function's INCLUDE_ASM line, its staging placeholder comment (`/* NAME: asm */`,
`/* NAME: asm -- PARKED ... */`) or its //@-tagged definition in SRC (rest of the unit
unchanged), all are compiled in parallel, and one line per version is printed
(status, bad, compiled length, score; COMPILE ERROR with the message).
--version NAME (batch 289; repeatable or a comma list): only that version of FILE, as
tools/regwhatif.py takes it - `--variants v.c --version best3 --short` shows one version's diff.

Numbers: "orig N" is the original function's length in instructions (its size in
config/functions.csv minus the alignment nops: the same for every variant); "bad" counts
differing aligned instructions plus unpaired ones; the score is equal instructions divided
by the longer of the two lengths (0..100%).

-c takes compiler ids (directory names under tools/compilers/), comma separated,
"all", or short forms like b210 / 2.4 (unique substring of an id).
--matrix FILE: one flag set per line (# comments allowed).

Comparison: instructions are aligned on opcode+registers (immediates ignored),
then compared exactly, except fields covered by a relocation in the compiled
object (jal target, %hi/%lo, %gp_rel ...), which are masked. Addresses implied
by those relocations are checked for consistency (one symbol = one address) and
listed with --syms. Status MATCH = same length and every word equal after
masking; MATCH* = that, but a symbol resolves to two different addresses.
LABELS: (batch 235, report only) under a MATCH / MATCH* function whose references aim at
other labels than the original's - a symbol with a known address (func_ / D_ / jtbl_XXXXXXXX,
a config/symbol_addrs.txt name, a tagged function) used where the original uses another
address: two stores / loads / calls to separate labels in swapped order, which the masking
hides and only the build's sha1 shows. Aliases (`sym + off`) compare by address.
layout (batch 255, report only, with --data): the object's data sections laid out as the
linker will place them (object order, each at its alignment) against the original's
addresses - `layout .rodata OK ...` or a `GAP` line per item that would land elsewhere
(guide section 2: how to read it; layout_lines below).

--brief (batch 273): the shortest useful output. On a whole file only the functions that do
not match get a line (with -f the named ones always do). Each such line (or version line) ends with
its class from tools/wall.py (`[regs] same instructions, other registers at 6 place(s) ...`;
1 referent, 2 calls, 3 flow, 4 regs / order / code - the first that differs), followed by the
rows around its first difference (for --variants: of the best version only, under `best:`);
--data prints only the data / layout lines that are not clean; no compiler output, no
--diff / --short. The default output is unchanged (tools/verify.sh and harness_all.py read it).

--opdiff (batch 283): for each function that does not match (--variants: the best version) the
two instruction lists aligned on their MNEMONICS only (difflib; registers, immediates and
relocations ignored) - one `@@` hunk per stretch where they differ, two equal rows around it
(`-` only in the original, `+` only in ours, `!` another mnemonic in the same place), then
`ours has more: ...; ours lacks: ...`. For a large function whose length differs by one or two
instructions: --diff aligns on opcode + registers, so after a register change it can pair the
wrong rows for a long stretch; this shows the added / missing instruction at once (batch 261
Part C). Works with --brief.

Exit code 0 if every checked function matched for at least one combination.
--data on a file with no //@ functions (a staging file whose functions are all parked or
asm, batch 97) only compiles it: `0/0 match` and exit 0, or COMPILE ERROR and exit 1.

Many copies per compile (batch 277): a --variants run of 8 versions or more compiles them as
renamed copies (NAME__vK), up to 64 per translation unit, the chunks in parallel - the fixed part
of a compile (~0.6 s) is paid per chunk, not per version. Each copy is scored exactly as a
single compile would be (study 286: identical code); the best version and the MATCH versions are
compiled again alone and that compile is the line printed (a differing copy gets a note).
Versions whose text around the function differs go into separate chunks; a chunk that fails
falls back to one compile per version. A `multi:` line says what ran. --single (or the
environment variable MWCC_TRY_SINGLE=1, e.g. for tools/check_parked.sh) forces one compile per
version, --multi the copies below 8 versions.

--timeout SEC (default 120; batch 221): the limit of ONE compile. A compile that does not
finish in time is killed and reported as one line (`TIMEOUT` for a --variants version, a
COMPILE ERROR line otherwise) - the other versions of a --variants run still get their lines
(before, one slow version, e.g. a pragma_variants.py `--set all` version, aborted the whole
run without a table).
"""
import argparse
import concurrent.futures as cf
import difflib
import os
import re
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile
import threading

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CC_DIR = os.path.join(ROOT, "tools", "compilers")
CACHE = "/tmp/mwcc_cc"  # in-container copy of the compilers (9p is ~15x slower)

# Current best guess for the game's settings (see docs/compiler.md).


def _compiler_txt():
    """cc and cflags from config/compiler.txt, the same file configure.py (the build) reads."""
    out = {}
    path = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "config", "compiler.txt")
    for line in open(path):
        if "=" in line and not line.lstrip().startswith("#"):
            k, v = line.split("=", 1)
            out[k.strip()] = v.strip()
    return out


DEFAULT_CC = _compiler_txt()["cc"]
DEFAULT_FLAGS = _compiler_txt()["cflags"]
BASE_FLAGS = ["-c", "-nostdinc", "-stderr"]

ELF_DEFAULT = os.path.join(ROOT, "disc", "SLUS_214.62")
GP_DEFAULT = 0x3A3EF0
TEXT_END = 0x356100

R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16 = 2, 4, 5, 6, 7


# --------------------------------------------------------------------- ELF in
class Image:
    def __init__(self, path):
        d = open(path, "rb").read()
        phoff, = struct.unpack_from("<I", d, 0x1C)
        phnum, = struct.unpack_from("<H", d, 0x2C)
        self.segs = []
        for i in range(phnum):
            t, off, va, pa, fsz, msz, fl, al = struct.unpack_from("<8I", d, phoff + 32 * i)
            if t == 1 and fsz:
                self.segs.append((va, off, fsz))
        self.d = d
        self._starts = None

    def bytes(self, va, n):
        for sva, off, fsz in self.segs:
            if sva <= va and va + n <= sva + fsz:
                return self.d[off + va - sva:off + va - sva + n]
        return None

    def word(self, va):
        for sva, off, fsz in self.segs:
            if sva <= va < sva + fsz:
                return struct.unpack_from("<I", self.d, off + va - sva)[0]
        raise ValueError("address %#x not in image" % va)

    def starts(self):
        """Likely function starts: jal targets + 16-aligned code after jr ra/padding."""
        if self._starts is None:
            va0, off, fsz = self.segs[0]
            n = (min(TEXT_END, va0 + fsz) - va0) // 4
            W = struct.unpack_from("<%dI" % n, self.d, off)
            s = set()
            for i, x in enumerate(W):
                if (x >> 26) == 3:
                    s.add(((x & 0x3FFFFFF) << 2) | ((va0 + 4 * i) & 0xF0000000))
                elif x == 0x03E00008:
                    j = i + 2
                    while j < n and W[j] == 0:
                        j += 1
                    if j < n and (va0 + 4 * j) % 16 == 0:
                        s.add(va0 + 4 * j)
            self._starts = sorted(s)
        return self._starts

    def extent(self, addr, size=None):
        """Words of the original function at addr, trailing nop padding removed. With the
        function's size (config/functions.csv) the length is exact; without it the end is
        guessed from the next likely function start."""
        import bisect
        if size:
            end = addr + size
        else:
            st = self.starts()
            k = bisect.bisect_right(st, addr)
            end = st[k] if k < len(st) else TEXT_END
            end = min(end, addr + 0x4000)
        ws = [self.word(a) for a in range(addr, end, 4)]
        n = len(ws)
        while ws and ws[-1] == 0:
            ws.pop()
        # a trailing nop that is the delay slot of a jump/return is code, not padding
        if ws and len(ws) < n and is_jump(ws[-1]):
            ws.append(0)
        return ws


def function_sizes():
    """address -> size from config/functions.csv (the split's function table), {} if missing."""
    path = os.path.join(ROOT, "config", "functions.csv")
    out = {}
    if os.path.exists(path):
        import csv
        for r in csv.DictReader(open(path)):
            out[int(r["addr"], 16)] = int(r["size"], 16)
    return out


def is_jump(w):
    op = w >> 26
    if op == 0 and (w & 0x3F) in (8, 9):  # jr, jalr
        return True
    if op in (2, 3):  # j, jal
        return True
    if op == 4 and ((w >> 16) & 0x3FF) == 0:  # b (beq zero,zero)
        return True
    return False


# --------------------------------------------------------------------- .o in
def read_obj(path):
    """Return {func_name: (bytes, [(offset, type, symname, symvalue_is_section)])}."""
    from elftools.elf.elffile import ELFFile
    from elftools.elf.relocation import RelocationSection
    out = {}
    with open(path, "rb") as f:
        e = ELFFile(f)
        symtab = e.get_section_by_name(".symtab")
        syms = list(symtab.iter_symbols())
        relsec = {}
        for sec in e.iter_sections():
            if isinstance(sec, RelocationSection):
                relsec[sec["sh_info"]] = sec
        for sym in syms:
            if sym["st_info"]["type"] != "STT_FUNC" or not isinstance(sym["st_shndx"], int):
                continue
            idx = sym["st_shndx"]
            sec = e.get_section(idx)
            data = sec.data()
            lo, size = sym["st_value"], sym["st_size"]
            body = data[lo:lo + size]
            rels = []
            if idx in relsec:
                for r in relsec[idx].iter_relocations():
                    off = r["r_offset"] - lo
                    if 0 <= off < size:
                        s = syms[r["r_info_sym"]]
                        name = s.name
                        if s["st_info"]["type"] == "STT_SECTION" or not name:
                            name = "<%s+%#x>" % (e.get_section(s["st_shndx"]).name
                                                 if isinstance(s["st_shndx"], int) else "?", s["st_value"])
                        rels.append((off, r["r_info_type"], name))
            # keep .rel.text TABLE order: MWCC writes each HI16 directly followed by its LO16
            # and GNU ld pairs them in that order (batch 74/75; offset order mis-pairs them
            # when luis of one symbol with different %hi are interleaved)
            out[sym.name] = (body, rels)
    return out


# ----------------------------------------------------------------- compare
def opkey(w):
    """Opcode + registers, immediates removed (for alignment only)."""
    op = w >> 26
    if op in (0, 0x1C, 0x10, 0x11, 0x12):  # SPECIAL, MMI, COP0/1/2 register forms
        if op == 0x11 and ((w >> 21) & 31) == 8:  # bc1x: has an offset
            return w & 0xFFFF0000
        return w
    if op in (2, 3):
        return w & 0xFC000000
    return w & 0xFFFF0000


def reloc_mask(t):
    if t == R_MIPS_26:
        return 0x03FFFFFF
    if t == R_MIPS_32:
        return 0xFFFFFFFF
    return 0x0000FFFF  # HI16, LO16, GPREL16, PC16, MWCC custom


def sext16(x):
    return x - 0x10000 if x & 0x8000 else x


def compare(orig, comp, rels, base, gp):
    """orig/comp: lists of words. Returns dict with status, rows, symbols."""
    rmask = {}
    rinfo = {}
    for off, t, name in rels:
        rmask[off // 4] = reloc_mask(t)
        rinfo[off // 4] = (t, name)
    sm = difflib.SequenceMatcher(None, [opkey(x) for x in orig], [opkey(x) for x in comp], autojunk=False)
    rows = []  # (i or None, j or None, ok)
    pairs = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal" or (tag == "replace" and i2 - i1 == j2 - j1):
            for k in range(i2 - i1):
                pairs.append((i1 + k, j1 + k))
        else:
            n = max(i2 - i1, j2 - j1)
            for k in range(n):
                i = i1 + k if i1 + k < i2 else None
                j = j1 + k if j1 + k < j2 else None
                if i is not None and j is not None:
                    pairs.append((i, j))
                else:
                    rows.append((i, j, False))
    for i, j in pairs:
        m = ~rmask.get(j, 0) & 0xFFFFFFFF
        rows.append((i, j, (orig[i] & m) == (comp[j] & m)))
    rows.sort(key=lambda r: (r[0] if r[0] is not None else (r[1] if r[1] is not None else 0) - 0.5,
                             r[1] if r[1] is not None else -1))
    bad = sum(1 for r in rows if not r[2])
    # symbol addresses implied by the original
    syms = {}
    refs = []  # (offset in the compiled function, symbol, address the original implies for it)
    jmap = {j: i for i, j in pairs}
    pend_hi = {}
    for off, t, name in rels:  # table order (HI16 then its LO16s), not offset order
        j = off // 4
        i = jmap.get(j)
        if i is None:
            continue
        o, c = orig[i], comp[j]
        pc = base + 4 * i
        if t == R_MIPS_26:
            addr = (((o & 0x3FFFFFF) << 2) | (pc & 0xF0000000)) - ((c & 0x3FFFFFF) << 2)
            syms.setdefault(name, set()).add(addr)
            refs.append((off, name, addr & 0xFFFFFFFF))
        elif t == R_MIPS_GPREL16:
            addr = gp + sext16(o & 0xFFFF) - sext16(c & 0xFFFF)
            syms.setdefault(name, set()).add(addr)
            refs.append((off, name, addr & 0xFFFFFFFF))
        elif t == R_MIPS_HI16:
            pend_hi[name] = (o & 0xFFFF, c & 0xFFFF)
        elif t == R_MIPS_LO16 and name in pend_hi:
            ho, hc = pend_hi[name]
            addr = ((ho << 16) + sext16(o & 0xFFFF)) - ((hc << 16) + sext16(c & 0xFFFF))
            syms.setdefault(name, set()).add(addr & 0xFFFFFFFF)
            refs.append((off, name, addr & 0xFFFFFFFF))
    inconsistent = [n for n, a in syms.items() if len(a) > 1]
    if bad == 0 and len(orig) == len(comp):
        status = "MATCH*" if inconsistent else "MATCH"
    else:
        status = "diff"
    n = max(len(orig), len(comp))
    good = sum(1 for r in rows if r[2])
    score = 100.0 * good / n if n else 100.0   # equal instructions / longer side: 0..100
    return dict(status=status, bad=bad, n_orig=len(orig), n_comp=len(comp), score=score,
                rows=rows, syms=syms, inconsistent=inconsistent, rinfo=rinfo, refs=refs)


# ------------------------------------------------- label order (batch 235)
# The comparison masks relocated fields, so two stores of one value to two labels (or two
# calls, two loads) in swapped order still say MATCH; only the build's sha1 caught them
# (batches 231, 233). Each reference of the compiled function implies the address the
# original used there (above: original target - our addend); a symbol whose own address is
# known (a splat label func_ / D_ / jtbl_XXXXXXXX, a name of config/symbol_addrs.txt, a tagged
# function of the file) must sit exactly there. An alias (a label inside an object reached
# as `sym + off`) compares by address, so it is silent. Report only: one `LABELS:` line.
LABEL_ADDR = re.compile(r"^(?:func|D|jtbl)_([0-9A-Fa-f]{8})$")
_ADDRS = None


def named_addrs():
    """name -> address of config/symbol_addrs.txt."""
    global _ADDRS
    if _ADDRS is None:
        _ADDRS = {}
        for line in open(os.path.join(ROOT, "config", "symbol_addrs.txt"), encoding="latin-1"):
            m = re.match(r"\s*(?://\s*ld:\s*)?([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+)", line)  # `// ld:` = linker-only (batch 265)
            if m:
                _ADDRS[m.group(1)] = int(m.group(2), 16)
    return _ADDRS


def label_line(res, funcaddr=None):
    """None, or the LABELS line of a function whose references aim at other labels than the
    original's (first differing pair, in the compiled function's order)."""
    bad = []
    for off, name, addr in sorted(res.get("refs", ())):
        own = named_addrs().get(name)
        if own is None:
            m = LABEL_ADDR.match(name)
            own = int(m.group(1), 16) if m else (funcaddr or {}).get(name)
        if own is not None and own != addr:
            bad.append((off, name, own, addr))
    if not bad:
        return None
    off, name, own, addr = bad[0]
    return ("LABELS: +%#x %s (%#x) where the original has %#x%s - the harness masks labels, the sha1 "
            "will differ (store / load order to separate labels?)" % (
                off, name, own, addr, (", and %d more" % (len(bad) - 1)) if len(bad) > 1 else ""))


# ----------------------------------------------------------------- compile
def resolve_ccs(spec):
    ids = sorted(x for x in os.listdir(CC_DIR) if os.path.isdir(os.path.join(CC_DIR, x)))
    if spec in ("all", "*"):
        return ids
    out = []
    for s in spec.split(","):
        s = s.strip()
        if s in ids:
            out.append(s)
            continue
        if re.fullmatch(r"b\d+", s):
            m = [x for x in ids if x.split("-")[1].endswith(s)]
        else:
            m = [x for x in ids if s in x]
        if len(m) != 1:
            sys.exit("compiler spec %r matches %r" % (s, m))
        out.append(m[0])
    return out


def cc_exe(ccid):
    src = os.path.join(CC_DIR, ccid)
    dst = os.path.join(CACHE, ccid)
    if os.path.isdir("/tmp") and os.access("/tmp", os.W_OK):
        if not os.path.exists(os.path.join(dst, ".ok")):
            # pid + thread id: two threads of one process (compile_check_only's proto_check
            # next to compile_one) copied into the same directory on a cold cache (batch 253)
            tmp = dst + ".%d.%d" % (os.getpid(), threading.get_ident())
            shutil.rmtree(tmp, ignore_errors=True)
            shutil.copytree(src, tmp)
            try:
                os.rename(tmp, dst)
            except OSError:
                shutil.rmtree(tmp, ignore_errors=True)
            open(os.path.join(dst, ".ok"), "w").close()
        src = dst
    for n in os.listdir(src):
        if n.lower().startswith("mwcc") and n.lower().endswith(".exe"):
            return os.path.join(src, n)
    raise FileNotFoundError("no mwcc*.exe in " + src)


COMPILE_TIMEOUT = 120   # seconds per compile; --timeout (batch 221)
TIMEOUT_MSG = "TIMEOUT"


def compile_one(ccid, flags, src, outdir, extra):
    exe = cc_exe(ccid)
    obj = os.path.join(outdir, "%s__%s.o" % (ccid, re.sub(r"[^A-Za-z0-9]+", "_", flags).strip("_") or "none"))
    cmd = ["wibo", exe] + BASE_FLAGS + extra + shlex.split(flags) + [src, "-o", obj]
    try:
        p = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=COMPILE_TIMEOUT)
    except subprocess.TimeoutExpired:
        # subprocess.run has killed the compiler; report it instead of aborting the caller's
        # ThreadPoolExecutor.map (which re-raised the exception and printed no table)
        return None, "%s: the compile did not finish in %d s" % (TIMEOUT_MSG, COMPILE_TIMEOUT), cmd
    msg = p.stdout.decode("latin-1", "replace")
    if p.returncode != 0 or not os.path.exists(obj):
        return None, msg, cmd
    return obj, msg, cmd


# ------------------------------------------------- calls without a prototype (batch 169)
# MWCC compiles a call to an undeclared name silently as an implicit `int f()` call - also a
# macro used above its #define (batch 170: `T2F9_PY(x)` became a `jal T2F9_PY`, and the miss
# looked like register allocation). Two checks, both only print WARNING lines:
#  - every object: undefined symbols that are neither splat labels (func_ / D_ / jtbl_ ...)
#    nor names in config/symbol_addrs.txt - the real link would fail on them;
#  - default and --data runs (not --variants): one more compile with -requireprotos (the
#    objects of all 93 units were byte-identical with it, batch 169), which reports each call
#    of a function that has no prototype in scope (an undeclared func_X also gets its float
#    arguments promoted to double: guide section 3, `fptodp`). MWCC_TRY_NOPROTO=1 skips it.
SPLAT_LABEL = re.compile(r"^(func|D|jtbl|L|B|lbl)_[0-9A-Fa-f]{6,8}$")
_KNOWN = None


def known_names():
    """Names of config/symbol_addrs.txt (the named symbols the link knows)."""
    global _KNOWN
    if _KNOWN is None:
        _KNOWN = set()
        for line in open(os.path.join(ROOT, "config", "symbol_addrs.txt"), encoding="latin-1"):
            m = re.match(r"\s*(?://\s*ld:\s*)?([A-Za-z_.$][\w.$]*)\s*=\s*0x", line)
            if m:
                _KNOWN.add(m.group(1))
    return _KNOWN


def unknown_undefined(obj):
    """Undefined symbols of the object that no game symbol has (sorted names)."""
    from elftools.elf.elffile import ELFFile
    out = set()
    with open(obj, "rb") as f:
        for s in ELFFile(f).get_section_by_name(".symtab").iter_symbols():
            if (s["st_shndx"] == "SHN_UNDEF" and s.name and not SPLAT_LABEL.match(s.name)
                    and s.name not in known_names()):
                out.add(s.name)
    return sorted(out)


def proto_check(ccid, flags, src, outdir, extra):
    """Compile with -requireprotos; [(line, name)] of the calls MWCC finds without a prototype
    (None if the compile failed for another reason - the main compile reports that)."""
    if os.environ.get("MWCC_TRY_NOPROTO"):
        return []
    d = os.path.join(outdir, "requireprotos")
    os.makedirs(d, exist_ok=True)
    obj, msg, cmd = compile_one(ccid, flags + " -requireprotos", src, d, extra)
    ls = msg.splitlines()
    out = []
    for i, l in enumerate(ls):
        if not re.match(r"#\s+Error:", l) or i + 1 >= len(ls) or "no prototype" not in ls[i + 1]:
            continue
        m = re.match(r"#\s+(\d+): ", ls[i - 1]) if i else None
        c = re.search(r"\^+", l)
        name = ls[i - 1][c.start():c.end()] if m and c else "?"
        out.append((int(m.group(1)) if m else 0, name.strip()))
    if obj is None and not out:
        return None
    return out


def print_warnings(protos, unknown, indent="  "):
    if protos:
        print("%sWARNING: call without a prototype (MWCC -requireprotos): %s" % (
            indent, ", ".join("line %d %s" % p for p in protos[:12]) + (" ..." if len(protos) > 12 else "")))
    if unknown:
        print("%sWARNING: undefined symbol(s) no game symbol has - the link would fail (a macro used "
              "above its #define? a missing declaration?): %s" % (indent, ", ".join(unknown)))


# ----------------------------------------------------------------- output
def disasm(w, va):
    try:
        import rabbitizer
        rabbitizer.config.regNames_gprAbiNames = rabbitizer.Abi.O32
        ins = rabbitizer.Instruction(w, vram=va, category=rabbitizer.InstrCategory.R5900)
        return ins.disassemble().replace("        ", " ")
    except Exception:
        return ".word 0x%08x" % w


def diff_row(addr, orig, comp, res, i, j, ok):
    lo = "%06x %08x %-34s" % (addr + 4 * i, orig[i], disasm(orig[i], addr + 4 * i)[:34]) if i is not None else " " * 51
    if j is not None:
        r = res["rinfo"].get(j)
        rr = (" <%s %s>" % ({4: "26", 5: "hi", 6: "lo", 7: "gp"}.get(r[0], str(r[0])), r[1])) if r else ""
        ro = "%04x %08x %s%s" % (4 * j, comp[j], disasm(comp[j], addr + 4 * j)[:34], rr)
    else:
        ro = ""
    return "%s %s %s" % (lo, " " if ok else "|", ro)


def print_diff(fn, addr, orig, comp, res, only_bad=False):
    print("--- %s @ %#x   orig %d insns | compiled %d insns   [%s, %d bad]" % (
        fn, addr, len(orig), len(comp), res["status"], res["bad"]))
    for i, j, ok in res["rows"]:
        if only_bad and ok:
            continue
        print(diff_row(addr, orig, comp, res, i, j, ok))


# ------------------------------------------------------------- --opdiff (batch 283)
def mnemonic(w, va):
    t = disasm(w, va)
    if t.startswith(".word") and "# " in t:   # e.g. cvt.w.s: rabbitizer shows it as data (R5900)
        t = t.split("# ", 1)[1]
    s = t.split(None, 1)
    return s[0] if s else "?"


def print_opdiff(fn, addr, orig, comp, res=None, context=2):
    """The two functions aligned on their mnemonics only (difflib; registers, immediates and
    relocations ignored): one `@@` hunk per stretch where the mnemonic sequences differ, with
    `context` equal rows around it, then the mnemonics one side has more of. For a large
    function whose length differs by one or two instructions, where --diff's alignment (opcode
    + registers) pairs the wrong rows after a register change (batch 261 Part C)."""
    from collections import Counter
    mo = [mnemonic(w, addr + 4 * i) for i, w in enumerate(orig)]
    mc = [mnemonic(w, addr + 4 * j) for j, w in enumerate(comp)]
    sm = difflib.SequenceMatcher(None, mo, mc, autojunk=False)
    ops = sm.get_opcodes()
    neq = sum(i2 - i1 for t, i1, i2, _, _ in ops if t == "equal")
    nh = sum(1 for t, *_ in ops if t != "equal")
    print("--- %s @ %#x   opdiff: orig %d | compiled %d insns, %d equal mnemonics, %d hunk(s)%s" % (
        fn, addr, len(orig), len(comp), neq, nh, ("  [%s]" % res["status"]) if res else ""))

    def row(i, j, mark):
        lo = "%06x %-34s" % (addr + 4 * i, disasm(orig[i], addr + 4 * i)[:34]) if i is not None else " " * 41
        ro = "%04x %s" % (4 * j, disasm(comp[j], addr + 4 * j)[:34]) if j is not None else ""
        print(("%s %s %s" % (lo, mark, ro)).rstrip())

    for group in (sm.get_grouped_opcodes(context) if nh else []):
        t0, i1, _, j1, _ = group[0]
        print("@@ orig %06x (#%d) / ours %04x (#%d)" % (addr + 4 * i1, i1, 4 * j1, j1))
        for t, i1, i2, j1, j2 in group:
            if t == "equal":
                for k in range(i2 - i1):
                    row(i1 + k, j1 + k, " ")
            elif t == "replace" and i2 - i1 == j2 - j1:
                for k in range(i2 - i1):
                    row(i1 + k, j1 + k, "!")
            else:
                for i in range(i1, i2):
                    row(i, None, "-")
                for j in range(j1, j2):
                    row(None, j, "+")
    co, cc = Counter(mo), Counter(mc)
    more = sorted((cc - co).items())
    less = sorted((co - cc).items())
    fmt = lambda xs: ", ".join(m if n == 1 else "%s x%d" % (m, n) for m, n in xs)
    if more or less:
        print("    ours has more: %s; ours lacks: %s" % (fmt(more) or "-", fmt(less) or "-"))


# ------------------------------------------------------------- --brief (batch 273)
def brief_class(orig, comp, res, addr, label=None):
    """(class, detail) of tools/wall.py for one compared function."""
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import wall
    try:
        return wall.classify(orig, comp, res, addr, label)
    except Exception as ex:  # report only: never let the class break a compare
        return "?", "%s: %s" % (type(ex).__name__, ex)


def brief_window(addr, orig, comp, res, before=2, after=5, indent="      "):
    """The rows around the first differing one (side by side, as --diff prints them)."""
    rows = res["rows"]
    k = next((n for n, r in enumerate(rows) if not r[2]), None)
    if k is None:
        return
    for i, j, ok in rows[max(0, k - before):k + after + 1]:
        print(indent + diff_row(addr, orig, comp, res, i, j, ok))


def brief_tag(cls, detail, width=150):
    s = "[%s] %s" % (cls, detail) if detail else "[%s]" % cls
    return s if len(s) <= width else s[:width - 3] + "..."


def print_data_brief(fn, *args):
    """Run check_data and print only what is not clean (no `data OK`, `bss`, `layout ... OK`)."""
    import contextlib
    import io
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        bad = fn(*args)
    for line in buf.getvalue().splitlines():
        if re.match(r"\s+data\s+(OK|bss)\b", line) or re.match(r"\s+layout\s+\S+\s+OK\b", line):
            continue
        print(line)
    return bad


def parse_annotations(src):
    fns = []
    for line in open(src, encoding="latin-1"):
        m = re.match(r"\s*//@\s*(\w+)\s+(0x[0-9A-Fa-f]+)", line)
        if m:
            fns.append((m.group(1), int(m.group(2), 16)))
    return fns


def check_data(obj, implied, img, funcaddr=None, asmdir=None):
    """Compare the object's data (.rodata/.data/.sdata items) with the game's bytes.

    The code comparison masks relocated fields, so a wrong string literal or table
    would still say MATCH. Each data symbol's address comes from the relocations of
    the compared functions (the address the original code uses for it), from its
    name (D_XXXXXXXX), or from a pointer to it inside data whose address is known
    (e.g. a table of string pointers). Relocated words inside the data are masked,
    except a word that points into the code of a tagged function (`funcaddr`: name ->
    original address): a jump-table entry. Its target is checked against the original
    word (batch 167: a switch whose case bodies sat in another order than the
    original's matched instruction for instruction, said `data OK`, and broke the sha1).
    Returns the number of items that differ."""
    from elftools.elf.elffile import ELFFile
    from elftools.elf.relocation import RelocationSection
    bad = 0
    funcaddr = funcaddr or {}
    with open(obj, "rb") as f:
        e = ELFFile(f)
        secs = list(e.iter_sections())
        symlist = list(e.get_section_by_name(".symtab").iter_symbols())
        # tagged functions per section: (start, end, original address) for jump-table targets
        code = {}
        for sym in symlist:
            if sym["st_info"]["type"] == "STT_FUNC" and isinstance(sym["st_shndx"], int) \
                    and funcaddr.get(sym.name) is not None:
                code.setdefault(sym["st_shndx"], []).append(
                    (sym["st_value"], sym["st_value"] + sym["st_size"], funcaddr[sym.name], sym.name))

        def code_target(tgt, addend):
            """Original address of a data word relocated against code, or None."""
            s = symlist[tgt]
            sh = s["st_shndx"]
            if not isinstance(sh, int) or sh not in code:
                return None
            t = s["st_value"] + addend
            for lo, hi, ad, fname in code[sh]:
                if lo <= t < hi:
                    return (ad + t - lo) & 0xFFFFFFFF, fname, t - lo
            return None
        relocs = {}  # section index -> [(offset, type, target symbol index)]
        for sec in secs:
            if isinstance(sec, RelocationSection):
                relocs.setdefault(sec["sh_info"], []).extend(
                    (r["r_offset"], r["r_info_type"], r["r_info_sym"]) for r in sec.iter_relocations())
        items = []
        for k, sym in enumerate(symlist):
            sh = sym["st_shndx"]
            if not isinstance(sh, int) or sym["st_info"]["type"] in ("STT_FUNC", "STT_SECTION", "STT_FILE"):
                continue
            sec = secs[sh]
            if not (sec["sh_flags"] & 2) or sec.name.startswith(".text") or not sym.name:
                continue
            size = sym["st_size"] or (sec["sh_size"] - sym["st_value"])
            addrs = set(implied.get(sym.name, set()))
            m = re.search(r"_([0-9A-F]{8})$", sym.name)
            if not addrs and m:
                addrs = {int(m.group(1), 16)}
            items.append([k, sym.name, sh, sec, sym["st_value"], size, addrs])
        # pointers inside data whose address is known give the address of their target
        known = {it[0]: next(iter(it[6])) for it in items if len(it[6]) == 1}
        for it in items:
            k, name, sh, sec, val, size, addrs = it
            if k not in known or sec["sh_type"] == "SHT_NOBITS":
                continue
            data = sec.data()
            for off, typ, tgt in relocs.get(sh, ()):
                if typ == R_MIPS_32 and val <= off < val + size:
                    ow = img.bytes(known[k] + off - val, 4)
                    if ow is None:
                        continue
                    addend = struct.unpack_from("<I", data, off)[0]
                    a = (struct.unpack("<I", ow)[0] - addend) & 0xFFFFFFFF
                    for it2 in items:
                        if it2[0] == tgt and not it2[6]:
                            it2[6] = {a}
        for k, name, sh, sec, val, size, addrs in items:
            if sec["sh_type"] == "SHT_NOBITS":
                print("    data  bss   %-22s %-7s size %#x" % (name, sec.name, size))
                continue
            if len(addrs) != 1:
                print("    data  ??    %-22s %-7s size %#x  address unknown%s" % (
                    name, sec.name, size, (" (several: %s)" % " ".join("%#x" % x for x in sorted(addrs)))
                    if addrs else " (no tagged function uses it)"))
                continue
            addr = next(iter(addrs))
            mine = bytearray(sec.data()[val:val + size])
            orig = img.bytes(addr, size)
            if orig is None:
                print("    data  ??    %-22s %-7s size %#x  %#x is outside the file image" % (name, sec.name, size, addr))
                continue
            orig = bytearray(orig)
            jbad = []
            for off, typ, tgt in relocs.get(sh, ()):
                j = off - val
                if 0 <= j < size:
                    w = 4 if typ == R_MIPS_32 else 0
                    if w:
                        ct = code_target(tgt, struct.unpack_from("<I", mine, j)[0])
                        ow = struct.unpack_from("<I", orig, j)[0]
                        if ct is not None and ct[0] != ow:
                            jbad.append("+%#x -> %s+%#x = %#x, original %#x" % (j, ct[1], ct[2], ct[0], ow))
                    mine[j:j + w] = orig[j:j + w] = bytes(w)
            if jbad:
                bad += 1
                print("    data  DIFF  %-22s %-7s size %#x  @ %#x, %d code pointer(s) aim elsewhere "
                      "(jump table: case bodies in another order?):" % (name, sec.name, size, addr, len(jbad)))
                for t in jbad[:4]:
                    print("          " + t)
            elif mine == orig:
                print("    data  OK    %-22s %-7s size %#x  @ %#x" % (name, sec.name, size, addr))
            else:
                bad += 1
                j = next(i for i in range(size) if mine[i] != orig[i])
                print("    data  DIFF  %-22s %-7s size %#x  @ %#x, first difference at +%#x:" % (
                    name, sec.name, size, addr, j))
                print("          compiled %r" % bytes(mine[max(0, j - 8):j + 24]))
                print("          original %r" % bytes(orig[max(0, j - 8):j + 24]))
        try:
            layout_lines(secs, items, asmdir)
        except Exception as ex:  # report only: never let it break the data check
            print("    layout ??    (%s: %s)" % (type(ex).__name__, ex))
    return bad


def asm_label_at(asmdir, addr):
    """Name of an asm data label (jtbl_ / D_XXXXXXXX) at addr in asmdir's .s files, or None."""
    if not asmdir or not os.path.isdir(asmdir):
        return None
    pat = re.compile(r"\b((?:jtbl|D)_%08X)\b" % addr)
    for fn in sorted(os.listdir(asmdir)):
        if fn.endswith(".s"):
            with open(os.path.join(asmdir, fn), errors="replace") as f:
                m = pat.search(f.read())
            if m:
                return m.group(1)
    return None


def layout_lines(secs, items, asmdir=None):
    """The `layout` lines of --data (batch 255; report only: no DIFF, exit code unchanged).

    The data check above compares each item with the bytes at the address the original
    uses for it, not where the linker will put it: tu_0023A040's 1-byte `""` after a jump
    table said `data OK` in staging and came out 4 bytes early in the build (batch 253 - a
    short literal is 4-aligned, the original's was 8-aligned). Here every data section of
    the object (each MWCC literal / table has its own) is laid out the way the linker does
    it - in object order, each at its own alignment - from the first section whose original
    address is known, and each section whose original address is known is compared with
    that position. One line per section name (.rodata, .data, .sdata):
      layout .rodata OK    3 items from 0x37c4c0: +0 +0x30 +0x50
      layout .rodata GAP   <item> here 0x37c50c (+0x4c), original 0x37c510 (+0x50): 4 bytes ...
    A GAP is either an asm item of the unit that the harness object does not hold (the jump
    table of an INCLUDE_ASM function, an INCLUDE_RODATA item: look at the asm data at that
    address - then the build fills it and all is well) or a C item the build would place
    off the original (give it the original's size / alignment, docs/guide/data.md). For a src/
    unit the GAP line names the asm item when asm/nonmatchings/<unit>/ has a label at the
    GAP's start (`the asm item jtbl_X starts there`): such a GAP is harmless."""
    secname, secaddr = {}, {}
    for k, name, sh, sec, val, size, addrs in sorted(items, key=lambda it: (it[2], it[4])):
        secname.setdefault(sh, name)
        if len(addrs) == 1 and sh not in secaddr:
            secaddr[sh] = next(iter(addrs)) - val
    groups = {}
    for i, sec in enumerate(secs):
        if sec["sh_type"] != "SHT_PROGBITS" or not (sec["sh_flags"] & 2) or (sec["sh_flags"] & 4) \
                or sec.name.startswith(".text") or sec["sh_size"] == 0:
            continue
        groups.setdefault(sec.name, []).append(i)
    for gname, idxs in groups.items():
        if len(idxs) < 2 or not any(i in secaddr for i in idxs):
            continue
        pos = first = None
        offs, gaps = [], []
        for i in idxs:
            sec = secs[i]
            al = max(1, sec["sh_addralign"])
            o = secaddr.get(i)
            if pos is None:
                if o is None:
                    continue  # before the first known section: cannot be placed
                pos = first = o
            else:
                pos = (pos + al - 1) // al * al
                if o is not None and o != pos:
                    gaps.append((i, pos, o))
                    pos = o
            offs.append("+%#x" % (pos - first) if pos != first else "+0")
            pos += sec["sh_size"]
        if not gaps:
            print("    layout %-7s OK    %d items from %#x: %s%s" % (
                gname, len(offs), first, " ".join(offs[:12]), " ..." if len(offs) > 12 else ""))
        for i, here, o in gaps:
            asm_item = asm_label_at(asmdir, here) if o > here else None
            why = ("%d bytes: the asm item %s starts there (the build fills them)" % (o - here, asm_item)) \
                if asm_item else \
                ("%d bytes the C object does not fill: an asm item there, or this item needs the "
                 "original's size / alignment" % (o - here)) if o > here else \
                ("the original has it %d bytes lower: C items bigger or in another order" % (here - o))
            print("    layout %-7s GAP   %-22s here %#x (+%#x), original %#x (+%#x): %s" % (
                gname, secname.get(i, "#%d" % i), here, here - first, o, o - first, why))


def split_variants(path):
    """(prefix, target tag or None, [(name, text)]) from a variants file: text before the
    first `//== NAME` line is shared by every variant; `//@ NAME 0xADDR` in it names the
    target function."""
    txt = open(path, encoding="latin-1").read()
    parts = re.split(r"^//==[ \t]*(\S*)[^\n]*\n", txt, flags=re.M)
    prefix, rest = parts[0], parts[1:]
    tag = re.search(r"^//@\s*(\w+)\s+(0x[0-9A-Fa-f]+)[^\n]*\n?", prefix, re.M)
    if tag:
        prefix = prefix[:tag.start()] + prefix[tag.end():]
    vs = [(rest[k] or "v%d" % (k // 2 + 1), rest[k + 1]) for k in range(0, len(rest), 2)]
    return prefix, (tag.group(1), int(tag.group(2), 16)) if tag else None, vs


def substitute(src_text, name, addr, body):
    """src_text with function `name` (its INCLUDE_ASM line, a staging placeholder comment
    `/* name: asm */` / `/* name: asm -- PARKED ... */` (may run over several lines; the
    form tools/promote.py reads), or its //@-tagged definition up to the next `}` in
    column 0) replaced by `body`; None if none is found."""
    tagline = "//@ %s %#x\n" % (name, addr)
    m = re.search(r'^INCLUDE_ASM\("[^"]+",\s*%s\);[^\n]*\n' % re.escape(name), src_text, re.M)
    if not m:
        m = re.search(r'^/\* %s: asm(?: \*/| --.*?\*/)[^\n]*\n' % re.escape(name), src_text, re.M | re.S)
    if m:
        return src_text[:m.start()] + tagline + body.rstrip() + "\n" + src_text[m.end():]
    m = re.search(r"^//@\s*%s\s+0x[0-9A-Fa-f]+[^\n]*\n" % re.escape(name), src_text, re.M)
    if m:
        e = re.compile(r"^\}[^\n]*\n", re.M).search(src_text, m.end())
        if e:
            return src_text[:m.start()] + tagline + body.rstrip() + "\n" + src_text[e.end():]
    return None


# ------------------------------------------------- many copies per compile (batch 277)
# A --variants run of MULTI_MIN versions or more puts the versions, renamed NAME__vK, as copies
# into one translation unit each (up to MULTI_CHUNK copies; the chunks compile in parallel) and
# cuts each copy out of the object: the fixed part of a compile (headers, the rest of the unit,
# ~0.6 s) is paid once per chunk instead of once per version (study 286: 120 versions 15.7 s ->
# 1.1 s; every copy byte-identical to its own compile). Versions whose text outside the function
# differs (a gen_variants head, a typedef) go into separate chunks; a pragma wrapper with push /
# pop stays with its copy. A chunk that does not compile, times out or lacks a copy falls back to
# one compile per version (so every error is reported per version). The best version and the
# MATCH versions (up to MULTI_RECHECK) are compiled again alone: the single compile is the judge.
MULTI_MIN = 8
MULTI_CHUNK = 64
MULTI_RECHECK = 8


def _skip_lit(text, k):
    """Index after a comment / string / char literal starting at k, or k if none starts there."""
    if text.startswith("//", k):
        e = text.find("\n", k)
        return len(text) if e < 0 else e
    if text.startswith("/*", k):
        e = text.find("*/", k + 2)
        return len(text) if e < 0 else e + 2
    if text[k] in "\"'":
        q, j = text[k], k + 1
        while j < len(text) and text[j] != q:
            j += 2 if text[j] == "\\" else 1
        return j + 1
    return k


def func_span(text, name):
    """(start, end) of the definition of `name` in text: from the start of its line (or of the
    line before, when the return type stands alone there) to after its closing brace; None if
    the text has no definition of it."""
    for m in re.finditer(r"\b%s\s*\(" % re.escape(name), text):
        k, depth = m.end() - 1, 0
        while k < len(text):                    # the parameter list
            j = _skip_lit(text, k)
            if j != k:
                k = j
                continue
            depth += {"(": 1, ")": -1}.get(text[k], 0)
            k += 1
            if depth == 0:
                break
        while k < len(text):
            j = _skip_lit(text, k)
            if j != k:
                k = j
            elif text[k].isspace():
                k += 1
            else:
                break
        if k >= len(text) or text[k] != "{":
            continue                            # a prototype or a call
        depth = 0
        while k < len(text):                    # the body
            j = _skip_lit(text, k)
            if j != k:
                k = j
                continue
            depth += {"{": 1, "}": -1}.get(text[k], 0)
            k += 1
            if depth == 0:
                break
        start = text.rfind("\n", 0, m.start()) + 1
        if not text[start:m.start()].strip():   # `static void\nname(...)`
            start = text.rfind("\n", 0, max(0, start - 1)) + 1
        return start, k
    return None


def _pragma_only(s):
    lines = [l.strip() for l in re.sub(r"/\*.*?\*/", "", s, flags=re.S).splitlines()]
    return all(not l or l.startswith("//") or l.startswith("#pragma") for l in lines)


def multi_groups(name, vs):
    """[(key, [(version index, head, func text, tail)])] - versions that can share a translation
    unit: same text around the function, or only a push / pop pragma wrapper (kept per copy).
    Versions without a definition of `name` are left out (compiled alone)."""
    groups = {}
    for k, (vname, body) in enumerate(vs):
        sp = func_span(body, name)
        if sp is None:
            continue
        head, fn, tail = body[:sp[0]], body[sp[0]:sp[1]], body[sp[1]:]
        wrap = _pragma_only(head) and _pragma_only(tail) and (
            (not head.strip() and not tail.strip()) or ("#pragma push" in head and "#pragma pop" in tail))
        key = "" if wrap else (head, tail)
        groups.setdefault(key, []).append((k, head, fn, tail, wrap))
    return list(groups.items())


def multi_text(src_text, name, addr, prefix, members):
    """The unit with the copies of `members` in place of the function; the first keeps `name`
    (callers in the unit see a definition), the others are renamed NAME__vK.
    Returns (text, {version index: symbol})."""
    syms, parts = {}, []
    shared = members[0]
    for n, (k, head, fn, tail, wrap) in enumerate(members):
        sym = name if n == 0 else "%s__v%d" % (name, k)
        syms[k] = sym
        fn = re.sub(r"\b%s\b" % re.escape(name), sym, fn)
        parts.append((head + fn + tail) if wrap else fn)
    body = "\n".join(parts) if shared[4] else shared[1] + "\n".join(parts) + shared[3]
    txt = substitute(src_text, name, addr, (prefix.strip() + "\n\n" if prefix.strip() else "") + body)
    return txt, syms


def run_variants(a):
    """--variants: put each variant of one function into the C file in place of the function
    and compare only that function; one line per variant."""
    prefix, tag, vs = split_variants(a.variants)
    if not vs:
        sys.exit("--variants: no `//== NAME` lines in %s" % a.variants)
    if a.version:
        want = [w for v in a.version for w in v.split(",") if w]
        names = [v for v, _ in vs]
        miss = [w for w in want if w not in names]
        if miss:
            sys.exit("--version: no version %s in %s (%s%s)" % (", ".join(miss), a.variants,
                     ", ".join(names[:20]), " ..." if len(names) > 20 else ""))
        vs = [v for v in vs if v[0] in want]
    if a.func:
        n, _, ad = a.func[0].partition("@")
        tag = (n, int(ad, 16) if ad else (tag[1] if tag and tag[0] == n else None))
    if not tag:
        sys.exit("--variants: name the function with -f NAME[@ADDR] or a //@ NAME 0xADDR line before the first //==")
    name, addr = tag
    if addr is None:
        addr = dict(parse_annotations(a.src)).get(name)
        m = re.search(r"_([0-9A-F]{8})$", name)
        addr = addr if addr is not None else (int(m.group(1), 16) if m else None)
    if addr is None:
        sys.exit("--variants: no address for %s" % name)
    src = os.path.abspath(a.src)
    src_text = open(src, encoding="latin-1").read()
    repo_inc = os.path.join(ROOT, "include")
    extra = ["-I" + os.path.abspath(d) for d in a.incs + [os.path.dirname(src), repo_inc]]
    flags = a.flags[0] if a.flags else DEFAULT_FLAGS
    ccid = resolve_ccs(a.cc)[0]
    cc_exe(ccid)
    outdir = a.keep or tempfile.mkdtemp(prefix="mwcc_var_")
    os.makedirs(outdir, exist_ok=True)
    if substitute(src_text, name, addr, "") is None:
        sys.exit("--variants: %s has no INCLUDE_ASM line, placeholder comment or //@-tagged definition in %s" % (name, a.src))

    def single_job(k):
        # the shared text (externs, helpers) goes in front of each variant
        vname, body = vs[k]
        txt = substitute(src_text, name, addr, (prefix.strip() + "\n\n" if prefix.strip() else "") + body)
        d = os.path.join(outdir, "v%02d" % k)
        os.makedirs(d, exist_ok=True)
        path = os.path.join(d, os.path.basename(src))
        open(path, "w", encoding="latin-1").write(txt)
        return path, d

    sizes = function_sizes()
    img = Image(a.elf)
    orig0 = img.extent(addr, sizes.get(addr))
    tagged = dict(parse_annotations(a.src))
    tagged[name] = addr
    import time
    t0 = time.time()
    # out[k] = (obj, msg, symbol of version k in obj, multi?)
    out = {}
    pool = cf.ThreadPoolExecutor(max_workers=max(1, a.jobs))
    use_multi = (a.multi or len(vs) >= MULTI_MIN) and not a.single and not os.environ.get("MWCC_TRY_SINGLE")
    n_multi = 0
    if use_multi:
        chunks = []
        for key, members in multi_groups(name, vs):
            if len(members) < 2:
                continue
            per = max(2, min(MULTI_CHUNK, -(-len(members) // max(1, a.jobs)), len(members)))
            per = max(per, min(16, len(members)))
            chunks += [members[i:i + per] for i in range(0, len(members), per)]
        cjobs = []
        for n, members in enumerate(chunks):
            txt, syms = multi_text(src_text, name, addr, prefix, members)
            d = os.path.join(outdir, "m%02d" % n)
            os.makedirs(d, exist_ok=True)
            path = os.path.join(d, os.path.basename(src))
            open(path, "w", encoding="latin-1").write(txt)
            cjobs.append((path, d, syms))
        for (path, d, syms), (obj, msg, cmd) in zip(cjobs, pool.map(
                lambda j: compile_one(ccid, flags, j[0], j[1], extra), cjobs)):
            if obj is None:
                continue                    # an error or a timeout: every version alone, below
            funcs = read_obj(obj)
            for k, sym in syms.items():
                if sym in funcs:
                    out[k] = (obj, msg, sym, True)
        n_multi = len(cjobs)
    rest = [k for k in range(len(vs)) if k not in out]
    paths = {k: single_job(k) for k in rest}
    for k, (obj, msg, cmd) in zip(rest, pool.map(lambda k: compile_one(ccid, flags, paths[k][0], paths[k][1], extra), rest)):
        out[k] = (obj, msg, name, False)

    parsed = {}     # object -> (read_obj, unknown_undefined): a many-copies object is read once

    def score(k):
        """(kind, data) of version k: ("timeout", why) / ("error", why) / ("missing", unk) /
        ("ok", (r, comp, unk))."""
        obj, msg, sym, multi = out[k]
        if obj is None and msg.startswith(TIMEOUT_MSG):
            return "timeout", msg.partition(": ")[2]
        if obj is None:
            ls = [l.lstrip("#").strip() for l in msg.splitlines()]
            e = next((i for i, l in enumerate(ls) if l.startswith("Error")), None)
            return "error", ("%s  (at: %s)" % (ls[e + 1] if e + 1 < len(ls) else "", ls[e - 1] if e else "")
                             if e is not None else (ls[-1] if ls else ""))
        if obj not in parsed:
            parsed[obj] = (read_obj(obj), unknown_undefined(obj))
        funcs, unk = parsed[obj]
        if sym not in funcs:
            return "missing", unk
        body, rels = funcs[sym]
        if multi:   # a copy: its own references only; a call of itself is a call of NAME
            unk = sorted(set(unk) & set(r[2] for r in rels))
            rels = [(o, t, name if n == sym else n) for o, t, n in rels]
        comp = list(struct.unpack("<%dI" % (len(body) // 4), body))
        return "ok", (compare(orig0, comp, rels, addr, a.gp), comp, unk)

    t_compiled = time.time()
    scored = {k: score(k) for k in range(len(vs))}
    t_scored = time.time()
    # the single compile is the judge: the best version and the matches again, alone
    rechecked = {}
    if n_multi:
        okk = [k for k in range(len(vs)) if scored[k][0] == "ok" and out[k][3]]
        top = max(okk, key=lambda k: scored[k][1][0]["score"], default=None)
        again = ([top] if top is not None else []) + [
            k for k in okk if k != top and scored[k][1][0]["status"].startswith("MATCH")][:MULTI_RECHECK - 1]
        apaths = {k: single_job(k) for k in again}
        for k, (obj, msg, cmd) in zip(again, pool.map(
                lambda k: compile_one(ccid, flags, apaths[k][0], apaths[k][1], extra), again)):
            copy = scored[k]
            out[k] = (obj, msg, name, False)
            scored[k] = score(k)
            s1 = copy[1][0] if copy[0] == "ok" else None
            s2 = scored[k][1][0] if scored[k][0] == "ok" else None
            same = s1 and s2 and (s1["status"], s1["bad"], s1["n_comp"], round(s1["score"], 3)) == \
                (s2["status"], s2["bad"], s2["n_comp"], round(s2["score"], 3))
            rechecked[k] = None if same else ("%s %.1f%%" % (s1["status"], s1["score"]) if s1 else copy[0])
    pool.shutdown()
    elapsed = time.time() - t0

    wid = max(len(v) for v, _ in vs)
    print("%s %#x: %d variants, orig %d insns%s" % (name, addr, len(vs), len(orig0), "" if a.brief else "   (%s %s)" % (ccid, flags)))
    best = None
    for k, (vname, _) in enumerate(vs):
        kind, data = scored[k]
        if kind == "timeout":
            print("  %-*s TIMEOUT  (%s)" % (wid, vname, data))
            continue
        if kind == "error":
            print("  %-*s COMPILE ERROR  %s" % (wid, vname, data))
            continue
        if kind == "missing":
            print("  %-*s missing (no function %s in the object)" % (wid, vname, name))
            print_warnings(None, data, "    ")
            continue
        r, comp, unk = data
        lab = label_line(r, tagged) if r["status"].startswith("MATCH") else None
        cls = brief_class(orig0, comp, r, addr, lab) if a.brief else None
        print("  %-*s %-6s %3d bad  comp %3d  %5.1f%%%s%s" % (wid, vname, r["status"], r["bad"], len(comp), r["score"],
              ("  inconsistent: " + ",".join(r["inconsistent"])) if r["inconsistent"] else "",
              ("  " + brief_tag(*cls, width=110)) if cls and cls[0] != "match" else ""))
        if rechecked.get(k):
            print("    (the copy in the many-copies compile said %s; this line is its own compile)" % rechecked[k])
        if lab:
            print("    " + lab)
        print_warnings(None, unk, "    ")
        if (a.diff or a.short) and not a.brief and not (a.short and r["status"] == "MATCH"):
            print_diff("%s [%s]" % (name, vname), addr, orig0, comp, r, only_bad=a.short)
        if best is None or r["score"] > best[1]:
            best = (vname, r["score"], r["status"], comp, r, cls)
    if n_multi:
        print("multi: %d of %d versions as copies in %d compile(s), %d alone, %d re-checked alone; %.1f s "
              "(compiles %.1f, scores %.1f, re-check %.1f)" % (
                  sum(1 for k in out if k not in rechecked and out[k][3]) + len(rechecked), len(vs), n_multi,
                  len(rest), len(rechecked), elapsed, t_compiled - t0, t_scored - t_compiled, elapsed - (t_scored - t0)))
    if best:
        print("best: %s (%s, %.1f%%)%s" % (best[0], best[2], best[1],
                                            ("  " + brief_tag(*best[5])) if best[5] and best[5][0] != "match" else ""))
        if a.brief and best[5] and best[5][0] != "match":
            brief_window(addr, orig0, best[3], best[4], indent="  ")
        if a.opdiff and best[2] != "MATCH":
            print_opdiff("%s [%s]" % (name, best[0]), addr, orig0, best[3], best[4])
    if not a.keep:
        shutil.rmtree(outdir, ignore_errors=True)
    sys.exit(0 if best and best[2].startswith("MATCH") else 1)


def compile_check_only(a):
    """--data on a file without //@ functions (a staging file whose functions are all parked or
    asm, batch 97): nothing to compare, so only check that the file compiles; prints a
    `0/0 match` line (tools/verify.sh reads it) and exits non-zero on a compile error."""
    repo_inc = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "include")
    src = os.path.abspath(a.src)
    extra = ["-I" + os.path.abspath(d) for d in a.incs + [os.path.dirname(src), repo_inc]]
    fl = (list(a.flags) or [DEFAULT_FLAGS])[0]
    c = resolve_ccs(a.cc)[0]
    outdir = a.keep or tempfile.mkdtemp(prefix="mwcc_try_")
    os.makedirs(outdir, exist_ok=True)
    cc_exe(c)   # warm the compiler cache before the two threads below use it (batch 253)
    with cf.ThreadPoolExecutor(max_workers=2) as ex:
        fp = ex.submit(proto_check, c, fl, src, outdir, extra)
        obj, msg, cmd = compile_one(c, fl, src, outdir, extra)
        protos = fp.result()
    if obj is None:
        print("%-26s %-28s COMPILE ERROR" % (c, fl))
        print("  " + " ".join(cmd))
        print("  " + msg.strip().replace("\n", "\n  "))
        sys.exit(1)
    print("%-26s %-28s 0/0 match (no //@ functions: compile check only)" % (c, fl))
    print_warnings(protos, unknown_undefined(obj))
    return 0


def main():
    global COMPILE_TIMEOUT
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src")
    ap.add_argument("-f", "--func", action="append", default=[], help="NAME@0xADDR (repeatable)")
    ap.add_argument("-c", "--cc", default=DEFAULT_CC, help="compiler id(s), comma list, or 'all'")
    ap.add_argument("-F", "--flags", action="append", default=[], help="one flag set (repeatable)")
    ap.add_argument("--matrix", help="file with one flag set per line")
    ap.add_argument("-I", dest="incs", action="append", default=[], help="include dir (passed as -I)")
    ap.add_argument("--diff", action="store_true", help="side-by-side diff for each function")
    ap.add_argument("--short", action="store_true", help="like --diff, but only the differing lines")
    ap.add_argument("--opdiff", action="store_true",
                    help="per function that does not match: a diff of the mnemonics only (difflib), "
                         "for a length that differs by one or two; --variants: of the best version "
                         "(batch 283)")
    ap.add_argument("--data", action="store_true",
                    help="also compare the object's data (string literals, tables) with the game")
    ap.add_argument("--syms", action="store_true", help="list symbol addresses implied by the original")
    ap.add_argument("--elf", default=ELF_DEFAULT)
    ap.add_argument("--gp", type=lambda x: int(x, 0), default=GP_DEFAULT)
    ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 4)
    ap.add_argument("--keep", help="keep objects in this directory")
    ap.add_argument("--timeout", type=int, default=COMPILE_TIMEOUT,
                    help="seconds one compile may take (default %(default)s); a slower one is "
                         "killed and reported as one line")
    ap.add_argument("-q", "--quiet", action="store_true", help="summary lines only")
    ap.add_argument("--brief", action="store_true",
                    help="per function: its line with the class of tools/wall.py and the rows around "
                         "the first difference; --data prints only what is not clean (batch 273)")
    ap.add_argument("-g", "--grid", action="store_true",
                    help="one line per combination: M = match, m = match with symbol "
                         "inconsistency, number = differing instructions")
    ap.add_argument("--variants", metavar="FILE",
                    help="try each variant in FILE (blocks after `//== NAME` lines) in place of one "
                         "function of SRC; one result line per variant")
    ap.add_argument("--version", action="append", default=[], metavar="NAME",
                    help="--variants: only the version(s) NAME (repeatable or a comma list), e.g. for "
                         "--diff / --short / --opdiff of one version (batch 289)")
    ap.add_argument("--multi", action="store_true",
                    help="--variants: many renamed copies per compile even below %d versions" % MULTI_MIN)
    ap.add_argument("--single", action="store_true",
                    help="--variants: one compile per version (the path before batch 277)")
    a = ap.parse_args()
    COMPILE_TIMEOUT = a.timeout
    if a.variants:
        return run_variants(a)
    if a.grid:
        a.quiet = True
    if a.data:
        a.quiet = False  # the data lines are printed with the per-function lines

    fns = []
    for f in a.func:
        n, _, ad = f.partition("@")
        fns.append((n, int(ad, 16) if ad else None))
    if not fns:
        fns = parse_annotations(a.src)
    if not fns and a.data:
        return compile_check_only(a)
    if not fns:
        sys.exit("no functions: use -f NAME@ADDR or //@ NAME 0xADDR lines in the source")
    ann = dict(parse_annotations(a.src))
    fns = [(n, ad if ad is not None else ann.get(n)) for n, ad in fns]
    if any(ad is None for n, ad in fns):
        sys.exit("missing address for %r" % [n for n, ad in fns if ad is None])

    flagsets = list(a.flags)
    if a.matrix:
        for line in open(a.matrix):
            line = line.split("#")[0].strip()
            if line:
                flagsets.append(line)
    if not flagsets:
        flagsets = [DEFAULT_FLAGS]
    ccs = resolve_ccs(a.cc)
    img = Image(a.elf)
    sizes = function_sizes()
    origs = {n: img.extent(ad, sizes.get(ad)) for n, ad in fns}
    # attached form: MWCC reads a separate "/work/..." argument as an option. include/ of
    # the repo is always on the path so src/ files (common.h) compile as they are.
    repo_inc = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "include")
    src = os.path.abspath(a.src)
    extra = ["-I" + os.path.abspath(d) for d in a.incs + [os.path.dirname(src), repo_inc]]

    outdir = a.keep or tempfile.mkdtemp(prefix="mwcc_try_")
    os.makedirs(outdir, exist_ok=True)
    for c in ccs:  # copy compilers to the cache once, before the pool starts
        cc_exe(c)
    combos = [(c, fl) for c in ccs for fl in flagsets]
    results = {}
    with cf.ThreadPoolExecutor(max_workers=max(1, a.jobs)) as ex:
        # the prototype check (batch 169) runs once, for the first combination, beside the compiles
        fproto = ex.submit(proto_check, combos[0][0], combos[0][1], src, outdir, extra)
        futs = {ex.submit(compile_one, c, fl, src, outdir, extra): (c, fl) for c, fl in combos}
        for fu in cf.as_completed(futs):
            results[futs[fu]] = fu.result()
        protos = fproto.result()

    any_match = {n: False for n, _ in fns}
    data_bad = False
    wid = max(len(n) for n, _ in fns)
    if a.grid:
        print("%-26s %-22s %5s %s" % ("compiler", "flags", "match", "".join(
            "%3s" % ("s%d" % (k + 1))[-3:] for k in range(len(fns)))))
        for k, (n, ad) in enumerate(fns):
            print("  s%-3d %-28s %#x" % (k + 1, n, ad))
    total = []
    for c, fl in combos:
        obj, msg, cmd = results[(c, fl)]
        if obj is None:
            print("%-26s %-28s COMPILE ERROR" % (c, fl))
            if not a.quiet:
                print("  " + " ".join(cmd))
                print("  " + msg.strip().replace("\n", "\n  "))
            continue
        funcs = read_obj(obj)
        nmatch = 0
        line = []
        for n, ad in fns:
            if n not in funcs:
                line.append("%s=missing" % n)
                continue
            body, rels = funcs[n]
            comp = list(struct.unpack("<%dI" % (len(body) // 4), body))
            orig = origs[n]
            # The original extent is a heuristic (next detected start). If the
            # compiled code is shorter and the rest of the original begins at a
            # 16-byte boundary right after a return, trust the compiled length.
            if ad not in sizes and len(orig) > len(comp) and orig[:len(comp)] and (ad + 4 * len(comp)) % 16 == 0:
                if len(comp) >= 2 and comp[-2] == 0x03E00008:
                    orig = orig[:len(comp)]
            res = compare(orig, comp, rels, ad, a.gp)
            if res["status"].startswith("MATCH"):
                nmatch += 1
                any_match[n] = True
            line.append((n, res, orig, comp))
        total.append((nmatch, c, fl))
        if a.grid:
            cells = []
            for item in line:
                if isinstance(item, str):
                    cells.append("  -")
                else:
                    r = item[1]
                    cells.append("  M" if r["status"] == "MATCH" else "  m" if r["status"] == "MATCH*"
                                 else "%3d" % min(r["bad"], 99))
            print("%-26s %-22s %2d/%d %s" % (c, fl, nmatch, len(fns), "".join(cells)))
            continue
        print(("%d/%d match" % (nmatch, len(fns))) if a.brief else ("%-26s %-28s %d/%d match" % (c, fl, nmatch, len(fns))))
        if not a.quiet:
            for item in line:
                if isinstance(item, str):
                    print("    " + item)
                    continue
                n, res, orig, comp = item
                lab = label_line(res, ann) if res["status"].startswith("MATCH") else None
                cls = brief_class(orig, comp, res, dict(fns)[n], lab) if a.brief else None
                if cls and cls[0] == "match" and not a.func:
                    continue   # --brief on a whole file: only what does not match
                print("    %-*s %-6s %3d bad  orig %3d  comp %3d  %5.1f%%%s%s" % (
                    wid, n, res["status"], res["bad"], res["n_orig"], res["n_comp"], res["score"],
                    ("  inconsistent: " + ",".join(res["inconsistent"])) if res["inconsistent"] else "",
                    ("  " + brief_tag(*cls)) if cls and cls[0] != "match" else ""))
                if lab:
                    print("      " + lab)
                if cls and cls[0] != "match":
                    brief_window(dict(fns)[n], orig, comp, res)
            if (a.diff or a.short) and not a.brief:
                for item in line:
                    if not isinstance(item, str):
                        n, res, orig, comp = item
                        if a.short and res["status"] == "MATCH":
                            continue
                        print_diff(n, dict(fns)[n], orig, comp, res, only_bad=a.short)
            if a.opdiff:
                for item in line:
                    if not isinstance(item, str) and item[1]["status"] != "MATCH":
                        n, res, orig, comp = item
                        print_opdiff(n, dict(fns)[n], orig, comp, res)
            if a.syms:
                for item in line:
                    if not isinstance(item, str):
                        n, res, orig, comp = item
                        for s, addrs in sorted(res["syms"].items()):
                            print("      sym %-30s %s" % (s, " ".join("%#x" % x for x in sorted(addrs))))
            if a.data:
                implied = {}
                for item in line:
                    if not isinstance(item, str):
                        for sname, addrs in item[1]["syms"].items():
                            implied.setdefault(sname, set()).update(addrs)
                asmdir = None
                if os.path.basename(os.path.dirname(os.path.abspath(a.src))) == "src":
                    asmdir = os.path.join(ROOT, "asm", "nonmatchings",
                                          os.path.splitext(os.path.basename(a.src))[0])
                if (print_data_brief(check_data, obj, implied, img, dict(fns), asmdir) if a.brief
                        else check_data(obj, implied, img, dict(fns), asmdir)):
                    data_bad = True
            if msg.strip() and not a.quiet and not a.brief:
                print("  [compiler output] " + msg.strip().replace("\n", "\n  "))
        if (c, fl) == combos[0]:
            print_warnings(protos, unknown_undefined(obj))
    if len(combos) > 1:
        best = max(t[0] for t in total)
        print("best: %d/%d by %s" % (best, len(fns), "; ".join("%s %s" % (c, fl) for m, c, fl in total if m == best)))
    if not a.keep:
        shutil.rmtree(outdir, ignore_errors=True)
    sys.exit(0 if all(any_match.values()) and not data_bad else 1)


if __name__ == "__main__":
    main()
