#!/usr/bin/env python3
"""Compare the rebuilt ELF with the original: prints OK or FAIL.

    python3 tools/check.py build/SLUS_214.62 disc/SLUS_214.62 [--map build/SLUS_214.62.map]

On FAIL it prints the first differing file offset, the matching vaddr (for the
loaded image: vaddr = offset - 0x800 + 0x100000), the nearest preceding symbol
from the linker map, and how many bytes differ in total. Exit code 0 = OK.
"""
import argparse
import bisect
import hashlib
import re
import sys
from pathlib import Path

LOAD_OFF, LOAD_VADDR, LOAD_FILESZ = 0x800, 0x100000, 0x29C380


def region(off: int) -> str:
    if off < LOAD_OFF:
        return "ELF header (elf_header databin)"
    if off >= LOAD_OFF + LOAD_FILESZ:
        return "ELF trailer (elf_trailer databin)"
    return f"vaddr 0x{off - LOAD_OFF + LOAD_VADDR:08X}"


def load_map(path: Path):
    """(addresses, names) of symbols in the GNU ld map, sorted by address."""
    syms = {}
    if path and path.exists():
        for m in re.finditer(r"^\s+0x([0-9a-f]{8,16})\s+([A-Za-z_.$][\w.$]*)\s*$",
                             path.read_text(errors="replace"), re.M):
            addr = int(m.group(1), 16)
            name = m.group(2)
            if LOAD_VADDR <= addr < 0x80000000 and not name.endswith(("_START", "_END", "_SIZE", "_VRAM")):
                syms.setdefault(addr, name)
    addrs = sorted(syms)
    return addrs, [syms[a] for a in addrs]


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("built")
    ap.add_argument("original")
    ap.add_argument("--map", type=Path)
    a = ap.parse_args()

    built = Path(a.built).read_bytes()
    orig = Path(a.original).read_bytes()
    hb, ho = hashlib.sha1(built).hexdigest(), hashlib.sha1(orig).hexdigest()
    if hb == ho:
        print(f"OK   {a.built}: sha1 {hb} matches {a.original} ({len(built)} bytes)")
        return 0

    print(f"FAIL {a.built}: sha1 {hb} != {ho} ({a.original})")
    if len(built) != len(orig):
        print(f"     size {len(built)} != {len(orig)} (diff {len(built) - len(orig):+d} bytes)")
    n = min(len(built), len(orig))
    first = next((i for i in range(n) if built[i] != orig[i]), n)
    ndiff = sum(1 for i in range(n) if built[i] != orig[i])
    print(f"     first difference at file offset 0x{first:X} = {region(first)}; "
          f"{ndiff} differing bytes in the common {n} bytes")
    if LOAD_OFF <= first < LOAD_OFF + LOAD_FILESZ:
        vaddr = first - LOAD_OFF + LOAD_VADDR
        addrs, names = load_map(a.map)
        i = bisect.bisect_right(addrs, vaddr) - 1
        if i >= 0:
            print(f"     nearest symbol: {names[i]} + 0x{vaddr - addrs[i]:X}")
        w = first & ~3
        print(f"     word at 0x{w:X}: built {built[w:w+4][::-1].hex()} original {orig[w:w+4][::-1].hex()}")
    return 1


if __name__ == "__main__":
    sys.exit(main())
