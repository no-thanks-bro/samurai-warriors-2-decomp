#!/usr/bin/env python3
"""Cheap check of batch 203 (func_0031A050: 69.9% -> MATCH by `extern T X[16];` instead of
`X[]`): re-run parked `--variants` files with each unsized extern array they use declared
SIZED (one at a time), and print the score before / after.

    tools/dk.sh python3 tools/sized_check.py [nonmatching/<Unit>/func_X.c ...]   (default: all)

For each parked file (a `--variants` file under nonmatching/), the unsized externs (`extern T
X[];`, also `X[][k]`) of its unit file, of include/*.h and of the file's own head that the
file's last version uses are sized one at a time (objects of more than 8 bytes only: a
sized object of 8 bytes or less becomes small data, a gp access): N = the gap to the next symbol of the link map
(build/SLUS_214.62.map) divided by the element size (1 / 2 / 4 / 8 for the basic types,
1 byte otherwise - an over-sized array; only whether it is sized matters to the test).
A unit-file declaration is changed in place in a scratch copy (scratch_sized/*.unit.c); a
header or head declaration gets a sized redeclaration (`extern T X[N];`, the composite type)
in front of the parked file's head. Output: one line per (file, symbol):
`base -> sized  file  SYM[N]`, `+` in front when the score rose. A rise is a lead, not a match: confirm it by sizing the
declaration in the unit (or the header) and re-running tools/check_parked.sh.
(batch 209)
"""
import bisect
import glob
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

MAP = "build/SLUS_214.62.map"
SMALL = 8         # objects of 8 bytes or less: sizing them makes them small data (gp)
OUT = "scratch_sized"
DECL = re.compile(r"^(\s*extern\s+((?:const\s+)?[\w\s\*]+?))\b(\w+)\s*\[\s*\]((?:\s*\[[^\]]*\])*)\s*;", re.M)
ELEM = {"u8": 1, "s8": 1, "char": 1, "u16": 2, "s16": 2, "short": 2, "int": 4, "u32": 4,
        "s32": 4, "f32": 4, "float": 4, "long": 4, "u64": 8, "s64": 8}


def load_map():
    addrs = {}
    for line in open(MAP, encoding="latin-1"):
        m = re.match(r"^\s+0x([0-9a-f]{8,16})\s+(\w+)\s*$", line)
        if m and not m.group(2).endswith("NON_MATCHING"):
            addrs.setdefault(m.group(2), int(m.group(1), 16))
    return addrs, sorted(set(addrs.values()))


ADDRS, ORDER = load_map()


def gap(name):
    a = ADDRS.get(name)
    if a is None:
        return None
    i = bisect.bisect_right(ORDER, a)
    return ORDER[i] - a if i < len(ORDER) else None


def count(typ, inner, name):
    g = gap(name)
    if not g:
        return None
    t = typ.replace("const", "").strip()
    esz = 4 if "*" in t else ELEM.get(t.split()[-1] if t.split() else "", 1)
    for k in re.findall(r"\[\s*(\w+)\s*\]", inner or ""):
        try:
            esz *= int(k, 0)
        except ValueError:
            pass
    return max(1, g // esz)


def decls(text):
    return {m.group(3): m for m in DECL.finditer(text)}


HDR = {}
for h in sorted(glob.glob("include/*.h")):
    for n, m in decls(open(h, encoding="latin-1").read()).items():
        HDR.setdefault(n, m)


def score(out):
    m = re.search(r"best:\s+\S+\s+\((\w+\*?),\s*([\d.]+)%\)", out)
    if m:
        return "MATCH" if m.group(1).startswith("MATCH") else m.group(2)
    return "ERR"


def run(src, var):
    p = subprocess.run([sys.executable, "tools/mwcc_try.py", src, "--variants", var,
                        "-I", "src", "-j", "1"], capture_output=True, text=True)
    return score(p.stdout + p.stderr)


def one(f):
    """the (file, symbol, N) jobs of one parked file: one symbol sized at a time"""
    unit = f.split("/")[1]
    src = "src/%s.c" % unit
    if not os.path.exists(src):
        return []
    t = open(f, encoding="latin-1").read()
    if "//==" not in t:
        return []
    body = t.split("//==")[-1]
    head = t.split("//==")[0]
    sd, hd = decls(open(src, encoding="latin-1").read()), decls(head)
    used = [n for n in set(sd) | set(HDR) | set(hd) if re.search(r"\b%s\b" % re.escape(n), body)]
    out = []
    for n in sorted(used):
        m = sd.get(n) or hd.get(n) or HDR.get(n)
        k = count(m.group(2), m.group(4), n)
        if k is None or gap(n) <= SMALL:
            continue
        out.append((f, unit, n, k))
    return out


def work(j):
    f, unit, n, k = j
    os.makedirs(OUT, exist_ok=True)
    tag = "%s__%s__%s" % (unit, os.path.basename(f)[:-2], n)
    t = open(f, encoding="latin-1").read()
    stext = open("src/%s.c" % unit, encoding="latin-1").read()
    sd = decls(stext)
    if n in sd:
        m = sd[n]
        stext = stext.replace(m.group(0), "%s%s[%d]%s;" % (m.group(1), n, k, m.group(4)), 1)
    else:
        m = decls(t.split("//==")[0]).get(n) or HDR[n]
        t = ("%s%s[%d]%s;" % (m.group(1), n, k, m.group(4))).strip() + "\n" + t
    open("%s/%s.unit.c" % (OUT, tag), "w", encoding="latin-1", newline="\n").write(stext)
    open("%s/%s.v.c" % (OUT, tag), "w", encoding="latin-1", newline="\n").write(t)
    return run("%s/%s.unit.c" % (OUT, tag), "%s/%s.v.c" % (OUT, tag))


def better(a, b):
    """is score a better than score b"""
    if a == "ERR":
        return False
    if b == "ERR":
        return True
    if a == "MATCH":
        return b != "MATCH"
    return b != "MATCH" and float(a) > float(b)


def main():
    files = sys.argv[1:] or sorted(glob.glob("nonmatching/*/*.c"))
    jobs = [j for f in files for j in one(f)]
    bases = sorted(set(j[0] for j in jobs))
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        base = dict(zip(bases, ex.map(lambda f: run("src/%s.c" % f.split("/")[1], f), bases)))
        res = list(ex.map(work, jobs))
    for (f, unit, n, k), after in zip(jobs, res):
        b = base[f]
        print("%s %6s -> %6s  %s  %s[%d]" % ("+" if better(after, b) else " ", b, after, f, n, k))


if __name__ == "__main__":
    main()
