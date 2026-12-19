#!/usr/bin/env python3
"""Nearest matched twins of a function: edit distance over the opcode sequence (batch 273).

    tools/dk.sh python3 tools/twins.py 0x1F90B0 [func_X ...] [-k 5] [--min 0.5]

Every function of config/functions.csv is read from the original (disc/SLUS_214.62, the
size of its row, trailing padding dropped) and reduced to one symbol per instruction: the
operation (primary opcode + function / format field; registers, immediates and targets
dropped). The similarity of two functions is 1 - Levenshtein distance / longer length
(1.00 = the same operations in the same order). A function is compared with every MATCHED
function (a C function of a src/ unit, a //@-tagged function of a staging/*.c or a
staging/fixes/*.c file) and the best k are printed with their file:

    func_002C44C0 0x2C44C0 0x1f0 (124 insns)
      0.97  func_002C69E0  0x2C69E0 0x1e8  src/tu_002C2160.c
      0.81  func_00319220  0x319220 0x200  staging/tu_00318B50.c

A twin is a hint for the form of the C (docs/guide/idioms.md, "Look for a twin first"), not the
form itself. Used by tools/card.py and tools/next.py (import: Index().nearest(...)).
The distance is Hyyro's bit-vector algorithm (exact Levenshtein, pure Python), with two
bounds that skip most candidates: length ratio and the multiset overlap of operations.
"""
import argparse
import bisect
import csv
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FUNCS = ROOT / "config/functions.csv"
ELF = ROOT / "disc/SLUS_214.62"
INC_RE = re.compile(r'^INCLUDE_ASM\("[^"]+",\s*(\w+)\);', re.M)
TAG_RE = re.compile(r"^//@\s*(\w+)\s+(0x[0-9A-Fa-f]+)", re.M)


def opclass(w):
    """One integer per operation: opcode + function / format field (no registers, no
    immediates). nop is its own symbol."""
    if w == 0:
        return 1
    op = w >> 26
    if op == 0:                       # SPECIAL: funct
        return 0x1000 | (w & 0x3F)
    if op == 1:                       # REGIMM: rt (bltz, bgez, ...)
        return 0x2000 | ((w >> 16) & 0x1F)
    if op in (0x10, 0x11, 0x12):      # COP0 / COP1 / COP2
        rs = (w >> 21) & 0x1F
        if rs >= 0x10:                # CO / fmt: the function field
            return (op << 12) | (rs << 6) | (w & 0x3F)
        if rs == 8:                   # bc1f / bc1t / likely forms
            return (op << 12) | (rs << 6) | ((w >> 16) & 3)
        return (op << 12) | (rs << 6)
    if op == 0x1C:                    # MMI: funct, and the sub-op of MMI0..MMI3
        f = w & 0x3F
        if f in (0x08, 0x09, 0x28, 0x29):
            return (op << 12) | (f << 5) | ((w >> 6) & 0x1F)
        return (op << 12) | (f << 5)
    return op << 12


def levenshtein(a, b):
    """Exact edit distance of two sequences (Hyyro / Myers bit-vector)."""
    if len(a) < len(b):
        a, b = b, a
    m = len(a)
    if m == 0:
        return len(b)
    if not b:
        return m
    peq = {}
    for i, c in enumerate(a):
        peq[c] = peq.get(c, 0) | (1 << i)
    full = (1 << m) - 1
    top = 1 << (m - 1)
    pv, mv, score = full, 0, m
    for c in b:
        eq = peq.get(c, 0)
        xv = eq | mv
        xh = (((eq & pv) + pv) ^ pv) | eq
        ph = (mv | ~(xh | pv)) & full
        mh = pv & xh
        if ph & top:
            score += 1
        elif mh & top:
            score -= 1
        ph = ((ph << 1) | 1) & full
        mh = (mh << 1) & full
        pv = (mh | ~(xv | ph)) & full
        mv = ph & xv
    return score


def similarity(a, b):
    n = max(len(a), len(b))
    return 1.0 - levenshtein(a, b) / n if n else 1.0


def c_units():
    out = []
    for line in (ROOT / "config/units.csv").read_text().splitlines():
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        r = [x.strip() for x in line.split(",")]
        if len(r) > 2 and r[1] == "c":
            a, b = (int(x, 16) for x in r[2].split("-"))
            out.append((r[0], a, b))
    return out


