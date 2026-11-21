#!/usr/bin/env python3
"""Who uses a symbol? (static or global? one unit or many?)

    tools/dk.sh python3 tools/refs.py D_0043F460        # by name
    tools/dk.sh python3 tools/refs.py 0x43F470          # by address (-> the symbol holding it)

Scans every function of the split (asm units, asm/nonmatchings, asm/matchings = the
original asm of functions already in C) for %hi/%lo/%gp_rel and jal/j/.word uses of
the symbol, and prints the functions grouped by unit (config/functions.csv). Only
symbolic references are found (spimdisasm pairs nearly all lui/lo; the ~60 unpaired
`lui` it leaves raw are not).
"""
import bisect
import csv
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
import progress  # noqa: E402  (map_symbols)
from rodata_range import refs_by_function  # noqa: E402

JREF = re.compile(r"\b(?:jal|j)\s+([A-Za-z_][\w.$]*)\s*$", re.M)


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    key = sys.argv[1]
    syms = progress.map_symbols()
    if re.fullmatch(r"(0x)?[0-9A-Fa-f]{5,8}", key):
        addr = int(key, 16)
        items = sorted((v, k) for k, v in syms.items() if not k.startswith(".") and
                       not k.endswith(("_START", "_END", "_SIZE", "_VRAM", ".NON_MATCHING")))
        i = bisect.bisect_right([v for v, _ in items], addr) - 1
        if i < 0:
            sys.exit("refs: no symbol at or below that address")
        base, key = items[i]
        print(f"0x{addr:X} = {key} + 0x{addr - base:X}")
    users = sorted(f for f, rs in refs_by_function().items() if key in rs)
    # jal/j targets are not in refs_by_function's %hi/%lo/.word scan
    for path in list((ROOT / "asm").glob("*.s")) + list((ROOT / "asm").glob("*matchings/**/*.s")):
        text = path.read_text()
        if key not in text:
            continue
        parts = re.split(r"^glabel (\S+)", text, flags=re.M)
        for i in range(1, len(parts), 2):
            if key in JREF.findall(parts[i + 1]) and parts[i] not in users:
                users.append(parts[i])
    unit = {r["name"]: r["tu_name"] for r in csv.DictReader((ROOT / "config/functions.csv").open())}
    by_unit = {}
    for f in users:
        by_unit.setdefault(unit.get(f, "?"), []).append(f)
    print(f"{key}: {len(users)} functions in {len(by_unit)} units")
    for u, fs in sorted(by_unit.items(), key=lambda x: -len(x[1])):
        print(f"  {u:28} {len(fs):4}  {' '.join(sorted(fs)[:6])}{' ...' if len(fs) > 6 else ''}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
