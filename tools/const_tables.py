#!/usr/bin/env python3
""".rodata tables declared without `const`, and what each parked function that reads one
gains from the const (batch 311 Part A; batch 318 Part F matched func_00288190 this way).

    tools/dk.sh python3 tools/const_tables.py                 # the list only: table, declarations, parked readers
    tools/dk.sh python3 tools/const_tables.py --run           # + one compile per parked function and table,
                                                              #   and one with all its tables const
    tools/dk.sh python3 tools/const_tables.py --run -f func_X # only these parked functions
    options: --all (list the tables without a parked reader too), --keep DIR (default scratch_const/), -j N

A declaration `extern T D_X...;` whose address lies in .rodata and that has no const on the object
itself is rewritten to `extern T const D_X...;` in a COPY of include/, src/<Unit>.c and the parked
file (nothing outside --keep is written). The readers come from the original's asm (the symbol
itself, or a symbol inside the declared table). A compile error "illegal implicit conversion" is
repaired by a const on the local pointer the failing line assigns to, or by a cast at a call; what is still broken is
printed as BROKEN with the error, for a look by hand.
"""
import argparse
import bisect
import concurrent.futures as cf
import csv
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
import progress  # noqa: E402
import check_parked  # noqa: E402
from rodata_range import refs_by_function  # noqa: E402

DECL = re.compile(r"^([ \t]*extern\s+)([^;(){}=]*?)\b([A-Za-z_]\w*)((?:\s*\[[^\]]*\])*)(\s*;)", re.M)
FPDECL = re.compile(r"^([ \t]*extern\s+[^;(){}=]*\(\s*\*\s*)([A-Za-z_]\w*)((?:\s*\[[^\]]*\])+\s*\)\s*\()", re.M)


LIST = re.compile(r"^([ \t]*extern\s+)([^;(){}=*,]*?\s)([A-Za-z_]\w*\s*(?:\[[^\]]*\]\s*)*(?:,\s*[A-Za-z_]\w*\s*(?:\[[^\]]*\]\s*)*)+)(;)", re.M)


def addr_of(name, syms):
    if name in syms:
        return syms[name]
    m = re.fullmatch(r"D_([0-9A-F]{8})", name)
    return int(m.group(1), 16) if m else None


def is_const(ty):
    """const on the object itself (after the last `*` of a pointer type)"""
    return re.search(r"\bconst\b", ty.rsplit("*", 1)[-1]) is not None


def decls(text):
    """(name, declaration line, const?) of every extern object"""
    for m in LIST.finditer(text):
        for n in re.findall(r"(?:^|,)\s*([A-Za-z_]\w*)", m.group(3)):
            yield n, m.group(1) + m.group(2) + "..., " + n + "[], ...;", is_const(m.group(2))
    for m in DECL.finditer(text):
        if "," in m.group(2):
            continue
        yield m.group(3), m.group(0).strip(), is_const(m.group(2))
    for m in FPDECL.finditer(text):
        yield m.group(2), m.group(0).strip() + "...", False


def constify(text, names):
    def one(m):
        if m.group(3) in names and "," not in m.group(2) and not is_const(m.group(2)):
            return m.group(1) + m.group(2) + "const " + m.group(3) + m.group(4) + m.group(5)
        return m.group(0)
    def lst(m):
        ns = re.findall(r"(?:^|,)\s*([A-Za-z_]\w*)", m.group(3))
        return m.group(1) + ("const " if set(ns) & names and not is_const(m.group(2)) else "") + m.group(2) + m.group(3) + m.group(4)
    text = LIST.sub(lst, text)
    text = DECL.sub(one, text)
    return FPDECL.sub(lambda m: m.group(1) + ("const " if m.group(2) in names else "") + m.group(2) + m.group(3), text)


