#!/usr/bin/env python3
"""Generate one mwcc_try.py --variants file from a base function and a small dictionary of
spellings per part: every combination of the chosen keys becomes one `//== NAME` version.
For functions made of independent parts with 2-4 plausible spellings each (batch 64: both
multi-part functions of SceneMugenSel matched in 6-9 runs this way).

    tools/dk.sh python3 tools/gen_variants.py T.c                      # each part's first key
    tools/dk.sh python3 tools/gen_variants.py T.c P=pc,pp O='*' -o scratch_x/v.c
    tools/dk.sh python3 tools/gen_variants.py T.c --list               # parts and their keys
    tools/dk.sh python3 tools/mwcc_try.py src/Unit.c --variants scratch_x/v.c

The template T.c (any path inside the repo):

    //@ func_003256E0 0x3256e0          <- text before the first `//%%` line is the shared head
    extern int D_X[];                      (it goes before the first //== line, unchanged)
    //%% BASE                          <- the function, with @{NAME} where a part goes
    void func_003256E0(void) {
        @{P}
        int old = @{O};
        @{ORD}
    }
    //%% P pc                          <- part P, key pc (the first key of a part is its default)
    MsWork *const w = &W;
    //%% P pp
    MsWork *w = &W;
    //%% O og
    W.top
    //%% O ow
    w->top
    //%%perm ORD                       <- a permutation part: its items, one per line (or
    a = 1;                                blocks separated by `//--` lines); keys are the item
    b = 2;                                orders: 012 (default, as written), 021, ..., or '*'
    c = 3;

Selection arguments: NAME=k1,k2 (or k1|k2) for several keys, NAME='*' for all keys (all
permutations of a perm part), nothing = the default key. Every combination of the selected
keys is written; the version name joins the keys of the parts in use (`pc_og_012`). A value
may span several lines: when @{NAME} stands alone on its line, the value's later lines get its
indentation. A value - a dict value or an item of a perm part - may itself contain @{OTHER}
(expanded too; OTHER's key joins the name: batch 283). Two versions with one name are refused
(several keys of a part nothing uses), so are more than --max versions (default 200) - narrow
the selection.

@{NAME} in the shared head works too (batch 73): such a head is expanded per version and
written in front of that version's BASE (its //@ tag lines stay shared). mwcc_try.py puts
the shared text and the version together in place of the function either way, so a
prototype or inline with a placeholder may sit in the head or in BASE.
"""
import argparse
import itertools
import re
import sys

PH = re.compile(r"@\{(\w+)\}")


def parse(path):
    """(head, base, parts) where parts = {NAME: [(key, text)]} in file order."""
    txt = open(path, encoding="latin-1").read()
    chunks = re.split(r"^//%%(perm)?[ \t]+(\S+)(?:[ \t]+(\S+))?[ \t]*\n", txt, flags=re.M)
    head, rest = chunks[0], chunks[1:]
    base, parts, perms = None, {}, set()
    for k in range(0, len(rest), 4):
        perm, name, key, body = rest[k], rest[k + 1], rest[k + 2], rest[k + 3]
        body = body.rstrip("\n")
        if name == "BASE" and not perm:
            base = body
        elif perm:
            items = ([b.strip("\n") for b in re.split(r"^//--[^\n]*\n?", body + "\n", flags=re.M)]
                     if re.search(r"^//--", body, re.M) else body.split("\n"))
            items = [i for i in items if i.strip()]
            if len(items) > 9:
                sys.exit("perm part %s: at most 9 items" % name)
            parts[name] = ("perm", items)
            perms.add(name)
        else:
            if key is None:
                sys.exit("part %s: missing key (`//%%%% %s KEY`)" % (name, name))
            parts.setdefault(name, ("dict", []))[1].append((key, body))
    if base is None:
        sys.exit("%s: no `//%%%% BASE` section" % path)
    return head, base, parts


def keys_of(kind, data):
    if kind == "perm":
        n = len(data)
        return ["".join(map(str, p)) for p in itertools.permutations(range(n))]
    return [k for k, _ in data]


def value(kind, data, key):
    if kind == "perm":
        return "\n".join(data[int(c)] for c in key)
    return dict(data)[key]


def subst(text, vals, depth=0):
    if depth > 8:
        sys.exit("@{...} nested too deep (a part that contains itself?)")

    def one(m):
        name = m.group(1)
        if name not in vals:
            sys.exit("@{%s}: no such part" % name)
        v = subst(vals[name], vals, depth + 1)
        line_start = text.rfind("\n", 0, m.start()) + 1
        indent = text[line_start:m.start()]
        if indent.strip() == "" and "\n" in v:
            v = v.replace("\n", "\n" + indent)
        return v

    return PH.sub(one, text)


