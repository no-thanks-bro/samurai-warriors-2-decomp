#!/usr/bin/env python3
"""Check (and repair) the line ranges of docs/guide/index.md against docs/guide/idioms.md.

usage: tools/dk.sh python3 tools/guide_index.py [--check | --fix | --show "KEY"]
                                               [--index FILE] [--target FILE]

The index (batch 275) lists the idioms by symptom. Each entry ends with references of the
form   1524-1613 "Register numbering"   = the line range in idioms.md and a few words of
the idiom's lead-in (its first line or two, `*` / backticks ignored). This tool checks that
each reference's first line still carries its words and that the range ends where that
idiom ends (the line before the next bullet `- `, bold paragraph `**`, heading or blank
line followed by unindented text).

  --check (default)  print each stale reference; last line "INDEX OK <n> references" or
                     "INDEX STALE <k> of <n>" (exit 1)
  --fix              move each stale reference to the one block whose lead-in carries its
                     words (after an insertion in idioms.md) and recompute every range end;
                     a reference whose words match no block or several is reported, not changed
  --show "KEY"       print the blocks whose lead-in carries KEY with their ranges (to write a
                     new index line)
Plain Python, no container needed: `python3 tools/guide_index.py` works anywhere.
"""
import argparse
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REF = re.compile(r'(\d+)(?:-(\d+))? "([^"]+)"')


def norm(s):
    s = s.replace("*", "").replace("`", "")
    return re.sub(r"\s+", " ", s).strip().lower()


def load(p):
    with open(p, encoding="utf-8") as f:
        return f.read().split("\n")


def is_start(line):
    return line.startswith("- ") or line.startswith("**") or line.startswith("#")


def block_end(L, s):
    """1-based start s -> 1-based last line of the block."""
    n = len(L)
    bold = L[s - 1].startswith("**") or L[s - 1].startswith("#")
    i = s  # 0-based index of the line after s
    last = s
    while i < n:
        t = L[i]
        if t.startswith("**") or t.startswith("#"):
            break
        if not bold and t.startswith("- "):
            break
        if t.strip() == "":
            # a blank line ends a bullet unless indented text follows
            j = i + 1
            while j < n and L[j].strip() == "":
                j += 1
            if j >= n:
                break
            if not bold and not L[j].startswith("  "):
                break
            i = j
            continue
        last = i + 1
        i += 1
    return last


def lead(L, s, k=2):
    return norm(" ".join(L[s - 1:s - 1 + k]))


def candidates(L, key):
    key = norm(key)
    out = []
    for s in range(1, len(L) + 1):
        if is_start(L[s - 1]) and key in lead(L, s):
            out.append(s)
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--fix", action="store_true")
    ap.add_argument("--show")
    ap.add_argument("--index", default=os.path.join(ROOT, "docs", "guide", "index.md"))
    ap.add_argument("--target", default=os.path.join(ROOT, "docs", "guide", "idioms.md"))
    a = ap.parse_args()
    L = load(a.target)
    if a.show:
        for s in candidates(L, a.show):
            print('%d-%d "%s"  %s' % (s, block_end(L, s), a.show, L[s - 1][:100]))
        return 0
    I = load(a.index)
    total = stale = unfixed = 0
    out = []
    for no, line in enumerate(I, 1):
        if not line.startswith("- ") and not line.startswith("| "):
            out.append(line)
            continue

        def sub(m):
            nonlocal total, stale, unfixed
            total += 1
            s = int(m.group(1))
            e = int(m.group(2)) if m.group(2) else None
            key = m.group(3)
            ok = 1 <= s <= len(L) and is_start(L[s - 1]) and norm(key) in lead(L, s)
            if ok and e == block_end(L, s):
                return m.group(0)
            stale += 1
            why = "range end %s, should be %d" % (e, block_end(L, s)) if ok else "line %d does not start it" % s
            if not a.fix:
                print('STALE index.md:%d  %s  (%s)' % (no, m.group(0), why))
                return m.group(0)
            if not ok:
                c = candidates(L, key)
                c1 = [x for x in c if norm(key) in norm(L[x - 1])]
                if len(c1) == 1:
                    c = c1
                if len(c) != 1:
                    unfixed += 1
                    print('CANNOT FIX index.md:%d  %s  (%d blocks carry the words)' % (no, m.group(0), len(c)))
                    return m.group(0)
                s = c[0]
            new = '%d-%d "%s"' % (s, block_end(L, s), key)
            print("fixed index.md:%d  %s -> %s" % (no, m.group(0), new))
            return new
        out.append(REF.sub(sub, line))
    if a.fix and stale:
        with open(a.index, "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(out))
    if a.fix:
        print("INDEX %s %d references, %d moved / re-ranged, %d left" % (
            "OK" if not unfixed else "STALE", total, stale - unfixed, unfixed))
        return 1 if unfixed else 0
    if stale:
        print("INDEX STALE %d of %d references (tools/guide_index.py --fix)" % (stale, total))
        return 1
    print("INDEX OK %d references" % total)
    return 0


if __name__ == "__main__":
    sys.exit(main())
