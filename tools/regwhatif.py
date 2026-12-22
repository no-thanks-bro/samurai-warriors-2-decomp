#!/usr/bin/env python3
"""Which register numbering would give the original's registers? (study image only)

    tools/dk.sh --study python3 tools/regwhatif.py src/<Unit>.c func_X
    tools/dk.sh --study python3 tools/regwhatif.py src/<Unit>.c func_X --variants v.c [--version NAME]
    tools/dk.sh --study python3 tools/regwhatif.py nonmatching/<Unit>/func_X.c        (a parked file)
    tools/dk.sh --study python3 tools/regwhatif.py src/<Unit>.c func_X --passes [N=M ...]
    options: -I DIR, --keep DIR (keep the capture), --all (list every hit)

A variants file anywhere else (a study's `staging/improved/<Unit>__func_X.c`, a fix file, a
scratch file) is given with its unit:
    tools/dk.sh --study python3 tools/regwhatif.py src/<Unit>.c func_X --variants FILE --version NAME
Without --version (a parked file or --variants) the version tools/mwcc_try.py scores best is
taken, as tools/wall.py does (batch 283; one --brief run first, printed as `regwhatif: version
NAME - the best-scoring of N ...`).

--keep DIR keeps every PCode stage of the capture (`000001-codegen_entry`, `000005-before_
scheduling`, `000006-after_scheduling`, `000007-before_register_allocation`, ... `.pcode.txt`):
for an [order] miss they show which statement each store / `lui` came from and whether the
order is set before or by the scheduler (study 294 Part B; guide procedure.md section 2).

--passes (batch 299; the method of docs/notes/batch306.md Part C) prints the trace of the
colouring passes for each class with a differing register - what to read when the verdict stops
at "the interference graph differs": per pass, the values that are stuck (as many neighbours as
there are registers, or more) and, from pass 2 on, the ones pushed, as `rN:neighbours left`
(a pair counts twice; `*` = the original has it in another register). The value pushed last is
coloured first and takes the lowest free register, so a value stuck in pass 1 is among the first; one or two
neighbours over the limit are the ones to look at. `N=M` moves value N to directly after M
(`fN=fM` in the float class) and shows the trace and the registers after the moves: which
values changed, and how many of the compared ones then agree with the original. Give --passes
last (it takes all the N=M behind it).

For a function whose miss is registers ("same instructions, other registers" - the [regs]
class of tools/wall.py / `mwcc_try.py --brief`). It compiles the function under GDB
(tools/regcapture.py: the compiler's own virtual registers and interference graph), compares
the object with the original (tools/mwcc_try.py), maps every register operand of our code to
the compiler's virtual register and the colour (register) the original gives it there, then
asks the colouring model (the Persona 4 project's regalloc_whatif.py, CC0, pinned in the study
image; it reproduces the compiler's simplify stack: values pushed in ascending virtual number
while their degree is below K, otherwise the lowest spill score / degree, ties to the later one;
colours in reverse push order, lowest free colour) whether moving ONE virtual to another place
in the scan order, or swapping two, gives the original's registers everywhere. It prints one of:

  => renumber: <the moves / swaps that work>  (scan order = virtual number: parameters, then
     declared locals in declaration order, then the compiler's temporaries in code order, a
     reused variable's later web last - docs/guide/idioms.md "Register numbering")
  => no renumbering: the interference graph differs - <two virtuals / a fixed register and the
     place>   (then no declaration-order sweep can work: change what is live, not the order)
  => no single move or swap gives it  (the graph allows it; two moves or a coalescing question)

Each virtual named is shown with the place it is first set (our offset and instruction), so it
can be found in the C. Batch 286's pilot (study) and batch 277 (this tool): see
docs/notes/batch277.md. Cost: one capture (~1-3 s) and the model search; 1-5 s per function
over the 51 [regs] parked functions (median 1.8 s). The search runs a faster copy of the model
(the same steps, its fixed set-up done once; tested equal on 3000 random runs) in up to 8
forked processes; every hit is confirmed with the original model before it is printed.
"""
import argparse
import difflib
import os
import re
import shutil
import struct
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import mwcc_try as MT  # noqa: E402
import regcapture as RC  # noqa: E402

WHATIF_DIR = os.environ.get("SW2_WHATIF_DIR", "/opt/p4")

GPR = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6",
       "t7", "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp",
       "fp", "ra"]
GPRN = {n: k for k, n in enumerate(GPR)}
GPRN["s8"] = 30
CALLEE_SAVED = {16, 17, 18, 19, 20, 21, 22, 23, 30, 31}
# PCode macro names -> the instruction the object shows (exact-key pass only)
NORM = {"dmove": "daddu", "la": "addiu", "zext": "andi", "b": "beq", "bnez": "bne", "beqz": "beq",
        "fcopy": "mov.s", "li": "addiu", "move": "daddu"}
SKIP_PCODE = {".start", ".end", "p2alignl", "<empty>"}
# the last two register operands may come in either order
COMMUTATIVE = {"addu", "daddu", "add", "dadd", "or", "and", "xor", "nor", "mult", "multu", "mult1",
               "multu1", "add.s", "mul.s", "adda.s", "mula.s", "madd.s", "msub.s", "madda.s",
               "msuba.s", "max.s", "min.s", "c.eq.s"}


def regname(cls, n):
    return GPR[n] if cls == 0 and 0 <= n < 32 else ("f%d" % n if cls == 1 else "c%d:%d" % (cls, n))


