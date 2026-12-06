#!/usr/bin/env python3
"""Group the functions of an od.sh disassembly by their code and show what differs.

    tools/dk.sh python3 tools/od_regs.py scratch_od/k_<file>/dis.txt [-g REGEX] [-f f1,f2] [-a]

(batch 96 study tool, moved from its scratch folder in batch 97; docs/notes/batch96.md shows
how its -g output was read: which register each value of a miniature got.)

DIS = scratch_od/k_<file>/dis.txt.  Each function's instructions are normalised (no
addresses, no raw words, branch targets as relative instruction offsets, relocation symbols
appended).  Functions with identical code are grouped.
  -g REGEX   print per function only the instructions matching REGEX, on one line
  -a         print every distinct listing in full (first function of each group)
  default    print the groups and the listing of the first group, then for each other group
             only the lines that differ from the first group (difflib).
"""
import re
import sys
import difflib
import argparse

ap = argparse.ArgumentParser()
ap.add_argument("dis")
ap.add_argument("-g")
ap.add_argument("-f")
ap.add_argument("-a", action="store_true")
args = ap.parse_args()

funcs = {}
order = []
cur = None
for line in open(args.dis):
    m = re.match(r"^([0-9a-f]+) <([^>]+)>:", line)
    if m:
        cur = m.group(2)
        funcs[cur] = []
        order.append(cur)
        continue
    if cur is None:
        continue
    m = re.match(r"^\s+([0-9a-f]+):\s+(\S+)\s*(.*)$", line)
    if m:
        addr = int(m.group(1), 16)
        op = m.group(2)
        ops = m.group(3).strip()
        ops = re.sub(r"\s+<[^>]+>", "", ops)
        if re.match(r"^b|^j\b", op) and re.search(r"(^|,)([0-9a-f]+)$", ops):
            mm = re.search(r"(^|,)([0-9a-f]+)$", ops)
            tgt = int(mm.group(2), 16)
            ops = ops[: mm.start(2)] + "%+d" % ((tgt - addr) // 4)
        funcs[cur].append([addr, op + " " + ops.replace("$", "")])
        continue
    m = re.match(r"^\s+([0-9a-f]+):\s+R_MIPS_(\S+)\s+(\S+)", line)
    if m and funcs[cur]:
        funcs[cur][-1][1] += "  <%s %s>" % (m.group(2), m.group(3))

sel = order
if args.f:
    sel = [f for f in order if f in args.f.split(",")]

if args.g:
    rx = re.compile(args.g)
    w = max(len(f) for f in sel)
    for f in sel:
        hits = [t for a, t in funcs[f] if rx.search(t)]
        print(f.ljust(w), " | ".join(hits))
    sys.exit(0)

groups = {}
gorder = []
for f in sel:
    key = "\n".join(t for a, t in funcs[f])
    if key not in groups:
        groups[key] = []
        gorder.append(key)
    groups[key].append(f)

first = gorder[0].split("\n")
for gi, key in enumerate(gorder):
    print("== group %d: %s (%d insns)" % (gi, " ".join(groups[key]), len(key.split("\n"))))
    if args.a or gi == 0:
        for t in key.split("\n"):
            print("   ", t)
    else:
        for d in difflib.unified_diff(first, key.split("\n"), lineterm="", n=0):
            if d.startswith("---") or d.startswith("+++"):
                continue
            print("   ", d)
