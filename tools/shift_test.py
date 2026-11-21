#!/usr/bin/env python3
"""Shiftability smoke test: relink the whole image DELTA bytes higher in memory
and check that every word that changed is explained by a relocation.

    tools/dk.sh python3 tools/shift_test.py [--delta 0x40]

Needs a finished build (`ninja`). Writes only to build/shift/. The file layout
is unchanged (segments are placed with AT()), only the addresses inside move.
Per changed word (classified by the original instruction / data word):
  j/jal   target index moved by delta/4      lui     %hi moved (carry)
  lo16    immediate moved by delta (addiu, loads/stores, not $gp-based)
  data    32-bit value moved by delta (vaddr >= 0x356100)
Anything else is "unexplained" (e.g. a $gp-relative offset that changed would
mean _gp did not move with the data). Words that hold an address but did NOT
change (missed relocations) cannot be seen here; see tools/split_stats.py.
"""
import argparse
import re
import struct
import subprocess
import sys
from collections import Counter
from pathlib import Path

LOAD_OFF, LOAD_VADDR, LOAD_FILESZ, TEXT_END = 0x800, 0x100000, 0x29C380, 0x356100
LO16_OPS = {0x09, 0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x28, 0x29, 0x2B, 0x31, 0x39,
            0x37, 0x3F, 0x1E, 0x1F, 0x36, 0x3E, 0x1A, 0x1B, 0x22, 0x26, 0x2A, 0x2E, 0x2C, 0x2D}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--delta", type=lambda s: int(s, 0), default=0x40)
    a = ap.parse_args()
    d = a.delta
    out = Path("build/shift")
    out.mkdir(parents=True, exist_ok=True)
    ld = Path("build/SLUS_214.62.ld").read_text()
    ld2, n = re.subn(r"\.main 0x100000 :", f".main 0x{LOAD_VADDR + d:X} :", ld)
    if n != 1:
        sys.exit("shift_test: could not find '.main 0x100000 :' in the linker script")
    (out / "shifted.ld").write_text(ld2)
    r = subprocess.run(["mips-linux-gnu-ld", "-EL", "--no-warn-rwx-segments",
                        "-T", "build/undefined_syms_auto.txt", "-T", "build/undefined_funcs_auto.txt",
                        "-T", str(out / "shifted.ld"), "-o", str(out / "shifted.elf")],
                       capture_output=True, text=True)
    if r.returncode:
        print("shift_test: link FAILED\n" + r.stderr[-2000:])
        return 1
    subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", str(out / "shifted.elf"), str(out / "shifted.bin")],
                   check=True)
    o = Path("build/SLUS_214.62").read_bytes()
    s = (out / "shifted.bin").read_bytes()
    if len(o) != len(s):
        print(f"shift_test: size changed {len(o)} -> {len(s)}")
        return 1

    cls = Counter()
    bad = []
    for off in range(LOAD_OFF, LOAD_OFF + LOAD_FILESZ, 4):
        wo, = struct.unpack_from("<I", o, off)
        ws, = struct.unpack_from("<I", s, off)
        if wo == ws:
            continue
        va = off - LOAD_OFF + LOAD_VADDR
        op = wo >> 26
        ok = None
        if va >= TEXT_END:
            ok = "data" if (ws - wo) & 0xFFFFFFFF == d else None
        elif op in (2, 3) and (wo ^ ws) >> 26 == 0:
            ok = "j/jal" if ((ws - wo) & 0x3FFFFFF) == d >> 2 else None
        elif (wo ^ ws) & 0xFFFF0000 == 0:      # only the immediate changed
            if op == 0x0F:
                ok = "lui"
            elif op in LO16_OPS and (wo >> 21) & 31 != 28:
                ok = "lo16" if ((ws - wo) & 0xFFFF) == d & 0xFFFF else None
        if ok:
            cls[ok] += 1
        else:
            bad.append((va, wo, ws))
    total = sum(cls.values()) + len(bad)
    print(f"shift_test: image relinked at +0x{d:X}: {total} words changed: "
          + ", ".join(f"{k} {v}" for k, v in sorted(cls.items())) + f", unexplained {len(bad)}")
    for va, wo, ws in bad[:20]:
        print(f"  unexplained at 0x{va:08X}: {wo:08X} -> {ws:08X}")
    print("SHIFT TEST: " + ("PASS" if not bad else "FAIL"))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
