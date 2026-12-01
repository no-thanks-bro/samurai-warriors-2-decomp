# Batch 81: StateTreasures promoted, batch 80's VU0 fixes in, func_002D2CF0 (real build)

**Summary.** All four mandatory parts of queue item 81 are done and in the build (sha1 OK):

- **StateTreasures** promoted (`src/StateTreasures.c`, 16 of 17 functions C, 7,552 bytes; 63 C units).
  The cast view TRGS / TrGs / TrChara / TrItem is gone: its only user (func_001F0120) matches with
  the direct member `D_004DEAB0.chara[i].r[j]` (GcItem) - 1 run.
- **Batch 80's fix files**: StateBattle func_001D8B50 (0x3D0, VU0) and SceneCharaSel func_002AA470
  (0x730, VU0) in; func_002A76E0's parameters reordered in `src/SceneTitle.c` (floats before the
  trailing ints), prototype in `SceneTitle.h`, `#include "vu0.h"` in SceneCharaSel.c. Fix files
  deleted.
- **ScenePreBattle func_002D2CF0** (0xB60) MATCH in 3 harness runs, as a **static** C function;
  then **func_002D7320 (0x5A0) and func_002D78C0 (0x5C0)** from their parked `static_callee`
  versions: both MATCH unchanged (only the cast at the call, `(PbPt *)`). ScenePreBattle now 39 of
  51 in C; its first C data: `.rodata 0x38EB40-0x38EBA0` (the jump table).
- **Tool**: `tools/rodata_range.py --staging staging/<Unit>.c` (and items outside the unit's
  file-map `.rodata` row no longer widen the range).

- **Part 5** (as budget allows): **StatePreBattle func_00230900 (0x630) and func_00232580 (0x770)
  MATCH** as templates (2 and 7 runs); StatePreBattle now 23 of 27 in C.

Functions added: 16 (StateTreasures) + 2 (fix files) + 3 (ScenePreBattle) + 2 (StatePreBattle) =
**23**, 7,552 + 976 + 1,840 + 2,912 + 1,440 + 1,472 + 1,584 + 1,904 = **19,680 bytes**. Parked: 0 new
(func_001EED10 moved, not retried). Two commits: parts 1-4 (571cfea, 20.409%), then part 5.

## Per function

| unit | address | size | runs | what made it match |
|---|---|---|---|---|
| StateTreasures | 16 functions | 7,552 | 1 | promoted as staged (batch 78); func_001F0120 with the direct member (1 variants run: view and direct both MATCH) |
| StateBattle | 0x1D8B50 | 0x3D0 | 0 | batch 80's fix file as is (apply_variant.py) |
| SceneCharaSel | 0x2AA470 | 0x730 | 0 | batch 80's fix file + func_002A76E0's reordered prototype |
| ScenePreBattle | 0x2D2CF0 | 0xB60 | 3 | template (scratch_b81/t_2D2CF0.c): `if ((A \|\| B \|\| C) != 0)` (value-`\|\|`, below), the rect test inline in if-return form, the stage word into a local first |
| ScenePreBattle | 0x2D7320 | 0x5A0 | 1 | batch 80's `static_callee` version (PbUCell view -> the new PbUnit members f46 / f47) |
| ScenePreBattle | 0x2D78C0 | 0x5C0 | 1 | the same (PbUF84 view -> the new PbUnit member f84) |
| StatePreBattle | 0x230900 | 0x630 | 2 | template: the mode-2 arm and the else arm as if / else with one shared final `return 0;` (an early `return 0;` in the mode-2 arm: 8 bad) |
| StatePreBattle | 0x232580 | 0x770 | 7 | template: the variable-id count byte as an integer sum with the index first (below), spb_on() `if (v == 0) return 0; return (v & 0x80) == 0;`, `(u8)(v & ~0x80) > 0` |

## Part 1: StateTreasures promotion

- `config/units.csv` row `StateTreasures,c,0x1EE660-0x1F0AA0,0x37B110-0x37B340,,` between
  StateConfig and MovieTelop (as batch 78 said), configure, `promote.py StateTreasures` (17
  functions, 16 C, 1 INCLUDE_ASM), parked func_001EED10 moved to `nonmatching/StateTreasures/`
  (re-run line updated; check_parked: 99.5%, unchanged). `--data`: 16/16, the six C rodata items
  OK; ninja OK at the first build. `staging/StateTreasures.c` deleted.
