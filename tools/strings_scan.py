#!/usr/bin/env python3
"""Extract printable ASCII strings from a binary and grep them for useful markers.

Usage:
    python tools/strings_scan.py <file> [--min N] [--base 0xVADDR --off 0xFILEOFF]
                                 [--dump out.txt] [--grep REGEX ...]

Without --grep, prints counts per built-in category plus a few samples each.
--base/--off map file offsets to vaddrs (for an ELF with one LOAD segment:
--base 0x100000 --off 0x800). --dump writes every string with its address
(keep such dumps local; they contain game text).
"""
import argparse
import re
import sys

CATS = [
    ("compiler", r"GCC|gcc|GNU|Metrowerks|MW |mwcc|CodeWarrior|MSL|SN Systems|ProDG|snc|ee-"),
    ("sony_ver", r"PsII|sceLib|LIBRARY|Copyright.*Sony|Sony Computer"),
    ("sce_names", r"^sce[A-Z]\w+|_sce\w+"),
    ("irx_paths", r"(?i)\.irx|cdrom0:|rom0:|host0:|mc0:|pfs0:|hdd0:"),
    ("src_paths", r"(?i)\.(c|cc|cpp|cxx|h|hpp|s)\b"),
    ("dirs", r"[A-Za-z]:\\\\|\\\\|/usr/|/home/|/src/"),
    ("asserts", r"(?i)assert|failed|error|warning|illegal|invalid|not found|overflow"),
    ("printf_fmt", r"%[-0-9.]*[dsxXfcpu]"),
    ("middleware", r"(?i)\bcri\b|adx|sofdec|\bsfd\b|bink|rad game|havok|renderware|criware|mpeg|ipu|\bpss\b"),
    ("cpp", r"(?i)typeinfo|vtable|__vt|__ti|__ct|__dt|std::|operator|class |exception|bad_alloc|pure virtual"),
    ("koei", r"(?i)koei|omega|musou|sengoku|tecmo"),
]


def extract(data, minlen):
    for m in re.finditer(rb"[\x20-\x7e\t]{%d,}" % minlen, data):
        yield m.start(), m.group().decode("ascii")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("file")
    ap.add_argument("--min", type=int, default=5)
    ap.add_argument("--base", type=lambda x: int(x, 0), default=0)
    ap.add_argument("--off", type=lambda x: int(x, 0), default=0)
    ap.add_argument("--dump")
    ap.add_argument("--grep", nargs="*")
    ap.add_argument("--samples", type=int, default=8)
    a = ap.parse_args()
    data = open(a.file, "rb").read()
    strs = [(o - a.off + a.base, s) for o, s in extract(data, a.min)]
    print("total strings (min %d): %d" % (a.min, len(strs)))
    if a.dump:
        with open(a.dump, "w", encoding="utf-8", newline="\n") as fh:
            for va, s in strs:
                fh.write("%08x %s\n" % (va, s))
    if a.grep:
        for pat in a.grep:
            r = re.compile(pat)
            hits = [(va, s) for va, s in strs if r.search(s)]
            print("\n== /%s/ : %d" % (pat, len(hits)))
            for va, s in hits[:a.samples]:
                print("  %08x %s" % (va, s[:160]))
        return
    for name, pat in CATS:
        r = re.compile(pat)
        hits = [(va, s) for va, s in strs if r.search(s)]
        print("\n== %s: %d" % (name, len(hits)))
        for va, s in hits[:a.samples]:
            print("  %08x %s" % (va, s[:160]))


if __name__ == "__main__":
    main()
