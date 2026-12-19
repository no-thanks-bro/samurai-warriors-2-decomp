#!/usr/bin/env python3
"""The prototype sweep (batch 261): callers whose prototype of a C function is wider than its
definition. For every C definition in src/*.c with a u8 / s8 / u16 / s16 (char / short) parameter
or return type, list the declarations elsewhere (include/*.h, other src/*.c, staging/*.c, parked
files under nonmatching/ and staging/nonmatching/) that give that position another type (`int`,
`u32`, the other sign, an old-style `f()`), and optionally give them the definition's type and
test each callee at once.

Why: batch 259 gave func_001DE8F0's callers the definition's `u8` parameters and a parked caller
(func_0027BC30, 92.0%) matched with no change of its own - a wider prototype makes the caller
keep or mask a value the original did not.

    tools/dk.sh python3 tools/proto_sweep.py                    # the list (scan only, ~4 s)
    tools/dk.sh python3 tools/proto_sweep.py --reverse          # also: definition int, a caller says u8 ...
    tools/dk.sh python3 tools/proto_sweep.py --apply [func_X ...] --batch N [--log FILE] [--dry-run]

A declaration that carries a kept-view comment (`keeps its view` / `int kept`) is tested again by
--apply (cheap, and the unit may have changed); batch 261's first run: 25 callees, 15 kept, 1
partly, 9 kept their view, no parked score moved (docs/notes/batch261.md, Part B).

--apply (the real-build agent; edits src/, include/, nonmatching/ - never staging/*.c, whose
declarations are only listed): callee by callee (all, or the ones named), every disagreeing
declaration in those paths gets the definition's type at the narrow positions (the declaration
keeps its own names and its other parameters' types; `f()` gets the definition's list), then the
units that see a changed declaration (`mwcc_try.py --data`, src and staging) and their parked files
(`check_parked.py`) are compiled before and after. Worse = a src unit that stops being clean, a
staging unit whose match count changes, a parked file that stops compiling. A src unit that got
worse by its own copy keeps its view (the copy goes back with a `keeps its view ... (batch 261)`
comment, its parked files' copies go back too); a change that hurt through a header goes back
whole. One line per callee: KEPT / PARTLY / REVERTED, the parked score changes (`UP` / `DOWN` /
`MATCH` / `BROKEN`). Edits are string replacements on a fresh read (safe next to another agent's
edits elsewhere in a file). Exit 0.
"""
import argparse
import concurrent.futures as cf
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))

NARROW = {"u8", "s8", "u16", "s16"}
CANON = {
    "unsigned char": "u8", "u8": "u8", "signed char": "s8", "char": "s8", "s8": "s8",
    "unsigned short": "u16", "unsigned short int": "u16", "u16": "u16",
    "short": "s16", "short int": "s16", "signed short": "s16", "signed short int": "s16", "s16": "s16",
    "int": "s32", "signed": "s32", "signed int": "s32", "s32": "s32",
    "unsigned": "u32", "unsigned int": "u32", "u32": "u32",
    "long": "s64", "long int": "s64", "s64": "s64", "unsigned long": "u64", "u64": "u64",
    "long long": "s64", "unsigned long long": "u64",
    "float": "f32", "f32": "f32", "double": "f64", "f64": "f64", "void": "void",
}
KEYW = {"return", "if", "else", "while", "case", "goto", "sizeof", "do", "for", "switch"}
RX = re.compile(r"^(?![ \t#/])([^\n;{}()=#]*?[\s*])(func_[0-9A-F]{8})\s*\(([^;{}]*?)\)\s*([;{])", re.M)


def read(p):
    return open(os.path.join(ROOT, p), encoding="latin-1", newline="").read()


def write(p, t):
    with open(os.path.join(ROOT, p), "w", encoding="latin-1", newline="") as f:
        f.write(t)


def blank_comments(t):
    """comments, string literals and #if 0 blocks -> spaces (newlines kept), so spans stay valid"""
    def sp(m):
        return re.sub(r"[^\n]", " ", m.group(0))
    t = re.sub(r"/\*.*?\*/", sp, t, flags=re.S)
    t = re.sub(r"//[^\n]*", sp, t)
    t = re.sub(r'"(?:\\.|[^"\\\n])*"', sp, t)
    t = re.sub(r"^[ \t]*#\s*if\s+0\b.*?^[ \t]*#\s*endif[^\n]*", sp, t, flags=re.S | re.M)
    return t


