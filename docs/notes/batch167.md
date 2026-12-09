# Batch 167 (real build): tu_00250FD0 and tu_00204B00 promoted

## Summary

- Both staging units promoted (steps 1 and 2), sha1 OK: tu_00250FD0 (0x250FD0-0x254C10)
  and tu_00204B00 (0x204B00-0x2081B0, its jump table at 0x37BBB0 emitted by the C).
- Progress **42.927% (2941) -> 43.818% (2995)**: +54 functions = 46 promoted (17 + 29) +
  8 new matches (the icon class 0x2526C0 / 0x252AB0 / 0x252D60, 0x2073E0, 0x2513E0,
  0x253AD0, 0x206E40, 0x2070E0). tu_00250FD0 now 22 of 30 (5 parked, 3 large not
  started), tu_00204B00 32 of 34 (0x204C50 parked at 98.0%, 0x205150 not tried).
- A promotion bug of batch 168 found and fixed (a switch in the wrong case order: harness
  MATCH, but a wrong jump table), and `tools/mwcc_try.py --data` now catches it.
- New headers `include/tu_00250FD0.h` / `include/tu_00204B00.h` (types.h's 205D80 / 205DC0
  moved there), two VU0 helpers in `include/vu0.h`. harness_all 92 units bad 0,
  check_parked 152 OK (no score moved but the ones of this batch).

## Step 1: tu_00250FD0

- `config/units.csv`: `tu_00250FD0,c,0x250FD0-0x254C10,,,` after tu_0024EDC0 (no boundary
  change, no data ranges, as batch 166 listed). configure, `tools/promote.py tu_00250FD0`
  (17 C + 13 INCLUDE_ASM), the ten parked files to `nonmatching/tu_00250FD0/` (check lines
  now on `src/`; `check_parked`: all ten at their header scores), `--data` 17/17, ninja
  sha1 OK.
