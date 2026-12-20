#!/usr/bin/env python3
"""staging_order.py FILE.c ... - are the functions of a staging file in address order? (batch 283)

    tools/dk.sh python3 tools/staging_order.py staging/<Unit>.c [...]

tools/verify.sh runs it in its harness mode on every staging file it checks (a failure fails the
check). A function of a staging file is a `//@ NAME 0xADDR` tag or a placeholder comment at the
start of a line, `/* NAME: asm */` or `/* NAME: asm -- PARKED ... */` (guide section 2). The
address of a placeholder comes from config/functions.csv (else from a func_XXXXXXXX name).

Output: `staging/U.c: order OK - N functions (T tagged, P placeholders)`, or one line per problem
and exit 1:
  ORDER    func_X (0x...) at line L comes after func_Y (0x...) at line K
  TWICE    func_X at lines K and L (a tag and a placeholder, or two of one kind)
  UNKNOWN  NAME at line L (no address: not in config/functions.csv, no address on its line)
  ADDRESS  func_X at line L: the tag says 0x..., config/functions.csv 0x...
tools/promote.py checks the same order against configure's skeleton only at the promotion; a
placeholder out of place is found here, while the file is still a staging file.
"""
import csv
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TAG = re.compile(r"^//@[ \t]*(\w+)(?:[ \t]+(0x[0-9A-Fa-f]+))?", re.M)
PH = re.compile(r"^[ \t]*/\*[ \t]*(\w+):[ \t]*asm\b", re.M)


def addresses():
    with (ROOT / "config/functions.csv").open(newline="") as fh:
        return {r["name"]: int(r["addr"], 16) for r in csv.DictReader(fh)}


def check(path, addr_of):
    text = Path(path).read_text(encoding="latin-1")
    items = []
    for kind, rx in (("tag", TAG), ("placeholder", PH)):
        for m in rx.finditer(text):
            line = text.count("\n", 0, m.start()) + 1
            name = m.group(1)
            given = int(m.group(2), 16) if kind == "tag" and m.group(2) else None
            known = addr_of.get(name)
            if known is None and re.fullmatch(r"func_[0-9A-Fa-f]{8}", name):
                known = int(name[5:], 16)
            items.append((line, kind, name, given, known))
    items.sort()
    probs, seen, last = [], {}, None
    for line, kind, name, given, known in items:
        if name in seen:
            probs.append(f"TWICE    {name} at lines {seen[name]} and {line}")
            continue
        seen[name] = line
        if given is not None and known is not None and given != known:
            probs.append(f"ADDRESS  {name} at line {line}: the tag says 0x{given:X}, config/functions.csv 0x{known:X}")
        a = given if given is not None else known
        if a is None:
            probs.append(f"UNKNOWN  {name} at line {line}")
            continue
        if last and a < last[0]:
            probs.append(f"ORDER    {name} (0x{a:X}) at line {line} comes after {last[1]} (0x{last[0]:X}) at line {last[2]}")
        if not last or a > last[0]:
            last = (a, name, line)
    ntag = sum(1 for i in items if i[1] == "tag")
    return probs, len(items), ntag


def main(argv):
    if not argv or argv[0] in ("-h", "--help"):
        print(__doc__)
        return 2
    addr_of, rc = addresses(), 0
    for p in argv:
        if not Path(p).is_file():
            print(f"{p}: no such file")
            rc = 1
            continue
        probs, n, ntag = check(p, addr_of)
        if probs:
            rc = 1
            print(f"{p}: order FAIL - {len(probs)} problem(s)")
            for q in probs:
                print("  " + q)
        else:
            print(f"{p}: order OK - {n} functions ({ntag} tagged, {n - ntag} placeholders)")
    return rc


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
