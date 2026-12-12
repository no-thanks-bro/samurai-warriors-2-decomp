# Batch 190 - tu_00329680, the board game's special squares: the small functions (staging, harness only)

## Summary

- **tu_00329680** (`staging/tu_00329680.c`, new, from scratch): the 21 functions under 0x400
  bytes of the file map's row 0x329680-0x332310 (33 functions, 0x8C90 bytes) were taken:
  **16 match** (0x2390 bytes), **5 parked** high (95.7-96.8%) in
  `staging/nonmatching/tu_00329680/`. The 12 large ones (0x440-0x12C0) stay asm
  placeholders. About 45 compile runs.
- What the unit is: the special squares of the board game (sugoroku). tu_0027C110.c's
  func_00285EF0 (square kind 7) calls the entry func_00332030; it throws the two dice, takes
  the event number 0..35 from them (D_005BE132) and runs it through the dispatcher
  func_00331D60 (jump table 0x398F40, 36 cases). Every event is a small state machine on the
  step byte D_005BE131: a message into PartsSugo6.c's box (D_00396420[k] -> D_005C1610, bit
  b5 of D_005C1815 = box shown), 180 frames wait (D_005BE128), then money (clamped to
  -99999..99999), goals, the pieces, the camera, or a battle (func_00329680 with D_004E2DC8 =
  k / 7 for k = 0, 7, ..., 35).
- Types and prototypes come from the C callers' units: tu_0027C110.c (T27Pl, T27Turn,
  t27_cell, t27_mode_req / step, the event bytes), tu_0033BE60.c (t33_used), PartsSugo6.c
  (PsSub: D_005C14E0 / 1550 / 1570), sugoroku.h (SgBits, D_005BE140), types.h (GameState).
- Data: both literals of the C functions check `data OK` - "%s" at 0x398EA0 (func_00329C00)
  and jtbl_00398F40 (func_00331D60).
- `tools/loop_guards.py --unit tu_00329680`: 0 guarded loops.
- Final check against the live `include/`: 16/16 match, both data items OK, the five parked
  files reproduce their scores.

## Per-function table

| address | size | runs | result / what made it match |
|---|---|---|---|
| 0x329680 | 0x210 | 2 | MATCH - battle event; the three battle callees of tu_00337D30 take `(j, 4)` (a1 = 4 in the delay slot; with `(4)` 91.7%) |
| 0x329890 | 0x370 | 3 | MATCH - event 1; `u8 lv` local, `d = func_002E6F10(0); add = d * ((lv + 10) * 5);` (call inline in the product: mult operands swapped), `add = add < 1000 ? add : 1000;` |
| 0x329C00 | 0x2F0 | 2 | MATCH - event 3; `d = 5 - func_00289970(j, ord); add = d * ((lv + 10) * 6);` and the `"%s"` sprintf |
| 0x329EF0 | 0x2B0 | 2 | MATCH - event 4; `b5 = 0;` before the step `++` |
| 0x32A1A0 | 0x390 | 2 | MATCH - event 2; `(func_002E6F10(0) + func_002E6F10(1)) * ((lv + 10) * 4)`, `< 1500 ? : 1500` |
| 0x32DE50 | 0x1C0 | 2 | MATCH - event 12; `D_005BE134[0] = 0;` before `D_005BE122[0] = 2;` |
| 0x32E010 | 0x1C0 | 2 | MATCH - event 13, the same order |
| 0x32E1D0 | 0x150 | 2 | MATCH - event 15 |
| 0x32E320 | 0x1D0 | 2 | MATCH - event 16 (level + 1 up to 49); `T329_GS->chara[c].f28` through a GameState cast view (keeps 0x28 in the load); takes `(j, sq)` - a1 passed through from the dispatcher |
| 0x32E4F0 | 0x270 | 2 | MATCH - event 17; the goal setter as an if / else-if chain (k == 0 / 1 / 2) - the switch gave 85.8% |
| 0x32E760 | 0x160 | 3 | MATCH - event 18; `b5 = 0; pl[j].f1C = 2; D_005BE131[0]++;` |
| 0x3313C0 | 0x190 | 1 | MATCH - event 30 |
| 0x331550 | 0x200 | 4 | MATCH - event 31 (money + 10%); the loop through a stepped game pointer (idiom 1) |
| 0x331750 | 0x200 | 1 | MATCH - event 32 (money - 10%), same form |
| 0x331950 | 0x210 | 1 | MATCH - event 33 |
| 0x331D60 | 0x2D0 | 2 | MATCH - the dispatcher; `int r = 0; switch (k) { case 0: ...; r = f(j); break; ... } return r;` (idiom 4) |
| 0x32FC60 | 0x340 | 6 + sweep | PARKED 96.7% - event 24 (one extra load) |
| 0x32FFA0 | 0x340 | (sibling) + sweep | PARKED 96.7% - event 25, the same source with message 66 / square 0x42 |
| 0x3302E0 | 0x340 | (sibling) + sweep | PARKED 96.7% - event 26, message 68 / square 0x47 |
| 0x331B60 | 0x200 | 8 + sweep | PARKED 96.8% - event 34 (schedule of one loop step) |
| 0x332030 | 0x2E0 | 5 + sweep | PARKED 95.7% - the entry (one load less at the end) |