- New `include/tu_00250FD0.h`: the functions other units call (func_00251250, 2513E0,
  252270, 2525D0, 2526A0, 252940, 252D40, 253490, 2535C0, 253700, 253AD0, 254940, 254AB0).
  Local copies dropped: PartsSugo6.c (`int func_00251250(QVec *, void *pos)` -> the
  owner's `QVec *pos`; the caller passes a `void *`), ItemModel.c (2513E0), StateBattle.c
  (2526A0 / 252940 / 252D40). `harness_all` 91 units bad 0, `check_parked` no score moved.

## Step 2: tu_00204B00

- `config/units.csv`: `tu_00204B00,c,0x204B00-0x2081B0,0x37BBB0-0x37BBE0,,` after
  StgTexture (the file map's row as it stands, the main session's decision).
- `tools/promote.py` refused the placeholder `/* func_00205150: asm -- not tried (...) */`
  (only `asm */` and `asm -- PARKED` are known): rewritten in the staging file as a comment
  line plus `/* func_00205150: asm */`, then 29 C + 5 INCLUDE_ASM.
- **The first build failed** (sha1, first difference at 0x37BBB4 = jtbl_0037BBB0 + 4)
  although `mwcc_try.py --data` said `data OK` and func_00207F70 MATCH: the switch had its
  case bodies in the wrong order. The original's table maps value 7 -> pass 1 (flag 0x10),
  1..6 -> passes 2..7, 9 -> pass 8 (8 = default); the bodies are laid out in source order,
  so `case 7:` comes first, then 1..6, then 9. Batch 168's C had `case 1: pass 1 ... case
  8: pass 8; case 9: break;` - the same instructions, only the table entries differ. Fixed;
  sha1 OK.
- **Tool fix** (`tools/mwcc_try.py` `check_data`): a relocated word in data that points
  into the code of a tagged function (a jump-table entry) is no longer masked; its target
  (function address + offset) is compared with the original word, a mismatch prints
  `data DIFF ... code pointer(s) aim elsewhere (jump table: case bodies in another
  order?)` with the first entries. Checked: batch 168's switch gives DIFF with 9 entries,
  the fixed one OK; `harness_all` over all 92 units: bad 0 (no false alarm).
- New `include/tu_00204B00.h`: func_00204F90 / 2050E0 (`int`, the callers declared
  `void`), 205000, 205150, 205930, 205BD0 (`void *m`; ScenePreBattle.c had `PbMat *`),
  205D80 / 205DC0 (moved from types.h), 2065B0 (`Obj70 *o, u16 id, void *m, f32 f`),
  2066F0, 2068C0, 2069F0, 206AA0, 206C70, 2075F0, 207EB0, 208170, 208180. Local copies
  dropped: StgTexture.c (8), Stage.c, tu_00196E60.c (3; its comments called 208170 / 8180
  "tu_002081B0" - gone with them), tu_00212E40.c, tu_00300360.c (2; `void *o, int id`),
  tu_00332E20.c (`T33Mat *, u16, T33Mat *, f32`; its six calls now cast the first argument
  `(Obj70 *)` instead of `(T33Mat *)`), ScenePreBattle.c; StatePreBattle.c and
  tu_0023C8C0.c include the header for 205D80 / 205DC0. `harness_all` 92 units bad 0,
  `check_parked` no score moved, ninja sha1 OK.
- `include/vu0.h`: `vu0MulMatrix3` (SOLVED 0x205970 0x205DE0 0x2061D0) and `vu0MinVector`
  (BLOCK 0x204C50), batch 168's `t204_MulMatrix3` / `t204_MinVector`; the unit and the
  parked func_00204C50 use them. `harness_all` bad 0, `check_parked` unchanged.
- func_002075F0's `#pragma opt_strength_reduction off` is noted in its comment.
- `staging/tu_00250FD0.c`, `staging/tu_00204B00.c` deleted (both verified in the build).

## Step 2b: the icon-function lead of batch 166 (cap 6 runs for the class: 5 used)

- func_00252D60 / func_002526C0 / func_00252AB0 (88%, one body): the original loads the
  first XYZ word's FTOI4 result in the order y, z, x and still writes `or x, y<<16`.
  Spellings of the expression move the loads but also the or's operands
  (`((u64)p0.y << 16) | (u64)p0.x | ...` = right order, `or y, x`: 99.3%); a y local
  coalesces the or result with it (92.7%). **What matched**: the y read through a volatile
  pointer inside the macro call, `SCE_GS_SET_XYZ(p0.x, *(volatile int *)&p0.y, p0.z)`
  (the brief's "volatile head read" for two load chains, here inline) - 4 runs on 252D60,
  then one stamp run: **all three MATCH**. Parked files deleted.

## Step 3: the units' functions under 0x400 (smallest first)

| function | size | before | runs | result |
|---|---|---|---|---|
| func_002073E0 | 0xB0 | 95.2% | 3 | **MATCH**: `func_001FCA30(id, SPR(u32, 0x88C))` - the argument as the callee's `u32` parameter type; with `SPR(int, ..)` the bit-set value `*bits \| m` took v1 instead of v0 |
| func_00254940 | 0xD0 | 91.8% | 4 | parked **98.0%**: the state as a member of the HUD block (`typedef struct { T250Hud h; T250St st; } T250HudSt;`, `s = &((T250HudSt *)&D_00583100)->st`: the two now alias, and the load no longer moves above the store); left `s->n = 0` before `i = 0` |
| func_00254AB0 | 0x160 | 69.2% | 4 | parked **97.7%**: the loop bound in a local declared at the top (`int n;` ... `n = s->cnt[SPR]; for (j = s->n; j < n; j++)`), not unrolled; left the addu register of `D_005833E0[SPR]` |
| func_002513E0 | 0x180 | 61.7% | 4 | **MATCH**: the second split-screen test `*(volatile u32 *)D_004E2F70 & 2` (the original reads the flag again after the slot stores, and the copy reads the slot back from memory - both from this one volatile read); locals declared `i, j, best, n` (the original's registers t4 / t3 / t2 / t1: the brief's numbering rule, predicted and right at the first try); `if (n <= i)` (`slt at` + `bnez`; `i >= n` and `!(i < n)` give `slt a3`) |
| func_00252270 | 0x1D0 | 86.2% | 3 | parked **94.0%**: three counters (k / n / m), declared n, m, k, j, i, one `T250Quad *q` for the three inner loops in the j block; left the b[] loop's counter against its compiler pointer IV (the open class of the brief) |
| func_00253AD0 | 0x240 | 77.8% | 2 | **MATCH**: the buffer through the direct member `D_00583100.buf[SPR]` (no `hud` pointer local - the original recomputes the block's address in the loop), the camera as `D_0039C4C0 = &D_004C4130[i]` (no walking `pc`: its `pc++` took the loop's last delay slot from the side IV), locals declared `i, s, cam` |
| func_00206E40 | 0x2A0 | 94.0% | 2 | **MATCH**: the fade as one local through three statements, `a = d / lim; a = 1.0f - a; a = t204_fmin(1.0f, 4.0f * a);` - the original's `nop; nop` before the `div.s` (a branch target) come with it. `a = 1.0f - d / lim; a = t204_fmin(..)` was enough here too |
| func_002070E0 | 0x300 | 95.8% | 3 | **MATCH**: the same three statements (the two-statement form, a separate local, if / else arms and the pragma sweep stay at 95.8%; `a = d; a = a / lim; ...` also matches) |
| func_00204C50 | 0x340 | 98.0% | 1 | stays parked at 98.0%: after the static call func_00204B00 MWCC reuses `a1` (it knows the callee leaves it alone) where the original rematerialises `addiu v0, sp, 0x60`; making func_00204B00 non-static: 97.6%. Not tried further |

Not reached (budget): func_00254440 (0x350, 61%), func_00254090 (0x3B0, 79%), the large
functions (0x2515F0, 0x252FC0, 0x251A80, 0x205150) and the item-165 leftovers.

## New idioms (also in docs/decomp_guide.md §6, "Promotions, a jump-table check, ...")

- A switch's case bodies are laid out in source order; a wrong case order gives the same
  instructions and a wrong jump table (now caught by `mwcc_try.py --data`).
- `nop; nop` before a `div.s` at a branch target: one float local through three
  statements (`a = d / lim; a = 1.0f - a; a = f(1.0f, 4.0f * a)`).
- A second read of a flag the original reloads: `*(volatile u32 *)D_X & 2`.
- A volatile read inside a macro argument pins the load order of one operand.
- The argument's type picks the register (`SPR(u32, ..)` for a u32 parameter).
- A global block through its member (`D_00583100.buf[..]`) rather than a pointer local when
  the original recomputes the address; `&tbl[i]` rather than a walking pointer.
- One wrapper struct over two globals (HUD + state) makes them alias.
- promote.py's placeholder limit (`asm -- not tried` is refused).

Headers: `include/tu_00250FD0.h`, `include/tu_00204B00.h` (new), `include/types.h`
(205D80 / 205DC0 moved out), `include/vu0.h` (vu0MulMatrix3, vu0MinVector) - rows in the
guide's headers table and §7 table.

## What remains

- tu_00250FD0: parked 0x252270 (94.0%), 0x254090 (79%), 0x254440 (61%), 0x254940 (98.0%),
  0x254AB0 (97.7%); not started 0x2515F0 (0x490), 0x251A80 (0x650, VU0), 0x252FC0 (0x4D0,
  VU0).
- tu_00204B00: parked 0x204C50 (98.0%); not tried 0x205150 (0x7E0, VU0).

## For the next review

- **The harness can say MATCH for a unit whose data is wrong**: batch 168's switch had its
  cases in another order, all instructions the same, only the jump-table words differed;
  `--data` masked relocated words, so the first sign was the full build's sha1. Fixed in
  `tools/mwcc_try.py` (code pointers in data are now compared); other staging units with a
  switch that were checked before this fix may be worth one `--data` run before their
  promotion (harness_all over the 92 built units is clean).
- `tools/promote.py` knows only the `/* func: asm */` and `/* func: asm -- PARKED ... */`
  placeholders; harness-only agents should not write `asm -- not tried (...)` (or
  promote.py could learn it).
- The HUD block D_00583100 and the state D_005833E8 (= +0x2E8) behave as one object in the
  original (0x254940 only gets close with a wrapper struct): a later batch may want one
  struct for both in the unit.
- 0x2070E0 / 0x206E40's fix (one local through three statements) may help other parked
  functions with `nop; nop` before a `div.s` (batch 168's notes name ItemModel /
  MotionManager cases).
- tu_00204B00.c's T204_CELL / T204_CELLI macros are each one very long line (as batch 168
  wrote them); cosmetic.