def split_params(s):
    """'a, b' -> [(text, offset)] at depth 0"""
    out, depth, cur, start = [], 0, "", 0
    for i, ch in enumerate(s):
        if ch == "," and depth == 0:
            out.append((cur, start))
            cur, start = "", i + 1
            continue
        depth += ch in "(["
        depth -= ch in ")]"
        cur += ch
    out.append((cur, start))
    return out


def param_type(p):
    """'const u8 k' -> ('u8', 'u8', 'k'); pointers / arrays / fn pointers -> ('ptr', text, '')"""
    p = re.sub(r"\s+", " ", p).strip()
    if p in ("", "void"):
        return ("void", p, "")
    if p == "...":
        return ("...", p, "")
    if "(" in p or "*" in p or "[" in p:
        return ("ptr", p, "")
    base = [w for w in p.split(" ") if w not in ("const", "volatile", "register")]
    name = ""
    if len(base) >= 2 and " ".join(base) not in CANON:
        name = base[-1]
        base = base[:-1]
    t = " ".join(base)
    return (CANON.get(t, t), t, name)


def ret_type(pre):
    r = re.sub(r"\b(extern|static|inline|const|volatile)\b", " ", pre)
    r = re.sub(r"\s+", " ", r).strip()
    if "*" in r:
        return "ptr"
    return CANON.get(r, r)


class Decl:
    def __init__(self, path, m, raw):
        self.path = path
        self.span = m.span()
        self.pre = m.group(1)
        self.pre_span = m.span(1)
        self.name = m.group(2)
        self.params_span = m.span(3)
        self.is_def = m.group(4) == "{"
        self.static = re.search(r"\bstatic\b", self.pre) is not None
        self.ret = ret_type(self.pre)
        ps = split_params(m.group(3))
        self.params = [param_type(p) for p, st in ps]
        self.pspans = [(self.params_span[0] + st, self.params_span[0] + st + len(p)) for p, st in ps]
        self.oldstyle = m.group(3).strip() == ""
        self.line = raw.count("\n", 0, self.span[0]) + 1
        self.text = raw[self.span[0]:self.span[1]]          # the statement up to its ';'


def scan_files():
    fs = []
    for pat in ("include/*.h", "src/*.c", "src/*.h", "staging/*.c", "nonmatching/**/*.c",
                "staging/nonmatching/**/*.c"):
        fs += glob.glob(os.path.join(ROOT, pat), recursive=True)
    return sorted(set(os.path.relpath(f, ROOT).replace(os.sep, "/") for f in fs))


def collect():
    decls = {}
    for p in scan_files():
        raw = read(p)
        if "func_" not in raw:
            continue
        t = blank_comments(raw)
        for m in RX.finditer(t):
            pre = m.group(1).strip()
            if not pre or re.search(r"\b(%s)\b" % "|".join(KEYW), pre) or re.search(r"[\[\]]", pre):
                continue
            decls.setdefault(m.group(2), []).append(Decl(p, m, raw))
    return decls


def definition(ds):
    defs = [d for d in ds if d.is_def and d.path.startswith("src/") and d.path.endswith(".c") and not d.static]
    return defs[0] if len(defs) == 1 else None


def disagreements(decls, reverse=False):
    """[(callee, def, [(decl, [positions], why)])]; position -1 = return type"""
    out = []
    for name in sorted(decls):
        ds = decls[name]
        d = definition(ds)
        if not d or d.oldstyle:
            continue
        dtypes = [t for t, _, _ in d.params]
        narrow = [i for i, t in enumerate(dtypes) if t in NARROW]
        rnarrow = d.ret in NARROW
        rows = []
        for x in ds:
            if x is d or x.is_def or x.path == d.path or x.static:
                continue
            pos, why = [], []
            if x.oldstyle:
                if narrow:
                    pos, why = narrow[:], ["()"]
            else:
                xt = [t for t, _, _ in x.params]
                if len(xt) != len(dtypes):
                    if narrow or rnarrow:
                        rows.append((x, [], "count %d vs %d" % (len(xt), len(dtypes))))
                    continue
                for i in narrow:
                    if xt[i] != dtypes[i]:
                        pos.append(i)
                        why.append("%d:%s" % (i + 1, x.params[i][1] or "?"))
                if reverse:
                    for i, t in enumerate(dtypes):
                        if t in ("s32", "u32") and xt[i] in NARROW:
                            pos.append(i)
                            why.append("%d:%s<-%s" % (i + 1, x.params[i][1], t))
            if rnarrow and x.ret != d.ret:
                pos.append(-1)
                why.append("ret:%s" % x.ret)
            if reverse and d.ret in ("s32", "u32") and x.ret in NARROW:
                pos.append(-1)
                why.append("ret:%s<-%s" % (x.ret, d.ret))
            if pos:
                rows.append((x, pos, " ".join(why)))
        if rows:
            out.append((name, d, rows))
    return out