The step-0 macro T329_MSG and the shared lessons found on the first run (bit b5 set before
the timer store `D_005BE128[0] = 0xB4`, b5 cleared before the step `++`) matched most of
the small events together.

## Parked

All five in `staging/nonmatching/tu_00329680/` with the best version, the diff class, what
was tried (each had one `tools/pragma_variants.py` run: none better) and the next idea.

- **func_0032FC60 / func_0032FFA0 / func_003302E0** (events 24-26, 0x340 each, VU0) 96.7%:
  the original reads `pl[j].sq` once and still computes the cell address twice (two
  t329_cell calls); ours reloads `pl[j].sq` after the v.x / v.y stores. A local sq makes
  MWCC share the cell address (76.9%). The vu0SubVector operands needed the pointer-local
  block (pb, pa, pd) and the compare `!(3600.0f < dist)`.
- **func_00331B60** (event 34) 96.8%: the original stores `last = 0x50` before it loads
  `list[r]` from the stack; ours loads first (registers v0 / v1 swapped there).
- **func_00332030** (the entry) 95.7%: at the end the original reads D_005BE122 again after
  the two f1D4 pointer stores; ours reuses the first read. A volatile read gives the reload
  but in the wrong place (98.9%, not kept).

## New idioms

1. **A loop over a record array inside a big block, with the block offset kept in every
   load** (0x331550 / 0x331750: `lw 0x2E48(v1)` with v1 stepped by 0x30): a pointer to the
   whole block, stepped one record at a time, read as `g->pl[0]` -
   `for (k = 0, g = T329_GAME; k < 4; k++, g = (T329Game *)((u8 *)g + sizeof(T329Pl)))
   { ... g->pl[0].money ... }` with `int k; T329Game *g; int m;` in that order. The index
   form gave 70.3% (counter and IV swapped), a `T329Pl *` IV dropped the 0x2E48 into the
   start address (96.9%), `p = &pl[k]` per step materialised `addiu t3, v1, 0x2E48` (96.9%).
2. **Callee prototype from the delay slot**: `jal func_00337ED0; addiu a1, zero, 4` means
   two parameters - with the guessed `(int k)` the 4 went to a0 and the caller's j
   register (s0) moved (91.7% -> 100%). Read the argument registers of every unknown callee.
3. **Products of a call result**: `d = call(); add = d * (expr);` keeps `mult s1, v0(d-side),
   v1`; the call inside the product swaps the operands (99.5%); for a sum of two calls the
   call inside the product is right (`(f(0) + f(1)) * ((lv + 10) * 4)`). The level as a
   `u8 lv` local is read into an s-register before the calls; the cap is
   `add < 1000 ? add : 1000` (`slti 0x3E8; beqz`), not the game's MIN `a > b ? b : a`.
