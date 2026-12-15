#!/usr/bin/env python3
"""The asm functions inside C units that nobody tried: no parked file under nonmatching/.

    tools/dk.sh python3 tools/untried.py                      # per unit: count, bytes, < 0x400, < 0x900
    tools/dk.sh python3 tools/untried.py --list               # every untried function, smallest first
    tools/dk.sh python3 tools/untried.py --list --max 0x400   # only those under 0x400
    tools/dk.sh python3 tools/untried.py --list --unit sc_ctrl [--unit Field ...]

A function counts as untried when it is a `class = mwcc` function of config/functions.csv
inside a C unit of config/units.csv, its line in src/<unit>.c is still an INCLUDE_ASM line,
and nonmatching/<unit>/<func>.c does not exist. Parked functions (with a file) are counted
separately in the summary. (Batch 217; the checkpoint after batch 215 used a throwaway
script for the same numbers.) The list's flags (VU0 / FPU) come from tools/funcasm.py.
"""
import argparse
import csv
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import progress  # noqa: E402

FUNCS = ROOT / "config/functions.csv"


def scan(units_wanted=None):
    rows = list(csv.DictReader(FUNCS.open()))
    out = []  # (unit, addr, size, name, state) state = untried / parked
    for unit, s, e in progress.c_units():
        if units_wanted and unit not in units_wanted:
            continue
        src = ROOT / "src" / f"{unit}.c"
        if not src.exists():
            continue
        asm_left = set(re.findall(r'^INCLUDE_ASM\("[^"]+",\s*(\w+)\);', src.read_text(), re.M))
        for r in rows:
            addr = int(r["addr"], 16)
            if not (s <= addr < e) or r["class"] != "mwcc" or r["name"] not in asm_left:
                continue
            parked = (ROOT / "nonmatching" / unit / f"{r['name']}.c").exists()
            out.append((unit, addr, int(r["size"], 16), r["name"], "parked" if parked else "untried"))
    return out


def flags_of(name, addr):
    import funcasm  # noqa: E402
    _, text = funcasm.find(name, addr)
    mns = [m.group(3) for m in map(funcasm._INSN.match, (text or "").split("\n")) if m]
    words = re.findall(r"\.word\s+0x[0-9A-Fa-f]+\s+#\s*(\S+)", text or "")
    fl = []
    if any(funcasm.COP2.match(x) for x in mns + words):
        fl.append("VU0")
    if any(x.endswith((".s", ".d")) or x in ("mtc1", "mfc1", "lwc1", "swc1") for x in mns):
        fl.append("FPU")
    return " ".join(fl)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--list", action="store_true", help="list the untried functions by size")
    ap.add_argument("--unit", action="append", help="only this unit (repeatable)")
    ap.add_argument("--max", type=lambda x: int(x, 0), help="--list: only functions smaller than this")
    ap.add_argument("--parked", action="store_true", help="--list: list the parked ones instead")
    a = ap.parse_args()
    items = scan(set(a.unit) if a.unit else None)
    if a.list:
        want = "parked" if a.parked else "untried"
        sel = sorted((x for x in items if x[4] == want and (a.max is None or x[2] < a.max)),
                     key=lambda x: (x[2], x[1]))
        for unit, addr, size, name, _ in sel:
            print(f"{unit:20} 0x{addr:06X} {size:#7x}  {flags_of(name, addr)}")
        print(f"# {len(sel)} functions, {sum(x[2] for x in sel):#x} bytes")
        return 0
    per = {}
    for unit, addr, size, name, st in items:
        d = per.setdefault(unit, {"n": 0, "b": 0, "s4": 0, "s9": 0, "pn": 0, "pb": 0})
        if st == "parked":
            d["pn"] += 1
            d["pb"] += size
            continue
        d["n"] += 1
        d["b"] += size
        d["s4"] += size < 0x400
        d["s9"] += size < 0x900
    print(f"{'unit':20} {'untried':>7} {'bytes':>8} {'<0x400':>6} {'<0x900':>6}   {'parked':>6} {'bytes':>8}")
    tot = dict.fromkeys(("n", "b", "s4", "s9", "pn", "pb"), 0)
    for unit, d in sorted(per.items(), key=lambda kv: -kv[1]["b"]):
        for k in tot:
            tot[k] += d[k]
        if d["n"] or d["pn"]:
            print(f"{unit:20} {d['n']:7} {d['b']:8,} {d['s4']:6} {d['s9']:6}   {d['pn']:6} {d['pb']:8,}")
    print(f"{'# total':20} {tot['n']:7} {tot['b']:8,} {tot['s4']:6} {tot['s9']:6}   {tot['pn']:6} {tot['pb']:8,}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