def repair(tree, out, names, types):
    """A failing assignment: const on the local pointer it goes to; another failing line (an
    argument): a cast at the table's name. True when something changed."""
    codes = re.findall(r"\(at: \d+: (.*)\)\s*$", out, re.M)
    ls = out.splitlines()
    for i, l in enumerate(ls):
        if "illegal implicit conversion" in l:
            for j in range(i - 1, max(-1, i - 5), -1):
                m = re.search(r"#\s*\d+:\s?(.*)", ls[j])
                if m:
                    codes.append(m.group(1))
                    break
    changed = False
    for code in dict.fromkeys(c.strip() for c in codes):
        for f in tree:
            t = f.read_text(encoding="latin-1")
            at = t.find(code)
            if at < 0:
                continue
            a = re.match(r"(?:for \()?(?:[\w ]+\*\s*(?:const\s+)?)?([A-Za-z_]\w*)\s*=[^=]", code)
            ds = []
            if a:
                ds = list(re.finditer(r"^([ \t]+)((?!const\b|return\b|extern\b)[A-Za-z_][\w ]*?\s*\*\s*)(?=[^;=()]*\b%s\b)"
                                      % re.escape(a.group(1)), t[:at + len(code)], re.M))
            if ds:
                d = ds[-1]
                n = t[:d.start(2)] + "const " + t[d.start(2):]
            else:
                # `(T *)D_X` for a plain one-dimensional table (arithmetic on it goes on), else `(void *)`
                n = t.replace(code, re.sub(r"(?<![\w)])(&?\b(?:%s)\b(?:\[[^\]]*\])*)" % "|".join(map(re.escape, names)),
                                           lambda m: "((%s *)%s)" % (types.get(m.group(1), "void"), m.group(1)), code))
            if n != t:
                f.write_text(n, encoding="latin-1", newline="\n")
                changed = True
                break
    return changed


def score(rel_unit, parked, name, inc):
    text = parked.read_text(encoding="latin-1")
    variants = re.search(r"^//==", text, re.M) is not None
    standalone = not variants and re.search(r'^\s*#\s*include\s+"common\.h"', text, re.M)
    cmd = [sys.executable, check_parked.TRY]
    if standalone:
        cmd += [str(parked), "-j", "1", "-I", str(inc)]
    else:
        if not variants:
            parked.write_text("//== try\n" + text, encoding="latin-1", newline="\n")
        cmd += [str(rel_unit), "--variants", str(parked), "-f", name, "-j", "1", "-I", str(inc)]
    out = check_parked.run(cmd)
    if standalone:
        m = re.search(r"^\s+%s\s+(\S+)\s+(\d+) bad\s+orig\s+\d+\s+comp\s+\d+\s+([\d.]+)%%" % re.escape(name), out, re.M)
        if "COMPILE ERROR" in out:
            m = None
        return (m.group(1), float(m.group(3)), out) if m else (None, None, out)
    m = re.search(r"^best: (\S+) \((\S+), ([\d.]+)%\)", out, re.M)
    return (m.group(2), float(m.group(3)), out) if m else (None, None, out)