# ------------------------------------------------------------------ our object
def obj_insn(w, va):
    """(mnemonic, [(class, number)] register operands in text order, text)."""
    import rabbitizer as R
    R.config.regNames_gprAbiNames = R.Abi.O32
    R.config.pseudos_enablePseudos = False
    ins = R.Instruction(w, vram=va, category=R.InstrCategory.R5900)
    t = ins.disassemble()
    if t.startswith(".word") and "# " in t:          # e.g. cvt.w.s: shown as data for the R5900
        t = t.split("# ", 1)[1].split(" #", 1)[0]
    parts = t.split(None, 1)
    mn = parts[0]
    regs = []
    for op in (parts[1].split(", ") if len(parts) > 1 else []):
        m = re.search(r"\(\$(\w+)\)$", op) or re.match(r"\$(\w+)$", op)
        if not m:
            continue
        r = m.group(1)
        if r in GPRN:
            regs.append((0, GPRN[r]))
        elif re.fullmatch(r"f\d+", r):
            regs.append((1, int(r[1:])))
    return mn, regs, re.sub(r"\s+", " ", t).replace("$", "")


def is_frame(mn, regs, w):
    """Prologue / epilogue: the frame adjust, saves / restores of callee-saved registers, jr ra."""
    if w == 0x03E00008:
        return True
    if mn in ("addiu", "daddiu") and regs[:2] == [(0, 29), (0, 29)]:
        return True
    if mn in ("sd", "sq", "sw", "ld", "lq", "lw", "swc1", "lwc1") and len(regs) == 2 and regs[1] == (0, 29):
        c, n = regs[0]
        return (c == 0 and n in CALLEE_SAVED) or (c == 1 and n >= 20)
    return False


# ------------------------------------------------------------------ PCode
PC_LINE = re.compile(r"^\s+pcode-(\d+): (.*?)\s+; flags")
PC_REG = re.compile(r"(gpr|class-1):r(\d+)")


def read_pcode(path):
    """[(pcode number, mnemonic, [(class, number)] in text order, text)]"""
    out = []
    for ln in open(path, encoding="latin-1"):
        m = PC_LINE.match(ln)
        if not m:
            continue
        text = m.group(2)
        mn = text.split(None, 1)[0]
        if mn in SKIP_PCODE:
            continue
        if mn == "jal":
            regs = []
        else:
            regs = [(0 if c == "gpr" else 1, int(n)) for c, n in PC_REG.findall(text)]
            if mn == "jalr":
                regs = regs[:1]
        out.append((int(m.group(1)), mn, regs, text))
    return out


def nz(regs):
    return [r for r in regs if r != (0, 0)]


def match_object(objs, pcs):
    """{object index: (pcode index, exact)} - exact key (mnemonic + registers) first, then the
    register multiset (macro expansions: sext, bgtu ...); among equal keys the pcode nearest to
    the one after the last match (the scheduler moves code, delay slots are filled)."""
    def ek(mn, regs):
        return (NORM.get(mn, mn), tuple(nz(regs)))

    def rk(regs):
        return tuple(sorted(r for r in nz(regs) if r != (0, 1)))

    used, res = set(), {}
    for pass_ in (0, 1):
        last = -1
        for k, (mn, regs, w) in enumerate(objs):
            if mn is None or k in res:
                if k in res:
                    last = res[k][0]
                continue
            key = ek(mn, regs) if pass_ == 0 else rk(regs)
            if pass_ == 1 and not key:
                continue
            cands = [i for i, (_, pm, pr, _) in enumerate(pcs) if i not in used and
                     (ek(pm, pr) if pass_ == 0 else rk(pr)) == key]
            if not cands:
                continue
            i = min(cands, key=lambda c: (abs(c - (last + 1)), c))
            used.add(i)
            res[k] = (i, pass_ == 0)
            last = i
    return res


# ------------------------------------------------------------------ input
def build_source(a, tmp):
    """(path to compile, function name, its address, extra include dirs)."""
    rel = os.path.relpath(os.path.abspath(a.src), ROOT).replace(os.sep, "/")
    parts = rel.split("/")
    parked_unit = None
    if len(parts) >= 3 and parts[0] == "nonmatching":
        parked_unit = "src/%s.c" % parts[1]
    elif len(parts) >= 4 and parts[0] == "staging" and parts[1] == "nonmatching":
        parked_unit = "staging/%s.c" % parts[2]
    func = a.func or (os.path.splitext(parts[-1])[0] if parked_unit else None)
    text = open(a.src, encoding="latin-1").read()
    if not parked_unit and re.search(r"^//==", text, re.M):
        m = re.match(r"(\w+?)__(func_[0-9A-Fa-f]{8})\.c$", parts[-1])   # <Unit>__func_X.c
        sys.exit("regwhatif: %s is a variants file - name the unit it goes into:\n"
                 "  tools/dk.sh --study python3 tools/regwhatif.py src/%s.c %s --variants %s "
                 "[--version NAME]" % (rel, m.group(1) if m else "<Unit>", func or (m.group(2) if m else
                                       "func_X"), rel))
    if not func:
        sys.exit("regwhatif: name the function (SRC.c FUNC)")
    incs = list(a.incs)
    vfile = a.variants
    unit = a.src
    if parked_unit and not a.variants:
        if re.search(r'^\s*#\s*include\s+"common\.h"', text, re.M) and not re.search(r"^//==", text, re.M):
            incs += [os.path.join(ROOT, "src")]          # standalone: compiled as it is
            addr = dict(MT.parse_annotations(a.src)).get(func)
            return a.src, func, addr or int(func[-8:], 16), incs
        unit = os.path.join(ROOT, parked_unit)
        vfile = a.src
        if not re.search(r"^//==", text, re.M):          # fragment: one version
            vfile = os.path.join(tmp, "fragment.c")
            open(vfile, "w", encoding="latin-1").write("//== try\n" + text)
    unit_text = open(unit, encoding="latin-1").read()
    addr = dict(MT.parse_annotations(unit)).get(func)
    if vfile:
        prefix, tag, vs = MT.split_variants(vfile)
        if tag and tag[0] == func:
            addr = tag[1]
        if addr is None:
            m = re.search(r"_([0-9A-Fa-f]{8})$", func)
            addr = int(m.group(1), 16) if m else None
        names = [n for n, _ in vs]
        want = a.version or best_version(unit, vfile, func, names, incs)
        if want not in names:
            sys.exit("regwhatif: no version %r in %s (%s)" % (want, vfile, ", ".join(names[:20])))
        body = dict(vs)[want]
        txt = MT.substitute(unit_text, func, addr, (prefix.strip() + "\n\n" if prefix.strip() else "") + body)
        if txt is None:
            sys.exit("regwhatif: %s has no INCLUDE_ASM line / placeholder / tagged definition in %s" % (func, unit))
        path = os.path.join(tmp, os.path.basename(unit))
        open(path, "w", encoding="latin-1").write(txt)
        incs = [os.path.dirname(os.path.abspath(unit))] + incs
        return path, func, addr, incs
    if addr is None:
        m = re.search(r"_([0-9A-Fa-f]{8})$", func)
        addr = int(m.group(1), 16) if m else None
    if addr is None:
        sys.exit("regwhatif: no address for %s (a //@ tag)" % func)
    return a.src, func, addr, incs


