#!/usr/bin/env python3
"""Why does a function not match? A mechanical class, and the triage of the parked files
(batch 273).

    tools/dk.sh python3 tools/wall.py                       # every parked file: one line each + totals
    tools/dk.sh python3 tools/wall.py nonmatching/sc_ctrl staging/nonmatching/tu_001145F0
    tools/dk.sh python3 tools/wall.py --md docs/parked_triage.md      # (re)write the triage table
    tools/check_parked.sh --triage                          # the same as the line above

The class of one compiled function against the original (`mwcc_try.py --brief` prints it for
every function / version; this file's classify() is the one definition). The checks run in
this order, and a function gets the first class whose test differs - never class N while an
earlier class still differs:

  1 referent  the same instructions and registers at every position; only relocation targets
              (MATCH*, a LABELS line: a wrong extern / label order) or immediates (a member
              offset, a constant) differ. Cheap: a declaration or a constant.
  2 calls     the called functions differ (ours calls X the original does not, or misses Y),
              or the same calls come in another order.
  3 flow      control flow differs: the counts of conditional / likely branches, jumps,
              returns, jr (switch) or basic blocks, or a branch aims elsewhere.
  4 regs      register / schedule, "same instructions, other registers": the same operation at
              every position, only register fields (and stack offsets) differ - the case for
              the register-colouring tools (item 277, tools/regwhatif.py).
  4 order     register / schedule, "other order": the same multiset of operations at other
              positions.
  4 code      register / schedule, everything else: operations added / missing (an extra move,
              a missing andi, a spill) with the same calls and the same control flow.

Over parked files (default nonmatching/ and staging/nonmatching/), each file is compiled the
way tools/check_parked.py does (a --variants file against its unit, a standalone file, a
fragment) with `--brief`, and the class of its best version is taken. BROKEN = it does not
compile, MATCH = it matches as it is. `--md FILE` writes the table (unit, function, size,
score, class, detail) with the totals per class (functions and bytes).

A row whose function is not really open is marked at the start of its detail (batch 283), so
that it does not read as a stale row:
  WAITS: a matching fix staging/fixes/<Unit>__func_X.c (tools/check_fixes.py --apply), a better
         version staging/improved/<Unit>__func_X.c, or the parked file matches as it is (a
         staging unit's file: its promotion / the staging file takes it; under nonmatching/:
         apply it, or its header names what it waits for);
  STALE: the function is C (tagged, no INCLUDE_ASM / placeholder) in its unit file - delete the
         parked file.
"""
import argparse
import collections
import concurrent.futures as cf
import os
import re
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from twins import opclass  # noqa: E402

CLASSES = ["referent", "calls", "flow", "regs", "order", "code"]
NUM = {"referent": "1", "calls": "2", "flow": "3", "regs": "4", "order": "4", "code": "4"}
SHIFTS = {0x00, 0x02, 0x03, 0x38, 0x3A, 0x3B, 0x3C, 0x3E, 0x3F}
LABEL_ADDR = re.compile(r"^(?:func|D|jtbl)_([0-9A-Fa-f]{8})$")
ALIAS = re.compile(r"^func_([0-9A-Fa-f]{8})_\w+$")   # a parked file's local alias prototype (func_X_q)
SP = 29


def sp_based(w):
    """a load / store / addiu whose base register is sp (a stack slot), or the frame addiu."""
    op = w >> 26
    return op not in (0, 1, 2, 3, 0x10, 0x11, 0x12, 0x1C) and ((w >> 21) & 31) == SP


# ------------------------------------------------------------------ instruction fields
def regs_imm(w):
    """(register fields, immediate fields) of one instruction word."""
    op = w >> 26
    if op == 0:
        f = w & 0x3F
        if f in SHIFTS:
            return w & 0x03FFF800, (w >> 6) & 0x1F
        return w & 0x03FFFFC0, 0
    if op in (2, 3):
        return 0, w & 0x03FFFFFF
    if op in (0x10, 0x11, 0x12):
        rs = (w >> 21) & 0x1F
        if rs >= 0x10:
            return w & 0x01FFFFC0 if op != 0x12 else w & 0x01FFFFFF, 0
        if rs == 8:            # bc1x: offset
            return 0, w & 0xFFFF
        return w & 0x001FF800, 0
    if op == 0x1C:
        return w & 0x03FFF800, 0
    return w & 0x03FF0000, w & 0xFFFF


