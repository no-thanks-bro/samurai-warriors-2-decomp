#!/usr/bin/env python3
"""Shared helpers for analysing a flat PS2 EE ELF image (one LOAD segment).

Used by tools/segmap.py. Not a stand-alone tool.

- `Image`: loads the first LOAD segment, gives word access by vaddr.
- `decode_branch`: branch / jump target of a word (or None).
- `find_functions`: control-flow linear sweep over text that splits it into
  functions using `jr ra`, tail `j`, unconditional backward branches, jump tables
  and a set of externally known starts (jal targets, data pointers).
- `scan_refs`: per-function address references built with lui+lo pairs and
  gp-relative accesses, plus jump-table detection.
"""
import struct

JR_RA = 0x03E00008

# opcodes
OP_SPECIAL, OP_REGIMM, OP_J, OP_JAL = 0, 1, 2, 3
BRANCH_OPS = {4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17}  # beq bne blez bgtz + likely
REGIMM_BRANCH_RT = {0, 1, 2, 3, 0x10, 0x11, 0x12, 0x13}
LOAD_OPS = {0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x37, 0x1E, 0x31, 0x35, 0x36, 0x1A, 0x1B, 0x22, 0x26}
STORE_OPS = {0x28, 0x29, 0x2B, 0x3F, 0x1F, 0x39, 0x3D, 0x3E, 0x2A, 0x2E, 0x2C, 0x2D}
MEM_OPS = LOAD_OPS | STORE_OPS
FLOAT_MEM = {0x31, 0x39}          # lwc1 swc1
VU_MEM = {0x36, 0x3E}             # lqc2 sqc2


def s16(x):
    return x - 0x10000 if x & 0x8000 else x


class Image:
    def __init__(self, path):
        d = open(path, "rb").read()
        self.raw = d
        phoff, = struct.unpack_from("<I", d, 0x1C)
        phnum, = struct.unpack_from("<H", d, 0x2C)
        for i in range(phnum):
            t, off, va, pa, fsz, msz, fl, al = struct.unpack_from("<8I", d, phoff + 32 * i)
            if t == 1 and fsz:
                self.base, self.off, self.filesz, self.memsz = va, off, fsz, msz
                break
        self.data = d[self.off:self.off + self.filesz]
        self.end = self.base + self.filesz
        self.bss_end = self.base + self.memsz
        n = self.filesz // 4
        self.words = struct.unpack_from("<%dI" % n, self.data, 0)

    def word(self, va):
        i = (va - self.base) >> 2
        if 0 <= i < len(self.words):
            return self.words[i]
        return None

    def contains(self, va):
        return self.base <= va < self.end

    def cstring(self, va, maxlen=256):
        o = va - self.base
        if not (0 <= o < self.filesz):
            return None
        e = self.data.find(b"\0", o, o + maxlen)
        if e < 0:
            return None
        return self.data[o:e]


def decode_branch(w, pc):
    """Return (kind, target) for control-transfer words, else None.

    kind: 'b' conditional branch, 'bu' unconditional branch (beq zero,zero / b),
          'bal' branch-and-link, 'j', 'jal', 'jr', 'jr_ra', 'jalr'.
    """
    op = w >> 26
    if op == OP_SPECIAL:
        f = w & 0x3F
        if f == 0x08:
            return ("jr_ra", None) if w == JR_RA else ("jr", (w >> 21) & 31)
        if f == 0x09:
            return ("jalr", (w >> 21) & 31)
        return None
    if op == OP_J or op == OP_JAL:
        t = ((pc + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
        return ("j" if op == OP_J else "jal", t)
    if op in BRANCH_OPS:
        rs, rt = (w >> 21) & 31, (w >> 16) & 31
        t = (pc + 4 + (s16(w & 0xFFFF) << 2)) & 0xFFFFFFFF
        if op == 4 and rs == 0 and rt == 0:
            return ("bu", t)
        return ("b", t)
    if op == OP_REGIMM:
        rt = (w >> 16) & 31
        if rt in REGIMM_BRANCH_RT:
            t = (pc + 4 + (s16(w & 0xFFFF) << 2)) & 0xFFFFFFFF
            rs = (w >> 21) & 31
            if rt in (0x10, 0x11, 0x12, 0x13):
                if rt == 0x11 and rs == 0:
                    return ("bal", t)
                return ("bal", t)
            if rt == 1 and rs == 0:          # bgez zero = unconditional
                return ("bu", t)
            return ("b", t)
        return None
    if op in (0x10, 0x11, 0x12) and ((w >> 21) & 31) == 8:   # bc0x / bc1x / bc2x
        t = (pc + 4 + (s16(w & 0xFFFF) << 2)) & 0xFFFFFFFF
        return ("b", t)
    return None


def find_jump_table(img, idx_jr, start_idx, lo_text, hi_text):
    """Given the word index of a `jr rX` (not ra), look back for the table load.

    Returns (table_vaddr, entries) or None. entries = list of text vaddrs.
    Recognises `lui rA,hi ... [addu rB,rA,rI] ... lw rX,lo(rB) ... jr rX`
    and `lui rA,hi; addiu rA,rA,lo; addu rB,rI,rA; lw rX,0(rB); jr rX`.
    Table length from a preceding `sltiu rT,rI,N` if found, else read while
    entries look like code addresses inside [lo_text, hi_text).
    """
    W = img.words
    jr_w = W[idx_jr]
    rx = (jr_w >> 21) & 31
    # find lw rx, off(rb) going back
    lw_i = None
    for k in range(idx_jr - 1, max(start_idx, idx_jr - 12) - 1, -1):
        w = W[k]
        if (w >> 26) == 0x23 and ((w >> 16) & 31) == rx:
            lw_i = k
            break
    if lw_i is None:
        return None
    w = W[lw_i]
    rb = (w >> 21) & 31
    off = s16(w & 0xFFFF)
    # resolve rb: walk back tracking an addu that combined a const base
    regs_need = {rb}
    base = None
    const_lo = 0
    for k in range(lw_i - 1, max(start_idx, lw_i - 600) - 1, -1):
        w = W[k]
        op = w >> 26
        if op == 0 and (w & 0x3F) in (0x21, 0x2D):     # addu / daddu rd, rs, rt
            rd, rs, rt = (w >> 11) & 31, (w >> 21) & 31, (w >> 16) & 31
            if rd in regs_need:
                regs_need.discard(rd)
                regs_need.update({rs, rt})
        elif op == 0x09:                                # addiu rt, rs, imm
            rt, rs = (w >> 16) & 31, (w >> 21) & 31
            if rt in regs_need and rs == rt:
                const_lo += s16(w & 0xFFFF)
            elif rt in regs_need:
                regs_need.discard(rt)
                regs_need.add(rs)
                const_lo += s16(w & 0xFFFF)
        elif op == 0x0F:                                # lui
            rt = (w >> 16) & 31
            if rt in regs_need:
                base = ((w & 0xFFFF) << 16) + const_lo + off
                break
    if base is None:
        return None
    base &= 0xFFFFFFFF
    if not img.contains(base):
        return None
    # table size from sltiu
    n = None
    for k in range(lw_i - 1, max(start_idx, lw_i - 24) - 1, -1):
        w = W[k]
        if (w >> 26) == 0x0B:                           # sltiu
            n = w & 0xFFFF
            break
    entries = []
    va = base
    limit = n if n and n < 4096 else 4096
    for _ in range(limit):
        e = img.word(va)
        if e is None or not (lo_text <= e < hi_text) or e & 3:
            break
        entries.append(e)
        va += 4
    if not entries:
        return None
    return base, entries
