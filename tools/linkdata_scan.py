#!/usr/bin/env python3
"""Parse the table of contents of Koei LINKDATA.?NS archives and fingerprint entries.

Usage:
    python tools/linkdata_scan.py <LINKDATA.ANS> [more files...] [--list]

Observed layout (Samurai Warriors 2 USA):
    u32 magic/id (0x00033B59, same in all three files)
    u32 entry_count
    u32 sector_size (0x800)
    u32 0
    entry_count x { u32 offset_in_sectors, u32 size_bytes }
Prints a histogram of the first 4 bytes of each entry and flags ELF / IRX
magic. Read-only.
"""
import collections
import struct
import sys


def scan(path, listing):
    with open(path, "rb") as fh:
        hdr = fh.read(16)
        magic, count, sect, zero = struct.unpack("<4I", hdr)
        toc = struct.unpack("<%dI" % (2 * count), fh.read(8 * count))
        entries = [(toc[2 * i], toc[2 * i + 1]) for i in range(count)]
        fh.seek(0, 2)
        flen = fh.tell()
        print("=== %s  len=%d magic=0x%08x entries=%d sector=0x%x" % (path, flen, magic, count, sect))
        heads = collections.Counter()
        elf = []
        total = 0
        nonzero = 0
        for i, (so, size) in enumerate(entries):
            total += size
            if size == 0:
                heads["<empty>"] += 1
                continue
            nonzero += 1
            fh.seek(so * sect)
            b = fh.read(16)
            key = b[:4]
            if key == b"\x7fELF":
                elf.append(i)
            k = key.hex() + " " + "".join(chr(c) if 32 <= c < 127 else "." for c in key)
            heads[k] += 1
            if listing:
                print("  %5d off=0x%09x size=%10d head=%s" % (i, so * sect, size, b.hex()))
        last_end = max(so * sect + size for so, size in entries)
        print("  non-empty entries %d, sum of sizes %d, last entry ends at 0x%x (file 0x%x)" % (
            nonzero, total, last_end, flen))
        print("  ELF entries: %s" % (elf or "none"))
        print("  most common first-4-byte signatures:")
        for k, v in heads.most_common(15):
            print("    %5d  %s" % (v, k))


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    listing = "--list" in sys.argv
    for p in args:
        scan(p, listing)


if __name__ == "__main__":
    main()