def is_branch(w):
    """conditional branch (incl. likely and bc1x), not `b` (beq zero, zero)."""
    op = w >> 26
    if op in (4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17):
        return not (op == 4 and ((w >> 16) & 0x3FF) == 0)
    if op == 1:
        return ((w >> 16) & 0x1F) in (0, 1, 2, 3, 0x10, 0x11, 0x12, 0x13)
    if op == 0x11 and ((w >> 21) & 0x1F) == 8:
        return True
    return False


def is_likely(w):
    op = w >> 26
    if op in (0x14, 0x15, 0x16, 0x17):
        return True
    if op == 1:
        return ((w >> 16) & 0x1F) in (2, 3, 0x12, 0x13)
    if op == 0x11 and ((w >> 21) & 0x1F) == 8:
        return bool((w >> 17) & 1)
    return False


def is_b(w):
    return (w >> 26) == 4 and ((w >> 16) & 0x3FF) == 0


def branch_target(w, i):
    """index of a PC-relative branch's target (i = index of the branch)."""
    off = w & 0xFFFF
    off = off - 0x10000 if off & 0x8000 else off
    return i + 1 + off


def flow_counts(ws, rel_j=None):
    """control-flow counts of one function and its block leaders."""
    c = collections.Counter()
    leaders = {0}
    n = len(ws)
    for i, w in enumerate(ws):
        op = w >> 26
        if is_branch(w):
            c["cond"] += 1
            c["likely"] += is_likely(w)
            leaders.update((branch_target(w, i), i + 2))
        elif is_b(w):
            c["jump"] += 1
            leaders.update((branch_target(w, i), i + 2))
        elif op == 2 and not (rel_j and i in rel_j):
            c["jump"] += 1
            leaders.add(i + 2)
        elif op == 0 and (w & 0x3F) == 8:
            if ((w >> 21) & 0x1F) == 31:
                c["return"] += 1
            else:
                c["jr"] += 1
            leaders.add(i + 2)
    c["blocks"] = len([x for x in leaders if 0 <= x < n])
    return c


# ------------------------------------------------------------------ names
_FN = None


def fn_tables():
    """(addr -> name, name -> addr) of config/functions.csv + named symbols."""
    global _FN
    if _FN is None:
        import csv
        a2n, n2a = {}, {}
        for r in csv.DictReader(open(os.path.join(ROOT, "config", "functions.csv"))):
            a = int(r["addr"], 16)
            a2n[a] = r["name"]
            n2a[r["name"]] = a
        for line in open(os.path.join(ROOT, "config", "symbol_addrs.txt"), encoding="latin-1"):
            m = re.match(r"\s*([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+)", line)
            if m and m.group(1) not in n2a:
                n2a[m.group(1)] = int(m.group(2), 16)
        _FN = (a2n, n2a)
    return _FN


def call_name_orig(w, pc):
    a2n = fn_tables()[0]
    t = ((w & 0x3FFFFFF) << 2) | (pc & 0xF0000000)
    return a2n.get(t, "0x%X" % t)


def call_name_ours(name):
    a2n, n2a = fn_tables()
    m = LABEL_ADDR.match(name) or ALIAS.match(name)
    a = int(m.group(1), 16) if m else n2a.get(name)
    return a2n.get(a, name) if a is not None else name


_MN = {}


def mnemonic(w):
    k = opclass(w)
    if k not in _MN:
        try:
            import rabbitizer
            _MN[k] = rabbitizer.Instruction(w, category=rabbitizer.InstrCategory.R5900).getOpcodeName()
        except Exception:
            _MN[k] = "op%X" % k
    return _MN[k]


