#!/usr/bin/env python3
"""Find parked attempts whose remaining diff is of one kind: compile every nonmatching/**/*.c the way
tools/check_parked.py does, with --short, and print the files with at most --max-bad differing
instructions whose differing lines match REGEX (and, with --also REGEX2, whose whole short output
also matches REGEX2), with those lines. Batch 79 (the batch 73 scan: float moves at a jal).

    tools/dk.sh python3 tools/scan_parked.py 'mov\\.s|mtc1|mfc1' --also jal --max-bad 12
    tools/dk.sh python3 tools/scan_parked.py '\\bor\\b' --max-bad 6 nonmatching/StateShop

Report only (changes nothing). ~1-2 min for all parked files."""
import argparse
import os
import re
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import check_parked as cp  # noqa: E402

TRY = os.path.join(ROOT, "tools", "mwcc_try.py")


def short(rel):
    text = open(os.path.join(ROOT, rel), encoding="latin-1").read()
    name = os.path.splitext(os.path.basename(rel))[0]
    variants = re.search(r"^//==", text, re.M) is not None
    if variants or not re.search(r'^\s*#\s*include\s+"common\.h"', text, re.M):
        unit = cp.unit_file(rel)
        if not unit or not os.path.isfile(os.path.join(ROOT, unit)):
            return ""
        vfile, tmp = rel, None
        if not variants:
            fd, tmp = tempfile.mkstemp(suffix=".c", prefix="scan_")
            with os.fdopen(fd, "w", encoding="latin-1") as f:
                f.write("//== try\n" + text)
            vfile = tmp
        try:
            return cp.run([sys.executable, TRY, unit, "--variants", vfile, "-f", name, "-j", "1", "--short"])
        finally:
            if tmp:
                os.unlink(tmp)
    return cp.run([sys.executable, TRY, rel, "-j", "1", "--short"])


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("regex", help="pattern a differing line must match")
    ap.add_argument("paths", nargs="*", help="files or folders (default: nonmatching)")
    ap.add_argument("--also", help="pattern the whole --short output must also match")
    ap.add_argument("--max-bad", type=int, default=12)
    a = ap.parse_args()
    rx, also = re.compile(a.regex), re.compile(a.also) if a.also else None
    roots = a.paths or ["nonmatching"]
    files = []
    for r in roots:
        p = os.path.join(ROOT, r)
        if os.path.isfile(p):
            files.append(r)
            continue
        for d, _, fs in os.walk(p):
            files += [os.path.relpath(os.path.join(d, f), ROOT).replace(os.sep, "/") for f in fs if f.endswith(".c")]
    for rel in sorted(files):
        out = short(rel)
        name = os.path.splitext(os.path.basename(rel))[0]
        isvar = " variants, orig " in out
        bads = [int(b) for n, b in re.findall(r"^\s+(\S+)\s+(?:diff|MATCH\*?)\s+(\d+) bad", out, re.M)
                if isvar or n == name]
        if not bads or min(bads) > a.max_bad:
            continue
        diff = [l for l in out.splitlines() if "|" in l and not l.startswith("---")]
        if any(rx.search(l) for l in diff) and (not also or also.search(out)):
            print("== %s  (%d bad)" % (rel, min(bads)))
            for l in diff[:16]:
                print("   " + l)


if __name__ == "__main__":
    main()