4. **A dispatcher whose case 0 branch fills its delay slot from the target (`b; ld ra`)
   while the others have `b; nop`, and `daddu v0, zero, zero` in the range check's delay
   slot**: `int r = 0; switch (k) { case ...: r = f(...); break; ... } return r;` - `return
   f()` in every case gave 75.0% (180 vs 178 insns). This is the "open class" of the guide
   (case 0's `b` fills from the target) solved by the result local.
5. **A bit setter with a constant 1 that reuses the compare's register** (`addiu v1, zero, 1;
   bne s1, v1; andi v0, v1, 1`): an if / else-if chain on k, not a switch; the first arm
   folds to `daddiu v1, zero, 0x10`.
6. **`c.lt.s const, x; bc1t skip`** = `if (!(3600.0f < x))` (`!(x > 3600.0f)` gives
   `c.le.s x, const; bc1f`).

## Promotion list

- `config/units.csv` row, between `SceneMugenSel` (line 117) and `tu_00332E20` (line 118):
  `tu_00329680,c,0x329680-0x332310,0x398EA0-0x398FD0,,`
  The text range is the file map's row 338. The .rodata range starts at 0x398EA0, not at the
  map's 0x398EB0: D_00398EA0 ("%s" plus zero pad to 0x398EB0) is used only by func_00329C00
  of this unit and checks `data OK @ 0x398ea0`. That needs the file map's .rodata rows moved:
  tu_00327170 0x398E70-0x398EA0 (its jtbl_00398E70, 0x30 bytes, ends there) and tu_00329680
  0x398EA0-0x398FD0 (`tools/rodata_range.py --staging` keeps to the map's row and so offers
  only 0x398F40-0x398FD0; it lists 0x398EA0 as "outside the unit's row").
- Data in the range: 0x398EA0 "%s" (C literal, func_00329C00), 0x398EB0 / 0x398EE0 /
  0x398F00 / 0x398F20 the jump tables of the asm functions func_0032B650 / func_0032C910 /
  func_0032D360 / func_0032F1C0 (moved into their INCLUDE_ASM files by configure),
  0x398F40 jtbl of func_00331D60 (C). No .data / .sdata / .sbss / .bss of its own.
- Linkage: every function of the unit except func_00332030 is called only by the dispatcher
  func_00331D60 (and that only by func_00332030) - static candidates for
  `tools/static_scan.py`; a test with all 20 C callees static changed no score. The asm
  ones (the 12 large and the 5 parked) stay global while asm. func_00332030 stays global
  (tu_0027C110.c's func_00285EF0, declared there `int func_00332030(int sq, int j);` - same
  as here).
- Prototypes of other units' functions first written here (no conflict with any header or
  C unit): `int func_00337ED0 / func_00338910 / func_00339300(int j, int k)` (tu_00337D30,
  asm), `u32 func_00289BE0(int *sq)` (tu_00289490, asm). The others match tu_0027C110.c /
  tu_0033BE60.c / ModelSugo6.c. A header move (sugoroku.h) is optional - the board-game C
  units each declare these locally.
- Types: T329Pl / T329Game / T329Turn / T329Cell are views of tu_0027C110.c's T27Pl /
  T27Turn / T27Cell (sugoroku.h SgPl at 0x2E50 is the same record from 0x2E50); T329Obj /
  T329Blk view ModelSugo6.c's object block (SgBlk). No type conflict with the build.

## Unit boundary

- **The row before, tu_00327170 (0x327170-0x329680, 17 functions, asm): a file of its own -
  keep the text rows as the map has them.** Nothing ties the two groups: no call either way
  (every function of this row is reached only through func_00332030 <- tu_0027C110.c;
  tu_00327170's group is entered by func_00328F10, and its func_003271D0 / 003271E0 are
  called by PartsSugo6.c and SceneCharaSel.c), and they share no private data -
  tu_00327170 has its own .sdata (0x39C2A8) and .sbss (0x39C7D0-0x39C7D8), this row has none;
  the globals both read (D_005C127A, D_0038C9F0, the D_005C18xx bytes) are read by many
  board-game units. func_00328F10 and the four small functions 0x329210-0x329370 have no
  reference at all (no caller, no table word in asm/data).
- **The .rodata rows need a fix, not the text rows**: "%s" at 0x398EA0 belongs to this unit
  (only func_00329C00 uses it), so tu_00327170's .rodata is 0x398E70-0x398EA0 and this
  unit's 0x398EA0-0x398FD0. The order (tu_00327170's table, then this unit's string and
  tables) fits one file as well as two, and the 13 zero bytes after "%s" fit a 16-aligned
  jump table as well as a file start - the data cannot prove two files; the missing links
  and the separate small data say two.
- The row after, tu_00332E20 (0x332310-0x337D30, C), starts with its own static func_00332310
  (batch 145) and its .rodata at 0x398FD0, right after this unit's jtbl_00398F40 (0x90 bytes
  to 0x398FD0) - the end is clean.

## What remains

- The 12 large functions: 0x32A530 (0x800), 0x32AD30 (0x4E0), 0x32B210 (0x440, FPU),
  0x32B650 (0x12C0), 0x32C910 (0xA50), 0x32D360 (0xAF0), 0x32E8C0 (0x4C0), 0x32ED80 (0x440,
  FPU), 0x32F1C0 (0x630), 0x32F7F0 (0x470), 0x330620 (0x4B0), 0x330AD0 (0x8F0) - no
  templates were made (the budget went to the parked five). m2c drafts of all of them were
  made in the batch's scratch folder (not kept); the dispatcher case list in
  func_00331D60 says which event each one is.
- Suggested next group: promote this file (with the five parked as asm), then the large
  ones smallest first - 0x32B210 / 0x32ED80 (FPU) and 0x32F7F0, the event macros T329_MSG /
  T329_MONEY and the money clamp carry over.

## For the next review

- **Boundary decision** (`NEEDS FABLE: yes - boundary`): keep tu_00327170 and tu_00329680
  as two units (text rows unchanged); move the .rodata split to 0x398EA0 (tu_00327170
  0x398E70-0x398EA0, tu_00329680 0x398EA0-0x398FD0) so that "%s" goes with
  func_00329C00.
- Idiom 4 (the `int r = 0; ... break; return r;` dispatcher) may close the guide's open
  class "case 0's `b` fills its delay slot from the target" - worth trying on the parked
  dispatchers that have that diff.
- Idiom 2: an unknown callee's prototype guessed short moves the caller's registers; the
  delay-slot argument registers say how many parameters it has.