# ------------------------------------------------------------------ the classification
def classify(orig, comp, res, base, label=None):
    """(class, detail) of a compiled function. orig / comp: word lists; res: the result of
    mwcc_try.compare(); base: the original's address; label: mwcc_try's LABELS line or None."""
    rinfo = res.get("rinfo", {})
    if res["status"] == "MATCH" and not label:
        return "match", ""
    if res["status"] == "MATCH*":
        return "referent", "MATCH*: one symbol, two addresses (%s)" % ",".join(res.get("inconsistent", []))
    if res["status"] == "MATCH":
        return "referent", "label order: " + label.split("LABELS: ", 1)[-1].split(" - ")[0]
    n = len(orig)
    same_len = n == len(comp)
    shapes_o = [opclass(w) for w in orig]
    shapes_c = [opclass(w) for w in comp]
    same_shape = same_len and shapes_o == shapes_c

    # 1 referent: same operations and registers everywhere, only (unrelocated) immediates differ
    if same_shape:
        imm_diff, reg_diff, br_diff = [], 0, False
        for j in range(n):
            o, c = orig[j], comp[j]
            if j in rinfo:
                m = {4: 0x03FFFFFF, 2: 0xFFFFFFFF}.get(rinfo[j][0], 0xFFFF)
                o, c = o & ~m, c & ~m
            if o == c:
                continue
            ro, io = regs_imm(o)
            rc, ic = regs_imm(c)
            if ro != rc:
                reg_diff += 1
            elif io != ic:
                imm_diff.append(j)
                if is_branch(o) or is_b(o) or o >> 26 in (2, 3):
                    br_diff = True
        other = [j for j in imm_diff if not sp_based(orig[j])]
        if not reg_diff and other and not br_diff:
            j = other[0]
            return "referent", "%d immediate(s) differ%s, first +%#x: %s / ours %s" % (
                len(other), (" (+%d stack offsets)" % (len(imm_diff) - len(other))) if len(imm_diff) > len(other) else "",
                4 * j, _dis(orig[j], base + 4 * j), _dis(comp[j], base + 4 * j))

    # 2 calls
    rel_jal = {j: rinfo[j][1] for j in rinfo if rinfo[j][0] == 4}
    oc = []
    lo_end = base + 4 * n
    for i, w in enumerate(orig):
        op = w >> 26
        if op == 3:
            oc.append(call_name_orig(w, base + 4 * i))
        elif op == 2:
            t = ((w & 0x3FFFFFF) << 2) | ((base + 4 * i) & 0xF0000000)
            if not (base <= t < lo_end):
                oc.append(call_name_orig(w, base + 4 * i))
        elif op == 0 and (w & 0x3F) == 9:
            oc.append("jalr")
    cc = []
    for j, w in enumerate(comp):
        op = w >> 26
        if op in (2, 3) and j in rel_jal:
            cc.append(call_name_ours(rel_jal[j]))
        elif op == 3:
            cc.append("0x%X?" % ((w & 0x3FFFFFF) << 2))
        elif op == 0 and (w & 0x3F) == 9:
            cc.append("jalr")
    if collections.Counter(oc) != collections.Counter(cc):
        plus = collections.Counter(cc) - collections.Counter(oc)
        minus = collections.Counter(oc) - collections.Counter(cc)
        parts = []
        if plus:
            parts.append("ours also calls " + ", ".join("%s%s" % (k, "" if v == 1 else " x%d" % v)
                                                          for k, v in sorted(plus.items())))
        if minus:
            parts.append("ours lacks " + ", ".join("%s%s" % (k, "" if v == 1 else " x%d" % v)
                                                    for k, v in sorted(minus.items())))
        return "calls", "; ".join(parts) + " (calls %d / ours %d)" % (len(oc), len(cc))
    if oc != cc:
        k = next(i for i in range(len(oc)) if oc[i] != cc[i])
        return "calls", "same calls, other order: call #%d is %s, ours %s" % (k + 1, oc[k], cc[k])

    # 3 control flow
    fo = flow_counts(orig)
    fc = flow_counts(comp, set(rel_jal))
    keys = ["cond", "likely", "jump", "return", "jr", "blocks"]
    d = [k for k in keys if fo[k] != fc[k]]
    if d:
        return "flow", ", ".join("%s %d / ours %d" % (k, fo[k], fc[k]) for k in d)
    bo = collections.Counter(opclass(w) for w in orig if is_branch(w))
    bc = collections.Counter(opclass(w) for w in comp if is_branch(w))
    if bo != bc:   # the same number of branches, other kinds: a condition the other way round
        rep = {opclass(w): w for w in orig + comp}
        return "flow", "branch kinds: original %s / ours %s" % (
            ", ".join("%s x%d" % (mnemonic(rep[k]), v) for k, v in sorted((bo - bc).items())),
            ", ".join("%s x%d" % (mnemonic(rep[k]), v) for k, v in sorted((bc - bo).items())))
    if same_shape:
        for j in range(n):
            if (is_branch(orig[j]) or is_b(orig[j])) and branch_target(orig[j], j) != branch_target(comp[j], j):
                return "flow", "a branch aims elsewhere: +%#x %s / ours %s" % (
                    4 * j, _dis(orig[j], base + 4 * j), _dis(comp[j], base + 4 * j))

    # 4 register / schedule
    if same_shape:
        nreg = nimm = 0
        first = firsti = None
        for j in range(n):
            ro, io = regs_imm(orig[j])
            rc, ic = regs_imm(comp[j])
            if j in rinfo:
                io = ic
            if ro != rc:
                nreg += 1
                first = j if first is None else first
            elif io != ic:
                nimm += 1
                firsti = j if firsti is None else firsti
        f = first if first is not None else firsti
        where = (", first +%#x: %s / ours %s" % (4 * f, _dis(orig[f], base + 4 * f), _dis(comp[f], base + 4 * f))) \
            if f is not None else ""
        if not nreg:
            return "regs", "same instructions and registers, other stack slots at %d place(s)%s" % (nimm, where)
        return "regs", "same instructions, other registers (tools/regwhatif.py) at %d place(s)%s%s" % (
            nreg, (", %d other immediate(s)" % nimm) if nimm else "", where)
    co, cc2 = collections.Counter(shapes_o), collections.Counter(shapes_c)
    if co == cc2:
        k = next(i for i in range(n) if shapes_o[i] != shapes_c[i])
        return "order", "same instructions, other order: first at +%#x (%s / ours %s)" % (
            4 * k, mnemonic(orig[k]), mnemonic(comp[k]))
    rep = {}
    for w in orig + comp:
        rep.setdefault(opclass(w), w)
    plus, minus = cc2 - co, co - cc2

    def fmt(c):
        return ", ".join("%s%s" % (mnemonic(rep[k]), "" if v == 1 else " x%d" % v)
                         for k, v in sorted(c.items(), key=lambda kv: (-kv[1], kv[0]))[:5]) + \
            (" ..." if len(c) > 5 else "")
    s = []
    if plus:
        s.append("ours has more: " + fmt(plus))
    if minus:
        s.append("ours lacks: " + fmt(minus))
    return "code", "%d / ours %d insns; %s" % (n, len(comp), "; ".join(s))