class Index:
    """The original's functions as operation sequences, and which of them are matched."""

    def __init__(self):
        self.rows = [r for r in csv.DictReader(FUNCS.open())]
        self.by_name = {r["name"]: r for r in self.rows}
        self.by_addr = {int(r["addr"], 16): r for r in self.rows}
        self.starts = sorted(self.by_addr)
        d = ELF.read_bytes()
        phoff, = struct.unpack_from("<I", d, 0x1C)
        t, off, va, pa, fsz, msz, fl, al = struct.unpack_from("<8I", d, phoff)
        self.va0, self.off0, self.fsz = va, off, fsz
        self.d = d
        self._seq = {}
        self._matched = None
        self._hist = {}

    # -- image
    def words(self, addr, size):
        o = self.off0 + addr - self.va0
        n = size // 4
        ws = list(struct.unpack_from("<%dI" % n, self.d, o))
        while ws and ws[-1] == 0:
            ws.pop()
        if ws and len(ws) < n and _is_jump(ws[-1]):
            ws.append(0)       # the delay slot nop of a final jump is code
        return ws

    def seq(self, name):
        s = self._seq.get(name)
        if s is None:
            r = self.by_name[name]
            s = [opclass(w) for w in self.words(int(r["addr"], 16), int(r["size"], 16))]
            self._seq[name] = s
        return s

    def func_at(self, addr):
        """functions.csv row of the function holding addr, or None."""
        k = bisect.bisect_right(self.starts, addr) - 1
        if k < 0:
            return None
        r = self.by_addr[self.starts[k]]
        return r if addr < int(r["addr"], 16) + int(r["size"], 16) else None

    # -- matched functions
    def matched(self):
        """name -> file of every matched function (C in src/, tagged in staging/)."""
        if self._matched is None:
            m = {}
            for unit, s, e in c_units():
                p = ROOT / "src" / f"{unit}.c"
                if not p.exists():
                    continue
                asm = set(INC_RE.findall(p.read_text(encoding="latin-1")))
                for addr in self.starts[bisect.bisect_left(self.starts, s):bisect.bisect_left(self.starts, e)]:
                    r = self.by_addr[addr]
                    if r["class"] == "mwcc" and r["name"] not in asm:
                        m[r["name"]] = f"src/{unit}.c"
            for p in sorted(list((ROOT / "staging").glob("*.c")) + list((ROOT / "staging/fixes").glob("*.c"))):
                for name, addr in TAG_RE.findall(p.read_text(encoding="latin-1")):
                    if name in self.by_name and name not in m:
                        m[name] = str(p.relative_to(ROOT)).replace("\\", "/")
            self._matched = m
        return self._matched

    def hist(self, name):
        h = self._hist.get(name)
        if h is None:
            h = {}
            for c in self.seq(name):
                h[c] = h.get(c, 0) + 1
            self._hist[name] = h
        return h

    def nearest(self, name, k=3, min_sim=0.0, exclude=()):
        """[(similarity, name, file)] of the k nearest matched functions, best first."""
        a = self.seq(name)
        la = len(a)
        if not la:
            return []
        ha = self.hist(name)
        cands = []
        for other, path in self.matched().items():
            if other == name or other in exclude:
                continue
            lb = len(self.seq(other))
            if not lb:
                continue
            ub = min(la, lb) / max(la, lb)
            if ub < min_sim:
                continue
            hb = self.hist(other)
            small, big = (ha, hb) if len(ha) < len(hb) else (hb, ha)
            ov = sum(min(v, big.get(c, 0)) for c, v in small.items())
            ub = ov / max(la, lb)
            if ub >= min_sim:
                cands.append((ub, other, path))
        cands.sort(reverse=True)
        best = []
        for ub, other, path in cands:
            if len(best) >= k and ub <= best[-1][0]:
                break
            s = similarity(a, self.seq(other))
            if s >= min_sim:
                best.append((s, other, path))
                best.sort(key=lambda x: -x[0])
                del best[k:]
        return best


def _is_jump(w):
    op = w >> 26
    return (op == 0 and (w & 0x3F) in (8, 9)) or op in (2, 3) or (op == 4 and ((w >> 16) & 0x3FF) == 0)


def resolve(ix, key):
    """functions.csv row for an address (0x1F90B0 / 1F90B0) or a name."""
    if key in ix.by_name:
        return ix.by_name[key]
    if re.fullmatch(r"(0x)?[0-9A-Fa-f]{5,8}", key):
        return ix.by_addr.get(int(key, 16))
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func", nargs="+", help="address or name; several allowed")
    ap.add_argument("-k", type=int, default=3, help="how many twins (default 3)")
    ap.add_argument("--min", type=float, default=0.0, help="lowest similarity to list (0..1)")
    a = ap.parse_args()
    ix = Index()
    for key in a.func:
        r = resolve(ix, key)
        if r is None:
            print(f"twins: {key}: no such function in config/functions.csv")
            continue
        n = r["name"]
        print(f"{n} 0x{int(r['addr'], 16):06X} {int(r['size'], 16):#x} ({len(ix.seq(n))} insns)")
        for s, o, path in ix.nearest(n, a.k, a.min):
            ro = ix.by_name[o]
            print(f"  {s:.2f}  {o:24} 0x{int(ro['addr'], 16):06X} {int(ro['size'], 16):#6x}  {path}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