def flat(s):
    return re.sub(r"\s+", " ", s).strip()


def cmd_scan(a):
    res = disagreements(collect(), a.reverse)
    if a.funcs:
        res = [r for r in res if r[0] in a.funcs]
    n = 0
    for name, d, rows in res:
        print("%s  def %s:%d  %s" % (name, d.path, d.line, flat(d.text[:-1])))
        for x, pos, why in rows:
            n += 1
            print("    %-48s %-22s %s" % ("%s:%d" % (x.path, x.line), why, flat(x.text)))
    print("callees %d, declarations %d" % (len(res), n))
    return 0


# ------------------------------------------------------------------ apply + test
def include_users():
    """header name -> files (src/*.c, staging/*.c, parked files) that include it, directly or not"""
    hdr_inc = {}
    for h in glob.glob(os.path.join(ROOT, "include", "*.h")):
        hn = os.path.basename(h)
        hdr_inc[hn] = set(re.findall(r'^\s*#\s*include\s+"([^"]+)"', read("include/" + hn), re.M))
    users = {}
    for p in scan_files():
        if p.startswith("include/"):
            continue
        seen, todo = set(), re.findall(r'^\s*#\s*include\s+"([^"]+)"', read(p), re.M)
        while todo:
            x = todo.pop()
            if x not in seen:
                seen.add(x)
                todo += list(hdr_inc.get(x, ()))
        for h in seen:
            users.setdefault(h, set()).add(p)
    return users


def unit_of(path):
    parts = path.split("/")
    if parts[0] == "src" or (parts[0] == "staging" and len(parts) == 2):
        return path
    if parts[0] == "nonmatching":
        return "src/%s.c" % parts[1]
    if parts[0] == "staging" and parts[1] == "nonmatching":
        return "staging/%s.c" % parts[2]
    return None


def parked_of(unit):
    top = os.path.join(ROOT, "nonmatching") if unit.startswith("src/") else os.path.join(ROOT, "staging", "nonmatching")
    d = os.path.join(top, os.path.basename(unit)[:-2])
    return sorted(os.path.relpath(f, ROOT).replace(os.sep, "/") for f in glob.glob(os.path.join(d, "**", "*.c"), recursive=True))


def run_unit(u):
    import harness_all
    f, m, bad, err, nonm, warn = harness_all.one(u)
    return (m, bad, err, nonm)


def run_parked(p):
    import check_parked
    st, score, rel, mode, extra, hdr = check_parked.check(p)
    return (st, score)


def measure(units, parked, jobs):
    with cf.ThreadPoolExecutor(max_workers=jobs) as ex:
        fu = {u: ex.submit(run_unit, u) for u in units}
        fp = {p: ex.submit(run_parked, p) for p in parked}
        return {u: f.result() for u, f in fu.items()}, {p: f.result() for p, f in fp.items()}


