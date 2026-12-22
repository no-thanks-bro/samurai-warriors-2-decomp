#!/usr/bin/env python3
"""tools/order_sweep.py on many parked files at once (batch 307 Part E): the best version of each
file is the start, N seeds each, one table row per file.

    tools/dk.sh python3 tools/sweep_parked.py --class regs,order --min 95 [--seeds 1,2] [-n 300] [--not Unit,Unit]
    tools/dk.sh python3 tools/sweep_parked.py nonmatching/<Unit>/func_X.c ... [--seeds 3,4]

--class / --min choose the rows of docs/parked_triage.md, --not leaves units out; files named directly are taken as they
are. A standalone parked file (no `//==` line) is swept against itself, the others against
src/<Unit>.c. The sweeps stay in --keep DIR (default build/sweep_parked), the winning version of
a file that got better in DIR/<func>.best.c. "same" = no version above the start; "ties" = other
versions with the start's score. Read a winner against its start before use: order_sweep.py knows
names, not types.
"""
import argparse
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
PY = sys.executable
ROW = re.compile(r"^  (\S+)\s+(MATCH\*?|diff)\b.*?([\d.]+)%", re.M)


def run(*cmd):
    p = subprocess.run([PY] + list(cmd), stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    return p.stdout.decode("utf-8", "replace")


def scores(unit, func, vfile):
    out = run("tools/mwcc_try.py", unit, "-f", func, "--variants", vfile)
    best = re.search(r"^best: (\S+) \((\S+), ([\d.]+)%\)", out, re.M)
    return out, best, [float(m[3]) for m in ROW.finditer(out)]


def rows(classes, low):
    for line in open("docs/parked_triage.md", encoding="utf-8"):
        c = [x.strip() for x in line.split("|")]
        if len(c) > 6 and c[5] in classes and re.fullmatch(r"[\d.]+%", c[4]) and float(c[4][:-1]) >= low:
            path = "nonmatching/%s/%s.c" % (c[1], c[2])
            if os.path.isfile(path):
                yield path, c[5]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*")
    ap.add_argument("--class", dest="cls", default="regs,order")
    ap.add_argument("--min", type=float, default=95.0)
    ap.add_argument("--not", dest="skip", default="", help="units to leave out (the other lane's)")
    ap.add_argument("--seeds", default="1,2")
    ap.add_argument("-n", type=int, default=300)
    ap.add_argument("--keep", default="build/sweep_parked")
    a = ap.parse_args()
    os.makedirs(a.keep, exist_ok=True)
    todo = [(f, "-") for f in a.files] or [
        r for r in rows(a.cls.split(","), a.min) if r[0].split("/")[1] not in a.skip.split(",")]
    print("| unit | function | class | start | runs | seeds: best (versions, ties) | result |")
    print("|---|---|---|---:|---:|---|---|")
    for path, cls in todo:
        func = os.path.splitext(os.path.basename(path))[0]
        unit = os.path.basename(os.path.dirname(path))
        src = "src/%s.c" % unit
        text = open(path, encoding="utf-8").read()
        start = path
        if not re.search(r"(?m)^//== ", text):
            tag = re.search(r"(?m)^//@ %s\b.*\n" % func, text)
            if not tag:
                print("| %s | %s | %s | | | | no //@ tag |" % (unit, func, cls))
                continue
            head = text[:tag.start()]   # its own prototypes / types (batch 309: func_001894D0)
            if re.search(r'(?m)^\s*#\s*include\s+"common\.h"', text):
                src, head = path, ""
            start = "%s/%s.start.c" % (a.keep, func)
            with open(start, "w", encoding="utf-8", newline="\n") as f:
                # up to the closing brace: a `#pragma pop` after it belongs to the file
                body = re.match(r"(?s).*?^\}\n", text[tag.end():], re.M)
                f.write(head + tag[0] + "//== best\n" + (body[0] if body else text[tag.end():]))
        out, best, _ = scores(src, func, start)
        if not best:
            print("| %s | %s | %s | | | | start does not compile: %s |"
                  % (unit, func, cls, out.strip().split("\n")[-1][:100]))
            continue
        name, base = best[1], float(best[3])
        cells, runs, top, win = [], "", (base, None), None
        for seed in a.seeds.split(","):
            vf = "%s/%s.s%s.c" % (a.keep, func, seed)
            msg = run("tools/order_sweep.py", start, name, "-o", vf, "-n", str(a.n), "--seed", seed).strip()
            m = re.search(r": (\d+) versions, (\d+) runs", msg)
            if not m:
                cells.append(msg.split("\n")[-1][:80])
                break
            runs = m[2]
            if m[1] == "0":
                cells.append("%s: no legal move" % seed)
                break
            out, b, all_ = scores(src, func, vf)
            if not b:
                cells.append("%s: no score" % seed)
                continue
            s = float(b[3])
            cells.append("%s: %s%s (%s, %d)" % (seed, b[3] + "%", " " + b[2] if b[2] != "diff" else "", m[1],
                                                sum(x == base for x in all_)))
            if s > top[0] or (b[2].startswith("MATCH") and not win):
                top, win = (s, b[1]), (vf, b[1], b[2])
        if win:
            t = open(win[0], encoding="utf-8").read()
            parts = re.split(r"(?m)^//== (\S+).*\n", t)
            body = dict(zip(parts[1::2], parts[2::2]))[win[1]]
            with open("%s/%s.best.c" % (a.keep, func), "w", encoding="utf-8", newline="\n") as f:
                f.write(parts[0] + "//== %s\n" % win[1] + body)
        print("| %s | %s | %s | %.1f%% | %s | %s | %s |" % (
            unit, func, cls, base, runs, "; ".join(cells),
            "**%.1f%% %s**" % (top[0], win[2] if win[2] != "diff" else win[1]) if win else "same"), flush=True)


if __name__ == "__main__":
    main()
