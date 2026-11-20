#!/usr/bin/env python3
"""Find code that references strings (via lui/addiu, lui/ori, gp-relative) in a PS2 EE ELF.

Usage:
    python tools/xrefs.py <file.elf> --text-end 0xADDR [--gp 0xADDR] REGEX [REGEX ...]

For each string matching a regex, prints the code addresses that build its
address. Heuristic: tracks the last `lui` per register within a short window.
Useful to locate which code range belongs to which library.
"""
import argparse
import re
import struct


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("elf")
    ap.add_argument("patterns", nargs="+")
    ap.add_argument("--text-end", type=lambda x: int(x, 0), required=True)
    ap.add_argument("--gp", type=lambda x: int(x, 0), default=None)
    ap.add_argument("--min", type=int, default=4)
    ap.add_argument("--max-refs", type=int, default=6)
    a = ap.parse_args()
    d = open(a.elf, "rb").read()
    phoff, = struct.unpack_from("<I", d, 0x1C)
    _, off0, va0, _, fsz, msz, _, _ = struct.unpack_from("<8I", d, phoff)
    n = (a.text_end - va0) // 4
    W = struct.unpack_from("<%dI" % n, d, off0)

    refs = {}
    lui = {}
    for i, w in enumerate(W):
        op = w >> 26
        rs = (w >> 21) & 31
        rt = (w >> 16) & 31
        imm = w & 0xFFFF
        simm = imm - 0x10000 if imm & 0x8000 else imm
        pc = va0 + 4 * i
        if op == 0x0F:  # lui
            lui[rt] = (imm << 16, i)
            continue
        target = None
        if op in (0x09, 0x0D) or op in (0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2B, 0x37, 0x3F, 0x1E, 0x1F, 0x31, 0x39):
            if rs in lui and i - lui[rs][1] < 64:
                hi = lui[rs][0]
                target = (hi | imm) if op == 0x0D else (hi + simm) & 0xFFFFFFFF
            elif rs == 28 and a.gp is not None and op != 0x0D:
                target = (a.gp + simm) & 0xFFFFFFFF
        if target is not None:
            refs.setdefault(target, []).append(pc)
        if w == 0x03E00008:
            lui.clear()

    strs = []
    for m in re.finditer(rb"[\x20-\x7e\t\n]{%d,}" % a.min, d[off0:off0 + fsz]):
        strs.append((va0 + m.start(), m.group().decode("ascii", "replace")))
    for pat in a.patterns:
        r = re.compile(pat)
        print("== /%s/" % pat)
        for va, s in strs:
            if r.search(s):
                rr = refs.get(va, [])
                print("  %08x refs=%-3d %s  %r" % (va, len(rr), " ".join("%08x" % x for x in rr[:a.max_refs]), s[:70]))


if __name__ == "__main__":
    main()
