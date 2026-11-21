#!/usr/bin/env python3
"""Suggest the .rodata range a C unit must provide (config/units.csv `rodata` column).

    tools/dk.sh python3 tools/rodata_range.py tu_001F6F20
    tools/dk.sh python3 tools/rodata_range.py tu_001F6F20 --also func_001F9200   # plan ahead

Looks at the unit's functions that are written in C (not INCLUDE_ASM in src/<unit>.c,
plus --also) and the .rodata items their original asm uses (jump tables, string
literals). Items that other units use too are left out (the C code reaches them through
an extern; they are listed as "keep it an extern"). Prints the smallest range that holds
the rest, ending at the next item so the padding after the last one is covered, and
checks every item inside it (splat's `SYM.NON_MATCHING` aliases are not listed):

  ok        used only by C functions of this unit (the C object emits it), or a jump
            table of one asm function of this unit (configure.py moves it into that
            function's INCLUDE_ASM file, mwccgap copies it)
  INCLUDE   not used by code, used by several functions of this unit, or other data
            (floats, tables) of one asm function - splat keeps those in their own .s
            (StgTexture D_0037BB08): needs an
            INCLUDE_RODATA("asm/nonmatchings/<unit>", SYM); line in the C file at its
            address position, e.g. just above the owner's INCLUDE_ASM line (works,
            StgTexture.c); or pick a smaller range
  SHARED    also used by another unit or by a C function and an asm function at once:
            avoid (reference it through an extern in C and keep it out of the range)

Needs a current split (configure.py) and build map (ninja).
"""
import argparse
import bisect
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
import progress  # noqa: E402  (c_units, map_symbols)

RODATA = (0x374300, 0x39BF00)
INC_RE = re.compile(r'^INCLUDE_ASM\("[^"]+",\s*(\w+)\);', re.M)
REF_RE = re.compile(r"%(?:hi|lo|gp_rel)\(([\w.]+)\)|\.word\s+([A-Za-z_][\w.]*)")
GLABEL = re.compile(r"^glabel (\S+)", re.M)
EXTERN_RE = re.compile(r"^\s*extern\b[^;]*?\b(D_[0-9A-F]{8})\b", re.M)


def refs_by_function():
    """function name -> set of symbols referenced, from every asm file of the split."""
    out = {}
    files = list((ROOT / "asm").glob("*.s")) + list((ROOT / "asm").glob("*matchings/**/*.s"))
    for path in files:
        text = path.read_text()
        parts = GLABEL.split(text)
        for i in range(1, len(parts), 2):
            body = parts[i + 1]
            out.setdefault(parts[i], set()).update(a or b for a, b in REF_RE.findall(body))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("unit")
    ap.add_argument("--also", action="append", default=[], help="treat this function as C too")
    a = ap.parse_args()
    units = {n: (s, e) for n, s, e in progress.c_units()}
    if a.unit not in units:
        sys.exit(f"rodata_range: {a.unit} is not a C unit in config/units.csv")
    t0, t1 = units[a.unit]
    syms = progress.map_symbols()
    addr_of = {k: v for k, v in syms.items()}
    # items the C object now emits have no name in the map: take the address from the name
    for r in {r for rs in refs_by_function().values() for r in rs}:
        m = re.search(r"_([0-9A-F]{8})$", r)
        if m and r not in addr_of:
            addr_of[r] = int(m.group(1), 16)
    src = (ROOT / "src" / f"{a.unit}.c").read_text()
    asm_funcs = set(INC_RE.findall(src))
    refs = refs_by_function()
    funcs = {f: addr_of.get(f) for f in refs if addr_of.get(f) is not None}
    unit_funcs = {f for f, ad in funcs.items() if t0 <= ad < t1}
    c_funcs = {f for f in unit_funcs if f not in asm_funcs} | set(a.also)
    users = {}
    for f, rs in refs.items():
        for r in rs:
            users.setdefault(r, set()).add(f)
    ro_syms = sorted((v, k) for k, v in addr_of.items() if RODATA[0] <= v < RODATA[1]
                     and not k.endswith(("_START", "_END", "_SIZE", "_VRAM", ".NON_MATCHING"))
                     and not k.startswith("."))
    used = sorted({(addr_of[r], r) for f in c_funcs for r in refs.get(f, ())
                   if r in addr_of and RODATA[0] <= addr_of[r] < RODATA[1]})
    # items other units use too stay in the shared data: the C code reaches them through an
    # extern, so they do not decide the range
    # items the C file declares extern (e.g. a table not defined in C) stay in the shared
    # data too, whoever uses them
    ext = set(EXTERN_RE.findall(src))
    owned = [(ad, r) for ad, r in used
             if not (users.get(r, set()) - unit_funcs) and r not in ext]
    for ad, r in used:
        if (ad, r) not in owned:
            why = "declared extern in the C file" if r in ext else "used by other units too"
            print(f"  (0x{ad:06X} {r}: {why} - keep it an extern, not in the range)")
    if not owned:
        print(f"{a.unit}: its C functions use no .rodata - leave the rodata column empty")
        return 0
    start = owned[0][0]
    addrs = [x for x, _ in ro_syms]
    i = bisect.bisect_right(addrs, owned[-1][0])
    end = addrs[i] if i < len(addrs) else RODATA[1]
    print(f"{a.unit}: rodata 0x{start:X}-0x{end:X}   (units.csv column: 0x{start:X}-0x{end:X})")
    worst = "ok"
    for ad, s in ro_syms:
        if not (start <= ad < end):
            continue
        u = users.get(s, set())
        inside = u & unit_funcs
        if u - unit_funcs or (inside & c_funcs and inside - c_funcs):
            st = "SHARED"
        elif not u or (len(inside) > 1 and not inside <= c_funcs):
            st = "INCLUDE"
        elif not inside <= c_funcs and not s.startswith("jtbl_"):
            st = "INCLUDE"  # splat migrates only jump tables into an asm function's file
        else:
            st = "ok"
        if st != "ok":
            worst = st if worst != "SHARED" else worst
        print(f"  0x{ad:06X} {s:24} {st:8} used by {', '.join(sorted(u)) or '-'}")
    if worst != "ok":
        print("  -> see the legend in tools/rodata_range.py --help")
    return 0


if __name__ == "__main__":
    sys.exit(main())
