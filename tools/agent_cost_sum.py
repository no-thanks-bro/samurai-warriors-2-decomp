#!/usr/bin/env python3
"""Per-session and per-item cost from the output of tools/agent_cost.py (checkpoint, playbook 4 step 3a).

    python tools/agent_cost.py <the chat subagents folder> > cost.txt
    python tools/agent_cost_sum.py cost.txt 293 295 304 306

One line per session of the named batches (end time, turns, mean context, token
equivalents), then a sum per item and the total. Token equivalents: fresh input +
cache write x 1.25 + cache read x 0.1 + output x 5 (docs/process_review.md).
"""
import re, sys, io

t = io.open(sys.argv[1], encoding="utf-8", errors="replace").read()
want = set(sys.argv[2:])
tot = {}
rows = []
for blk in re.split(r"^== ", t, flags=re.M)[1:]:
    m = re.search(r"You are batch (\d+)", blk)
    if not m or m.group(1) not in want:
        continue
    b = m.group(1)
    tu = re.search(r"turns (\d+), (\S+) \.\. (\S+)", blk)
    u = re.search(r"fresh in (\d+)k, cache write (\d+)k, cache read (\d+)k, out (\d+)k", blk)
    c = re.search(r"mean (\d+)k", blk)
    fi, cw, cr, out = map(int, u.groups())
    eq = fi + cw * 1.25 + cr * 0.1 + out * 5
    rows.append((tu.group(2), b, int(tu.group(1)), tu.group(3), int(c.group(1)), eq / 1000.0))
    tot[b] = tot.get(b, 0) + eq / 1000.0
for r in sorted(rows, key=lambda r: (r[1], r[2])):
    print("batch %s  ended %s  turns %3d  mean ctx %3dk  eq %.2fM" % (r[1], r[3], r[2], r[4], r[5]))
for b in sorted(tot):
    print("item", b, "%.2fM" % tot[b])
print("total %.2fM, sessions %d" % (sum(tot.values()), len(rows)))