# ------------------------------------------------------------------ model
def load_model():
    sys.path.insert(0, WHATIF_DIR)
    if "MWCCPS2_DEBUGGER" not in os.environ:
        os.environ["MWCCPS2_DEBUGGER"] = RC.DEBUGGER
    import regalloc_whatif as W
    return W


def fast_model(W, path):
    """The model of regalloc_whatif.py with its per-run set-up done once: the degrees, the edge
    weights and the spill scores are the same in every run, only the scan positions change.
    The same algorithm step for step (simplify stack, then colours); its answers are checked
    against the original class below (the base colouring, and every hit before it is printed)."""
    class Fast(W.Model):
        def __init__(self, p):
            super().__init__(p)
            nodes = self.cap.nodes
            self._act = [i for i in range(self.P, len(nodes)) if nodes[i].flags & 0x2]
            pr = [n.is_paired for n in nodes]
            self._pr = pr
            self._nbw = {i: [(j, 2 if (pr[i] or pr[j]) else 1) for j in nodes[i].neighbors] for i in self._act}
            self._deg0 = {i: sum(w for _, w in self._nbw[i]) for i in self._act}
            self._inf = {i: bool(nodes[i].flags & 0x80) for i in self._act}
            self._spill = {i: self.raw[i].get("spill_score_i32", 0) for i in self._act}
            self._nball = [tuple(n.neighbors) for n in nodes]

        def stack(self, pos, scores):
            deg = dict(self._deg0)
            done, pushed = set(), []
            nbw = self._nbw

            def push(i):
                done.add(i)
                pushed.append(i)
                for j, w in nbw[i]:
                    if j in deg and j not in done:
                        deg[j] -= w

            def cost(i):
                if self._inf[i] or not deg[i]:
                    return float("inf")
                return scores.get(self.number[i], self._spill[i]) / deg[i]

            scan = sorted(self._act, key=lambda i: pos[i])
            K = self.K
            while True:
                while True:
                    progressed, remaining = False, []
                    for i in scan:
                        if i in done:
                            continue
                        if deg[i] < K:
                            push(i)
                            progressed = True
                        else:
                            remaining.insert(0, i)
                    if not progressed:
                        break
                if not remaining:
                    return list(reversed(pushed))
                best = remaining[0]
                for i in remaining[1:]:
                    if cost(i) < cost(best):
                        best = i
                push(best)

        def colour(self, order):
            nodes, cap, P, pr = self.cap.nodes, self.cap, self.P, self._pr
            colours = [n.assigned_color if n.index < P else -1 for n in nodes]
            mask, cursor = cap.ordinary_mask, cap.fallback_cursor
            lowest = W.RA._lowest_color
            for i in order:
                nb = self._nball[i]
                while True:
                    avail = mask
                    for j in nb:
                        c = colours[j]
                        if c != -1:
                            avail &= ~((3 << c) if pr[j] else (1 << c))
                    c = lowest(avail, P, pr[i])
                    if c is not None:
                        colours[i] = c
                        break
                    if cursor < len(cap.fallback_colors):
                        mask |= 1 << cap.fallback_colors[cursor]
                        cursor += 1
                        continue
                    break
            return colours
    return Fast(W.Path(path))


