# Batch 226 - tu_0026A1B0 from scratch (staging, harness only)

## Summary

- New staging file `staging/tu_0026A1B0.c` for the file-map row 0x26A1B0-0x277F50
  (23 functions, 0xDDA0 bytes; .rodata row 0x38BC80-0x38BCF8). Not in `config/units.csv`.
- **12 of 23 functions MATCH in the harness** (0x1A20 bytes = 11.8% of the row): the ten
  small ones of step 1 that are not parked, plus the set-up pair func_0026AA90 (0x5D0) and
  func_0026B060 (0x670) of step 2.
- **4 parked** in `staging/nonmatching/tu_0026A1B0/`: func_0026A520 99.0%, func_00270910
  98.4%, func_00276CA0 64.8% (with `#pragma opt_rotateloops off`), func_00277A00 48.5%.
  Each had its pragma_variants run (`--set all`, `--timeout 60`).
- **7 not started**: func_00277330 (twin of the parked 0x276CA0) and the six giants
  (0x26B840 / 0x26D1D0, 0x26EBA0 / 0x26F750, 0x270C00 / 0x273AA0) - see "The pairs".
- Final check against the live `include/`: `tools/verify.sh staging/tu_0026A1B0.c` =
  12/12 match, VERIFY PASS; the four parked files give the scores above against the
  staging file as committed. `tools/loop_guards.py` first: 0 constant-init guards.
- What it is: the battle HUD's per-player KO panels. Player k has a 0x2C-byte state record
  at D_00583100 + 0x3E8 + k * 0x2C (`T26ARec`) and a 0x1740-byte part at 0xA310 of each of
  tu_001FEBA0's two frame buffers (`T26APart`; its first 0x3C0 bytes belong to
  tu_002691D0). tu_001FEBA0's func_00204350 sets the sprites up, its func_00204790 draws
  them each frame; tu_001A1EB0's func_001A36D0 reports a new KO count (func_00270420),
  tu_001D5740's func_001D7530 / func_001D75E0 start and stop a panel (func_002704E0 /
  func_00270570). Types were taken from `src/tu_001FEBA0.c` (T1FEHdr / T1FEQuad / T1FEStrip
  / T1FEHud, the T1FE_X / Y8 / SY macros) and `src/tu_00268030.c`.

## Per function

| function | size | result | runs | what decided it |
|---|---|---|---|---|
| func_0026A1B0 | 0x370 | MATCH, static | draft | one-player KO-panel reset; `T26ARec *r = &D_00583100.r[k]` (see idioms) |
| func_0026A9A0 | 0xF0 | MATCH, static | draft | resets the record and clears fC30 / fC80 / fE30 (only func_002704E0 calls it) |
| func_0026B6D0 | 0x170 | MATCH | draft | resets the record and clears func_0026AA90's f3C0 / f410 / f640 / fAA0 |
| func_00270420 | 0xC0 | MATCH | 2+ | new KO count; the explicit `return;` (idiom 1) |
| func_002704E0 | 0x90 | MATCH | draft | panel start; keeps k / r in t4 / t5 across the static func_0026A9A0 |
| func_00270570 | 0x80 | MATCH | draft | panel stop |
| func_002705F0 | 0xE0 | MATCH, static | draft | clears fFE0 / f1030 / f1280 (only the giants call it) |
| func_002706D0 | 0x240 | MATCH | 2+ | one-player set-up of fFE0...; store order f04, f0C, f08, f2A |
| func_00270910 | 0x2F0 | parked 98.4% | 8 | two-player twin of func_002706D0; only the temps of k * 0x2C |
| func_00276980 | 0xB0 | MATCH, static | draft | the digit block's start position (512 / 192 or 384 minus size, halved) |
| func_00276A30 | 0x270 | MATCH | 2+ | scissor per player count; a u64 local per arm (idiom 2) |
| func_0026A520 | 0x480 | parked 99.0% | 7 | two-player twin of func_0026A1B0; only the temps of k * 0x2C |
| func_00277A00 | 0x550 | parked 48.5% | 3 | KO digits; register colouring (see its header) |
| func_0026AA90 | 0x5D0 | MATCH | 2 | one-player set-up; `x -= 0x83` before the texture chain, declaration order (60 of 120 orders) |
| func_0026B060 | 0x670 | MATCH | 1 | written from func_0026AA90 at once: `y = off + 0x9D` inside the player loop |
| func_00276CA0 | 0x690 | parked 64.8% | 3 | one-player KO zoom (VU0); MiniMap.c's two screen inlines; loop shape open |

"draft" = matched at the first compile of the eleven drafted together; "2+" = fixed after
the first compile (the exact count was not kept).

## Parked

