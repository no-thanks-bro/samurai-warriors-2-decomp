#!/usr/bin/env python3
"""Per-block store listing of a phase switch / store blast, with the interpolator commands
drafted as C (batch 73; batch 71's scratch_b71/cases.py + order.py made general).

    tools/dk.sh python3 tools/case_stores.py 0x2B5D10 --reg s1=W:0x5C1D30 --reg s0=O:0x5C1830 \
        --rec W.lerp=8,0x14,22 --rec O.lerp=0x10,0x14,1 [--member W.phase=0x1C0 ...] [--draft]

funcasm.py's listing of the function is split at its labels; per block every store is printed
as `name = value` (constants tracked through `addiu r, zero, imm` / `daddu r, zero, zero` /
register copies; a value the tool cannot follow shows as ?reg), calls and branches in between.
Bases: `--reg REG=NAME:ADDR` (a register that holds &NAME = ADDR, e.g. `SsWork *const w = &W;`
in s1), `--base NAME:ADDR` (the same record block when no register
holds it: every store is folded; batch 293 - no made-up `--reg k0=W:ADDR`) and every folded
`%lo(D_X)` store whose D_X lies in [ADDR, ADDR+0x1000). Since batch 89
a --reg base is followed per block: from each label until the register is redefined in that
block (a constant, copy, load, other write or call), so an a-register base that other blocks
reuse for constants is found (SceneCharaSel 0x2ADEE0: a2 = &D_005C1830, `li a2, 0x172` in
case 0). Since batch 105 a stored value carried into a label is what all the label's
predecessors agree on (the fall-through unless the code above ends in `b` / `jr`, and every
branch to it after its delay slot; a loop head drops what its body writes): a case block's
store of a compare-chain constant (`li a3, 0x10; beq a0, a3, ...`, later `sh a3` in another
case) shows that constant, no longer the previous block's. `addiu r, x, %lo(D_X)`
with D_X at a base's ADDR makes r that base anywhere (also a register not given with --reg). `--rec NAME.f=OFF,SIZE,COUNT` names records of the StLerp layout (0x14:
cur[4], tgt[4], a0, a1, len, time) inside a base; `--member NAME.f=OFF` names single members.
The jump table entries that point at a block (any jtbl in asm/data/ whose `.word .L...` are
labels of this function) are printed with the block: `case k`. Since batch 289 every label of
the table a `jr` dispatches on (the last jtbl_X named above it) counts as a successor of the
`jr` block, so constants set before the dispatch (`li a3, 0x80` at entry) reach the cases.

Per block, `last:` lists the records in the order of their LAST store (batch 71: writing the
commands in that order placed all 522 stores of SceneMugenSel 0x326250 at the first compile),
and --draft prints C for the block: each record's stores as put / at / to commands
(`X_put(&w->lerp[k], x, y, w, h, a)` = cur + tgt + a0 + a1 + len 0 + time 0, `X_at(..., a)` =
cur + a0 + time 0, `X_to(..., a, n)` = tgt + a1 + len), other members as plain stores, all in
last-store order, the block's calls (`func_X(...);`) where they fall. Records whose stores fit
none of the three are printed field by field; a value the tool could not follow is `?reg`.
`last nonzero:` / --nonzero: the order of each record's last store of a NONZERO value - use it
for a block with a call in it, where MWCC sinks every `$zero` store down to the call (batch 73:
SceneStageSel 0x2B5D10's case 1 matched only in this order).
"""
import argparse
import glob
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LERP = {0: "cur[0]", 2: "cur[1]", 4: "cur[2]", 6: "cur[3]", 8: "tgt[0]", 10: "tgt[1]",
        12: "tgt[2]", 14: "tgt[3]", 16: "a0", 17: "a1", 18: "len", 19: "time"}


