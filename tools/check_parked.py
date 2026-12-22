#!/usr/bin/env python3
"""Compile every parked attempt and report whether it still builds, with its score.
Report only: never changes a file, always exits 0 (not part of tools/verify.sh).

    tools/check_parked.sh                                # every nonmatching/**/*.c
    tools/check_parked.sh nonmatching/sc_ctrl            # one unit's folder
    tools/check_parked.sh nonmatching/Stage/func_00191570.c staging/nonmatching/SceneStageSel
    tools/check_parked.sh --unit MiniMap staging/improved/MiniMap__func_002191D0.c
    tools/check_parked.sh --unit MiniMap                 # the unit's own folders (batch 303)
    (= tools/dk.sh python3 tools/check_parked.py [paths...] [--unit U] [-j N] [-v])

Each file is compiled the way its header's re-run line says, picked by its form:

  variants    the file has `//== NAME` lines: mwcc_try.py <unit file> --variants FILE
              -f <name from the file name>; the best variant's score is reported
  standalone  no `//==`, but `#include "common.h"`: mwcc_try.py FILE (its own //@ tags);
              the score of the function the file is named after
  fragment    neither (a function body plus a few prototypes, "paste it over the
              INCLUDE_ASM line"): compiled as a one-version variants file against the unit

The unit file is src/<Unit>.c for nonmatching/<Unit>/..., staging/<Unit>.c for
staging/nonmatching/<Unit>/...  A file elsewhere (a study's better version in staging/improved/,
a copy in a scratch folder) names its unit with --unit U (batch 283: src/U.c, else staging/U.c,
for every file given; without a path: nonmatching/U/ and staging/nonmatching/U/, batch 303);
without --unit a file named `<Unit>__func_X.c` (the staging/improved/ and
staging/fixes/ form) takes the unit from its name. The function is the file name without the
`<Unit>__` part.  Output, one line per file, then a count line:

  OK     81.2%  nonmatching/cmnparts/func_001AF1F0.c  [variants]  header 81.2%
  OK     MATCH  ...          (a parked attempt that matches now: promote it)
  BROKEN nonmatching/saveload/func_003205E0.c  [standalone]  identifier 'Big4E3090' redeclared (line 97)
  parked files: 78   OK 77 (MATCH 0)   BROKEN 1

`header` is the first "best N%" (else the first "N%") in the file's leading comment: a
quick hint when the score moved since the file was written. A variants file where only
some versions fail to compile is OK with "k/n versions broken" appended.
"""
import argparse
import concurrent.futures as cf
import glob
import os
import re
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TRY = os.path.join(ROOT, "tools", "mwcc_try.py")


def files_from(args):
    paths = args or ["nonmatching"]
    if UNIT and not args:                # the unit's own parked files, not everything against it
        paths = [p for p in ("nonmatching/" + UNIT, "staging/nonmatching/" + UNIT)
                 if os.path.isdir(os.path.join(ROOT, p))]
        if not paths:
            print("no parked files of %s (no nonmatching/%s/)" % (UNIT, UNIT))
    out = []
    for p in paths:
        ap = os.path.join(ROOT, p)
        if os.path.isdir(ap):
            out += glob.glob(os.path.join(ap, "**", "*.c"), recursive=True)
        elif os.path.isfile(ap):
            out.append(ap)
        else:
            print("no such file or folder: %s" % p)
    return sorted(set(os.path.relpath(f, ROOT).replace(os.sep, "/") for f in out))


UNIT = None          # --unit U (batch 283)


def unit_file(rel):
    if UNIT:
        for cand in ("src/%s.c" % UNIT, "staging/%s.c" % UNIT):
            if os.path.isfile(os.path.join(ROOT, cand)):
                return cand
        return "src/%s.c" % UNIT
    parts = rel.split("/")
    if len(parts) >= 4 and parts[0] == "staging" and parts[1] == "nonmatching":
        return "staging/%s.c" % parts[2]
    if len(parts) >= 3 and parts[0] == "nonmatching":
        return "src/%s.c" % parts[1]
    m = re.match(r"^(\w+?)__\w+\.c$", parts[-1])
    if m:
        return "src/%s.c" % m.group(1) if os.path.isfile(os.path.join(ROOT, "src", m.group(1) + ".c")) \
            else "staging/%s.c" % m.group(1)
    return None


def header_score(text):
    head = text[:4000]
    m = re.search(r"best[^%\n]{0,40}?(\d+(?:\.\d+)?)%", head, re.I) or re.search(r"(\d+(?:\.\d+)?)%", head)
    return m.group(1) + "%" if m else None


