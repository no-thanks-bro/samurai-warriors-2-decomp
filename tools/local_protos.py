#!/usr/bin/env python3
"""List a C file's local prototypes of OTHER units' functions, with the owner unit, whether the
owner is a C unit and defines the function in C, which headers already declare it and which other
src/*.c declare it too (and how) - the worklist of a header clean-up (batch 67 used it for
StateBattle.c's 56 moves).

    tools/dk.sh python3 tools/local_protos.py src/StateBattle.c | sort -k2,2

One line per prototype:
    func_00181F90  sc_ctrl   C DEF | void func_00181F90(void); | hdr=- | -
    (owner, C / asm unit, DEF = defined in C there, the prototype, headers, other src copies)
"""
import csv
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    src = sys.argv[1]
    txt = open(os.path.join(ROOT, src), encoding="latin-1").read()
    own = os.path.splitext(os.path.basename(src))[0]
    fn = {int(r["addr"], 16): r["tu_name"] for r in csv.DictReader(open(os.path.join(ROOT, "config", "functions.csv")))}
    protos = re.findall(r"^([A-Za-z][^\n;(]*?\b(func_([0-9A-F]{8}))\s*\([^;{]*\)\s*;)", txt, re.M)
    srcs = {os.path.basename(p): open(p, encoding="latin-1").read() for p in glob.glob(os.path.join(ROOT, "src", "*.c"))}
    hdrs = {os.path.basename(p): open(p, encoding="latin-1").read() for p in glob.glob(os.path.join(ROOT, "include", "*.h"))}
    for decl, name, addr in protos:
        unit = os.path.splitext(fn.get(int(addr, 16), "?"))[0]
        if unit == own:
            continue
        cfile = unit + ".c"
        isc = cfile in srcs
        defined = isc and re.search(r"^[^\n;]*\b%s\s*\([^;]*\)\s*\n?\{" % name, srcs[cfile], re.M) is not None
        inh = [h for h, t in hdrs.items() if re.search(r"\b%s\s*\(" % name, t)]
        others = []
        for s, t in srcs.items():
            if s == os.path.basename(src):
                continue
            m = re.search(r"^([^\n]*\b%s\s*\([^)]*\)\s*;)" % name, t, re.M)
            if m and not m.group(1).startswith((" ", "\t")):
                others.append("%s: %s" % (s, m.group(1).strip()))
        print("%-14s %-16s %s %s | %s | hdr=%s | %s" % (name, unit, "C" if isc else "asm", "DEF" if defined else "-",
              decl.strip(), ",".join(inh) or "-", " ; ".join(others) or "-"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