def _dis(w, va):
    try:
        import rabbitizer
        rabbitizer.config.regNames_gprAbiNames = rabbitizer.Abi.O32
        return rabbitizer.Instruction(w, vram=va, category=rabbitizer.InstrCategory.R5900) \
            .disassemble().replace("        ", " ").strip()
    except Exception:
        return ".word 0x%08x" % w


# ------------------------------------------------------------------ parked files
BRIEF_FUNC = re.compile(r"^\s+(\S+)\s+(MATCH\*?|diff)\s+(\d+) bad\s+(?:orig\s+\d+\s+)?comp\s+\d+\s+([\d.]+)%"
                        r"(?:\s+inconsistent: \S+)?(?:\s+\[(\w+)\]\s*(.*))?$", re.M)
BRIEF_BEST = re.compile(r"^best: (\S+) \((\S+), ([\d.]+)%\)\s*(?:\[(\w+)\]\s*(.*))?$", re.M)


def triage_one(rel):
    """(rel, status, score, class, detail) of one parked file, compiled with --brief."""
    import check_parked as cp
    path = os.path.join(ROOT, rel)
    text = open(path, encoding="latin-1").read()
    name = os.path.splitext(os.path.basename(rel))[0]
    try_py = os.path.join(ROOT, "tools", "mwcc_try.py")
    variants = re.search(r"^//==", text, re.M) is not None
    if variants or not re.search(r'^\s*#\s*include\s+"common\.h"', text, re.M):
        unit = cp.unit_file(rel)
        if not unit or not os.path.isfile(os.path.join(ROOT, unit)):
            return rel, "BROKEN", None, "broken", "no unit file %s" % unit
        vfile, tmp = rel, None
        if not variants:
            fd, tmp = tempfile.mkstemp(suffix=".c", prefix="wall_")
            with os.fdopen(fd, "w", encoding="latin-1") as f:
                f.write("//== try\n" + text)
            vfile = tmp
        try:
            out = cp.run([sys.executable, try_py, unit, "--variants", vfile, "-f", name, "-j", "1", "--brief"])
        finally:
            if tmp:
                os.unlink(tmp)
        m = BRIEF_BEST.search(out)
        if not m:
            return rel, "BROKEN", None, "broken", cp.first_error(out)
        st, sc = m.group(2), float(m.group(3))
        cls = m.group(4) or ("match" if st == "MATCH" else "?")
        return rel, st, sc, cls, (m.group(5) or "").strip()
    out = cp.run([sys.executable, try_py, rel, "-j", "1", "--brief", "-f", name])
    if "COMPILE ERROR" in out:
        return rel, "BROKEN", None, "broken", cp.first_error(out)
    for m in BRIEF_FUNC.finditer(out):
        if m.group(1) == name:
            cls = m.group(5) or ("match" if m.group(2) == "MATCH" else "?")
            return rel, m.group(2), float(m.group(4)), cls, (m.group(6) or "").strip()
    return rel, "BROKEN", None, "broken", "function %s missing from the output" % name


