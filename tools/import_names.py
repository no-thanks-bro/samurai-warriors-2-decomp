#!/usr/bin/env python3
"""Copy function names from config/functions.csv into config/symbol_addrs.txt.

    .venv/Scripts/python -I tools/import_names.py      # or tools/dk.sh python3 tools/import_names.py

Takes rows whose name_confidence is high or medium and whose name is a real name
(not func_XXXXXXXX). Writes them between the BEGIN/END markers at the end of
symbol_addrs.txt (replacing what was there), so re-running after the map changes
is safe. Skipped: names given to more than one address (would be duplicate
symbols) and addresses or names already named by hand above the markers.
After running: configure.py + ninja, and fix C code that called the old func_ name.
"""
import csv
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FUNCS = ROOT / "config/functions.csv"
SYMS = ROOT / "config/symbol_addrs.txt"
BEGIN = "// BEGIN names imported from config/functions.csv by tools/import_names.py (do not edit)"
END = "// END names imported from config/functions.csv"


def main():
    text = SYMS.read_text()
    manual = text.split(BEGIN)[0].rstrip("\n") + "\n"
    have_names = set(re.findall(r"^\s*([\w.$]+)\s*=", manual, re.M))
    have_addrs = {int(x, 16) for x in re.findall(r"^\s*[\w.$]+\s*=\s*(0x[0-9A-Fa-f]+)", manual, re.M)}
    rows = [r for r in csv.DictReader(FUNCS.open())
            if r["name_confidence"] in ("high", "medium") and not re.fullmatch(r"func_[0-9A-F]{8}", r["name"])]
    count = {}
    for r in rows:
        count[r["name"]] = count.get(r["name"], 0) + 1
    out, skipped = [], []
    for r in rows:
        a = int(r["addr"], 16)
        if count[r["name"]] > 1 or r["name"] in have_names or a in have_addrs:
            skipped.append(r["name"])
            continue
        out.append(f"{r['name']} = 0x{a:06X}; // type:func  ({r['name_confidence']}, {r['class']})")
    SYMS.write_text(manual + "\n" + BEGIN + "\n" + "\n".join(out) + "\n" + END + "\n")
    print(f"import_names: {len(out)} names written, {len(skipped)} skipped "
          f"(duplicate or already named): {', '.join(sorted(set(skipped)))}")


if __name__ == "__main__":
    main()
