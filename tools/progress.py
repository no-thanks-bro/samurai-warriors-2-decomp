#!/usr/bin/env python3
"""Decompilation progress: game (MWCC) code that is built from matching C.

    tools/dk.sh ninja progress          # or: tools/dk.sh python3 tools/progress.py [-v]

A function counts as done when it lies in a C unit (config/units.csv) and is not
an INCLUDE_ASM line of that unit's src/<name>.c. The denominator is every function
with class `mwcc` in config/functions.csv (written by tools/segmap.py); GCC library
and hand-written asm functions are not counted. Without functions.csv it falls back
to every function in 0x172000-0x356100 (from the linker map) and says so.

The number only means something when the build matches: it reads the last build
(build/SLUS_214.62.map) and warns if build/SLUS_214.62 is not the original.
"""
import argparse
import csv
import hashlib
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FUNCS = ROOT / "config/functions.csv"
UNITS = ROOT / "config/units.csv"
MAP = ROOT / "build/SLUS_214.62.map"
BIN = ROOT / "build/SLUS_214.62"
SHA1 = "fbf675a6e7b35440f08999acb01f9b34c5cb0eb4"
INC_RE = re.compile(r'^INCLUDE_ASM\("[^"]+",\s*(\w+)\);', re.M)


def c_units():
    out = []
    for line in UNITS.read_text().splitlines():
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        r = [x.strip() for x in line.split(",")]
        if r[1] != "c":
            continue
        a, b = (int(x, 16) for x in r[2].split("-"))
        out.append((r[0], a, b))
    return out


def map_symbols():
    syms = {}
    if MAP.exists():
        for m in re.finditer(r"^\s+0x([0-9a-f]{8,16})\s+([A-Za-z_.$][\w.$]*)\s*$", MAP.read_text(errors="replace"), re.M):
            syms.setdefault(m.group(2), int(m.group(1), 16))
    return syms


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-v", "--verbose", action="store_true", help="list the C functions")
    a = ap.parse_args()

    syms = map_symbols()
    if not syms:
        sys.exit("progress: build/SLUS_214.62.map missing - run tools/dk.sh ninja first")
    if FUNCS.exists():
        funcs = [(int(r["addr"], 16), int(r["size"], 16), r["name"]) for r in csv.DictReader(FUNCS.open())
                 if r["class"] == "mwcc"]
        basis = "class=mwcc functions in config/functions.csv"
    else:
        addrs = sorted(v for k, v in syms.items() if 0x100000 <= v < 0x356100 and not k.startswith(("main_", ".")))
        addrs = sorted(set(addrs))
        funcs = [(x, y - x, "") for x, y in zip(addrs, addrs[1:] + [0x356100]) if x >= 0x172000]
        basis = "FALLBACK: all symbols in 0x172000-0x356100 (config/functions.csv missing)"
    total_n, total_b = len(funcs), sum(s for _, s, _ in funcs)

    done = []
    rows = []
    for name, a0, b0 in c_units():
        src = ROOT / "src" / f"{name}.c"
        asm = {syms.get(n) for n in INC_RE.findall(src.read_text())} if src.exists() else None
        unit = [f for f in funcs if a0 <= f[0] < b0]
        cdone = [f for f in unit if asm is not None and f[0] not in asm]
        done += cdone
        rows.append((name, len(cdone), len(unit), sum(f[1] for f in cdone), sum(f[1] for f in unit)))

    dn, db = len(done), sum(f[1] for f in done)
    ok = BIN.exists() and hashlib.sha1(BIN.read_bytes()).hexdigest() == SHA1
    print(f"progress: {100 * db / total_b:.3f}% of game code in matching C "
          f"({db:,} / {total_b:,} bytes; {dn} / {total_n} functions)")
    print(f"  basis: {basis}")
    if not ok:
        print("  WARNING: build/SLUS_214.62 does not match the original - the number is not valid")
    print(f"  {'C unit':24} {'funcs':>9} {'bytes':>17}")
    for name, n, nt, b, bt in rows:
        print(f"  {name:24} {n:>4}/{nt:<4} {b:>7,}/{bt:<9,}")
    if a.verbose:
        for addr, size, nm in sorted(done):
            print(f"    0x{addr:06X} {size:#7x} {nm}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