class ClassModel:
    def __init__(self, W, path):
        import json
        self.slow = W.Model(W.Path(path))
        self.m = fast_model(W, path)
        doc = json.load(open(path))
        ra = doc["register_allocation"]
        self.root = {}
        for e in ra["parent_map"]["entries"]:
            self.root[int(e["node_id"].split("-")[-1])] = int(e.get("parent_id", e["node_id"]).split("-")[-1])
        self.captured = {int(n["id"].split("-")[-1]): n["assigned_color_i16"] for n in ra["nodes"]}
        nodes = self.m.cap.nodes
        self.active = sorted(self.m.number[i] for i in range(self.m.P, len(nodes)) if nodes[i].flags & 0x2)
        self.allowed = set(k for k in range(32) if self.m.cap.ordinary_mask >> k & 1) | set(self.m.cap.fallback_colors)

    def canon(self, v):
        seen = 0
        while self.root.get(v, v) != v and seen < 64:
            v, seen = self.root[v], seen + 1
        return v

    def neighbours(self, v):
        i = self.m.index.get(v)
        return set() if i is None else set(self.m.number[j] for j in self.m.cap.nodes[i].neighbors)

    def reproduces(self):
        """The original model reproduces the captured stack and colours, and the fast one gives
        the same colours."""
        nodes = self.slow.cap.nodes
        st = self.slow.stack({i: float(i) for i in range(len(nodes))}, {}) == self.slow.observed
        got = self.slow.run()
        same = all(got.get(v) == self.captured.get(v) for v in self.active)
        return st and same and got == self.m.run()

    def run(self, ats=(), swaps=()):
        return self.m.run(ats=ats, swaps=swaps)

    def run_slow(self, ats=(), swaps=()):
        return self.slow.run(ats=ats, swaps=swaps)


def trace_passes(m, pos):
    """The simplify loop of the model with its passes: ([(pushed, stuck, spill)], stack), pushed /
    stuck = [(array index, degree at that moment)] in scan order, spill = the value pushed over
    the limit when the pass pushed nothing else (or None). stack = the order of colouring."""
    deg, done, order, passes = dict(m._deg0), set(), [], []

    def push(i):
        done.add(i)
        order.append(i)
        for j, w in m._nbw[i]:
            if j in deg and j not in done:
                deg[j] -= w

    def cost(i):
        return float("inf") if m._inf[i] or not deg[i] else m._spill[i] / deg[i]

    scan = sorted(m._act, key=lambda i: pos[i])
    while len(done) < len(scan):
        pushed, stuck = [], []
        for i in scan:
            if i in done:
                continue
            if deg[i] < m.K:
                pushed.append((i, deg[i]))
                push(i)
            else:
                stuck.append((i, deg[i]))
        spill = None
        if not pushed:
            best = stuck[-1][0]                 # the compiler's list is built backwards
            for i, _ in reversed(stuck[:-1]):
                if cost(i) < cost(best):
                    best = i
            spill = (best, deg[best])
            push(best)
        passes.append((pushed, stuck, spill))
    return passes, list(reversed(order))


def print_passes(cm, cid, moves, want, diff, cur, where):
    """--passes: the trace of one class, after the moves (N, M) when there are any."""
    TRACED.add(cid)
    m = cm.m
    for n, k in moves:
        for v in (n, k):
            if v not in m.index or m.index[v] not in m._deg0:
                print("  --passes: r%d is no value of this class that gets a register%s" % (
                    v, " (merged into r%d)" % cm.canon(v) if cm.canon(v) != v else ""))
                return
    ats = [(n, k + 0.5) for n, k in moves]
    pos = {i: float(i) for i in range(len(m.cap.nodes))}
    for n, k in moves:
        pos[m.index[n]] = m.index[k] + 0.5
    passes, stack = trace_passes(m, pos)
    if stack != m.stack(pos, {}):
        print("  --passes: the trace does not follow the model's own stack - do not use it")
        return

    def show(items):
        return " ".join("r%d:%d%s" % (m.number[i], d, "*" if m.number[i] in diff else "") for i, d in items) or "-"
    print("  passes (%d registers; rN:neighbours left; * = to recolour)%s" % (
        m.K, "; moved: " + ", ".join("r%d after r%d" % x for x in moves) if moves else ""))
    named = []
    for p, (pushed, stuck, spill) in enumerate(passes, 1):
        print("    pass %d: %d pushed%s" % (p, len(pushed), "" if p == 1 or not pushed else ": " + show(pushed)))
        if stuck:
            print("      stuck: %s" % show(stuck))
        if spill:
            print("      nothing below the limit: pushed over it: %s" % show([spill]))
        named += [i for i, _ in (pushed if p > 1 else []) + stuck if i not in named]
    got = cm.run_slow(ats=ats)
    if named:
        print("    the values, first coloured first (register now%s -> original's):" % (" / after the moves" if moves else ""))
    else:
        print("    nothing is stuck: coloured in one run, the last value scanned (highest number) first")
    for i in sorted(named, key=stack.index):
        v = m.number[i]
        cs = "/".join(regname(cid, c) for c in sorted(want.get(v, ()))) or "?"
        reg = regname(cid, cur.get(v, -1)) + (" / " + regname(cid, got.get(v, -1)) if moves else "")
        print("      r%-4d %-9s -> %-5s set at %s" % (v, reg, cs, where(v)))
    if moves:
        one = {v: next(iter(cs)) for v, cs in want.items() if len(cs) == 1}
        ch = [v for v in cm.active if got.get(v) != cur.get(v)]
        print("    after the moves: %d of %d compared values have the original's register (before: %d); changed: %s" % (
            sum(got.get(v) == c for v, c in one.items()), len(one), sum(cur.get(v) == c for v, c in one.items()),
            ", ".join("r%d %s -> %s" % (v, regname(cid, cur.get(v, -1)), regname(cid, got.get(v, -1))) for v in ch[:16])
            + (" ... (+%d)" % (len(ch) - 16) if len(ch) > 16 else "") if ch else "none"))