- Direct member instead of the cast view (the queue's two-run budget, 1 used): only func_001F0120
  used TRGS; `GcItem it = D_004DEAB0.chara[i].r[j];` MATCHES as the view did. The parked
  func_001EED10 never used the view. No other change to the unit.
- Guide §6 got the block "StateTreasures (batch 78; promoted in batch 81)" with its seven idioms.

## Part 2: batch 80's fix files

- StateBattle 0x1D8B50: `apply_variant.py src/StateBattle.c staging/fixes/StateBattle__func_001D8B50.c
  fix`; the fix file's long header became a short comment; local declarations only (BtlCam,
  BtlPad, func_0011BAB0, func_002DBF60, func_001645D0) as the fix file said. `--data`: 32/32.
  StateBattle.c: 32 of 33 in C (only func_001D9530 parked).
- SceneCharaSel 0x2AA470: `src/SceneTitle.c` func_002A76E0 is now `(int i, s16 *pt, u8 *col, f32
  sx, f32 sy, int c, int b)`; prototype in `include/SceneTitle.h` (no C file declared it before);
  `#include "vu0.h"` in SceneCharaSel.c (after types.h); the function applied from a copy of the
  fix file without its two head lines (include / prototype). `--data`: SceneCharaSel 18/18,
  SceneTitle unchanged (harness_all: 63 units, 0 bad). SceneCharaSel.c: 18 of 25 in C.
- `staging/nonmatching/ScenePreBattle/func_002D7320.c` / `func_002D78C0.c` moved to
  `nonmatching/ScenePreBattle/` (and then put into the build in part 4, so deleted again).
- Guide: §7 got the depth-1 rule, §6 the block "VU0 pilot (batch 80; applied in batch 81)" (`QVec
  v = {0};`, the second-index CSE, `(u32)i`, the static-callee prerequisite, `if (d || rec.b2)
  return;`, the wrapper order, stack slots, int conversion, the inlined function with unused
  result); headers table: SceneTitle.h row (func_002A76E0).

## Part 3: `tools/rodata_range.py --staging`

- `tools/dk.sh python3 tools/rodata_range.py --staging staging/<Unit>.c` (or `<Unit> --staging
  <other file>`): the C functions are the staging file's `//@` tags, the externs come from the
  staging file, the text range from the unit's `.text` row in `config/file_map.csv` (fallback: the
  tags' addresses). Usage in the docstring, guide §2 (promotion step) and §5.
- Also fixed: a splat label of a folded offset into ANOTHER unit's table (func_001F06B0's
  `%lo(D_00388EC0 + 0x444)` = D_00389304 .. D_003893FC, types.h's message table) looked owned and
  widened StateTreasures' range to 0x37B110-0x389450; items outside the unit's file-map `.rodata`
  row(s) are now listed as "outside the unit's .rodata row" and do not decide the range.
  Checked: StateTreasures (staging copy and the real unit) -> 0x37B110-0x37B340, StateShop /
  SceneCharaSel / StateDemo / tu_001F6F20 unchanged.
- Not fixed (known, guide §5): folded labels INSIDE the unit's own row of a table the C file
  declares extern (func_002D2CF0's D_0038E9D4 .. D_0038EB34 are offsets of the externs D_0038E9D0 /
  D_0038EB00) are still listed as owned items - the range is decided by hand there.

## Part 4: func_002D2CF0 and its two callers

- `refs.py`: 5 callers, all in ScenePreBattle (0x2D3850, 0x2D48F0, 0x2D7320, 0x2D78C0, 0x2D7E80);
  so `static` (prototype `static int func_002D2CF0(PbUnit *u, PbPt *t);`). The asm callers
  0x2D3850 / 0x2D48F0 / 0x2D7E80 still link to it (same object; build OK).