def sizes():
    import csv
    return {r["name"]: int(r["size"], 16) for r in csv.DictReader(open(os.path.join(ROOT, "config", "functions.csv")))}


_UNIT_TEXT = {}


def waits(rel, cls):
    """batch 283: 'WAITS: ...' / 'STALE: ...' when the row's function is not really open, else ''."""
    parts = rel.replace("\\", "/").split("/")
    name, unit = os.path.splitext(parts[-1])[0], parts[-2] if len(parts) > 1 else ""
    if "__" in name:                       # a staging/improved/ or a fixes-form file given by hand
        unit, name = name.split("__", 1)
    staged = rel.startswith("staging/nonmatching/")
    ufile = ("staging/%s.c" if staged else "src/%s.c") % unit
    fix = "staging/fixes/%s__%s.c" % (unit, name)
    if os.path.isfile(os.path.join(ROOT, fix)):
        return "WAITS: a matching fix %s (tools/check_fixes.py --apply)" % fix
    if ufile not in _UNIT_TEXT:
        try:
            _UNIT_TEXT[ufile] = open(os.path.join(ROOT, ufile), encoding="latin-1").read()
        except OSError:
            _UNIT_TEXT[ufile] = None
    t = _UNIT_TEXT[ufile]
    if t is not None and re.search(r"^//@\s*%s\b" % name, t, re.M) and not re.search(
            r'^\s*INCLUDE_ASM\(\s*"[^"]*"\s*,\s*%s\s*\)|^\s*/\*\s*%s:\s*asm\b' % (name, name), t, re.M):
        return "STALE: %s is C in %s - delete the parked file" % (name, ufile)
    imp = "staging/improved/%s__%s.c" % (unit, name)
    if os.path.isfile(os.path.join(ROOT, imp)) and not rel.startswith("staging/improved/"):
        return "WAITS: a better version %s (copy it over this file)" % imp
    if cls == "match":
        return ("WAITS: matches as it is - %s takes it (its promotion)" % ufile if staged else
                "WAITS: matches as it is - apply it (tools/apply_variant.py), or its header names what it waits for")
    return ""