def parse_args():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func")
    ap.add_argument("--reg", action="append", default=[], help="REG=NAME:ADDR")
    ap.add_argument("--base", action="append", default=[],
                    help="NAME:ADDR - a block no register holds (its stores are folded %%lo(D_X))")
    ap.add_argument("--rec", action="append", default=[], help="NAME.f=OFF,SIZE,COUNT")
    ap.add_argument("--member", action="append", default=[], help="NAME.f=OFF")
    ap.add_argument("--draft", action="store_true", help="print a C draft per block")
    ap.add_argument("--prefix", default="ss", help="name prefix of the put / at / to inlines (default ss)")
    ap.add_argument("--nonzero", action="store_true",
                    help="draft in the order of the last store of a NONZERO value (stores of $zero "
                         "float to the end of a block before a call; batch 73)")
    return ap.parse_args()


def main():
    a = parse_args()
    regs0 = {}
    bases = {}
    for r in a.reg:
        reg, _, rest = r.partition("=")
        name, _, addr = rest.partition(":")
        regs0[reg] = name
        bases[name] = int(addr, 16)
    for b in a.base:
        name, sep, addr = b.partition(":")
        if not sep:
            sys.exit("case_stores: --base wants NAME:ADDR, got %s" % b)
        bases[name] = int(addr, 16)
    recs = []
    for r in a.rec:
        nm, _, rest = r.partition("=")
        base, _, field = nm.partition(".")
        off, size, cnt = [int(x, 0) for x in rest.split(",")]
        recs.append((base, field, off, size, cnt))
    members = {}
    for m in a.member:
        nm, _, off = m.partition("=")
        base, _, field = nm.partition(".")
        members[(base, int(off, 0))] = field

    out = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "funcasm.py"), a.func, "--raw"],
                         stdout=subprocess.PIPE, stderr=subprocess.STDOUT, cwd=ROOT).stdout.decode("latin-1")
    lines = out.splitlines()
    m = re.match(r"# (\w+) @ (0x[0-9A-Fa-f]+), size (0x[0-9a-fA-F]+)", lines[0]) if lines else None
    if not m:
        sys.exit(out)
    fstart, fsize = int(m.group(2), 16), int(m.group(3), 16)
    labels = set()
    for line in lines:
        mm = re.match(r"^\.L([0-9A-F]+):", line)
        if mm:
            labels.add(int(mm.group(1), 16))
    # jump tables pointing into this function
    cases = {}
    jtargets = {}       # jtbl name -> the labels of this function it holds (batch 289)
    for path in glob.glob(os.path.join(ROOT, "asm", "data", "*.s")):
        tbl, k = None, 0
        for line in open(path, encoding="latin-1"):
            mm = re.match(r"\s*dlabel (jtbl_\w+)", line)
            if mm:
                tbl, k = mm.group(1), 0
                continue
            mm = re.search(r"\.word \.L([0-9A-F]+)", line)
            if mm and tbl:
                t = int(mm.group(1), 16)
                if fstart <= t < fstart + fsize:
                    cases.setdefault(t, []).append("%s case %d" % (tbl, k))
                    if t not in jtargets.setdefault(tbl, []):
                        jtargets[tbl].append(t)
                k += 1
            elif tbl and "enddlabel" in line:
                tbl = None

    def name_of(base, off):
        for b, f, o, size, cnt in recs:
            if b == base and o <= off < o + size * cnt:
                k, r = divmod(off - o, size)
                return ("%s.%s[%d]" % (b, f, k), LERP.get(r, "+%x" % r) if size == 0x14 else "+%x" % r)
        if (base, off) in members:
            return (base, members[(base, off)])
        return (base, "f%X" % off)

    blocks = [["entry", None, []]]
    regs = dict((r, ("BASE", n)) for r, n in regs0.items())
    regs["zero"] = 0
    clobber = 0
    # A --reg base is followed in EVERY block, from the block's label until the register is
    # redefined in that block (a constant, a copy, a load, any other write, a call); the value a
    # register carries across a label is kept for its use as a stored value. `addiu r, x,
    # %lo(SYM)` with SYM at a base's address (re)defines the base anywhere. (Batch 89: in
    # SceneCharaSel 0x2ADEE0 a2 = &D_005C1830 at entry, `li a2, 0x172` in case 0, stores through
    # a2 again in cases 6 / 20 - batch 85's blind spot.)
    base_at = dict((addr, name) for name, addr in bases.items())
    SRC_FIRST = ("sb", "sh", "sw", "sd", "sq", "swc1", "sqc2", "mtc1", "mthi", "mtlo",
                 "mult", "multu", "div", "divu", "dmult", "dmultu", "ddiv", "ddivu", "nop")
    CALLER_SAVED = ("v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5",
                    "t6", "t7", "t8", "t9", "at")
    killed = set()      # --reg registers redefined since the current block's label

    def setreg(r, v):
        regs[r] = v
        if r in regs0:
            killed.add(r)

    # Batch 105: the registers at a label are what ALL its predecessors agree on - the fall-through
    # (unless the code above ends in `b` / `jr`) and every branch to it, taken after its delay
    # slot; a loop head also drops what the loop body writes. Before, the values of the block
    # printed above were carried into the label, so a case block that stores a compare-chain
    # constant (ScenePreBattle 0x2CDBF0: `sh a3` with a3 = 0x10 from `li a3, 0x10; beq a0, a3`)
    # got the constant of the previous case instead.
    INSN = re.compile(r"^\s*([0-9A-F]{6})\s+(\S+)\s*(.*)$")
    loopw = {}          # label -> registers written between it and a backward branch to it
    pos = {}
    for i, line in enumerate(lines):
        mm = re.match(r"^\.L([0-9A-F]+):", line)
        if mm:
            pos[int(mm.group(1), 16)] = i
            continue
        mm = INSN.match(line)
        if mm and mm.group(2).startswith("b"):
            mt = re.search(r"\.L([0-9A-F]+)", mm.group(3))
            if mt and int(mt.group(1), 16) in pos:
                w = loopw.setdefault(int(mt.group(1), 16), set())
                for l2 in lines[pos[int(mt.group(1), 16)]:i + 2]:
                    m2 = INSN.match(l2)
                    if not m2:
                        continue
                    o2 = [x.strip().lstrip("$") for x in re.split(r",\s*", m2.group(3).split("#")[0].replace("$", ""))]
                    if m2.group(2) in ("jal", "jalr"):
                        w.update(CALLER_SAVED)
                    elif m2.group(2) not in SRC_FIRST and not m2.group(2).startswith(("b", "j")):
                        w.add(o2[0])
    snaps = {}          # label -> register states of the branches to it seen so far
    brq = None          # (targets, unconditional) of a branch whose delay slot is next
    rec = None          # ... whose delay slot is done: record the state before the next line
    dead = False        # the code above the next label ends in an unconditional jump
    jref = None         # the last jtbl_X an instruction named (the table a `jr` dispatches on)

    for line in lines[1:]:
        if clobber:
            clobber -= 1
            if clobber == 0:
                for r in CALLER_SAVED:
                    regs.pop(r, None)
                    if r in regs0:
                        killed.add(r)
        if rec is not None:
            for t in rec[0]:
                snaps.setdefault(t, []).append(dict(regs))
            if rec[1]:
                dead = True
            rec = None
        mm = re.match(r"^\.L([0-9A-F]+):", line)
        if mm:
            lab = int(mm.group(1), 16)
            blocks.append([".L%s" % mm.group(1), lab, []])
            killed.clear()
            inc = ([] if dead else [dict(regs)]) + snaps.get(lab, [])
            new = {}
            for r in set().union(*inc) if inc else ():
                vs = [s_.get(r, "?" + r) for s_ in inc]
                new[r] = vs[0] if all(v == vs[0] for v in vs) else "?" + r
            for r in loopw.get(lab, ()):
                if r in new or r in regs0:
                    new[r] = "?" + r
            new["zero"] = 0
            regs.clear()
            regs.update(new)
            dead = False
            continue
        mm = INSN.match(line)
        if not mm:
            continue
        if brq is not None:
            rec, brq = brq, None    # this is the delay slot: record the state after it
        addr, op, args = mm.groups()
        args = args.split("#")[0].strip().replace("$", "")
        ops = [x.strip().lstrip("$") for x in re.split(r",\s*", args)] if args else []
        mj = re.search(r"\b(jtbl_\w+)", args)
        if mj:
            jref = mj.group(1)
        if op.startswith("b") or op in ("j", "jr"):
            mt = re.search(r"\.L([0-9A-F]+)", args)
            unc = op in ("b", "j", "jr") or (op == "beq" and ops[:2] == ["zero", "zero"])
            tg = [int(mt.group(1), 16)] if mt else []
            # Batch 289: a `jr` through a jump table goes to every label of that table (the one
            # the code above named; all tables into this function if none), so the entry
            # block's constants reach the cases (0x2F9D10: a3 = 0x80, t0 = 0x28 were ?a3 / ?t0).
            if op == "jr" and ops and ops[0] != "ra":
                tg = list(jtargets.get(jref) or sorted(cases))
            brq = (tg, unc)
        ev = blocks[-1][2]
        mlo = re.match(r"%lo\((\w+)\)$", ops[2]) if op == "addiu" and len(ops) == 3 else None
        mla = re.search(r"_([0-9A-F]{8})$", mlo.group(1)) if mlo else None
        if mla and int(mla.group(1), 16) in base_at:
            setreg(ops[0], ("BASE", base_at[int(mla.group(1), 16)]))
        elif op == "addiu" and len(ops) == 3 and ops[1] == "zero":
            setreg(ops[0], int(ops[2], 0))
        elif op in ("daddu", "addu", "or") and len(ops) == 3 and ops[1] == "zero" and ops[2] == "zero":
            setreg(ops[0], 0)
        elif op in ("daddu", "addu", "or") and len(ops) == 3 and ops[2] == "zero":
            src = ("BASE", regs0[ops[1]]) if ops[1] in regs0 and ops[1] not in killed else None
            setreg(ops[0], src or regs.get(ops[1], "?" + ops[1]))
        elif op in ("sh", "sb", "sw"):
            mo = re.match(r"(-?0x[0-9A-Fa-f]+|-?\d+|%lo\((\w+)\))\((\w+)\)", ops[1])
            target = None
            if mo:
                off, sym, breg = mo.groups()
                if sym:
                    sa = re.search(r"_([0-9A-F]{8})$", sym)
                    sa = int(sa.group(1), 16) if sa else None
                    best = None
                    for bn, ba in bases.items():   # the nearest base below the address
                        if sa is not None and ba <= sa < ba + 0x1000 and (best is None or ba > best[1]):
                            best = (bn, ba)
                    if best:
                        target = name_of(best[0], sa - best[1])
                    if target is None:
                        target = (sym, "")
                else:
                    bv = regs.get(breg)
                    if breg in regs0 and breg not in killed:
                        bv = ("BASE", regs0[breg])
                    if isinstance(bv, tuple) and bv[0] == "BASE":
                        target = name_of(bv[1], int(off, 0))
            if target is None:
                ev.append(("raw", "%s %s %s" % (addr, op, args)))
                continue
            v = regs.get(ops[0], "?" + ops[0])
            if isinstance(v, int):
                if op == "sh":
                    v &= 0xFFFF
                    v = v - 0x10000 if v & 0x8000 else v
                elif op == "sb":
                    v &= 0xFF
            ev.append(("st", addr, op, target, v))
        elif op in ("jal", "jalr") or op.startswith("b") or op in ("jr", "lw", "lbu", "lh", "lhu"):
            ev.append(("raw", "%s %s %s" % (addr, op, args)))
            if op in ("jal", "jalr"):
                clobber = 2     # after the delay-slot instruction
            elif op in ("lw", "lbu", "lh", "lhu"):
                setreg(ops[0], "?" + ops[0])
        else:
            # any other write ends what the register held (a --reg base: until the next label)
            if ops and op not in SRC_FIRST and (ops[0] in regs or ops[0] in regs0):
                setreg(ops[0], "?" + ops[0])

    def fmt(v):
        if isinstance(v, int):
            return hex(v) if v >= 0 else "-" + hex(-v)
        if isinstance(v, tuple) and v[0] == "BASE":
            return "&" + v[1]
        return str(v)

    for lab, laddr, ev in blocks:
        sts = [e for e in ev if e[0] == "st"]
        if not ev:
            continue
        tag = ("  <- " + ", ".join(cases[laddr])) if laddr in cases else ""
        print("--- %s%s" % (lab, tag))
        for e in ev:
            if e[0] == "raw":
                print("  %s" % e[1])
            else:
                _, addr, op, (rec, fld), v = e
                print("  %s %s %s%s = %s" % (addr, op, rec, ("." + fld) if fld else "", fmt(v)))
        if not sts:
            continue
        last, first, lastnz = {}, {}, {}
        for i, (_, _, _, (rec, fld), v) in enumerate(sts):
            key = rec if "[" in rec or rec.endswith("lerp") else rec + "." + fld
            last[key] = i
            first.setdefault(key, i)
            if v != 0:
                lastnz[key] = i
        for k in last:
            lastnz.setdefault(k, last[k])
        print("  last : " + " ".join("%s@%d" % (k, last[k]) for k in sorted(last, key=last.get)))
        print("  last nonzero: " + " ".join("%s@%d" % (k, lastnz[k]) for k in sorted(lastnz, key=lastnz.get)))
        print("  first: " + " ".join(k for k in sorted(first, key=first.get)))
        if not a.draft:
            continue
        print("  draft:")
        # calls: a command whose last store comes after a call follows it in the source (a
        # store in the call's delay slot still counts as before it)
        calls = []
        for e in ev:
            if e[0] == "raw" and " jal " in " %s " % e[1]:
                ja = int(e[1].split()[0], 16)
                calls.append([sum(1 for s_ in sts if int(s_[1], 16) <= ja + 4), e[1].split()[-1]])
        order = lastnz if a.nonzero else last
        for k in sorted(order, key=order.get):
            while calls and calls[0][0] <= last[k]:
                print("    %s(...);" % calls.pop(0)[1])
            fs = {}
            for _, _, _, (rec, fld), v in sts:
                kk = rec if "[" in rec or rec.endswith("lerp") else rec + "." + fld
                if kk == k:
                    fs[fld] = v
            if not ("[" in k or k.endswith("lerp")):
                print("    %s = %s;" % (k.replace(".", "->", 1) if not k.startswith("D_") else k, fmt(list(fs.values())[-1])))
                continue
            cur = [fs.get("cur[%d]" % i) for i in range(4)]
            tgt = [fs.get("tgt[%d]" % i) for i in range(4)]
            kb, kf = k.split(".", 1)
            kf, _, kn = kf.partition("[")
            one = any(b == kb and f == kf and cnt == 1 for b, f, o, size, cnt in recs)
            ref = "&%s->%s" % (kb.lower(), kf) if one else "&%s->%s[%s" % (kb.lower(), kf, kn)
            keys = set(fs)
            p = a.prefix
            put = set(LERP.values())
            at = {"cur[0]", "cur[1]", "cur[2]", "cur[3]", "a0", "time"}
            to = {"tgt[0]", "tgt[1]", "tgt[2]", "tgt[3]", "a1", "len"}
            if keys == put and cur == tgt and fs["a0"] == fs["a1"] and fs["len"] == 0 and fs["time"] == 0:
                print("    %s_put(%s, %s, %s);" % (p, ref, ", ".join(fmt(x) for x in cur), fmt(fs["a0"])))
            elif keys == at | to and fs["time"] == 0:
                print("    %s_at(%s, %s, %s);" % (p, ref, ", ".join(fmt(x) for x in cur), fmt(fs["a0"])))
                print("    %s_to(%s, %s, %s, %s);" % (p, ref, ", ".join(fmt(x) for x in tgt), fmt(fs["a1"]), fmt(fs["len"])))
            elif keys == at and fs["time"] == 0:
                print("    %s_at(%s, %s, %s);" % (p, ref, ", ".join(fmt(x) for x in cur), fmt(fs["a0"])))
            elif keys == to:
                print("    %s_to(%s, %s, %s, %s);" % (p, ref, ", ".join(fmt(x) for x in tgt), fmt(fs["a1"]), fmt(fs["len"])))
            else:
                print("    /* %s: %s */" % (k, ", ".join("%s = %s" % (f, fmt(v)) for f, v in fs.items())))
        for c in calls:
            print("    %s(...);" % c[1])


if __name__ == "__main__":
    main()
