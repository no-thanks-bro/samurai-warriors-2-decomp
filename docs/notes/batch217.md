# Batch 217 (real build): the untried small functions of the old open units

## Summary

- Queue item 217. This file is updated per unit (one commit per unit).
- **Step 1 - the tool `tools/untried.py`**: for every C unit of `config/units.csv`, the
  `class = mwcc` functions still `INCLUDE_ASM` in `src/<unit>.c` that have no
  `nonmatching/<unit>/<func>.c`. Summary per unit (untried count, bytes, how many under 0x400 /
  0x900, and the parked count / bytes), `--list [--max 0x400] [--unit U ...]` by size with the
  VU0 / FPU flags, `--parked` lists the parked ones instead. A line in guide §2. At the start of
  this batch: **163 untried functions (305,296 bytes), 72 under 0x400, 118 under 0x900; 195
  parked (190,512 bytes)** (the checkpoint's throwaway count said 176 / 319,840 - it probably
  counted non-mwcc functions too).
- **tu_0018C480: complete, 10 / 10** (9 functions, 0x4A0 bytes; the unit had only
  func_0018C890). 8 MATCH at the first compile, two fixes in one more run.

## Per-function table

| unit | function | size | runs | what made it match |
|---|---|---|---|---|
| tu_0018C480 | func_0018C480 / func_0018C4F0 | 0x70 each | 1 | load / save the 16 script argument words (sc_ctrl's D_004C7840 + 0x1BA8) with memcpy, `u32 i` |
| tu_0018C480 | func_0018C560 | 0x10 | 1 | empty |
| tu_0018C480 | func_0018C570 | 0x50 | 2 | the clear loop reaches the words through their own label `D_004C93E8` (not `D_004C7840.f1BA8`: the offset sits in the `lui / addiu`, not in the `sw`) |
| tu_0018C480 | func_0018C5C0 / func_0018C740 | 0x80 each | 1 | position / 5000 (map cell) or / 1000 (sub-cell) into `u8 c[2]`, then func_00190780 / func_0018C640 |
| tu_0018C480 | func_0018C640 | 0x100 | 2 | Field.h's `fld_cell()` on a local `StageHdr *h = D_0039C4E8;` (the direct global gave the register colouring of the magic constant / h / mfhi in another order), and `(... & bit) == 0` (`xor; sltiu`; `!(...)` gives `sltu; xori`) |
| tu_0018C480 | func_0018C7C0 | 0xD0 | 1 | the direction code as nested if / else-if returns |
| tu_0018C480 | func_0018C8C0 | 0x70 | 1 | `if (dz < dx) return dx; dx = dz; return dx;` |

## Skipped (with reasons)

## Parked

## New idioms

- **`== 0` against `!`** (func_0018C640): `return (x & m) == 0;` is `xor v0, v0, zero; sltiu
  v0, v0, 1`; `return !(x & m);` is `sltu v0, zero, v0; xori v0, v0, 1`.

## What remains per unit

## For the next review