- **func_0026A520 99.0%** and **func_00270910 98.4%**: the same residue - the original
  computes 5k and 10k in v0 and 11k / 44k in v1 for the record pointer, ours keeps the chain
  in v1. Both have `off = 0 / 0xC0` by a nested test right after the record pointer; the
  matched func_0026B060 has the same test but spills r, so it does not show the pattern.
  720 declaration orders, the pointer forms, if / else, volatile, do-while: no change.
- **func_00276CA0 64.8%**: plain C 39.0%, `#pragma opt_rotateloops off` 64.8% - the loop
  shape is the gap, not the VU0 part. Leads in the header (r before the SPR 0x150 buffer
  load; a loop form without the pragma).
- **func_00277A00 48.5%**: the head is exact up to the call of func_00276980; k / r swap
  s1 / s2 and the loop colouring differs. Next: a declaration-order permutation.

## New idioms

1. **An extra `b` to a `b`** (the then-branch jumps to a join that only jumps to the end) =
   an explicit `return;` after the inner if / else inside the outer if (func_00270420).
2. **A value computed in each arm and stored once at the join** (the scissor word) = a
   `u64 v` local assigned in each arm, then `t->val = v;` after the if (func_00276A30).
3. **Record pointer vs direct member**: `D_00583100.r[k].f` folds the field offsets into
   `%lo`; the original's `base + 44k` with small displacements is `T26ARec *r =
   &D_00583100.r[k]` (or `&h->r[k]` with `T26AHud *const h = &D_00583100`).
4. **A variable assigned twice in a loop body is not hoisted**: func_0026A520's y =
   T26A_SY(off + 0x99) - one assignment and MWCC hoists the whole scaling out of the player
   loop (66%); `y = off + 0x99` assigned again before the inner loop keeps it inside like
   the original (96.5%, then 99.0% by declaration order). func_0026B060, where the original
   does hoist it, matched with one assignment inside the loop.
5. **A division in both arms of an if inside a loop**: with `T26A_SY((int)py)` written in
   both arms MWCC hoists the whole y out of both loops; the original keeps the `/ 480` in
   each arm and hoists only `(int)py * 640`. An int local `y = (int)py;` assigned in each
   arm reproduces it (func_00277A00).
6. **Static callee keeps FPU registers too**: with func_00276980 static and defined above,
   MWCC keeps the digit count in t6 and `36 * (n - 1)` in f3 across the call (global: s7 and
   f20, a larger frame) - guide "Static callee keeps registers" holds for FPU temps.
7. **Lerp constants are folded differences**: 0x3E999998 is `(3.5f - 3.2f)`, not `0.3f`
   (0x3E99999A) nor `0.29999998f` (0x3E999999); 0x40C33334 = `(9.6f - 3.5f)`, 0xC119999A =
   `(3.2f - 12.8f)` (func_00276CA0).
8. **A u8 field converted to float** goes through the unsigned path (bltz / srl / andi /
   or); `(f32)(int)r->f29` gives the plain `mtc1; cvt.s.w`.
9. **MiniMap.c's `mn_xyz` / `mn_scr` pair** (copy, y * 7/6 / 2, + (1792, 1936),
   65534 - z, vftoi4, z >> 4) is the screen conversion of this unit too (func_00276CA0 /
   func_00277330); declare the vector that is copied each digit (`QVec v`) before the
   running position (`QVec pos`) for the original's stack order.

## Unit boundary

- **Before - tu_002691D0** (0x2691D0-0x26A1B0, 2 functions: func_002691D0 0x4D0,
  func_002696A0 0xB10 VU0): it uses the same per-player record (D_00583100 + 0x3E8 +
  k * 0x2C, the fields 0x00 and 0x2B, which this unit never touches) and the first 0x3C0
  bytes of the same per-player buffer part (0xA310-0xA6D0; this unit starts at 0xA6D0 =
  f3C0), and the same two callers in tu_001FEBA0 (func_00204350 / func_00204790). It is
  most likely the head of the same source file: the row would be 0x2691D0-0x277F50.
  Not merged here (item 226 says report only); Fable decides.
- **After - tu_00277F50** (13 functions; item 230 writes it): it uses no D_00583100; it
  has its own .data from 0x36C7E0 and .rodata from 0x38BCF8 (right after this row's four
  jump tables) and works on the unit / character blocks (D_004E5BE0, D_00484350). A
  different file - the end at 0x277F50 holds.
- tu_00268030 before tu_002691D0 uses buffer offset 0x8010 and D_00583488: separate.

## Promotion list

Row for `config/units.csv`, right after `tu_00268030` (before `tu_00278E50`):

```
tu_0026A1B0,c,0x26A1B0-0x277F50,,,
```

(If Fable merges tu_002691D0 first, the row becomes 0x2691D0-0x277F50 and the file gets
the two asm placeholders in front.)

- **Data**: `tools/rodata_range.py --staging staging/tu_0026A1B0.c` = no .rodata used by
  the C functions - leave the column empty. The row's .rodata 0x38BC80-0x38BCF8 is the four
  jump tables of func_00270C00 / func_00273AA0 (asm); it becomes this unit's rodata range
  when those are C. All .bss is extern: D_00583100 / D_005833E0 (tu_001FEBA0), D_004E3070,
  D_004E2F70, D_004DEAB0.
- **Parked functions** stay asm at promotion (the placeholders name their files).
  func_00276CA0's parked file brings `#include "vu0.h"`, `T26AIVec` and the two inlines in
  its prefix; func_00277A00's brings `T26A_TU` / `T26A_TO` and `int func_001A7980(int v)`.
