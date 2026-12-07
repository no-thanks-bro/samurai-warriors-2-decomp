#!/usr/bin/env python3
"""users.py SYM [SYM ...] | --unit-funcs UNIT : who references each symbol (hi/lo/gp/.word + jal/j),
grouped by unit. One scan for all symbols (refs.py scans once per symbol).
  tools/dk.sh python3 tools/users.py --unit-funcs tu_001DB650   (batch 112, kept in tools/ in batch 113)
"""
import csv, re, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from rodata_range import refs_by_function  # noqa

JREF = re.compile(r"\b(?:jal|j)\s+([A-Za-z_][\w.$]*)\s*$", re.M)
GL = re.compile(r"^glabel (\S+)", re.M)

rows = list(csv.DictReader((ROOT / "config/functions.csv").open()))
unit = {r["name"]: r["tu_name"] for r in rows}
args = sys.argv[1:]
if args and args[0] == "--unit-funcs":
    syms = [r["name"] for r in rows if r["tu_name"] == args[1]]
else:
    syms = args
want = set(syms)
users = {s: set() for s in syms}
for f, rs in refs_by_function().items():
    for s in rs & want:
        users[s].add(f)
for path in list((ROOT / "asm").glob("*.s")) + list((ROOT / "asm").glob("*matchings/**/*.s")):
    text = path.read_text()
    parts = GL.split(text)
    for i in range(1, len(parts), 2):
        for t in JREF.findall(parts[i + 1]):
            if t in want:
                users[t].add(parts[i])
for s in syms:
    by = {}
    for f in users[s]:
        by.setdefault(unit.get(f, "?"), []).append(f)
    desc = "; ".join(f"{u}: {' '.join(sorted(fs))}" for u, fs in sorted(by.items()))
    print(f"{s}: {desc if desc else '(no users)'}")