def new_text(x, d):
    """declaration statement x rewritten with d's types at the narrow positions"""
    base = x.span[0]
    seg = x.text
    edits = []
    if x.oldstyle:
        edits.append((x.params_span[0] - base, x.params_span[1] - base,
                      flat(d.text[d.params_span[0] - d.span[0]:d.params_span[1] - d.span[0]])))
    else:
        for i, (lo, hi) in enumerate(x.pspans):
            if d.params[i][0] in NARROW and x.params[i][0] != d.params[i][0]:
                lead = re.match(r"\s*", seg[lo - base:hi - base]).group(0)
                nm = x.params[i][2]
                edits.append((lo - base, hi - base, lead + d.params[i][1] + ((" " + nm) if nm else "")))
    if d.ret in NARROW and x.ret != d.ret:
        lo, hi = x.pre_span
        pre = seg[lo - base:hi - base]
        stor = " ".join(w for w in ("extern", "static", "inline") if re.search(r"\b%s\b" % w, pre))
        lead = re.match(r"\s*", pre).group(0)
        edits.append((lo - base, hi - base, lead + ((stor + " ") if stor else "") + d.ret + " "))
    for lo, hi, new in sorted(edits, reverse=True):
        seg = seg[:lo] + new + seg[hi:]
    return seg


def replace_once(p, old, new, note=None):
    """in file p: old -> new (first occurrence); note: a comment for the end of new's line"""
    t = read(p)
    i = t.find(old)
    if i < 0:
        return False
    t = t[:i] + new + t[i + len(old):]
    if note:
        e = t.find("\n", i + len(new))
        e = len(t) if e < 0 else e
        line_rest = t[i + len(new):e]
        if line_rest.rstrip().endswith("*/"):
            k = i + len(new) + line_rest.rstrip().rfind("*/")
            t = t[:k].rstrip() + "; " + note + " */" + t[k + 2:]
        else:
            t = t[:e] + " /* " + note + " */" + t[e:]
    write(p, t)
    return True


def score_num(s):
    if s is None:
        return -1.0
    if s.startswith("MATCH"):
        return 100.0 if s == "MATCH" else 99.99
    return float(s.rstrip("%"))


def first_miss(nonm, err):
    if err:
        return "compile error: " + err[:80]
    for l in nonm:
        m = re.match(r"(func_\w+)\s+(\S+).*?([\d.]+)%", l)
        if m:
            return "%s falls to %s%%" % (m.group(1), m.group(3)) if m.group(2) == "diff" else "%s %s" % (m.group(1), m.group(2))
    return flat(" ".join(nonm))[:80] or "not clean"