def attempt(job):
    keep, unit, name, names, label, types = job
    d = keep / ("%s__%s" % (name, label))
    if d.exists():
        shutil.rmtree(d)
    d.mkdir(parents=True)
    shutil.copytree(ROOT / "include", d / "include")
    shutil.copy(ROOT / "src" / (unit + ".c"), d / (unit + ".c"))
    parked = d / ("p_%s.c" % name)
    shutil.copy(ROOT / "nonmatching" / unit / (name + ".c"), parked)
    tree = [parked, d / (unit + ".c")] + sorted((d / "include").glob("*.h"))
    if names:
        for f in tree:
            t = f.read_text(encoding="latin-1")
            n = constify(t, names)
            if n != t:
                f.write_text(n, encoding="latin-1", newline="\n")
    for _ in range(30):
        st, sc, out = score(d / (unit + ".c"), parked, name, d / "include")
        broken = re.search(r"COMPILE ERROR|illegal implicit", out)
        if not (names and broken and repair(tree, out, names, types)):
            break
    (d / "out.txt").write_text(out, encoding="latin-1", errors="replace")
    return st, sc, ("" if st else check_parked.first_error(out))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--run", action="store_true")
    ap.add_argument("--all", action="store_true", help="list the tables no parked function reads too")
    ap.add_argument("-f", "--func", action="append", default=[])
    ap.add_argument("--keep", default="scratch_const")
    ap.add_argument("-j", "--jobs", type=int, default=8)
    a = ap.parse_args()
    syms = progress.map_symbols()
    lo, hi = (int(re.search(r"0x([0-9a-f]+)\s+main_RODATA_%s\b" % w, progress.MAP.read_text(errors="replace")).group(1), 16)
              for w in ("START", "END"))
    where, const = {}, set()
    for f in sorted((ROOT / "include").glob("*.h")) + sorted((ROOT / "src").glob("*.c")) + \
            sorted((ROOT / "nonmatching").glob("*/*.c")):
        for n, line, c in decls(f.read_text(encoding="latin-1")):
            ad = addr_of(n, syms)
            if ad is None or not lo <= ad < hi:
                continue
            where.setdefault(n, []).append((f.relative_to(ROOT).as_posix(), line, c))
    tables = {n for n, w in where.items() if any(not c for _, _, c in w)}
    alladdr = sorted((addr_of(n, syms), n) for n in where)
    keys = [x for x, _ in alladdr]
    refs = refs_by_function()
    unit_of = {r["name"]: r["tu_name"] for r in csv.DictReader((ROOT / "config/functions.csv").open())}
    readers = {}
    for p in sorted((ROOT / "nonmatching").glob("*/func_*.c")):
        fn = p.stem
        for s in refs.get(fn, ()):
            ad = addr_of(s, syms)
            if ad is None or not lo <= ad < hi or s.startswith("jtbl_"):
                continue
            i = bisect.bisect_right(keys, ad) - 1
            if i >= 0 and ad - keys[i] < 0x400:
                for x, n in alladdr:
                    if x == keys[i] and n in tables:
                        readers.setdefault((p.parent.name, fn), set()).add(n)
    print("%d .rodata objects declared without const, %d parked functions read one" % (len(tables), len(readers)))
    for n in sorted(tables, key=lambda n: addr_of(n, syms)):
        rd = sorted(f for (u, f), t in readers.items() if n in t)
        if not rd and not a.all:
            continue
        bad = [(f, l) for f, l, c in where[n] if not c]
        print("%s  %s  [%d declaration(s): %s]  parked readers: %s" %
              (n, bad[0][1], len(bad), ", ".join(sorted({f for f, _ in bad}))[:160], " ".join(rd) or "-"))
    if not a.run:
        return 0
    keep = (ROOT / a.keep).resolve()
    types = {}
    for n in tables:
        for _, l, c in where[n]:
            m = re.match(r"extern\s+([A-Za-z_]\w*)\s+%s\[\w*\];" % n, l)
            if m and not c:
                types[n] = m.group(1)
    jobs = []
    for (u, f), t in sorted(readers.items()):
        if a.func and f not in a.func:
            continue
        ts = sorted(t)
        jobs.append((keep, u, f, set(), "base", types))
        jobs += [(keep, u, f, {n}, n, types) for n in ts]
        if len(ts) > 1:
            jobs.append((keep, u, f, set(ts), "all", types))
    with cf.ThreadPoolExecutor(max_workers=a.jobs) as ex:
        res = list(ex.map(attempt, jobs))
    print("\nunit function: tables -> score (base = as parked)")
    base = {}
    for (k, u, f, names, label, _), (st, sc, err) in zip(jobs, res):
        val = "MATCH" if st == "MATCH" else st + " " + str(sc) if st and st != "diff" else "%s%%" % sc if st else "BROKEN " + err
        if label == "base":
            base[f] = sc
        mark = ""
        if sc is not None and base.get(f) is not None and label != "base":
            mark = "  BETTER" if sc > base[f] or st == "MATCH" else "  worse" if sc < base[f] else ""
        print("  %-18s %s  %-12s %s%s" % (u, f, label, val, mark))
    return 0


if __name__ == "__main__":
    sys.exit(main())
