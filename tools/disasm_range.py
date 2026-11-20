#!/usr/bin/env python3
"""Disassemble a vaddr range of a PS2 EE ELF (R5900) for quick inspection.

Usage:
    python tools/disasm_range.py <file.elf> <start_vaddr_hex> <count_words>

Uses rabbitizer (pip install rabbitizer). Assumes a single LOAD segment
mapping file offset `seg_off` to `seg_vaddr` (read from the program header).
Output is for local inspection only; do not commit disassembly of game code.
"""
import struct
import sys

import rabbitizer


def load_segments(d):
    phoff, = struct.unpack_from("<I", d, 0x1C)
    phnum, = struct.unpack_from("<H", d, 0x2C)
    segs = []
    for i in range(phnum):
        t, off, va, pa, fsz, msz, fl, al = struct.unpack_from("<8I", d, phoff + 32 * i)
        if t == 1 and fsz:
            segs.append((va, off, fsz))
    return segs


def read_word(d, segs, va):
    for sva, off, fsz in segs:
        if sva <= va < sva + fsz:
            return struct.unpack_from("<I", d, off + va - sva)[0]
    return None


def main():
    d = open(sys.argv[1], "rb").read()
    start = int(sys.argv[2], 16)
    n = int(sys.argv[3])
    segs = load_segments(d)
    rabbitizer.config.regNames_gprAbiNames = rabbitizer.Abi.O32
    for i in range(n):
        va = start + 4 * i
        w = read_word(d, segs, va)
        if w is None:
            break
        ins = rabbitizer.Instruction(w, vram=va, category=rabbitizer.InstrCategory.R5900)
        print("%08x: %08x  %s" % (va, w, ins.disassemble()))


if __name__ == "__main__":
    main()
