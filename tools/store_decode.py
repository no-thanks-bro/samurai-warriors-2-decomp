#!/usr/bin/env python3
"""Decode a function's stores (and calls) into a readable sequence; compare the original's
sequence with a compiled version's. For "store-blast" functions (dozens of scheduled
`sh`/`sb`/`sw` with one `lui` per store) a position diff says 5-20% for a nearly right
statement order; the store sequences show where the orders part.

    tools/dk.sh python3 tools/store_decode.py 0x2A3A10 [0x2A44A0 ...]           # original
    tools/dk.sh python3 tools/store_decode.py 0x2A3A10 --src src/SceneTitle.c    # ours vs original
    tools/dk.sh python3 tools/store_decode.py 0x2A3A10 --src src/SceneTitle.c --variants v.c
    tools/dk.sh python3 tools/store_decode.py 0x2A3A10 --src src/SceneTitle.c --variants v.c --side NAME

Original only: one line per store in address order, `sh W.lerp[3].tgt[0] = D_0038D528[0]`
(target = where the store goes, value = a constant, `TABLE[i]` for a value loaded from a known
address, `?reg` when unknown), `call NAME` lines, then the records ordered by their LAST store
(the order that matched in batch 56) and by their first store, and every record's stores.

--src: compiles SRC as the build does (mwcc_try.py's compiler and flags; the function's
INCLUDE_ASM line or //@-tagged definition as it is in SRC) and prints the two sequences side
by side, `|` where a line differs. --variants FILE (mwcc_try.py's format: `//== NAME`
blocks, shared text before the first one): one summary line per variant -
    NAME  status bad score | stores 189/189 set ok  same-place 150  in-order 180
(`set ok` = the same stores, any order; same-place = equal at the same index; in-order =
longest common subsequence) - and with --side NAME the side-by-side view of that variant.

Names: the target and table names come from build/SLUS_214.62.elf (the last link: nearest
symbol, `SYM+0xOFF`; a load is `SYM[i]` in elements of its width). Name the parts of a work
block yourself (they override the symbols):
    --base W=0x5C1860,0x190               addresses in [base, base+size) are W.f<off>
    --rec W.lerp=0x5C1868,0x14,18,lerp    records: W.lerp[k].<field>; FIELDS = a preset
                                          (lerp = StLerp) or `0:x/4:y/8:z` (offset:name)
    --preset scenetitle                   the SceneTitle work blocks (StObj O, StWork W);
                                          chosen by itself for functions of that unit
                                          unless --base/--rec are given
The decoder follows lui/addiu/ori constants, $gp, register copies and loads in straight
line (branches are ignored, a call clears the caller-saved registers); it is a reading aid,
not a proof - the harness (mwcc_try.py) still decides MATCH.
"""
import argparse
import bisect
import collections
import concurrent.futures as cf
import csv
import difflib
import os
import re
import shutil
import struct
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mwcc_try as mt  # noqa: E402

ROOT = mt.ROOT
GP = mt.GP_DEFAULT
LINKED = os.path.join(ROOT, "build", "SLUS_214.62.elf")

FIELD_PRESETS = {
    # StLerp (0x14) = Bullet.c BulletLerp = cmnparts.c CpLerp
    "lerp": {0: "cur[0]", 2: "cur[1]", 4: "cur[2]", 6: "cur[3]", 8: "tgt[0]", 10: "tgt[1]",
             12: "tgt[2]", 14: "tgt[3]", 16: "a0", 17: "a1", 18: "len", 19: "time"},
}
UNIT_PRESETS = {
    "scenetitle": dict(bases=[("O", 0x5C1830, 0x30), ("W", 0x5C1860, 0x190), ("F", 0x5C19F0, 0x107)],
                       recs=[("O.lerp", 0x5C1840, 0x14, 1, "lerp"), ("W.lerp", 0x5C1868, 0x14, 18, "lerp")]),
}
UNIT_OF_PRESET = {"SceneTitle": "scenetitle"}

CALLER_SAVED = set(range(1, 16)) | {24, 25, 31}
STORES = {0x28: ("sb", 1), 0x29: ("sh", 2), 0x2B: ("sw", 4), 0x3F: ("sd", 8), 0x1F: ("sq", 16),
          0x39: ("swc1", 4), 0x2A: ("swl", 4), 0x2E: ("swr", 4)}
LOADS = {0x20: 1, 0x24: 1, 0x21: 2, 0x25: 2, 0x23: 4, 0x27: 4, 0x37: 8, 0x1E: 16}


def sext(x):
    return x - 0x10000 if x & 0x8000 else x