def write_md(path, res):
    sz = sizes()
    order = CLASSES + ["match", "broken", "?"]
    tot = collections.OrderedDict((c, [0, 0]) for c in order)
    rows, marks = [], collections.Counter()
    for rel, st, sc, cls, det in res:
        name = os.path.splitext(os.path.basename(rel))[0]
        unit = rel.split("/")[-2]
        b = sz.get(name, 0)
        tot.setdefault(cls, [0, 0])
        tot[cls][0] += 1
        tot[cls][1] += b
        w = waits(rel, cls)
        if w:
            marks[w.split(":")[0]] += 1
            det = w + (" - " + det if det else "")
        rows.append((order.index(cls) if cls in order else 99, -(sc or 0), unit, name, b, sc, cls, det, rel))
    rows.sort()
    out = ["# Parked functions by mechanical class",
           "",
           "Generated by `tools/wall.py --md docs/parked_triage.md` (or `tools/check_parked.sh --triage`);",
           "do not edit by hand. Every parked file of `nonmatching/` and `staging/nonmatching/`, compiled",
           "as `tools/check_parked.py` does, classified by its best version (classes in `tools/wall.py`:",
           "1 referent, 2 calls, 3 flow, 4 regs / order / code = register / schedule).",
           "",
           "| class | functions | bytes |",
           "|---|---:|---:|"]
    for c, (k, b) in tot.items():
        if k:
            out.append("| %s%s | %d | %d |" % ((NUM[c] + " ") if c in NUM else "", c, k, b))
    out.append("| total | %d | %d |" % (sum(v[0] for v in tot.values()), sum(v[1] for v in tot.values())))
    out += ["", "Rows marked WAITS: %d (a matching fix, a better version, or the file matches as it is - "
                "not stale); STALE: %d (the function is C now - delete the parked file)." % (marks["WAITS"], marks["STALE"])]
    out += ["", "| unit | function | size | score | class | detail |", "|---|---|---:|---:|---|---|"]
    for _, _, unit, name, b, sc, cls, det, rel in rows:
        det = det.replace("|", "\\|")
        if len(det) > 140:
            det = det[:137] + "..."
        out.append("| %s | %s | %#x | %s | %s | %s |" % (
            unit, name if not rel.startswith("staging/") else name + " (staging)", b,
            "%.1f%%" % sc if sc is not None else "-", cls, det))
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(out) + "\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("paths", nargs="*", help="parked files or folders (default: nonmatching staging/nonmatching)")
    ap.add_argument("--md", metavar="FILE", help="write the triage table (docs/parked_triage.md)")
    ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 4)
    a = ap.parse_args()
    import check_parked as cp
    files = cp.files_from(a.paths or ["nonmatching", "staging/nonmatching"])
    with cf.ThreadPoolExecutor(max_workers=max(1, a.jobs)) as ex:
        res = list(ex.map(triage_one, files))
    sz = sizes()
    tot = collections.Counter()
    totb = collections.Counter()
    for rel, st, sc, cls, det in res:
        name = os.path.splitext(os.path.basename(rel))[0]
        tot[cls] += 1
        totb[cls] += sz.get(name, 0)
        if not a.md:
            w = waits(rel, cls)
            det = w + (" - " + det if det and w else det)
            print("%-8s %6s  %-52s %s" % (cls, ("%.1f%%" % sc) if sc is not None else "-", rel, det[:110]))
    print("classes: " + "  ".join("%s %d (%d bytes)" % (c, tot[c], totb[c])
                                  for c in CLASSES + ["match", "broken", "?"] if tot[c]))
    if a.md:
        write_md(os.path.join(ROOT, a.md) if not os.path.isabs(a.md) else a.md, res)
        print("wrote %s (%d files)" % (a.md, len(res)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
