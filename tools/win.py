"""Group the functions of an od.sh disassembly by the instruction window after a call (batch 84).

    tools/dk.sh python3 tools/win.py scratch_od/k_<file>/dis.txt SYM N [skip] [gen.c]

Prints each distinct window (the N instructions after SYM's jal + delay slot, `skip` more
skipped first; relocation symbols attached, branch targets dropped) with the functions that
produce it. With a generated minimal-test file whose `/* index ... */` comment names each
function's spelling (one `name spelling` per line), the spellings are printed too - "which of
250 spellings gives the original's 7 instructions" in one od.sh compile."""
import re
import sys

path, sym, n = sys.argv[1], sys.argv[2], int(sys.argv[3])
skip = int(sys.argv[4]) if len(sys.argv) > 4 and sys.argv[4].isdigit() else 0
idx = {}
for a in sys.argv[4:]:
    if a.endswith(".c"):
        txt = open(a).read()
        m = re.search(r"/\* index\n(.*?)\*/", txt, re.S)
        if m:
            for line in m.group(1).splitlines():
                p = line.split(None, 1)
                if len(p) == 2:
                    idx[p[0]] = p[1]

funcs = []
cur = None
for line in open(path):
    m = re.match(r"^[0-9a-f]+ <([^>]+)>:", line)
    if m:
        cur = [m.group(1), []]
        funcs.append(cur)
        continue
    if cur is None:
        continue
    m = re.match(r"^\s+[0-9a-f]+:\s+(R_MIPS_\S+)\s+(\S+)", line)
    if m:
        if cur[1]:
            t = m.group(1)
            cur[1][-1][1] = ("%hi " if t == "R_MIPS_HI16" else "") + m.group(2)
        continue
    m = re.match(r"^\s+[0-9a-f]+:\s+(\S+)\s*(.*)$", line)
    if m:
        s = (m.group(1) + " " + re.sub(r"\s+<[^>]+>", "", m.group(2).strip())).strip()
        s = re.sub(r"^(b\w*\s.*?),?[0-9a-f]+$", r"\1", s)  # drop branch targets
        cur[1].append([s, None])

groups = {}
for name, ins in funcs:
    for k, (s, r) in enumerate(ins):
        if s.startswith("jal") and r == sym:
            w = ins[k + 2 + skip:k + 2 + skip + n]
            key = " ; ".join(x[0] + (" {" + x[1] + "}" if x[1] else "") for x in w)
            groups.setdefault(key, []).append(name)
            break
for key, names in sorted(groups.items(), key=lambda kv: -len(kv[1])):
    print("%3d  %s" % (len(names), key))
    for nm in names:
        print("       %s  %s" % (nm, idx.get(nm, "")))