# ------------------------------------------------------------------ names
class Names:
    def __init__(self, bases, recs):
        self.bases = bases
        self.recs = []
        for name, addr, stride, count, fields in recs:
            if fields in FIELD_PRESETS:
                f = FIELD_PRESETS[fields]
            elif fields:
                f = {int(o, 0): n for o, n in (p.split(":") for p in fields.split("/"))}
            else:
                f = {}
            self.recs.append((name, addr, stride, count, f))
        self.syms = []
        self.addr_name = {}
        if os.path.exists(LINKED):
            from elftools.elf.elffile import ELFFile
            best = {}
            with open(LINKED, "rb") as fh:
                for s in ELFFile(fh).get_section_by_name(".symtab").iter_symbols():
                    n = s.name
                    if not n or n.startswith((".", "$")) or "." in n or s["st_info"]["type"] in ("STT_SECTION", "STT_FILE"):
                        continue
                    a = s["st_value"]
                    # prefer a real name over a D_/func_ label at the same address
                    rank = 1 if re.match(r"(D|func|jtbl|jmp)_[0-9A-F]{8}$", n) else 0
                    if a not in best or rank < best[a][0]:
                        best[a] = (rank, n)
            self.addr_name = {a: n for a, (r, n) in best.items()}
            self.syms = sorted(self.addr_name)
        fpath = os.path.join(ROOT, "config", "functions.csv")
        if os.path.exists(fpath):
            for r in csv.DictReader(open(fpath)):
                self.addr_name.setdefault(int(r["addr"], 16), r["name"])

    def func(self, a):
        return self.addr_name.get(a, "func_%08X" % a)

    def target(self, a):
        """(record, label) for a store address."""
        for name, base, stride, count, f in self.recs:
            if base <= a < base + stride * count:
                k, off = divmod(a - base, stride)
                rec = name if count == 1 else "%s[%d]" % (name, k)
                return rec, "%s.%s" % (rec, f.get(off, "f%X" % off))
        for name, base, size in self.bases:
            if base <= a < base + size:
                lab = "%s.f%X" % (name, a - base)
                return lab, lab
        lab = self.sym(a)
        return lab.split("+")[0], lab

    def sym(self, a):
        k = bisect.bisect_right(self.syms, a) - 1
        if k >= 0 and a - self.syms[k] < 0x10000:
            s = self.syms[k]
            return self.addr_name[s] if a == s else "%s+0x%X" % (self.addr_name[s], a - s)
        return "0x%X" % a

    def value(self, a, width):
        """name of a loaded value: TABLE[i] in elements of the load width."""
        for name, base, stride, count, f in self.recs:
            if base <= a < base + stride * count:
                return self.target(a)[1]
        for name, base, size in self.bases:
            if base <= a < base + size:
                return "%s.f%X" % (name, a - base)
        k = bisect.bisect_right(self.syms, a) - 1
        if k >= 0 and a - self.syms[k] < 0x10000:
            s = self.syms[k]
            off = a - s
            if off % width == 0:
                return "%s[%d]" % (self.addr_name[s], off // width)
            return "%s+0x%X" % (self.addr_name[s], off)
        return "[0x%X]" % a


# ------------------------------------------------------------------ decoder
def gpr_dests(w):
    """GPRs an instruction writes (approximate, enough to invalidate tracked values)."""
    op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    fn = w & 0x3F
    if op == 0:
        if fn in (0x08, 0x0C, 0x0D, 0x0F, 0x11, 0x13):
            return []
        return [rd]
    if op == 3:
        return [31]
    if op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x18, 0x19, 0x1A, 0x1B, 0x1E) or op in LOADS:
        return [rt]
    if op in (0x22, 0x26):  # lwl / lwr
        return [rt]
    if op == 0x1C:
        return [rd]
    if op in (0x10, 0x11, 0x12) and rs in (0, 1, 2):  # mfc / dmfc / cfc (qmfc2 = 1)
        return [rt]
    return []


def fpr_dest(w):
    op, rs = w >> 26, (w >> 21) & 31
    if op == 0x31:
        return (w >> 16) & 31
    if op == 0x11:
        if rs == 4:  # mtc1
            return (w >> 11) & 31
        if rs in (0x10, 0x14):
            return (w >> 6) & 31
    return None


