#!/usr/bin/env python3
"""Heuristic code/data map and function-count estimate for a PS2 EE ELF.

Usage:
    python tools/code_scan.py <file.elf> [--block 0x400] [--map]

For every block it measures the fraction of words that decode as valid R5900
instructions (rabbitizer) and counts `jr $ra`. It then reports the last block
that still looks like code, prologue counts (addiu sp,sp,-N), jal targets, and
a list of contiguous code/data runs. Heuristic only.
"""
import argparse
import collections
import struct

import rabbitizer

R5900 = rabbitizer.InstrCategory.R5900


def seg(d):
    phoff, = struct.unpack_from("<I", d, 0x1C)
    t, off, va, pa, fsz, msz, fl, al = struct.unpack_from("<8I", d, phoff)
    return va, off, fsz, msz


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("elf")
    ap.add_argument("--block", type=lambda x: int(x, 0), default=0x400)
    ap.add_argument("--map", action="store_true", help="print per-run map")
    ap.add_argument("--text-end", type=lambda x: int(x, 0), default=None,
                    help="override detected end of code for counting")
    a = ap.parse_args()
    d = open(a.elf, "rb").read()
    va0, off0, fsz, msz = seg(d)
    nwords = fsz // 4
    words = struct.unpack_from("<%dI" % nwords, d, off0)

    valid = bytearray(nwords)
    for i, w in enumerate(words):
        if w == 0:
            valid[i] = 1  # nop
            continue
        ins = rabbitizer.Instruction(w, vram=va0 + 4 * i, category=R5900)
        valid[i] = 1 if ins.isValid() else 0

    bw = a.block // 4
    blocks = []
    for b in range(0, nwords, bw):
        seg_words = words[b:b + bw]
        v = sum(valid[b:b + bw]) / len(seg_words)
        jr = sum(1 for w in seg_words if w == 0x03E00008)
        zero = sum(1 for w in seg_words if w == 0) / len(seg_words)
        blocks.append((va0 + 4 * b, v, jr, zero))

    def is_code(blk):
        _, v, jr, zero = blk
        return v > 0.97 and jr >= 1 and zero < 0.6

    runs = []
    for blk in blocks:
        c = is_code(blk)
        if runs and runs[-1][0] == c:
            runs[-1][2] = blk[0] + a.block
        else:
            runs.append([c, blk[0], blk[0] + a.block])
    last_code = max((r for r in runs if r[0]), key=lambda r: r[2])
    print("segment vaddr 0x%x filesz 0x%x memsz 0x%x (bss 0x%x)" % (va0, fsz, msz, msz - fsz))
    if a.map:
        for c, s, e in runs:
            print("  %s 0x%08x-0x%08x (0x%x)" % ("CODE" if c else "data", s, e, e - s))
    text_end = a.text_end or last_code[2]
    print("last code-like block ends at 0x%08x" % last_code[2])
    n = (text_end - va0) // 4
    tw = words[:n]
    jr_ra = sum(1 for w in tw if w == 0x03E00008)
    pro = collections.Counter()
    for w in tw:
        if (w & 0xFFFF0000) == 0x27BD0000 and (w & 0x8000):
            pro["addiu sp,sp,-N"] += 1
        if (w & 0xFFFF0000) == 0x67BD0000 and (w & 0x8000):
            pro["daddiu sp,sp,-N"] += 1
        if (w & 0xFFFF0000) == 0xFFBF0000:
            pro["sd ra,N(sp)"] += 1
        if (w & 0xFFFF0000) == 0xAFBF0000:
            pro["sw ra,N(sp)"] += 1
        if (w & 0xFFFF0000) == 0x7FBF0000:
            pro["sq ra,N(sp)"] += 1
    jal_targets = set()
    for i, w in enumerate(tw):
        if (w >> 26) == 3:
            jal_targets.add(((va0 + 4 * i) & 0xF0000000) | ((w & 0x03FFFFFF) << 2))
    in_text = {t for t in jal_targets if va0 <= t < text_end}
    print("code bytes (0x%x..0x%x): 0x%x (%d)" % (va0, text_end, text_end - va0, text_end - va0))
    print("jr $ra: %d" % jr_ra)
    for k, v in pro.items():
        print("%s: %d" % (k, v))
    print("distinct jal targets inside code: %d (outside: %d)" % (
        len(in_text), len(jal_targets) - len(in_text)))
    # pointer-table scan in data: words pointing into code at 4-aligned addresses
    dstart = (text_end - va0) // 4
    ptrs = [w for w in words[dstart:] if va0 <= w < text_end and w % 4 == 0]
    print("data words that look like code pointers: %d (distinct %d)" % (len(ptrs), len(set(ptrs))))
    # function starts that follow `jr ra; <delay>; nop-padding`
    padded = set()
    for i in range(n - 2):
        if tw[i] == 0x03E00008:
            k = i + 2
            while k < n and tw[k] == 0:
                k += 1
            if k < n and k > i + 2:
                padded.add(va0 + 4 * k)
    starts = in_text | padded
    print("starts after jr ra + nop padding: %d" % len(padded))
    print("function-start estimate (jal targets U padded starts): %d" % len(starts))
    # alignment of jal targets per region: GCC (.align 3) gives ~50%% 8-aligned starts,
    # 16-byte-only alignment points to a different compiler (MWCC here)
    print("jal-target alignment (mod 16) per 64 KB:")
    per = collections.defaultdict(collections.Counter)
    for t in in_text:
        per[t >> 16][t % 16] += 1
    for k in sorted(per):
        c = per[k]
        print("  0x%08x  n=%4d  mod16==0: %4d  mod16==8: %4d" % (k << 16, sum(c.values()), c[0], c[8]))


if __name__ == "__main__":
    main()
