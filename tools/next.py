#!/usr/bin/env python3
"""What to take next: the functions not matched yet, ranked by their nearest matched twin
(batch 273). A table, no decisions.

    tools/dk.sh python3 tools/next.py                         # the best 40 of every state
    tools/dk.sh python3 tools/next.py -n 100 --state untried,parked --max 0x400
    tools/dk.sh python3 tools/next.py --unit tu_0027C110 --unit StateBattle -n 0     # -n 0 = all
    tools/dk.sh python3 tools/next.py --sort size             # largest first (default: value)

Every `mwcc` function of config/functions.csv that is not matched (C in src/, //@-tagged in a
staging/*.c or staging/fixes/*.c file) gets a state:
  untried         in a C unit, still INCLUDE_ASM, no parked file
  parked          in a C unit, with nonmatching/<unit>/<func>.c (score / class from
                  docs/parked_triage.md, tools/check_parked.sh --triage)
  staging         a placeholder comment of a staging/<Unit>.c file, no parked file
  staging-parked  a staging/nonmatching/<Unit>/<func>.c file (with or without a staging file)
  asm-unit        in a unit that has neither a C file nor a staging file yet
and its nearest matched twin (tools/twins.py: 1 - Levenshtein / longer length over the opcode
sequences). value = similarity x size in bytes: big functions with a close matched twin first;
a twin under --floor (0.40, the floor of tools/card.py) is noise, so those rows come after all
others (still by similarity x size). A twin is a hint for the form, not the form: read it with
tools/card.py. About 25 s for all (about 350 functions).
"""
import argparse
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import twins  # noqa: E402

STATES = ["untried", "parked", "staging", "staging-parked", "asm-unit"]


def triage_table():
    """function -> (score, class) from docs/parked_triage.md, {} if it does not exist."""
    p = ROOT / "docs/parked_triage.md"
    out = {}
    if p.exists():
        for line in p.read_text(encoding="utf-8").splitlines():
            c = [x.strip() for x in line.split("|")]
            if len(c) > 6 and c[2].startswith("func_"):
                out[c[2].split()[0]] = (c[4], c[5])
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-n", type=int, default=40, help="rows to print (0 = all; default 40)")
    ap.add_argument("--state", default=",".join(STATES), help="comma list of states (default: all)")
    ap.add_argument("--unit", action="append", help="only this unit (repeatable)")
    ap.add_argument("--max", type=lambda x: int(x, 0), help="only functions smaller than this many bytes")
    ap.add_argument("--min-sim", type=float, default=0.0, help="only twins at least this similar (0..1)")
    ap.add_argument("--sort", choices=["value", "sim", "size"], default="value")
    ap.add_argument("--floor", type=float, default=0.40,
                    help="--sort value: twins below this similarity rank after all others (default 0.40)")
    a = ap.parse_args()
    want = set(a.state.split(","))
    bad = want - set(STATES)
    if bad:
        ap.error("unknown state(s): %s" % ",".join(sorted(bad)))
    ix = twins.Index()
    matched = ix.matched()
    cu = twins.c_units()
    asm_left = {}
    for unit, s, e in cu:
        p = ROOT / "src" / f"{unit}.c"
        if p.exists():
            asm_left[unit] = set(twins.INC_RE.findall(p.read_text(encoding="latin-1")))
    placeholders = {}   # name -> staging unit
    for p in sorted((ROOT / "staging").glob("*.c")):
        for m in re.finditer(r"^/\* (func_\w+): asm", p.read_text(encoding="latin-1"), re.M):
            placeholders[m.group(1)] = p.stem
    staged = {p.stem: p.parent.name for p in (ROOT / "staging/nonmatching").glob("*/*.c")}
    tri = triage_table()

    rows = []
    for r in ix.rows:
        name = r["name"]
        if r["class"] != "mwcc" or name in matched:
            continue
        addr, size = int(r["addr"], 16), int(r["size"], 16)
        if a.max is not None and size >= a.max:
            continue
        unit = next((u for u, s, e in cu if s <= addr < e), None)
        if unit and unit in asm_left:
            if name not in asm_left[unit]:
                continue   # C in src (should be in matched; defensive)
            st = "parked" if (ROOT / "nonmatching" / unit / f"{name}.c").exists() else "untried"
        elif name in staged:
            unit, st = staged[name], "staging-parked"
        elif name in placeholders:
            unit, st = placeholders[name], "staging"
        else:
            unit = r["tu_name"][:-2] if r["tu_name"].endswith(".c") else r["tu_name"]
            st = "asm-unit"
        if st not in want or (a.unit and unit not in a.unit):
            continue
        rows.append([name, addr, size, unit, st])

    for row in rows:
        best = ix.nearest(row[0], 1, a.min_sim)
        row += list(best[0]) if best else [0.0, "-", "-"]
    rows = [r for r in rows if r[5] >= a.min_sim]

    def value(r):   # a twin under the floor is noise: such rows come after every real twin
        return (r[5] >= a.floor, r[5] * r[2])
    key = {"value": lambda r: tuple(-x for x in value(r)), "sim": lambda r: (-r[5], -r[2]),
           "size": lambda r: -r[2]}[a.sort]
    rows.sort(key=key)
    shown = rows if a.n == 0 else rows[:a.n]
    print("%-4s %-15s %-15s %-14s %7s %5s  %-15s %-26s %s" % (
        "#", "function", "unit", "state", "size", "sim", "twin", "twin file", "parked"))
    for k, (name, addr, size, unit, st, sim, tw, tf) in enumerate(shown, 1):
        pk = " ".join(tri.get(name, ())) if st.endswith("parked") else ""
        print("%-4d %-15s %-15s %-14s %#7x %5.2f  %-15s %-26s %s" % (k, name, unit[:15], st, size, sim, tw, tf, pk))
    tot = {}
    for r in rows:
        t = tot.setdefault(r[4], [0, 0])
        t[0] += 1
        t[1] += r[2]
    print("# %d functions (%s); %d shown" % (len(rows), ", ".join(
        "%s %d / %#x bytes" % (s, tot[s][0], tot[s][1]) for s in STATES if s in tot), len(shown)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