def decode(words, base, names, stack=False):
    """[(addr, text, record)] for the stores and calls of a word list (relocations resolved);
    stores through $sp only with stack=True."""
    reg = {0: ("c", 0), 28: ("c", GP)}
    fpr = {}
    stk = {}  # values spilled to the stack (an address kept in a slot comes back on reload)
    out = []
    pend_call = None
    for i, w in enumerate(words):
        pc = base + 4 * i
        op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        imm = w & 0xFFFF
        if op in STORES and rs == 29:
            stk[sext(imm)] = (fpr if op == 0x39 else reg).get(rt, ("u", "?r%d" % rt))
        if op in LOADS and rs == 29 and sext(imm) in stk and stk[sext(imm)][0] == "c":
            if rt:
                reg[rt] = stk[sext(imm)]
        elif op in STORES and rs == 29 and not stack:
            pass  # register saves / stack locals
        elif op in STORES:
            mn, width = STORES[op]
            b = reg.get(rs)
            if op == 0x39:
                v = fpr.get(rt, ("u", "$f%d" % rt))
            else:
                v = reg.get(rt, ("u", "?r%d" % rt))
            if b and b[0] == "c":
                rec, lab = names.target((b[1] + sext(imm)) & 0xFFFFFFFF)
            else:
                rec, lab = "?", "%#x(%s)" % (sext(imm), b[1] if b else "r%d" % rs)
            if v[0] == "c":
                vs = "0x%X" % v[1] if op != 0x39 else "0x%08X" % v[1]
            elif v[0] == "m":
                vs = names.value(v[1], v[2])
            else:
                vs = v[1]
            out.append((pc, "%-4s %s = %s" % (mn, lab, vs), rec))
        elif op in LOADS or op == 0x31:
            b = reg.get(rs)
            width = LOADS.get(op, 4)
            if b and b[0] == "c":
                v = ("m", (b[1] + sext(imm)) & 0xFFFFFFFF, width)
            else:
                v = ("u", "ld(%#x(%s))" % (sext(imm), b[1] if b else "r%d" % rs))
            if op == 0x31:
                fpr[rt] = v
            elif rt:
                reg[rt] = v
        elif op == 0x0F:
            reg[rt] = ("c", imm << 16)
        elif op in (0x09, 0x19) and reg.get(rs, ("u",))[0] == "c":
            reg[rt] = ("c", (reg[rs][1] + sext(imm)) & 0xFFFFFFFF)
        elif op == 0x0D and reg.get(rs, ("u",))[0] == "c":
            reg[rt] = ("c", reg[rs][1] | imm)
        elif op == 0 and (w & 0x3F) in (0x21, 0x2D, 0x25) and rt == 0:  # move
            rd = (w >> 11) & 31
            reg[rd] = reg.get(rs, ("u", "?r%d" % rs))
        elif op == 0x11 and rs == 4:  # mtc1 rt -> fs
            fpr[(w >> 11) & 31] = reg.get(rt, ("u", "?r%d" % rt))
        else:
            for d in gpr_dests(w):
                if d:
                    reg[d] = ("u", "?r%d" % d)
            fd = fpr_dest(w)
            if fd is not None:
                fpr[fd] = ("u", "$f%d" % fd)
        if pend_call is not None:  # the delay slot ran; now the call
            out.append((pend_call[0], "call %s" % pend_call[1], "call"))
            for r in CALLER_SAVED:
                reg.pop(r, None)
            fpr = {k: v for k, v in fpr.items() if k >= 20}
            pend_call = None
        if op == 3:
            pend_call = (pc, names.func(((w & 0x3FFFFFF) << 2) | (pc & 0xF0000000)))
        elif op == 0 and (w & 0x3F) == 0x09:
            pend_call = (pc, "(jalr)")
    return out