- What it does: p = the centre of unit u's grid cell (`1000.0f * (int)u->f46 + 500.0f`, same for
  f47); on stages (pb_dd(): D_004E2DDC, the != 2 arm first) 1, 2, 3, 5, 6 the point is tested
  against groups of rectangles (D_0038E9D0, 19 int rects x0, y0, x1, y1); inside one rect of a
  group -> t = the group's target point (D_0038EB00, 7 int points), return 1; else `*t = p;`
  (`ld` / `sd`), return 0. Groups: stage 1 {0} -> T0, {1, 2, 3} -> T1; stage 2 {4, 5, 6} -> T2,
  {7, 8} -> T3; stage 3 {9..12} -> T4; stage 5 {13..15} -> T5; stage 6 {16..18} -> T6.
- Types (ScenePreBattle.c): `PbPt` (`f32 x, y`, aligned 8 - the ld/sd copy), PbUnit got `f46` /
  `f47` (0x46 / 0x47) and `f84` (u32, 0x84; the old pad), so the two callers use members instead of
  their local views PbUCell / PbUF84 (same code). Local to the function: PbRect / PbIPt, the
  externs `const PbRect D_0038E9D0[19]` / `const PbIPt D_0038EB00[7]` (kept in asm data: only the
  jump table comes from C), `pb_dd()`, `pb_in()`, PB_IN / PB_TO.
- Runs: (1) 8 versions (stage inline != / ==, test inline if-return / `&&`, stage word first /
  in the switch): best 93.5%, all misses the `sltu v0, zero, v0` after each `||` operand / join;
  (2) the value-`||` forms (`r = (A || B); if (r)` and `if ((A || B) != 0)`): both MATCH; (3) the
  clean static version: MATCH. `--data`: 39/39, `.rodata size 0x58 @ 0x38eb40` OK.
- `config/units.csv`: ScenePreBattle rodata `0x38EB40-0x38EBA0` (jtbl_0038EB40, 22 entries 0..21,
  then 8 bytes of zero pad; the next item D_0038EBA0 is an extern of 0x2D7320). Build OK at once.
- Then 0x2D7320 / 0x2D78C0: their parked `static_callee` versions, with `(int *)pp` -> `(PbPt *)pp`
  (the old casts no longer compile against the new prototype) and the member names; both MATCH at
  the first run, `--data` 39/39, ninja OK. Their helpers (PbRec290, D_0038EBA0 / BC0 / BC4,
  pb_stage, pb_inrect, pb_live, PB_PROJ) sit above func_002D7320 with a comment. The parked files
  are deleted (in the build now).
- `tools/check_parked.sh` after the change: 84 files, all OK. The other parked caller,
  func_002D48F0, needed `int t;` -> `PbPt t;` (it passed `&t`; "illegal implicit conversion"
  otherwise): 49.0% -> **49.8%** (still the .data template double copy, not retried).
  0x2D3850 and 0x2D7E80 have no parked attempts (INCLUDE_ASM, never tried) - nothing to measure.

## New idioms (copied into guide §6 "ScenePreBattle (batch 81)"; 5-7 into the StatePreBattle block)

1. **Every `||` operand and join normalised with `sltu v0, zero, v0`** = the `||` chain used as a
   value: `if ((A || B || C) != 0)` (or a variable `r = A || B || C; if (r)`); a plain `if (A || B ||
   C)` branches on each operand (47 bad). A single operand has no `sltu`.
2. **A rectangle test inline in if-return form** (`if (a && b && c && d) return 1; return 0;`);
   `return a && b && c && d;` gives very different code (31-44%).
3. **A float pair copied with `ld` / `sd`**: `typedef struct { f32 x, y; }
   __attribute__((aligned(8))) PbPt;` and `*t = p;`.
4. **Jump-table entries that go to the default**: empty cases `case 0: case 4: case 7: ... case 21:
   break;` (the table starts at 0 and ends at the highest listed case).
5. **Paths that branch to the function's final `return 0` block** after the other arm's call = an
   if / else with one shared `return 0;` (not an early `return 0;` in the first arm).