- **Linkage**: static now: func_0026A1B0 (only func_0026AA90), func_0026A9A0 (only
  func_002704E0), func_002705F0 (only the giants, asm), func_00276980 (only 0x276CA0 /
  0x277330 / 0x277A00, all asm for now - MWCC emits the unreferenced static, guide batch 99).
  Static candidates still asm: func_0026A520 (only func_0026B060), func_0026B840 (only
  0x26EBA0), func_0026D1D0 (only 0x26F750), func_00277A00 (only 0x26EBA0 / 0x26F750).
  Global (called from other units): func_0026AA90, func_0026B060, func_0026B6D0,
  func_0026EBA0, func_0026F750, func_00270420, func_002704E0, func_00270570,
  func_002706D0, func_00270910, func_00270C00, func_00273AA0, func_00276A30,
  func_00276CA0, func_00277330.
- **Prototype conflicts in other units** (same code either way today, fix at promotion):
  `src/tu_001A1EB0.c` declares `void func_00270420(void);` - it is `(int k)`
  (func_001A36D0 passes k in a0); `src/tu_001FEBA0.c` has `func_0026B6D0(int a)` - the
  parameter is the player k (called with 1). This unit reads `GsPlayer` +4 as a u32 KO count
  (`T26A_KO`), where `include/types.h` has `s16 f04`.
- No new shared header needed: the types are the unit's own (`T26A*`); a later merge with
  tu_001FEBA0's T1FE* types is possible but not required.

## The pairs (one player / two players)

Counted as `diff` of the two functions' asm with addresses and label names removed
(lines `<` plus `>`):

| pair | sizes | lines | differing lines | what |
|---|---|---|---|---|
| func_0026AA90 / func_0026B060 | 0x5D0 / 0x670 | 379 / 423 | 246 | set-up of f3C0 / f410 / f640 / fAA0 - **both MATCH** |
| func_00276CA0 / func_00277330 | 0x690 / 0x6D0 | 427 / 444 | 111 | KO-count zoom (VU0); the closest pair - 0x277330 next after 0x276CA0 |
| func_0026EBA0 / func_0026F750 | 0xBB0 / 0xCD0 | 772 / 848 | 810 | per-frame panel draw; call func_0026A9A0, func_001A7980, func_00277A00 and their helper |
| func_0026B840 / func_0026D1D0 | 0x1990 / 0x19D0 | 1661 / 1681 | 902 | the draw helpers (VU0) of 0x26EBA0 / 0x26F750; each calls func_00270420 and func_001A7980 |
| func_00270C00 / func_00273AA0 | 0x2EA0 / 0x2EE0 | 3020 / 3036 | 1820 | the big panel draws (VU0); func_001A79D0 (digit UVs) x9, func_002705F0, the four jump tables |

## What remains

- func_00277330 (from the parked func_00276CA0 once that matches), then the giants, smallest
  pair first: 0x26EBA0 / 0x26F750 (0xBB0 / 0xCD0, FPU; both call the parked func_00277A00).
- The four parked functions (leads in their headers); 0x26A520 / 0x270910 share one residue.
- Suggested next group: finish 0x276CA0 / 0x277330 (one batch, the VU0 inlines are in place),
  then 0x26EBA0 / 0x26F750 as a pair.

## For the next review

- Boundary: tu_002691D0 (two functions before this row) looks like the head of this file
  (same record and buffer part, same callers) - merge or keep separate is Fable's call.
- Twelve harness MATCHes ready for promotion with the row above; no include/ changes needed.
- Idioms 4-7 are worth a line in guide §6 (hoisting and lerp constants).

## Commands

```
tools/dk.sh python3 tools/mwcc_try.py staging/tu_0026A1B0.c --data
tools/dk.sh python3 tools/mwcc_try.py staging/tu_0026A1B0.c --variants staging/nonmatching/tu_0026A1B0/func_0026A520.c
tools/dk.sh python3 tools/rodata_range.py --staging staging/tu_0026A1B0.c
tools/verify.sh staging/tu_0026A1B0.c
```