# ------------------------------------------------------------------ compiled side
def resolve(comp, rels, syms_implied, names):
    """Words of a compiled function with its relocations applied (symbol addresses from the
    D_XXXXXXXX name, the linked ELF, or the address the original implies for it)."""
    by_name = {v: k for k, v in names.addr_name.items()}

    def addr_of(n):
        m = re.search(r"_([0-9A-F]{8})$", n)
        if m and not n.startswith("<"):
            return int(m.group(1), 16)
        if n in by_name:
            return by_name[n]
        a = syms_implied.get(n)
        if a:
            return collections.Counter(a).most_common(1)[0][0] if isinstance(a, list) else min(a)
        return None

    w = list(comp)
    rl = sorted(rels)
    for k, (off, t, n) in enumerate(rl):
        j = off // 4
        S = addr_of(n)
        if S is None:
            continue
        if t == mt.R_MIPS_HI16:
            lo = next((o for o, t2, n2 in rl[k + 1:] if t2 == mt.R_MIPS_LO16 and n2 == n), None)
            ahl = ((w[j] & 0xFFFF) << 16) + (sext(comp[lo // 4] & 0xFFFF) if lo is not None else 0)
            v = (S + ahl) & 0xFFFFFFFF
            w[j] = (w[j] & 0xFFFF0000) | (((v + 0x8000) >> 16) & 0xFFFF)
        elif t == mt.R_MIPS_LO16:
            w[j] = (w[j] & 0xFFFF0000) | ((S + sext(comp[j] & 0xFFFF)) & 0xFFFF)
        elif t == mt.R_MIPS_GPREL16:
            w[j] = (w[j] & 0xFFFF0000) | ((S + sext(comp[j] & 0xFFFF) - GP) & 0xFFFF)
        elif t == mt.R_MIPS_26:
            w[j] = (w[j] & 0xFC000000) | (((S + ((comp[j] & 0x3FFFFFF) << 2)) >> 2) & 0x3FFFFFF)
    return w


def compile_versions(a, name, addr):
    """[(version name, words or None, compare result or error text)]"""
    src = os.path.abspath(a.src)
    text = open(src, encoding="latin-1").read()
    versions = [("as-is", text)]
    if a.variants:
        prefix, tag, vs = mt.split_variants(a.variants)
        versions = []
        for vname, body in vs:
            t = mt.substitute(text, name, addr, (prefix.strip() + "\n\n" if prefix.strip() else "") + body)
            if t is None:
                sys.exit("%s has neither an INCLUDE_ASM line nor a //@-tagged definition in %s" % (name, a.src))
            versions.append((vname, t))
    extra = ["-I" + os.path.dirname(src), "-I" + os.path.join(ROOT, "include")]
    ccid = mt.resolve_ccs(mt.DEFAULT_CC)[0]
    mt.cc_exe(ccid)
    outdir = tempfile.mkdtemp(prefix="store_decode_")
    jobs = []
    for k, (vname, t) in enumerate(versions):
        d = os.path.join(outdir, "v%02d" % k)
        os.makedirs(d)
        p = os.path.join(d, os.path.basename(src))
        open(p, "w", encoding="latin-1").write(t)
        jobs.append((vname, p, d))
    with cf.ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as ex:
        res = list(ex.map(lambda j: mt.compile_one(ccid, mt.DEFAULT_FLAGS, j[1], j[2], extra), jobs))
    out = []
    for (vname, p, d), (obj, msg, cmd) in zip(jobs, res):
        if obj is None:
            ls = [l.lstrip("#").strip() for l in msg.splitlines() if l.strip()]
            out.append((vname, None, "COMPILE ERROR " + (ls[-1] if ls else "")))
            continue
        funcs = mt.read_obj(obj)
        if name not in funcs:
            out.append((vname, None, "no function %s in the object (still INCLUDE_ASM?)" % name))
            continue
        body, rels = funcs[name]
        out.append((vname, list(struct.unpack("<%dI" % (len(body) // 4), body)), rels))
    shutil.rmtree(outdir, ignore_errors=True)
    return out


def lcs(a, b):
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return sum(bl.size for bl in sm.get_matching_blocks())


def record_orders(seq):
    first, last = {}, {}
    for i, (pc, txt, rec) in enumerate(seq):
        if rec == "call":
            continue
        first.setdefault(rec, i)
        last[rec] = i
    return sorted(last, key=last.get), last, sorted(first, key=first.get)


def print_orig(name, addr, size, unit, seq):
    ns = sum(1 for s in seq if s[2] != "call")
    print("== %s %#x (%s, %s): %d stores, %d calls" % (name, addr, unit, hex(size) if size else "?", ns, len(seq) - ns))
    for k, (pc, txt, rec) in enumerate(seq):
        print("  %3d %06X  %s" % (k, pc, txt))
    by_last, last, by_first = record_orders(seq)
    print("  -- records by LAST store:  " + " ".join("%s@%d" % (r, last[r]) for r in by_last))
    print("  -- records by first store: " + " ".join(by_first))
    groups = collections.OrderedDict()
    for pc, txt, rec in seq:
        if rec != "call":
            groups.setdefault(rec, []).append(txt.split(None, 1)[1].replace(rec + ".", "", 1))
    print("  -- stores per record (first-store order):")
    for r in by_first:
        print("     %-12s %s" % (r, ", ".join(groups[r])))


def side_by_side(oseq, cseq):
    a = [t for _, t, _ in oseq]
    b = [t for _, t, _ in cseq]
    n = max(len(a), len(b))
    for k in range(n):
        x = a[k] if k < len(a) else ""
        y = b[k] if k < len(b) else ""
        print("  %3d %-50s %s %s" % (k, x, " " if x == y else "|", y))
    ol = record_orders(oseq)[0]
    cl = record_orders(cseq)[0]
    print("  -- records by LAST store, original: " + " ".join(ol))
    print("  -- records by LAST store, ours:     " + " ".join(cl))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func", nargs="+", help="address (0x2A3A10) or name; several only without --src")
    ap.add_argument("--src", help="C file to compile (the unit's src/<unit>.c)")
    ap.add_argument("--variants", help="mwcc_try.py --variants file (needs --src)")
    ap.add_argument("--side", help="with --variants: print the side-by-side view of this variant")
    ap.add_argument("--base", action="append", default=[], help="NAME=ADDR,SIZE")
    ap.add_argument("--rec", action="append", default=[], help="NAME=ADDR,STRIDE,COUNT[,FIELDS]")
    ap.add_argument("--preset", help="named layout: " + ", ".join(UNIT_PRESETS))
    ap.add_argument("--no-calls", action="store_true", help="leave the call lines out")
    ap.add_argument("--stack", action="store_true", help="also list stores through $sp (register saves, locals)")
    a = ap.parse_args()

    rows = {}
    for r in csv.DictReader(open(os.path.join(ROOT, "config", "functions.csv"))):
        rows[int(r["addr"], 16)] = r
    by_name = {r["name"]: k for k, r in rows.items()}
    targets = []
    for f in a.func:
        if re.fullmatch(r"(0x)?[0-9A-Fa-f]{5,8}", f):
            ad = int(f, 16)
        elif f in by_name:
            ad = by_name[f]
        else:
            sys.exit("unknown function %s" % f)
        r = rows.get(ad)
        targets.append((r["name"] if r else "func_%08X" % ad, ad, int(r["size"], 16) if r else None,
                        re.sub(r"\.c$", "", r["tu_name"]) if r else "?"))
    if a.src and len(targets) > 1:
        sys.exit("--src takes one function")

    bases = []
    recs = []
    for s in a.base:
        n, _, v = s.partition("=")
        ad, sz = v.split(",")
        bases.append((n, int(ad, 0), int(sz, 0)))
    for s in a.rec:
        n, _, v = s.partition("=")
        p = v.split(",")
        recs.append((n, int(p[0], 0), int(p[1], 0), int(p[2], 0), p[3] if len(p) > 3 else ""))
    preset = a.preset or (UNIT_OF_PRESET.get(targets[0][3]) if not (bases or recs) else None)
    if preset:
        bases += UNIT_PRESETS[preset]["bases"]
        recs += UNIT_PRESETS[preset]["recs"]
    names = Names(bases, recs)
    img = mt.Image(mt.ELF_DEFAULT)

    def strip(seq):
        return [s for s in seq if not (a.no_calls and s[2] == "call")]

    if not a.src:
        for name, ad, size, unit in targets:
            print_orig(name, ad, size, unit, strip(decode(img.extent(ad, size), ad, names, a.stack)))
        return 0

    name, ad, size, unit = targets[0]
    orig = img.extent(ad, size)
    oseq = strip(decode(orig, ad, names, a.stack))
    otxt = [t for _, t, _ in oseq]
    vers = compile_versions(a, name, ad)
    print("%s %#x: original %d stores/calls, %d insns" % (name, ad, len(oseq), len(orig)))
    wid = max(len(v[0]) for v in vers)
    best = None
    for vname, comp, rels in vers:
        if comp is None:
            print("  %-*s %s" % (wid, vname, rels))
            continue
        r = mt.compare(orig, comp, rels, ad, GP)
        words = resolve(comp, rels, r["syms"], names)
        cseq = strip(decode(words, ad, names, a.stack))
        ctxt = [t for _, t, _ in cseq]
        same = sum(1 for x, y in zip(otxt, ctxt) if x == y)
        cnt = collections.Counter(otxt)
        cnt.subtract(collections.Counter(ctxt))
        miss = sum(v for v in cnt.values() if v > 0)
        extra = -sum(v for v in cnt.values() if v < 0)
        setok = "set ok" if not miss and not extra else "set -%d +%d" % (miss, extra)
        k = lcs(otxt, ctxt)
        print("  %-*s %-6s %3d bad %5.1f%% | stores %d/%d %s  same-place %d  in-order %d" % (
            wid, vname, r["status"], r["bad"], r["score"], len(ctxt), len(otxt), setok, same, k))
        if not a.variants or a.side == vname:
            side_by_side(oseq, cseq)
        if best is None or (r["score"], k) > best[1:]:
            best = (vname, r["score"], k)
    if a.variants and best:
        print("best: %s (%.1f%%, in-order %d)" % best)
    return 0


if __name__ == "__main__":
    sys.exit(main())
