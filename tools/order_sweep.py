#!/usr/bin/env python3
"""Random legal reorders of a function's statements as a --variants file (batch 303 Part D): for
an [order] / [regs] residual whose place in the C is unknown (a loop's preheader, a spill order).

    tools/dk.sh python3 tools/order_sweep.py V.c [NAME] -o OUT.c [-n 300] [--seed 1] [--from TEXT]
    tools/dk.sh python3 tools/mwcc_try.py src/<Unit>.c -f func_X --variants OUT.c

V.c = a variants file (shared head with the `//@` tag, `//== NAME` versions); NAME = the version
to start from (default: the first). Only runs of one-line assignments between two braces / calls /
declarations are touched (--from: only below the first line that holds TEXT); each version moves
one to six statements of one or two runs, never over a statement that writes what they read or
the other way round. It knows names, not types: a store through a pointer stays above a later
read through a pointer, but two stores through different pointers count as independent - read the
winning version (`diff` against the start) before it goes into src/. 300 versions take about 5 s;
try three or four seeds, then put the one move that matters into its plainest form.
"""
import argparse
import random
import re
import sys

ASSIGN = re.compile(r"((?:\*\s*)?[A-Za-z_][\w.\[\]>\-+ ]*?) ([-+*/|&]?)= (.*);$")
COPY = re.compile(r"vu0CopyVector\(&(\w+), &(\w+)\);$")
DECL = re.compile(r"(?:const )?[A-Za-z_]\w* [*A-Za-z_]")


def access(line):
    """(written, read, stores memory, reads memory) of a one-line statement; None = not one."""
    m = COPY.match(line)
    if m:
        return {m[1]}, {m[2]}, False, False
    m = ASSIGN.match(line)
    if not m or DECL.match(line):
        return None
    lhs, op, rhs = m[1].strip(), m[2], m[3]
    names = lambda s: set(re.findall(r"(?<![\w.>])[A-Za-z_]\w*(?:\.\w+)?", s))
    read = names(rhs)
    if re.fullmatch(r"\w+(\.\w+)?", lhs):
        return {lhs}, read | ({lhs} if op else set()), False, "->" in rhs or "[" in rhs
    return {"@" + lhs}, read | names(lhs) | ({"@" + lhs} if op else set()), True, "->" in rhs


def clash(a, b):
    return any(x == y or x.startswith(y + ".") or y.startswith(x + ".") for x in a for y in b)


def depends(a, b):
    (w1, r1, s1, m1), (w2, r2, s2, m2) = a, b
    return (s1 and m2) or (m1 and s2) or clash(w1, w2) or clash(w1, r2) or clash(r1, w2)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawTextHelpFormatter)
    ap.add_argument("file")
    ap.add_argument("name", nargs="?")
    ap.add_argument("-o", "--out", required=True)
    ap.add_argument("-n", type=int, default=300)
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--from", dest="start")
    a = ap.parse_args()
    rnd = random.Random(a.seed)
    parts = re.split(r"(?m)^//== (\S+).*\n", open(a.file, encoding="utf-8").read())
    versions = dict(zip(parts[1::2], parts[2::2]))
    if not versions or (a.name and a.name not in versions):
        sys.exit("order_sweep: no version %s in %s" % (a.name or "at all", a.file))
    base = versions[a.name or parts[1]].rstrip("\n")
    lines = base.split("\n")
    first = 0
    if a.start:
        first = next((i for i, l in enumerate(lines) if a.start in l), None)
        if first is None:
            sys.exit("order_sweep: no line with %r" % a.start)
    acc = {i: access(l.strip()) for i, l in enumerate(lines) if i > first}
    runs, cur = [], []
    for i in range(first + 1, len(lines) + 1):
        if acc.get(i):
            cur.append(i)
        else:
            if len(cur) > 1:
                runs.append(cur)
            cur = []
    if not runs:
        sys.exit("order_sweep: no run of two assignments")

    def reorder(run):
        o = list(run)
        for _ in range(rnd.randint(1, 3)):
            i, d = rnd.randrange(len(o)), rnd.choice((-1, 1))
            for _ in range(rnd.randint(1, 6)):
                j = i + d
                if not 0 <= j < len(o) or depends(acc[o[i]], acc[o[j]]):
                    break
                o[i], o[j] = o[j], o[i]
                i = j
        return o

    seen, out = {base}, [parts[0]]
    for _ in range(a.n * 50):
        if len(seen) > a.n:
            break
        new = list(lines)
        for run in rnd.sample(runs, min(len(runs), rnd.randint(1, 2))):
            for x, y in zip(run, reorder(run)):
                new[x] = lines[y]
        text = "\n".join(new)
        if text not in seen:
            out.append("//== R%d_%d\n%s\n" % (a.seed, len(seen), text))
            seen.add(text)
    with open(a.out, "w", encoding="utf-8", newline="\n") as f:
        f.write("".join(out))
    print("%s: %d versions, %d runs of statements" % (a.out, len(seen) - 1, len(runs)))


if __name__ == "__main__":
    main()
