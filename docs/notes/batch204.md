# Batch 204 (harness only): the new unit tu_001FEBA0 from scratch (staging)

## Summary

- New staging file `staging/tu_001FEBA0.c` (0x1FEBA0-0x204B00, 16 functions; the battle HUD's
  frame / gauge set-up and draw, frame buffers of 0xDDD0 bytes): **9 of 16 C, all MATCH**
  (`mwcc_try.py --data`: 9/9, both jump tables at 0x37BB40 / 0x37BB60 OK, checked against the
  live `include/`). All 9 functions under 0x400 done (7 MATCH, 2 parked) plus the two smallest
  large ones (func_00203970 0x4B0, func_00203E20 0x530 FPU).
- Parked: func_00203690 96.7%, func_00202100 89.4% (`staging/nonmatching/tu_001FEBA0/`, both
  `check_parked.sh` OK, one pragma sweep each).
- Not started (budget): func_001FEBA0 0x730 (looked at, structure below); left for the
  promotion batch and later as the queue says: 0x201470, 0x1FF360, 0x202440, 0x202CA0.
- One match needs an optimizer pragma: func_00203E20 (`opt_rebuildconditionals off`, found by
  the sweep; without it the saved registers differ, 93.7%).
- Boundary: the text / .data / .rodata rows of the file map stand; the .bss row looks wrong
  (below, "For the next review").

## Per-function table

