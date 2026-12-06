#!/usr/bin/env python3
"""Which parked functions differ only in register names? Reads tools/scan_parked.py output.

    tools/dk.sh python3 tools/scan_parked.py . --max-bad 40 > scratch_x/scan.txt
    tools/dk.sh python3 tools/scan_regonly.py scratch_x/scan.txt [MIN_FRACTION]

(batch 96 study tool, moved from its scratch folder in batch 97.) For each `== <file>  (N bad)`
block of the scan it counts the diff lines whose two instructions are equal once every
register name is replaced by one placeholder ("reg-only") and the other diff lines, and
prints the functions whose reg-only fraction is at least MIN_FRACTION (default 0.8), most
register-only first. Batch 96 found 13 such parked functions this way (docs/notes/batch96.md
"Other parked functions with a register-only diff").
"""
import re
import sys

txt = open(sys.argv[1]).read()
min_frac = float(sys.argv[2]) if len(sys.argv) > 2 else 0.8
blocks = re.split(r"(?m)^== ", txt)[1:]
REG = re.compile(r"\$(\w+)")


def norm(s):
    s = re.sub(r"<[^>]*>", "", s)
    return REG.sub("R", s).split()


res = []
for b in blocks:
    lines = b.split("\n")
    m = re.match(r"(\S+)\s+\((\d+) bad\)", lines[0])
    if not m:
        continue
    f, nbad = m.group(1), int(m.group(2))
    regonly = other = 0
    for l in lines[1:]:
        if "|" not in l:
            continue
        left, right = l.split("|", 1)
        lt = left.strip().split(None, 2)
        rt = right.strip().split(None, 2)
        if len(lt) < 3 or len(rt) < 3:
            other += 1
            continue
        if norm(lt[2]) == norm(rt[2]):
            regonly += 1
        else:
            other += 1
    res.append((f, nbad, regonly, other))
res.sort(key=lambda r: (-(r[2] / max(1, r[2] + r[3])), r[1]))
for f, nbad, r, o in res:
    if r + o and r / (r + o) >= min_frac:
        print("%-55s bad %3d  reg-only %3d  other %3d" % (f, nbad, r, o))