def best_version(unit, vfile, func, names, incs):
    """The version tools/mwcc_try.py scores best (its `best:` line with --brief, as tools/wall.py
    takes a parked file's score; batch 283) - before, `best` or the first version was taken,
    which in many parked files is not the best-scoring one."""
    if len(names) == 1:
        return names[0]
    import subprocess
    cmd = [sys.executable, os.path.join(ROOT, "tools", "mwcc_try.py"), unit, "--variants", vfile,
           "-f", func, "--brief"] + ["-I" + d for d in incs]
    out = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, cwd=ROOT,
                         universal_newlines=True, errors="replace").stdout
    m = re.search(r"^best: (\S+) \((\S+), ([\d.]+)%\)", out, re.M)
    if not m or m.group(1) not in names:
        want = "best" if "best" in names else names[0]
        print("regwhatif: no best version from mwcc_try.py - taking %s (--version picks one)" % want)
        return want
    print("regwhatif: version %s - the best-scoring of %d (%s, %s%%; --version picks another)"
          % (m.group(1), len(names), m.group(2), m.group(3)))
    return m.group(1)


# ------------------------------------------------------------------ main
def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src")
    ap.add_argument("func", nargs="?")
    ap.add_argument("--variants")
    ap.add_argument("--version")
    ap.add_argument("-I", dest="incs", action="append", default=[])
    ap.add_argument("--keep", help="keep the capture in this directory")
    ap.add_argument("--all", action="store_true", help="list every hit (default: the first few)")
    ap.add_argument("--passes", nargs="*", metavar="N=M",
                    help="trace the colouring passes; N=M moves value N after M (fN=fM: float class)")
    a = ap.parse_args()
    a.moves = []
    for s in a.passes or ():
        m = re.fullmatch(r"([rf]?)(\d+)=([rf]?)(\d+)", s)
        if not m or (m.group(1) == "f") != (m.group(3) == "f"):
            ap.error("--passes takes N=M or fN=fM, not %r (give --passes last)" % s)
        a.moves.append((1 if m.group(1) == "f" else 0, int(m.group(2)), int(m.group(4))))
    tmp = tempfile.mkdtemp(prefix="regwhatif_")
    try:
        return run(a, tmp)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def run(a, tmp):
    src, func, addr, incs = build_source(a, tmp)
    cap = RC.capture(src, func, a.keep or os.path.join(tmp, "cap"), incs)
    if cap["obj"] is None:
        print("%s: %s" % (func, cap["why"]))
        return 1
    funcs = MT.read_obj(cap["obj"])
    if func not in funcs:
        print("%s: not in the object" % func)
        return 1
    body, rels = funcs[func]
    comp = list(struct.unpack("<%dI" % (len(body) // 4), body))
    orig = MT.Image(MT.ELF_DEFAULT).extent(addr, MT.function_sizes().get(addr))
    res = MT.compare(orig, comp, rels, addr, MT.GP_DEFAULT)
    if res["status"].startswith("MATCH"):
        print("%s %#x: %s - nothing to do" % (func, addr, res["status"]))
        return 0
    if not cap["ok"]:
        print("%s %#x: %.1f%%  capture failed: %s" % (func, addr, res["score"], cap["why"]))
        return 1

    # our instructions, and their partner in the original
    objs, otext = [], {}
    for j, w in enumerate(comp):
        mn, regs, t = obj_insn(w, addr + 4 * j)
        otext[j] = t
        if w == 0 or mn in ("jal", "j") or is_frame(mn, regs, w):
            objs.append((None, [], w))
        else:
            objs.append((mn, regs, w))
    # our instruction -> the original's, aligned register-blind (mwcc_try's alignment keys on the
    # registers, so a register miss makes it pair moved instructions); a pair is used only when
    # the two differ at most in registers
    sm = difflib.SequenceMatcher(None, [mkey(w) for w in orig], [mkey(w) for w in comp], autojunk=False)
    align = {}
    for blk in sm.get_matching_blocks():
        for k in range(blk.size):
            align[blk.b + k] = blk.a + k

    def valid(j, i):
        return regs_only(orig[i], comp[j], res["rinfo"].get(j)) and zero_pattern(orig[i]) == zero_pattern(comp[j])

    pair = {j: i for j, i in align.items() if valid(j, i)}
    other = (len(align) - len(pair)) + (len(orig) - len(align)) + (len(comp) - len(align))

    final = read_pcode(cap["final_pcode"])
    omap = match_object(objs, final)
    last_round = {}
    for cid, label, j, p in cap["rounds"]:
        last_round[cid] = (label, j, p)

    W = load_model()
    print("%s %#x: %.1f%%  %d bad  (%d place(s) differ in more than registers%s)" % (
        func, addr, res["score"], res["bad"], other, "" if other else ": a register-only miss"))
    verdicts = []
    for cid in sorted(last_round):
        label, jpath, ppath = last_round[cid]
        verdicts.append(analyse_class(a, W, cid, label, jpath, ppath, final, objs, omap, orig, comp,
                                      align, valid, addr, otext))
    if a.passes is not None:
        for c in sorted(set(range(2)) - TRACED):
            if not TRACED or any(c == x[0] for x in a.moves):
                print("  --passes: no register of the %s class differs - no trace" % ("float" if c else "GPR"))
    v = [x for x in verdicts if x and x != "exchanged"]
    if not v and "exchanged" in verdicts:
        print("  => not a colouring question: with the instructions above in the original's order every "
              "register agrees - an order question (statement order / schedule)")
    elif not v:
        print("  => no register of a virtual differs: the miss is %s" % (
            "in the %d place(s) that differ in more than registers (immediates, stack slots, order)" % other
            if other else "in fixed registers or the frame"))
    return 0


SHOWN = set()   # exchanged instruction pairs already printed (one line for both classes)


TRACED = set()  # classes --passes has printed


def zero_pattern(w):
    """Which register operands are $zero (`daddu s1, s5, zero` is a move, `daddu s1, zero, zero`
    a clear: not the same instruction with other registers)."""
    _, regs, _ = obj_insn(w, 0)
    return tuple(r == (0, 0) for r in regs)


def mkey(w):
    """The instruction without its registers and immediates (for the register-blind alignment)."""
    op = w >> 26
    if op in (0, 0x1C):
        return (op, w & 0x7FF)
    if op == 0x11:
        fmt = (w >> 21) & 31
        return (op, fmt, (w >> 16) & 31 if fmt == 8 else w & 0x3F)
    if op in (1, 0x36, 0x3E):
        return (op, (w >> 16) & 31)
    if op == 0x12:
        return (op, w)
    return (op,)


def regs_only(o, c, rinfo):
    """True if the two words differ at most in their register fields: the opcode, function,
    shift amount and immediate are equal (an immediate under a relocation and a branch offset
    are not compared)."""
    op = o >> 26
    if op != c >> 26:
        return False
    if op in (0, 0x1C):                        # SPECIAL / MMI: sa + function (MMI sub-op) equal
        return (o & 0x7FF) == (c & 0x7FF)
    if op == 0x11:                             # COP1: fmt equal; function equal (bc1x: its cond)
        fmt = (o >> 21) & 31
        if fmt != (c >> 21) & 31:
            return False
        return ((o >> 16) & 31) == ((c >> 16) & 31) if fmt == 8 else (o & 0x3F) == (c & 0x3F)
    if op in (2, 3, 4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17):   # jumps, branches: offsets not compared
        return True
    if op == 1:                                # REGIMM: rt is the sub-op
        return ((o >> 16) & 31) == ((c >> 16) & 31)
    if op == 0x12:                             # COP2 (VU0 macro): no GPR / FPR in it
        return o == c
    if op in (0x36, 0x3E):                     # lqc2 / sqc2: the VU register (rt) is not ours
        return ((o >> 16) & 31) == ((c >> 16) & 31) and (rinfo is not None or (o & 0xFFFF) == (c & 0xFFFF))
    return rinfo is not None or (o & 0xFFFF) == (c & 0xFFFF)


def analyse_class(a, W, cid, label, jpath, ppath, final, objs, omap, orig, comp, align, valid, addr, otext):
    vpc = read_pcode(ppath)
    # this class's virtual PCode against the final one: same instructions, maybe a few more later
    sm = difflib.SequenceMatcher(None, [x[1] for x in vpc], [x[1] for x in final], autojunk=False)
    f2v = {}
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            for k in range(i2 - i1):
                f2v[j1 + k] = i1 + k
    cm = ClassModel(W, jpath)
    first_set = {}    # virtual -> first PCode index in vpc
    for k, (_, _, regs, _) in enumerate(vpc):
        for c, n in regs:
            if c == cid and n >= 32:
                first_set.setdefault(cm.canon(n), k)
    def places(j, regs, theirs_regs):
        """[(virtual or None, physical number, ours, theirs)] for each register operand of class
        cid of our instruction j, with the original's register at the same operand."""
        hit = omap.get(j)
        if hit is None:
            return None
        fi, exact = hit
        vi = f2v.get(fi)
        if vi is None:
            return []
        fregs, vregs = nz(final[fi][2]), nz(vpc[vi][2])
        if len(fregs) != len(vregs):
            return []
        nzpos = [t for t, r in enumerate(regs) if r != (0, 0)]
        out = []
        for q, t in enumerate(nzpos):
            ours, theirs = regs[t], theirs_regs[t]
            if ours[0] != cid or theirs[0] != cid:
                continue
            cand = ([q] if q < len(fregs) and fregs[q] == ours else []) if exact else \
                [p for p, r in enumerate(fregs) if r == ours]
            for vc, vn in set(vregs[p] for p in cand):
                out.append((cm.canon(vn) if vn >= 32 else None, vn, ours[1], theirs[1]))
        return out

    oregs = {}

    def orig_regs(i):
        if i not in oregs:
            mo, ro, _ = obj_insn(orig[i], addr + 4 * i)
            oregs[i] = (mo, ro)
        return oregs[i]

    def gather(pairing):
        """want {virtual: {colour: [offsets]}}, fixed [(offset, ours, orig)], swapped operand
        places, unmapped count - from one pairing of our instructions with the original's."""
        want, fixed, unmapped = {}, [], 0

        def add(pl, j):
            for v, vn, o, t in pl:
                if v is not None:
                    want.setdefault(v, {}).setdefault(t, []).append(4 * j)
                elif o != t:
                    fixed.append((4 * j, o, t))

        later = []        # commutative instructions whose source operands differ: decided below
        for j, (mn, regs, w) in enumerate(objs):
            if mn is None or j not in pairing or not valid(j, pairing[j]):
                continue
            mo, ro = orig_regs(pairing[j])
            if mo != mn or len(ro) != len(regs):
                continue
            pl = places(j, regs, ro)
            if pl is None:
                if any(regs[t] != ro[t] and regs[t][0] == cid for t in range(len(regs))):
                    unmapped += 1
                continue
            if mn in COMMUTATIVE and len(regs) >= 2 and regs[-2:] != ro[-2:]:
                later.append((j, mn, regs, ro))
                continue
            add(pl, j)
        # a commutative operator whose operands come in the other order: take the pairing of the
        # source operands that agrees with every other place (the order is the frontend's)
        swapped = []
        for j, mn, regs, ro in later:
            crossed = ro[:-2] + [ro[-1], ro[-2]]
            best = None
            for name, th in (("straight", ro), ("crossed", crossed)):
                pl = places(j, regs, th) or []
                bad = sum(1 for v, vn, o, t in pl if v is not None and want.get(v) and t not in want[v])
                good = sum(1 for v, vn, o, t in pl if v is not None and want.get(v) and t in want[v])
                if best is None or (bad, -good) < best[0]:
                    best = ((bad, -good), name, pl)
            if best[1] == "crossed":
                swapped.append((4 * j, mn))
            add(best[2], j)
        return want, fixed, swapped, unmapped

    def cost(pairing, want):
        return (sum(len(cs) - 1 for cs in want.values()) +
                sum(1 for j, i in pairing.items() if objs[j][0] is not None and not valid(j, i)))

    # two instructions of the same kind may be in the other order in the original (two
    # independent statements, two induction-variable steps): exchange their partners when that
    # makes every virtual want one colour (a greedy search over neighbouring pairs)
    pairing = dict(align)
    want, fixed, swapped, unmapped = gather(pairing)
    exchanged = []
    for _ in range(6):
        base = cost(pairing, want)
        if not base:
            break
        hot = set(o // 4 for cs in want.values() if len(cs) > 1 for offs in cs.values() for o in offs)
        hot |= set(j for j, i in pairing.items() if objs[j][0] is not None and not valid(j, i))
        best = None
        for j1 in sorted(hot):
            for j2 in range(max(0, j1 - 12), j1 + 13):
                if j2 == j1 or j1 not in pairing or j2 not in pairing or mkey(comp[j1]) != mkey(comp[j2]):
                    continue
                trial = dict(pairing)
                trial[j1], trial[j2] = pairing[j2], pairing[j1]
                if not (valid(j1, trial[j1]) and valid(j2, trial[j2])):
                    continue
                g = gather(trial)
                c = cost(trial, g[0])
                if c < base and (best is None or c < best[0]):
                    best = (c, trial, g, (min(j1, j2), max(j1, j2)))
        if best is None:
            break
        pairing, (want, fixed, swapped, unmapped) = best[1], best[2]
        exchanged.append(best[3])
    new = sorted(set(exchanged) - SHOWN)
    if new:
        SHOWN.update(new)
        print("  in the other order in the original (their partners exchanged): %s" % (
            ", ".join("+%#x / +%#x" % (4 * x, 4 * y) for x, y in new)))
    if not want and not fixed:
        return "exchanged" if exchanged else None
    rn = lambda n: regname(cid, n)
    cur = cm.run()
    diff = {v: cs for v, cs in want.items() if any(c != cur.get(v) for c in cs)}
    if swapped:
        print("  %s: operands of a commutative operator in the other order at %s - the frontend's tree, not "
              "colouring (docs/guide/index.md: operand order)" % (label, ", ".join("+%#x %s" % s for s in swapped[:4])))
    if not diff and not fixed:
        if unmapped:
            print("  %s: %d differing place(s) could not be mapped to the compiler's code" % (label, unmapped))
        if swapped:
            print("  => not a colouring question: only the operand order differs")
            return "order"
        return "exchanged" if exchanged else None

    def where(v):
        k = first_set.get(v)
        if k is None:
            return "?"
        fi = next((f for f, vv in f2v.items() if vv == k), None)
        j = next((jj for jj, (ff, _) in omap.items() if ff == fi), None) if fi is not None else None
        return ("+%#x %s" % (4 * j, otext[j])) if j is not None else ("pcode %s" % vpc[k][3][:48])

    print("  %s: %d virtual(s) to recolour (of %d placed), model %s" % (
        label, len(diff), len(want), "reproduces the compiler's colouring" if cm.reproduces()
        else "does NOT reproduce the capture - answers below are not reliable"))
    for v in sorted(diff, key=lambda x: first_set.get(x, 1 << 30)):
        cs = diff[v]
        tgt = "/".join("%s (at %s)" % (rn(c), ",".join("+%#x" % o for o in sorted(set(cs[c]))[:3])) for c in sorted(cs))
        print("    r%-4d %-4s -> %-26s set at %s" % (v, rn(cur.get(v, -1)), tgt, where(v)))
    if a.passes is not None:
        print_passes(cm, cid, [(n, m) for c, n, m in a.moves if c == cid], want, diff, cur, where)
    # --- the graph checks: no renumbering can give these
    reason = None
    for off, o, t in fixed:
        reason = reason or ("ours has the fixed register %s at +%#x where the original has %s (an argument / "
                            "return / scratch register: not a colouring question)" % (rn(o), off, rn(t)))
    for v, cs in want.items():
        if len(cs) > 1 and not reason:
            (c1, o1), (c2, o2) = sorted(cs.items())[:2]
            reason = ("r%d is one value in ours but %s at +%#x and %s at +%#x in the original (two values / a "
                      "split web there)" % (v, rn(c1), min(o1), rn(c2), min(o2)))
    tg = {v: next(iter(cs)) for v, cs in want.items() if len(cs) == 1}
    for v, c in sorted(tg.items()):
        if reason:
            break
        if c not in cm.allowed:
            reason = "r%d would need %s, which the allocator never gives (instruction selection)" % (v, rn(c))
        elif c in cm.neighbours(v):
            reason = ("r%d needs %s, but %s is fixed and live while r%d is (a call / argument / return value) "
                      "- set at %s" % (v, rn(c), rn(c), v, where(v)))
        else:
            nb = cm.neighbours(v)
            for w in sorted(nb):
                if w > v and tg.get(w) == c:
                    reason = ("r%d and r%d both need %s in the original but are live at the same time in ours "
                              "(r%d set at %s; r%d set at %s)" % (v, w, rn(c), v, where(v), w, where(w)))
                    break
            # the allocator gives the lowest free ordinary colour: each lower one must be taken by
            # something live with v (a fixed register, or a value the original keeps there / that
            # has no place of its own in the comparison)
            if not reason and cm.m.cap.ordinary_mask >> c & 1:
                for lc in range(c):
                    if not (cm.m.cap.ordinary_mask >> lc & 1) or lc in nb:
                        continue
                    if any(w >= 32 and (w not in want or tg.get(w) == lc) for w in nb):
                        continue
                    reason = ("r%d needs %s, but %s comes first and nothing live with r%d can hold it in ours "
                              "(set at %s) - in the original another value is live in %s there" % (
                                  v, rn(c), rn(lc), v, where(v), rn(lc)))
                    break
    if reason:
        print("  => no renumbering: the interference graph differs - " + reason)
        return "graph"
    # --- the model: one virtual moved in the scan order, or two swapped
    def ok(got):
        return all(got.get(v) == c for v, c in tg.items())
    act = cm.active
    # every virtual is tried as the one moved when the graph is small; in a large one only the
    # virtuals that must change colour (each model run costs 1-3 ms there)
    movers = act if len(act) <= 120 else sorted(diff)
    tasks = [("move", m) for m in movers] + [("swap", v) for v in sorted(diff)]
    _G.update(cm=cm, tg=tg, act=act, diff=diff)
    hits = run_tasks(tasks)
    out, named, n_moves, n_tries = [], set(), 0, sum(h[3] for h in hits.values())
    for m in sorted(movers, key=lambda x: (x not in diff, x)):
        scan = [31] + [x for x in act if x != m]     # m placed right after scan[k] (31 = first)
        cur_k = max(k for k, x in enumerate(scan) if x < m)
        ks = [k for k in hits[("move", m)][2] if ok(cm.run_slow(ats=[(m, scan[k] + 0.5)]))]
        n_moves += len(ks)
        runs = []
        for k in ks:                                  # runs of neighbouring places
            if runs and (k == runs[-1][1] + 1 or (k == runs[-1][1] + 2 and runs[-1][1] + 1 == cur_k)):
                runs[-1][1] = k
            else:
                runs.append([k, k])
        for k1, k2 in runs:
            named.update([m, scan[k1]] + ([scan[k2 + 1]] if k2 + 1 < len(scan) else []))
            lo = "first" if scan[k1] == 31 else "after r%d" % scan[k1]
            hi = ("before r%d" % scan[k2 + 1]) if k2 + 1 < len(scan) else "last"
            out.append(("number r%d %s (%s)" if k1 == k2 else "number r%d anywhere %s and %s") % (m, lo, hi))
    swaps = []
    moved = set(m for m in movers if any(o.startswith("number r%d " % m) for o in out))
    for v in sorted(diff):
        for w in hits[("swap", v)][2]:
            # a swap with a bystander is only news when moving v alone does not work
            if (w in diff or v not in moved) and ok(cm.run_slow(swaps=[(v, w)])):
                swaps.append((v, w))
                named.update([v, w])
    if not out and not swaps:
        print("  => no single move or swap gives it (%d orders tried): the graph allows these colours, but "
              "not by one change of the order - two moves, or a coalescing difference" % n_tries)
        return "none"
    out += ["swap the numbers of r%d and r%d" % s for s in swaps]
    lim = None if a.all else 6
    print("  => renumber (%d single move(s), %d swap(s) work): %s%s" % (
        n_moves, len(swaps), "; ".join(out[:lim]), "" if lim is None or len(out) <= lim else "; ... (--all)"))
    shown = " ".join(out[:lim])
    for v in sorted(named - set(diff) - {31}):
        if re.search(r"\br%d\b" % v, shown) and first_set.get(v) is not None:
            print("    r%-4d %-4s set at %s" % (v, rn(cur.get(v, -1)), where(v)))
    return "renumber"


_G = {}   # the search's state, shared with forked workers


def _task(t):
    """One mover over every place in the scan order, or one virtual swapped with every other:
    (kind, virtual, [hit places (scan index) / swap partners], model runs)."""
    cm, tg, act, diff = _G["cm"], _G["tg"], _G["act"], _G["diff"]

    def ok(got):
        return all(got.get(v) == c for v, c in tg.items())
    kind, m = t
    if kind == "move":
        scan = [31] + [x for x in act if x != m]
        cur_k = max(k for k, x in enumerate(scan) if x < m)
        ks = [k for k, an in enumerate(scan) if k != cur_k and ok(cm.run(ats=[(m, an + 0.5)]))]
        return kind, m, ks, len(scan) - 1
    ws = [w for w in act if w != m and not (w in diff and w < m)]
    return kind, m, [w for w in ws if ok(cm.run(swaps=[(m, w)]))], len(ws)


def run_tasks(tasks):
    """{(kind, virtual): result of _task} - in forked worker processes when there is enough work
    (the model is plain Python: one run is 0.1-3 ms, a large function needs ~10000 runs)."""
    n = len(_G["act"]) * len(tasks)
    workers = min(os.cpu_count() or 1, 8, len(tasks))
    if n < 4000 or workers < 2:
        return {(r[0], r[1]): r for r in map(_task, tasks)}
    import multiprocessing as mp
    try:
        with mp.get_context("fork").Pool(workers) as pool:
            return {(r[0], r[1]): r for r in pool.map(_task, tasks, chunksize=1)}
    except (OSError, ValueError):
        return {(r[0], r[1]): r for r in map(_task, tasks)}


if __name__ == "__main__":
    sys.exit(main())