| function | size | runs | result / what made it match |
| --- | --- | --- | --- |
| func_00204730 | 0x60 | 1 | MATCH at the first compile (free both buffers, clear D_004E5BD8) |
| func_00202090 | 0x70 | 2 | MATCH: `T1FEHud *const h = &D_00583100` (a base register for both buffer words; the direct global gave four `lui`s, a plain pointer local is propagated) |
| func_001FF2D0 | 0x90 | 4 | MATCH: a quad pointer per record (`q = &b->fDA50[j]; q->xyz0 = 0`: the original adds 0xDA50 with `ori at` and keeps 0x30 in the displacement) and the inner loop not unrolled with a slti test: `u32 j; (int)j < 9` (guide §6 "Loop pragmas as plain C" (C)); `j < 9u` gives sltiu, `int j` unrolls 3x |
| func_00204A20 | 0xE0 | 2 | MATCH: `T1FEHud *const h` first (s0 = &D_00583100 before the test) |
| func_00201FA0 | 0xF0 | 2 | MATCH: `T1FEHud *const h` (98.3% with the global: the D_005834C4 store and the base addiu swapped) |
| func_00204790 | 0x290 | 1 | MATCH at the first compile; func_00264A70 / func_00267350 take the battle entry in a1 (their entry code reads 0xB8(a1)) |
| func_00203690 | 0x2E0 | 8 + sweep | PARKED 96.7% (below) |
| func_00202100 | 0x340 | 10 + sweep | PARKED 89.4% (below) |
| func_00204350 | 0x3E0 | 2 | MATCH: `T1FEHud *const h` declared first (s4 = h before func_001BF250); both switches with their cases in table order (`--data`: both jump tables OK) |
| func_00203970 | 0x4B0 | 12 + sweep run | MATCH (template `gen_variants`): the gauge record pointer from the global (`T1FEGauge *g = &D_00583100.g[k];`) declared **before** `T1FEHud *const h` (the other order: k * 5 in v1, 98.7%; found as a plain alternative in the sweep run); the y scale `T1FE_SY(y)` written inline in every vertex (a local: 67-77%), the record's byte f0C cleared first; the gauge sprites as a struct `T1FEGq { T1FEQuad fr[3]; T1FEQuad bar[2]; }` at 0xD190 (as a flat `[5]` array: 69.8%) |
| func_00203E20 | 0x530 | 9 + sweep + 2 | MATCH with `#pragma opt_rebuildconditionals off` (sweep: 93.7% -> 97.0%; it fixes the saved registers of gauge / buffer / y, which no declaration order, if/else form or inline moved) and `x = 12 - d;` in a local before `MAX(0, MIN(x, 24))` (in the MIN: one register swap, 97.0%); `min.s` through a one-line asm inline `t1fe_min` (as StgTexture.c's `st_min`); the float test `1.0f > f` (`f < 1.0f` gives c.lt.s / bc1f) |

## Parked functions (`staging/nonmatching/tu_001FEBA0/`)

- func_00203690 96.7%: three `slt a0` where the original has `slt at` (the 5% tests); the
  count reloads need a volatile read (our stand-in). Details in the file's header.
- func_00202100 89.4%: registers of the head (the original keeps &D_004C7970 in a2 as a real
  base, numbered first). Details in the file's header.
- Both are good candidates for the next pragma idea or a reread study; neither got a
  different pragma result in its sweep.

## New idioms (for the guide, if the next review agrees)

- *An HUD block reached both as a base and through its buffer words*: `T1FEHud *const h =
  &D_00583100;` declared first keeps one base register (lw 0x2E0(h)); the plain pointer local
  is propagated to `lui` pairs, the direct global gives one `lui` per use (5 functions here).
- *The order of two pointer locals into one global picks the multiply's registers*
  (func_00203970): `g = &G.g[k]` before `h = &G` gives `sll v0, k, 2` like the original.
- *A clamp `MAX(0, MIN(12 - d, 24))` whose 12 - d stays in a0*: compute the difference in a
  local first (the recomputed `d + 12` of the other clamp stays in the macro).
- *`opt_rebuildconditionals off` as the fix of three saved registers* (func_00203E20) - the
  sweep is worth running before trying many declaration orders.

## Unit boundary

- **Before**: StgTexture.c (0x1FACE0-0x1FEBA0, the stage texture unit; .rodata
  0x37BAF8-0x37BB40). This unit calls nothing in it and it calls nothing here; no shared
  data; another subject.
- **After**: tu_00204B00.c (0x204B00-0x2081B0, stage-object draw). No calls either way, no
  shared data (its .rodata starts with its own D_0037BB80; its .bss with D_00583570, right
  after this unit's last symbol); another subject. Nothing suggests this unit is the front of
  tu_00204B00.c, so no function here must become static for it.
- **Callers from outside**: StateBattle.c (func_00204730, func_00204A20, func_00204350),
  tu_001A0380 (func_00201470), sc_ctrl.c (func_00203690 via func_00182BE0), tu_00151020.c and
  tu_00161620.c (func_00203970). No data table holds an address of this unit's functions.
- **Linkage for the promotion**: global (called from other units): func_00201470,
  func_00203690, func_00203970, func_00204350, func_00204730, func_00204A20. Only called inside
  the unit (static candidates): func_001FEBA0, func_001FF2D0, func_001FF360, func_00201FA0,
  func_00202090, func_00202100, func_00202440, func_00202CA0, func_00203E20, func_00204790.
  The staging file keeps them all global (prototypes at the top); the promotion batch should
  check the symbol bindings of the original before making any static.
- **.data** 0x369130-0x369150 (D_00369130 / 32 / 3E / 40): used only by func_001FF360 and
  func_00201470 (both still asm); rows tu_001F6F20 0x369110 < this unit < tu_00208EC0
  0x369150 - fits.
- **.rodata** 0x37BB40-0x37BB80: the two jump tables of func_00204350 (`rodata_range.py
  --staging`: `0x37BB40-0x37BB80`, both "ok"); D_00377CD0 (the side colours, folded offset
  D_00377CEC = row 7) is another unit's table, kept extern.
- **.bss**: StgTexture.c's own .bss is only 0x5830F0-0x583100 (D_005830F0..FC); the HUD block
  D_00583100 (0x583100-0x583570, read by 8 units - tu_0026A1B0, tu_00260250, this one,
  tu_00250FD0, tu_00268030, tu_002691D0, tu_00151020, tu_001A1EB0 - never by StgTexture) lies
  between it and this unit's symbols D_00583498 / D_005834C4 / D_005834C8 and reaches past
  them: the gauge records at +0x440 (`T1FEGauge g[2]`, 0x14 each; tu_00151020.c's `Rec14`
  view starts at +0x444 with the same fields: its f0 / f4 = our f04 / f08, f8 = f0C "active",
  fB / fC = f0F / f10 the colour indices). One object, and by position this unit's.

## Promotion list (for the promotion batch)

1. `config/units.csv`: `tu_001FEBA0,c,0x1FEBA0-0x204B00,0x37BB40-0x37BB80,,` between the
   StgTexture row (line 66) and tu_00204B00 (line 67).
2. `src/tu_001FEBA0.c` from `staging/tu_001FEBA0.c`: placeholders become `INCLUDE_ASM` lines
   (func_001FEBA0, func_001FF360, func_00201470, func_00202100, func_00202440, func_00202CA0,
   func_00203690); the parked files move to `nonmatching/tu_001FEBA0/`.
3. All data stays extern (none of the unit's .data / .bss is defined in C; the .rodata row is
   the two jump tables, emitted by func_00204350).
4. Types: `T1FEHud` / `T1FEBuf` / `T1FEGauge` are this unit's view of D_00583100; the other
   units' views (tu_00250FD0's T250Hud, tu_00151020's Big583100, ...) differ - keep them local
   until a header for the HUD block is planned. The globals D_004E2F84 / 88 (game-state words
   after D_004E2F70) are declared locally (no header has them).
5. `#pragma push / opt_rebuildconditionals off / pop` around func_00203E20 (tag line above the
   pragma, as in ModelSugo6.c).

## What remains

- func_001FEBA0 (0x730, not started): clears D_00583498 (a word, 4 bytes at +0x28, two s16
  arrays of 9 at +4 / +0x16 in a 3-step loop), then for both buffers (outer counter on the
  stack): fDDB0 / fDD20 headers (func_00105190 and two GIF words each), the strip fDD40
  (func_00105B60, image 0x3F2B, colour 0x40404040, float ST pairs 0.33 / 0.39 / 0.75 / 0.875),
  9 x fDA50 quads (image 0x3F0B for j < 7, else 0x3EEE; vertices from `-0xE00 / SPR 0x154`,
  cleared after) with 2 x fD4B0 pair quads each (alpha 0x40 - 0x20 * m), then an unrolled
  copy of UV words through 128-bit stack temporaries (sq / lq). A template needs the
  `-0xE00 / SPR(int, 0x154) + 0x8000` y with a zero row (T1FE_Y(0)).
- The four FPU / VU0 large ones (0x202440, 0x202CA0, 0x201470, 0x1FF360) as the queue says.

## For the next review

- **Boundary (NEEDS FABLE)**: the file-map rows for text / .data / .rodata stand. The .bss
  row of tu_001FEBA0 (0x583498-0x583570) should probably be **0x583100-0x583570** (the whole
  HUD block, one object by position this unit's) and StgTexture's .bss ends at 0x583100. It
  matters only if a unit ever defines D_00583100 in C; nothing in this batch needs it.
- The two parked functions and func_001FEBA0 are the next small steps in this unit; then the
  promotion (no shared header needed).