def cmd_apply(a):
    res = disagreements(collect())
    if a.funcs:
        res = [r for r in res if r[0] in a.funcs]
    users = include_users()
    log = open(os.path.join(ROOT, a.log), "a", encoding="utf-8", newline="\n") if a.log else None

    def out(s):
        print(s, flush=True)
        if log:
            log.write(s + "\n")
            log.flush()
    for name, d, rows in res:
        todo = [(x, new_text(x, d)) for x, pos, why in rows
                if pos and x.path.startswith(("src/", "include/", "nonmatching/"))]
        skipped = [(x, why) for x, pos, why in rows if not (pos and x.path.startswith(("src/", "include/", "nonmatching/")))]
        if not todo:
            out("%s  SKIP  only %s" % (name, "; ".join("%s %s" % (x.path, w) for x, w in skipped)))
            continue
        files = sorted(set(x.path for x, _ in todo))
        hdrs = [p for p in files if p.startswith("include/")]
        units, parked = set(), set()
        for p in files:
            for u in (users.get(os.path.basename(p), ()) if p in hdrs else [p]):
                if unit_of(u):
                    units.add(unit_of(u))
                if u.startswith(("nonmatching/", "staging/nonmatching/")):
                    parked.add(u)
        units = {u for u in units if os.path.isfile(os.path.join(ROOT, u))}
        for u in list(units):
            parked |= set(parked_of(u))
        units, parked = sorted(units), sorted(parked)
        if a.dry_run:
            out("%s  DRY  files %s  units %d  parked %d" % (name, " ".join(files), len(units), len(parked)))
            for x, nt in todo:
                out("    %s:%d  %s  ->  %s" % (x.path, x.line, flat(x.text), flat(nt)))
            continue
        before_u, before_p = measure(units, parked, a.jobs)
        for x, nt in todo:
            replace_once(x.path, x.text, nt)
        after_u, after_p = measure(units, parked, a.jobs)

        def worse_list(au, ap):
            w = []
            for u in units:
                bm, bbad, _, _ = before_u[u]
                am, abad, aerr, anonm = au[u]
                if u.startswith("src/") and abad and not bbad:
                    w.append((u, first_miss(anonm, aerr)))
                elif u.startswith("staging/") and am != bm:
                    w.append((u, "%s -> %s" % (bm, am)))
            for p in parked:
                if ap[p][0] == "BROKEN" and before_p[p][0] != "BROKEN":
                    w.append((p, "BROKEN"))
            return w
        worse = worse_list(after_u, after_p)
        reverted = set()
        if worse:
            whole = False
            back = {}                      # file -> note (None = no note)
            for u, why in worse:
                inc = set()
                for q in ([u, unit_of(u)] if u != unit_of(u) else [u]):
                    inc |= {h for h in hdrs if q in users.get(os.path.basename(h), ())}
                if inc:
                    whole = True
                    break
                if u.startswith("src/") and u in files:
                    has = ("returns %s" % d.ret) if (d.ret in NARROW and not any(
                        d.params[i][0] in NARROW for i in range(len(d.params)))) else \
                        "has %s" % flat(d.text[:-1]).split(name, 1)[1].lstrip()
                    back[u] = "keeps its view: the definition (%s) %s; with it %s (batch %s)" % (
                        os.path.basename(d.path)[:-2], has, why, a.batch)
                    for q in parked_of(u):
                        if q in files:
                            back.setdefault(q, None)
                elif u in files:
                    back.setdefault(u, None)
                    if unit_of(u) in files:
                        back.setdefault(unit_of(u), None)
                elif unit_of(u) in files:
                    back.setdefault(unit_of(u), None)
                    for q in parked_of(unit_of(u)):
                        if q in files:
                            back.setdefault(q, None)
                else:
                    whole = True
                    break
            if whole:
                back = {p: None for p in files}
            for x, nt in todo:
                if x.path in back:
                    replace_once(x.path, nt, x.text, back[x.path])
                    back[x.path] = None        # one note per file
                    reverted.add(x.path)
            after_u, after_p = measure(units, parked, a.jobs)
            if worse_list(after_u, after_p) and not whole:
                for x, nt in todo:
                    if x.path not in reverted:
                        replace_once(x.path, nt, x.text)
                        reverted.add(x.path)
                after_u, after_p = measure(units, parked, a.jobs)
        changes = []
        for p in parked:
            b, af = before_p[p], after_p[p]
            if b != af:
                if af[0] == "BROKEN":
                    tag = "BROKEN"
                elif b[0] == "BROKEN":
                    tag = "FIXED"
                elif af[1] == "MATCH":
                    tag = "MATCH"
                else:
                    tag = "UP" if score_num(af[1]) > score_num(b[1]) else "DOWN"
                changes.append("%s %s %s->%s" % (tag, p, b[1] or b[0], af[1] or af[0]))
        still = worse_list(after_u, after_p)
        kept = [p for p in files if p not in reverted]
        state = "KEPT" if not reverted else ("PARTLY" if kept else "REVERTED")
        if still:
            state += " !! still worse: " + "; ".join("%s %s" % w for w in still)
        out("%s  %s  def %s  kept: %s%s%s%s" % (
            name, state, os.path.basename(d.path)[:-2], " ".join(kept) or "-",
            ("  reverted: " + " ".join(sorted(reverted))) if reverted else "",
            ("  why: " + "; ".join("%s %s" % w for w in worse)) if worse else "",
            ("  parked: " + "; ".join(changes)) if changes else ""))
        if skipped:
            out("    not touched: " + "; ".join("%s %s" % (x.path, w) for x, w in skipped))
    if log:
        log.close()
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("funcs", nargs="*", help="only these callees")
    ap.add_argument("--reverse", action="store_true", help="scan: also int definitions with narrow declarations")
    ap.add_argument("--apply", action="store_true", help="edit and test callee by callee")
    ap.add_argument("--dry-run", action="store_true", help="--apply: print the edits and the test sets only")
    ap.add_argument("--log", help="--apply: append the result lines to this file (repo-relative) too")
    ap.add_argument("--batch", default="N", help="--apply: the batch number for the kept-view comments")
    ap.add_argument("-j", "--jobs", type=int, default=max(2, (os.cpu_count() or 4) // 2))
    a = ap.parse_args()
    return cmd_apply(a) if a.apply else cmd_scan(a)


if __name__ == "__main__":
    sys.exit(main())