def reachable(head, base, parts):
    """The parts BASE or the head use, directly or through the values of used parts - dict
    values and perm items alike (batch 283: a part used only inside a //%%perm item was left
    out of the version name, so two versions got one name - study 288 Part C)."""
    used, todo = [], PH.findall(base) + PH.findall(head)
    while todo:
        n = todo.pop(0)
        if n in used or n not in parts:
            continue
        used.append(n)
        kind, data = parts[n]
        for t in (data if kind == "perm" else [t for _, t in data]):
            todo += PH.findall(t)
    return used


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("template")
    ap.add_argument("select", nargs="*", help="NAME=key1,key2 | NAME=* (default: each part's first key)")
    ap.add_argument("-o", "--out", help="write the variants file here (default: stdout)")
    ap.add_argument("--list", action="store_true", help="list the parts and their keys")
    ap.add_argument("--max", type=int, default=200, help="refuse more versions than this (default 200)")
    a = ap.parse_args()
    head, base, parts = parse(a.template)
    used = reachable(head, base, parts)
    if a.list:
        for name, (kind, data) in parts.items():
            ks = keys_of(kind, data)
            print("%-8s %s%s" % (name, "perm of %d items: %s ... (%d orders)" % (len(data), ks[0], len(ks))
                                 if kind == "perm" else " ".join(ks),
                                 "" if name in used else "   (not used in BASE)"))
        return 0
    sel = {}
    for s in a.select:
        name, eq, ks = s.partition("=")
        if not eq or name not in parts:
            sys.exit("bad selection %r (parts: %s)" % (s, " ".join(parts)))
        kind, data = parts[name]
        allk = keys_of(kind, data)
        want = allk if ks.strip() == "*" else [k for k in re.split(r"[,|]", ks) if k]
        bad = [k for k in want if k not in allk]
        if bad:
            sys.exit("part %s has no key %s (keys: %s)" % (name, ", ".join(bad),
                     " ".join(allk) if kind == "dict" else "orders of 0..%d" % (len(data) - 1)))
        sel[name] = want
    names = list(parts)
    lists = [sel.get(n, keys_of(*parts[n])[:1]) for n in names]
    total = 1
    for l in lists:
        total *= len(l)
    if total > a.max:
        sys.exit("%d versions (more than --max %d): narrow the selection" % (total, a.max))
    # A head with @{...} cannot stay shared: its //@ tag lines stay in front of the first
    # //== line, the rest of it is expanded per version and put before the version's BASE.
    vhead = ""
    if PH.search(head):
        keep = [l for l in head.split("\n") if re.match(r"\s*//@", l)]
        vhead = "\n".join(l for l in head.split("\n") if not re.match(r"\s*//@", l)).strip("\n")
        head = "\n".join(keep)
        for l in vhead.split("\n"):
            for n in PH.findall(l):
                if n not in parts:
                    sys.exit("template head: @{%s} (line `%s`): no such part" % (n, l.strip()))
    out = [head.rstrip("\n") + "\n" if head.strip() else ""]
    seen = {}
    for combo in itertools.product(*lists):
        vals = {n: value(parts[n][0], parts[n][1], k) for n, k in zip(names, combo)}
        vname = "_".join(k for n, k in zip(names, combo) if n in used or not used) or "base"
        if vname in seen:   # never two versions of one name (mwcc_try.py would report both under it)
            other = seen[vname]
            diff = [n for n, k1, k2 in zip(names, other, combo) if k1 != k2]
            sys.exit("two versions would be named %r (%s): part(s) %s %s - select one key of %s"
                     % (vname, " / ".join("_".join(c) for c in (other, combo)), ", ".join(diff),
                        "are not used in BASE" if all(n not in used for n in diff)
                        else "give the same name", "it" if len(diff) == 1 else "each"))
        seen[vname] = combo
        body = subst(base, vals)
        if vhead:
            body = subst(vhead, vals) + "\n\n" + body
        out.append("//== %s\n%s\n" % (vname, body))
    txt = "".join(out)
    if a.out:
        open(a.out, "w", encoding="latin-1").write(txt)
        print("%s: %d versions" % (a.out, total))
    else:
        sys.stdout.write(txt)
    return 0


if __name__ == "__main__":
    sys.exit(main())