def first_error(out):
    ls = out.splitlines()
    for i, l in enumerate(ls):
        if "COMPILE ERROR" in l and "COMPILE ERROR  " in l and l.split("COMPILE ERROR", 1)[1].strip():
            return l.split("COMPILE ERROR", 1)[1].strip()
        if re.search(r"#\s*Error:", l):
            msg = ls[i + 1].lstrip(" #").strip() if i + 1 < len(ls) else ""
            prev = ls[i - 1].lstrip(" #").strip() if i else ""
            m = re.match(r"(\d+):", prev)
            return msg + (" (line %s)" % m.group(1) if m else "")
    for l in ls:
        if l.strip().startswith(("Traceback", "--variants:", "no functions", "missing")):
            return l.strip()
    return (ls[-1].strip() if ls else "no output")


def run(cmd):
    p = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, cwd=ROOT, timeout=600)
    return p.stdout.decode("latin-1", "replace")


def check(rel):
    path = os.path.join(ROOT, rel)
    text = open(path, encoding="latin-1").read()
    name = os.path.splitext(os.path.basename(rel))[0].split("__")[-1]
    hdr = header_score(text)
    variants = re.search(r"^//==", text, re.M) is not None
    if variants or not re.search(r'^\s*#\s*include\s+"common\.h"', text, re.M):
        mode = "variants" if variants else "fragment"
        unit = unit_file(rel)
        if not unit or not os.path.isfile(os.path.join(ROOT, unit)):
            return ("BROKEN", None, rel, mode, "no unit file %s" % unit, hdr)
        vfile = rel
        tmp = None
        if not variants:
            fd, tmp = tempfile.mkstemp(suffix=".c", prefix="parked_")
            with os.fdopen(fd, "w", encoding="latin-1") as f:
                f.write("//== try\n" + text)
            vfile = tmp
        try:
            out = run([sys.executable, TRY, unit, "--variants", vfile, "-f", name, "-j", "1"])
        finally:
            if tmp:
                os.unlink(tmp)
        mode += " vs " + unit
        m = re.search(r"^best: (\S+) \((\S+), ([\d.]+)%\)", out, re.M)
        if not m:
            return ("BROKEN", None, rel, mode, first_error(out), hdr)
        nv = len(re.findall(r"^  \S+\s+(?:MATCH\*?|diff|COMPILE ERROR|missing)", out, re.M))
        nb = len(re.findall(r"^  \S+\s+(?:COMPILE ERROR|missing)", out, re.M))
        extra = "%d/%d versions broken: %s" % (nb, nv, first_error(out)) if nb else ""
        status, score = m.group(2), m.group(3)
        return ("OK", status if status.startswith("MATCH") else score + "%", rel, mode, extra, hdr)
    out = run([sys.executable, TRY, rel, "-j", "1"])
    if "COMPILE ERROR" in out:
        return ("BROKEN", None, rel, "standalone", first_error(out), hdr)
    m = re.search(r"^\s+%s\s+(\S+)\s+(\d+) bad\s+orig\s+\d+\s+comp\s+\d+\s+([\d.]+)%%" % re.escape(name), out, re.M)
    if not m:
        m2 = re.search(r"^\s+%s\s+(missing|\S+)" % re.escape(name), out, re.M)
        return ("BROKEN", None, rel, "standalone",
                ("function %s missing from the object" % name) if m2 else first_error(out), hdr)
    status, score = m.group(1), m.group(3)
    return ("OK", status if status.startswith("MATCH") else score + "%", rel, "standalone", "", hdr)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("paths", nargs="*", help="files or folders (default: nonmatching)")
    ap.add_argument("--unit", help="the unit of every file given (a parked file outside "
                    "nonmatching/<Unit>/); without a path: the unit's own parked files")
    ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 4)
    a = ap.parse_args()
    global UNIT
    UNIT = a.unit
    files = files_from(a.paths)
    with cf.ThreadPoolExecutor(max_workers=max(1, a.jobs)) as ex:
        res = list(ex.map(check, files))
    n_ok = n_bad = n_match = 0
    for st, score, rel, mode, extra, hdr in res:
        if st == "OK":
            n_ok += 1
            n_match += score == "MATCH"
            print("OK     %-6s %s  [%s]%s%s" % (score, rel, mode, ("  header " + hdr) if hdr else "",
                                                ("  " + extra) if extra else ""))
        else:
            n_bad += 1
            print("BROKEN %s  [%s]  %s" % (rel, mode, extra))
    print("parked files: %d   OK %d (MATCH %d)   BROKEN %d" % (len(res), n_ok, n_match, n_bad))
    return 0


if __name__ == "__main__":
    sys.exit(main())
