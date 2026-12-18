#!/usr/bin/env python3
"""Print the file-map rows of address ranges with their functions, for writing queue items.

    python tools/rows.py 104290-107928 2DB8E0-2DD390     # ranges, hex, end exclusive
    python tools/rows.py tu_0014FF00 tu_00143B80         # or rows by their file-map name

One line per `.text` row of config/file_map.csv that overlaps the range: the row's name,
`(C UNIT <name>)` when the text range of a unit in config/units.csv overlaps the row (then
it is no unopened row: do not put it into a from-scratch item), the row's compiler class,
and every function of config/functions.csv in it as ADDRESS/SIZE (hex). A `#` line gives the
totals: functions, bytes, and how many are large (0x400 bytes and more).

Reads only the three config files (no Docker, no asm/), so it also works while a build runs.
"""
import csv
import sys


def num(text):
    return int(text, 16)


def main(args):
    if not args or args[0] in ("-h", "--help"):
        print(__doc__)
        return 0
    rows = [r for r in csv.DictReader(open("config/file_map.csv")) if r["section"] == ".text"]
    funcs = [(num(f["addr"]), num(f["size"])) for f in csv.DictReader(open("config/functions.csv"))]
    units = []
    for line in open("config/units.csv"):
        cols = line.strip().split(",")
        if len(cols) > 2 and "-" in cols[2]:
            ulo, uhi = (num(x) for x in cols[2].split("-"))
            units.append((ulo, uhi, cols[0]))
    for arg in args:
        if "-" in arg and not arg.startswith("tu_"):
            lo, hi = (num(x) for x in arg.split("-"))
        else:
            hit = [r for r in rows if r["name"] == arg]
            if not hit:
                print(f"# {arg}: no .text row of that name in config/file_map.csv")
                continue
            lo, hi = num(hit[0]["start"]), num(hit[0]["end"])
        count = total = large = 0
        for r in rows:
            start, end = num(r["start"]), num(r["end"])
            if end <= lo or start >= hi:
                continue
            inside = [f for f in funcs if start <= f[0] < end]
            count += len(inside)
            total += sum(size for _, size in inside)
            large += sum(1 for _, size in inside if size >= 0x400)
            owner = [u[2] for u in units if u[0] < end and u[1] > start]
            mark = " (C UNIT %s)" % owner[0] if owner else ""
            print("- %s%s [%s]: %s" % (r["name"], mark, r["compiler"],
                                      " ".join("%X/%X" % f for f in inside)))
        print("# %X-%X: %d functions, 0x%X bytes, %d large" % (lo, hi, count, total, large))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
