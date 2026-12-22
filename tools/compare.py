#!/usr/bin/env python3
"""Compile a C file with the game's compiler and compare its functions with the original.

    tools/dk.sh python3 tools/compare.py src/Bullet.c                     # every function of the file
    tools/dk.sh python3 tools/compare.py src/Bullet.c -f func_001B4E90 --diff
    tools/dk.sh python3 tools/compare.py src/Bullet.c --data              # its data as well
    tools/dk.sh python3 tools/compare.py test.c -c b145,b210 -F "-O2" -F "-O4,p" -g

The functions come from `//@ NAME 0xADDR` lines in the source, one directly above each function,
or from -f NAME@0xADDR.

Instructions are compared exactly, except for fields the linker fills in (jal targets, %hi / %lo,
%gp_rel), which are masked. The addresses those fields imply are checked too: MATCH = same length
and every word equal; MATCH* = that, but one symbol would need two addresses. A `LABELS:` line
means that a reference aims at another label than in the original. "bad" counts differing and
unpaired instructions, the score is equal instructions / the longer length.

--data compares string literals, tables and jump tables with the bytes at the address the original
uses (`DIFF` = not equal). Its `layout` lines show where the linker will place each item: `OK`, or
`GAP` with the distance to the original address.

-c takes compiler ids (folder names in tools/compilers/), a unique part of one, a comma list or
`all`; --matrix FILE has one flag set per line. Exit code 0 when every function matched.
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
            # and GNU ld pairs them in that order (offset order mis-pairs them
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


# ------------------------------------------------- label order
# The comparison masks relocated fields, so two stores of one value to two labels (or two
# calls, two loads) in swapped order still say MATCH. Each reference of the compiled function
# implies the address the original used there (original target - our addend); a symbol whose own address is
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
            m = re.match(r"\s*(?://\s*ld:\s*)?([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+)", line)  # `// ld:` = linker-only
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
    return ("LABELS: +%#x %s (%#x) where the original has %#x%s: the build's sha1 "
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
            # pid + thread id: two threads of one process may copy at the same time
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


COMPILE_TIMEOUT = 120   # seconds per compile; --timeout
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


# ------------------------------------------------- calls without a prototype
# MWCC compiles a call to an undeclared name silently as an implicit `int f()` call - also a
# macro used above its #define. Two checks, both only print WARNING lines:
#  - every object: undefined symbols that are neither splat labels (func_ / D_ / jtbl_ ...)
#    nor names in config/symbol_addrs.txt - the real link would fail on them;
#  - one more compile with -requireprotos, which reports each call
#    of a function that has no prototype in scope (an undeclared func_X also gets its float
#    arguments promoted to double). SW2_NOPROTO=1 skips it.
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
    if os.environ.get("SW2_NOPROTO"):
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
    word (a switch whose case bodies sit in another order can still match instruction
    for instruction).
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
    """The `layout` lines of --data. Every data section of the object is laid out as the linker
    does it (object order, each at its own alignment) from the first section whose original address
    is known; one line per section name. A GAP is either an asm item of the unit, which the
    build fills (the line then names it), or a C item whose size or alignment is not the
    original's."""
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
    ap.add_argument("-g", "--grid", action="store_true",
                    help="one line per combination: M = match, m = match with symbol "
                         "inconsistency, number = differing instructions")
    a = ap.parse_args()
    COMPILE_TIMEOUT = a.timeout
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

    outdir = a.keep or tempfile.mkdtemp(prefix="sw2_compare_")
    os.makedirs(outdir, exist_ok=True)
    for c in ccs:  # copy compilers to the cache once, before the pool starts
        cc_exe(c)
    combos = [(c, fl) for c in ccs for fl in flagsets]
    results = {}
    with cf.ThreadPoolExecutor(max_workers=max(1, a.jobs)) as ex:
        # the prototype check runs once, for the first combination, beside the compiles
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
        print("%-26s %-28s %d/%d match" % (c, fl, nmatch, len(fns)))
        if not a.quiet:
            for item in line:
                if isinstance(item, str):
                    print("    " + item)
                    continue
                n, res, orig, comp = item
                lab = label_line(res, ann) if res["status"].startswith("MATCH") else None
                print("    %-*s %-6s %3d bad  orig %3d  comp %3d  %5.1f%%%s" % (
                    wid, n, res["status"], res["bad"], res["n_orig"], res["n_comp"], res["score"],
                    ("  inconsistent: " + ",".join(res["inconsistent"])) if res["inconsistent"] else ""))
                if lab:
                    print("      " + lab)
            if a.diff or a.short:
                for item in line:
                    if not isinstance(item, str):
                        n, res, orig, comp = item
                        if a.short and res["status"] == "MATCH":
                            continue
                        print_diff(n, dict(fns)[n], orig, comp, res, only_bad=a.short)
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
                if check_data(obj, implied, img, dict(fns), asmdir):
                    data_bad = True
            if msg.strip() and not a.quiet:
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
