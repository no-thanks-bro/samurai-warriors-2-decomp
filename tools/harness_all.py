#!/usr/bin/env python3
"""mwcc_try.py --data on every src/*.c unit (or the given C files) in parallel - the harness half
of tools/verify.sh in about 30 s (no configure, no ninja, no sha1: use it between header moves,
then run tools/verify.sh once at the end). tools/verify.sh itself runs this script for its unit
check and checks each unit reported BAD here again on its own, so keep the line formats
`BAD  <file> ...` and `units N, bad M` (the last line) as they are.

    tools/dk.sh python3 tools/harness_all.py                 # all src/*.c
    tools/dk.sh python3 tools/harness_all.py src/StateBattle.c staging/SceneStageSel.c

Prints one line per unit that is not clean (a function not MATCH, MATCH*, a data DIFF, a compile
error with its first message), then `units N, bad M`. Exit code 1 when M > 0.
A unit with mwcc_try's WARNING lines (a call without a prototype, an undefined symbol no game
symbol has; batch 169) gets a `WARN` line with them; it does not count as bad.
"""
import concurrent.futures as cf
import glob
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def one(f):
    p = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "mwcc_try.py"), f, "--data", "-j", "1"],
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, cwd=ROOT)
    out = p.stdout.decode("latin-1", "replace")
    m = re.search(r"(\d+)/(\d+) match", out)
    bad = "DIFF" in out or "MATCH*" in out or "COMPILE ERROR" in out or p.returncode != 0
    err = ""
    if "COMPILE ERROR" in out:
        ls = out.splitlines()
        for i, l in enumerate(ls):
            if "Error:" in l:
                err = ls[i - 1].strip() + " | " + (ls[i + 1].strip() if i + 1 < len(ls) else "")
                break
    nonm = [l.strip() for l in out.splitlines() if re.match(r"\s+func_\w+\s+(diff|MATCH\*|missing)", l)]
    warn = [l.strip()[len("WARNING: "):] for l in out.splitlines() if l.strip().startswith("WARNING:")]
    ls = out.splitlines()
    for i, l in enumerate(ls):
        if l.strip().startswith("LABELS:"):
            fn = ls[i - 1].split()[0] if i else "?"
            warn.append("LABEL " + fn + " " + l.strip()[len("LABELS: "):])
    return f, (m.group(0) if m else "?"), bad, err, nonm[:4], warn


def main():
    files = sys.argv[1:] or sorted(os.path.relpath(f, ROOT) for f in glob.glob(os.path.join(ROOT, "src", "*.c")))
    with cf.ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        res = list(ex.map(one, files))
    nbad = 0
    for f, m, bad, err, nonm, warn in res:
        if bad:
            nbad += 1
            print("BAD  %-28s %s %s %s" % (f, m, err, " ; ".join(nonm)))
        for w in warn:
            if w.startswith("LABEL "):
                print("LABEL %-27s %s" % (f, w[len("LABEL "):]))
            else:
                print("WARN %-28s %s" % (f, w))
    print("units %d, bad %d" % (len(res), nbad))
    return 1 if nbad else 0


if __name__ == "__main__":
    sys.exit(main())
