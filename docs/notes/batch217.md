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
- **tu_002179F0: complete, 5 / 5** (4 functions, 0x270 bytes; the unit had only
  func_00217B20). 3 MATCH at the first compile, func_00217AE0's copy is `vu0CopyVector` (run 2).
- **tu_0017BFE0: complete, 14 / 14** (13 functions, 0x300 bytes: the BGM front end; the unit
  had only func_0017C2E0). 12 MATCH at the first compile, 2 more in 2 runs. **Header change**:
  `include/tu_0017BFE0.h` `int func_0017C0E0(int fade)` (was `void`; the definition returns the
  id that played, its callers SceneChapterTitle.c / StatePreBattle.c ignore it - same code).
  `tools/harness_all.py` 124 units bad 0, `tools/check_parked.sh` 195 OK, 0 broken.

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
| tu_002179F0 | func_002179F0 | 0xF0 | 1 | GS packet (DMA / DIRECT tags, TEST_1, a sprite) through `u32 *p` / `u64 *q` that hop over each other (`q = (u64 *)(p + 4); p = (u32 *)(q + 4); ...; return p + 12;` gives the original's chain of `addiu v0` for the return value) |
| tu_002179F0 | func_00217AE0 | 0x40 | 2 | `vu0CopyVector(&o->a, v)` (a struct copy has no `nop` and uses v1) |
| tu_002179F0 | func_00217B70 | 0xF0 | 1 | the camera's screen offset: `o->a.y + (2048.0f - 0.25f * func_00100FA0())` (`adda.s zero, 2048; msub.s`) |
| tu_002179F0 | func_00217C60 | 0x60 | 1 | `SPR(u32 *, 0x158) = func_002179F0(SPR(u32 *, 0x158));` between the two halves of a func_001051D0 packet |
| tu_0017BFE0 | 0x17BFE0 / 0x17C000 / 0x17C0C0 / 0x17C0D0 / 0x17C150 / 0x17C250 / 0x17C260 / 0x17C2C0 | 0x10-0x20 | 1 | one-liners (`return f() != 0;`, byte getters / setters) |
| tu_0017BFE0 | func_0017C020 | 0x40 | 1 | the materialised `\|\|`: `int r = func_0017C000() != 0; if (!r) r = func_0017BFE0() != 0; return r;` |
| tu_0017BFE0 | func_0017C060 | 0x60 | 1 | nested if / else-if |
| tu_0017BFE0 | func_0017C0E0 | 0x70 | 2 | `int r = D_0039C4D4;` (a `u8` local adds three `andi`), `if (!a \|\| b) { if (r != 0x28) r = 0x28; } else stop(fade);` |
| tu_0017BFE0 | func_0017C170 | 0xE0 | 2 | the call's plain arguments as locals assigned before the ternary argument: `lsn = D_0043F460.lsn[0]; loop = -(D_00377190[id] == 1); func_001156E0(lsn, buf ? table[id].sector : 0, loop);` (written inline, MWCC evaluates the ternary first) |
| tu_0017BFE0 | func_0017C270 | 0x50 | 1 | `func_00115810(vol * 0x1F72 / 15, a1)` (u8 vol) |

## Skipped (with reasons)

## Parked

## New idioms

- **`== 0` against `!`** (func_0018C640): `return (x & m) == 0;` is `xor v0, v0, zero; sltiu
  v0, v0, 1`; `return !(x & m);` is `sltu v0, zero, v0; xori v0, v0, 1`.
- **A ternary argument is evaluated before the plain ones** (func_0017C170): in `f(a, c ? x :
  0, b)` MWCC issues the branch first and loads `a` / `b` after the join. The original loaded
  `a` and `b` first: plain locals assigned in statements before the call (`lsn = ...; loop =
  ...; f(lsn, c ? x : 0, loop);`) keep them there - they are not folded into the call. (A
  volatile read, an inline for the ternary, an if / else local all stayed at 67.9%.)

## What remains per unit

## For the next review