6. **`addiu a0, id, 0xC1; addu v1, a0, s0` with the base CSE'd in s0**: `*(u8 *)((u32)(id + 0xC1) +
   (u32)view)`; the member form `view->cnt[id]` folds 0xC1 into the load and puts s0 first. Keep
   the member form for a constant index.
7. **`(u8)(v & ~0x80) > 0`** for `and -0x81; andi 0xFF; blez`; **`if (v == 0) return 0; return (v &
   0x80) == 0;`** for `bnez v, L; b J; daddu v0, 0` + `andi; xor zero; sltiu`.

## Part 5: StatePreBattle 0x230900 / 0x232580 (templates)

- **func_00230900** (0x630, the side page: cursor D_00598C70[p], 3 entries in mode 2 else 5; returns
  1 when a button was taken). Run 1: 98.0%, 8 bad - the mode-2 arm's 0x1000 / 0x4000 paths branch
  to the function's final `daddu v0, zero, zero` (after the else arm's func_0034CC10 call); my
  early `return 0;` in the mode-2 arm made its own copy. Run 2 (if / else, one shared `return 0;`):
  MATCH. Everything else matched at the first compile: the pad select of 0x230F30, `switch
  (D_00598C70[p] + 5)` with cases 5, 6, 7 ascending for the 7, 6, 5 chain, the redundant mode
  re-tests in the else arm (`if (D_004E2DC0[0] != 2)` around func_0022FAA0(2) / (3) and the 0x10
  message), the reused compare constants as call arguments (plain C), a new extern
  `extern char *const D_003890B4;` (.rodata message pointer, next to D_0038915C / D_00389178).
- **func_00232580** (0x770, the item-kind page: 0x40 / 0x80 clear / set bit 7 of a count byte of
  the player's character - kind 0x28 when no number is entered (D_00598C74 == 0xFF), else kind
  D_00598C74 -, 0x10 back, the four direction repeats edit a two-digit number exactly as
  StateTreasures' func_001EF4C0). Runs: (1) 9 versions (spb_on() if-return / zero-test-first /
  `&&`, three count-test spellings): best 90.5% (zero-test-first + `(u8)(v & ~0x80) > 0`), the miss:
  the variable-id byte's address. The original: `addiu a0, id, 0xC1` first, the base `chara + 4`
  in s0 (kept across the sound call), `addu v1, a0, s0; lbu 0(v1)`; ours with StateShop's view
  `((SpbCnt *)((u8 *)&chara[c] + 4))->cnt[id]`: `addu v1, s0, id; lbu 0xC1(v1)`. (2) index forms
  `(id) + 0xC1` through the f04 member / the pad array / `p + 4`: no change. (3) `(u32)((id) +
  0xC1)` as the index (or integer sums): 4 bad - only the `addu` operand order (s0 first). (4) a
  block-local base pointer (one / two definitions): no change. (5) the integer sum with the index
  first, `*(u8 *)((u32)(id + 0xC1) + (u32)view)`, for the variable id and the view for the
  constant 0x28 (the integer sum splits that constant into +4 / +0xE9): **MATCH** (runs 6-7: the
  clean version). Per-function cap 12: 7 used.

## What remains in the touched units

- StateTreasures: func_001EED10 (0x6C0, 99.5%, batch 84 studies it).
- StateBattle: func_001D9530 (parked).
- SceneCharaSel: 0x2A9410 (0x8A0, FPU), 0x2A9CB0 (0x7C0, VU0), 0x2AABA0 (0xB00), 0x2AC6E0 (0xE40,
  VU0), 0x2ADEE0 (0x1440); parked 0x2AF680, 0x2AD970.
- ScenePreBattle: 6 not attempted - func_002CDBF0, 0x2D0070, 0x2D0970, **0x2D3850** (calls
  func_002D2CF0, which is static C now - the batch 80 prerequisite is gone), 0x2D5580 (VU0),
  **0x2D7E80** (calls func_002D2CF0 too); 6 parked.
- StatePreBattle: func_0022FB10 (0xCF0, VU0; item 85), func_002345D0 (0x7E0; with it the rodata
  range can grow to 0x37C060-0x37C150); parked 0x231C50 / 0x233120 (study 84 has 0x233120).

## For the next review

- func_002D2CF0 being static C removes the "same-unit asm callee" prerequisite for 0x2D3850 and
  0x2D7E80 too: good real-build candidates (both large; 0x2D3850 is in the VU0 backlog).
- `rodata_range.py` still lists the folded labels inside the unit's own extern tables (D_0038E9D4
  ..); fixing that needs the externs' sizes (a C parse) - left as it is, the guide's §5 note covers
  it.
- staging/ now holds only batch 82's files (`staging/fixes/` and `staging/nonmatching/<Unit>/` dirs
  of the applied items are gone; batch 84 creates `staging/fixes/` again).
