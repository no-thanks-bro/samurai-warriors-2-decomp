# Batch 206 (harness only): the new unit tu_00260250 from scratch (staging)

## Summary

- New staging file `staging/tu_00260250.c` for the file map's row 0x260250-0x268030 (16
  functions): a player's part of the battle HUD frame (0xC40 bytes per player in each of
  tu_001FEBA0's two frame buffers, at 0x83D0 / 0x9010) and the helpers of its item row.
- **11 of 16 in C, all MATCH in the harness** (`mwcc_try.py --data`: 11/11, no data items):
  all 7 functions under 0x400 but one (6 MATCH, func_00261DB0 parked 97.8%) and all 5 of the
  queue's "smallest large ones" (func_00260250, func_002645E0, func_00262240, func_00261270,
  func_00260760).
- Not started, as the queue says: func_00262770 (0x1E70), func_00264A70 (0x1160),
  func_00265BD0 (0x1780), func_00267350 (0xCE0).
- `tools/loop_guards.py --unit tu_00260250`: 0 constant-init guards.
- Checked against the live `include/` (no header snapshot) before the commit.

## Per-function table

| function | size | runs | result / what made it match |
| --- | --- | --- | --- |
| func_00262740 | 0x30 | 2 | MATCH: the one store as a cast view `((T260Hud *)&D_00583100)->pl[k].f18 = 0x3C` (the direct member puts 0x368 in the `addiu`) |
| func_00262140 | 0x100 | 1 | MATCH at the first compile (rand % 120 / 60 blink, grey RGBAQ) |
| func_00260650 | 0x110 | 4 | MATCH: the row as `T260Row { T260Quad f000; T260Quad f050[4][2]; }` (the nested array gives the original's pointer IVs) and `T260Quad *s;` declared first |
| func_00261B50 | 0x260 | 1 | MATCH at the first compile |
| func_00261870 | 0x2E0 | 2 | MATCH: `t *= 2.0f;` as its own statement after the rand quotient |
| func_00261DB0 | 0x390 | 8 + sweep x2 | PARKED 97.8% (below) |
| func_00260E80 | 0x3F0 | 6 | MATCH: the table read into `tx = x + T[i][0]; ty = y + T[i][1];` at the top of the inner loop body (hoisted to the preheader as in the original), the y scale written in each store, the table `extern const` (a non-const table is not hoisted past the calls) |
| func_00260250 | 0x400 | 1 | MATCH, stamped from func_00260E80 (head quad not cleared; `tx = x + 0x1F + T[i][0]`) |
| func_002645E0 | 0x490 | 1 | MATCH at the first compile (template): every sprite of the part gets its texture header and cleared vertices (macro `T260_CLR`), the strips through func_00105E90 |
| func_00262240 | 0x500 | 10 | MATCH (template): q assigned **after** the position, v.x / v.y before v.z / v.w; the size as a sum then `s = 16.0f * (f32)s;` in both branches (a plain product or one expression swaps the `mul.s` operands; without the split the inner sum and the x slide are scheduled the other way); `ret = 1;` after the RGBAQ store |
| func_00261270 | 0x600 | 1 | MATCH at the first compile (template): y on this screen is `SY * 8 + 0x7900` (MiniMap.c / PartsSugo6.c), UVs `(u << 4) \| 8` |
| func_00260760 | 0x720 | 1 | MATCH, stamped from func_00261270's template (plus the frame quad) |

## Parked functions (`staging/nonmatching/tu_00260250/`)

- **func_00261DB0** 97.8% (5 bad of 225): the pop-in icon. Left: the 14.0f constant and
  `(f32)m` swap FPRs in the x sum, and the original has one more `nop`. Lifted from 94.7% by
  func_00262240's lesson (v.x / v.y written before v.z / v.w). Next idea in the file:
  `(f32)(r->f19 - 1)` without the local m in the new arrangement (func_00262240's form). The
  pragma sweep ran on both bests; nothing better.

## New idioms (for the guide, if the next review agrees)

- *Table values read into locals at the top of the inner loop body* (`tx = x + T[i][0]` with
  `T` an `extern const s16 [4][2]`) are hoisted to the outer loop as the original does; locals
  set before the inner loop schedule the j-init and the loads differently (95.6%), and a
  non-const table is not hoisted past the calls (37%).
- *A struct with a nested array* (`T260Quad f050[4][2]`) gives the pointer IVs of the original
  for `&q->f050[i][j]`; a flat array indexed `i * 2 + j` does not.
- *Product of a constant and a sum*: when the original keeps `mul.s f11, const, sum`, write
  the sum first and then `s = 16.0f * (f32)s;` - the plain `16.0f * s` (or `s * 16.0f`, `s *=
  16.0f`) swapped the operands here; the cast form fixed both branches of func_00262240.
- *Position before the pointer*: in func_00262240 the quad pointer set after the vector's
  x / y (and v.z / v.w after x / y) fixed the head's registers (61% -> 92%); the same order
  lifted func_00261DB0 from 94.7% to 97.8%.
- *Two `lui`s for `T[i][0]` and `T[i][1]`* (the asm's split labels D_0038BC50 / D_0038BC52)
  come from the plain `T[i][0]` / `T[i][1]` in a loop with calls - no special spelling needed.

## Unit boundary

- **Callers.** All the unit's functions are called only inside the unit, except
  func_00262740 (from tu_001A0380's func_001A0580), func_00262770 / func_002645E0 /
  func_00265BD0 (from tu_001FEBA0's func_00204350) and func_00264A70 / func_00267350 (from
  tu_001FEBA0's func_00204790). The unit itself calls only func_00105190, func_00105910,
  func_00105E90 (tu_00105100), func_00107040 (GS helpers) and its own functions.
- **Front end: not tu_0025CDA0.c's rest.** tu_0025CDA0 is the secret duel scenes; it shares
  no calls and no data with this unit. The text row 0x260250 starts a new subject.
- **Back end: tu_00268030 (5 functions) is probably a unit of its own.** Its functions (268030
  a helper of 268A00's draw, 268130 an init called from func_00204350, 268A00 a draw from
  func_00204790, 2690B0 / 2691A0 from tu_001D34B0) follow the same pattern (set up / draw a
  part of tu_001FEBA0's buffer, 0x8010 part) but use their own record D_00583488 (the HUD
  block at +0x388, just after this unit's two T260Pl records at +0x350..+0x388) and font.c's
  .data; there are no calls either way between tu_00260250 and tu_00268030. No evidence to
  merge them: keep the two rows.
- **.bss 0x5BE0E0-0x5BE120: this unit's.** D_005BE0E0 / D_005BE100 (`int [2][4]`, the item
  icons' centres y / x per player) are written only by func_00260760 / func_00261270;
  tu_00352680's func_00352740 only reads them (to place an effect on an icon). Batch 175's
  decision (the row is this unit's) stands. Not defined in C (extern).
- **.rodata 0x38BC40-0x38BC80**: three tables, all used by this unit only - D_0038BC40 (s16
  [4][2], func_00260250 / 0760), D_0038BC50 (s16 [4][2], func_00260E80 / 1270), D_0038BC60
  (`{u16 u, v, id}` x 4 + 8 zero bytes to 0x38BC80, func_00260760 / 1270). The asm's labels
  D_0038BC42 / 52 / 62 / 64 are inside these tables (`T[i][1]`, `.v`, `.id`). The C declares the
  three as `extern const`, so `rodata_range.py --staging` says "keep it an extern"; it also
  prints a range 0x38BC42-0x38BC80 for the interior labels - **ignore it, leave the rodata
  column empty** (the tables stay in the asm data; the C's references are symbol + addend).

## Promotion list (for the promotion batch)

1. `config/units.csv`: `tu_00260250,c,0x260250-0x268030,,,` after the tu_0025CDA0 row (line 98)
   and before tu_0027C110 - no rodata column (all three tables extern, see above).
2. `src/tu_00260250.c` from `staging/tu_00260250.c`: the placeholders become `INCLUDE_ASM` lines
   (func_00261DB0, func_00262770, func_00264A70, func_00265BD0, func_00267350); the parked file
   moves to `nonmatching/tu_00260250/`.
3. All data stays extern (D_00583100 the HUD block, D_004E3070 / D_004E3080 the texture
   handles, D_004E2F70, the three .rodata tables, the .bss pair D_005BE0E0 / D_005BE100).
4. Types are local: `T260Quad` / `T260Row` / `T260Strip` / `T260Part` (the part, 0xC40) /
   `T260Pl` (the player record, 0x1C) / `T260Hud` / `T260Icon`; they mirror tu_001FEBA0's
   T1FEQuad / T1FEBuf and tu_001A1EB0's side record - keep them local until a HUD header is
   planned. Macros `T260_X / T260_Y / T260_SY` (the same as tu_001FEBA0's) and `T260_CLR`.
5. Linkage: global needed for func_00262740, func_00262770, func_002645E0, func_00264A70,
   func_00265BD0, func_00267350 (other units call them); the other ten are only called inside
   the unit (static candidates; staging keeps them global, as the harness needs).

## What remains

- func_00261DB0 (parked 97.8%, one idea left in its file).
- The four large ones: func_00267350 (0xCE0 FPU), func_00264A70 (0x1160 VU0 FPU),
  func_00265BD0 (0x1780), func_00262770 (0x1E70 VU0 FPU). func_00262770 / func_00265BD0 are
  set-ups like func_002645E0 (T260Part's members at 0x2D0..0xBD0 are already named by it);
  func_00264A70 / func_00267350 are the per-frame draws (they call the helpers matched here).

## For the next review

- **Boundary (NEEDS FABLE)**: the text row 0x260250-0x268030 stands (not tu_0025CDA0's rest);
  tu_00268030 after it looks like a unit of its own (no shared calls / data); the .bss row
  0x5BE0E0-0x5BE120 is this unit's (writer), tu_00352680 only reads it; the rodata column at
  promotion stays empty (all extern), despite `rodata_range.py`'s printed range.
- The unit is promotable as it is (11 of 16 MATCH, 1 parked, 4 large not started).
