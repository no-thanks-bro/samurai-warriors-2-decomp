# Batch 241 (real build): the open units' untried functions without VU0

## Summary

- Header step: `include/tu_001A1EB0.h` (new) holds one declaration of the eight stat functions
  func_001A5660 .. func_001A5C80 (`int (int ch)`, the definitions' type) and func_001A60E0;
  ScenePreBattle.c (`void` copies of four) and tu_0019D020.c (local copies of eight) include it
  now. harness_all and check_parked unchanged.
- Sweep for the `mov.s f13, f12` residual (float argument move against a callee's int argument
  loads) in parked files at 95%+: no file of that class (see below). Nothing changed.
- tu_0027C110: func_00286110 (0x780) MATCH in 4 runs; func_00288190 (0x810) parked at 99.6%,
  func_00283830 (0xD90) parked at 99.3%.
- cmnparts: func_001AF330 (0x5F0, the parts sprite) MATCH in 2 runs, func_001AEAF0 (0x700, the
  parts object set-up with the same sprite) MATCH in 1 run (one shared macro CP_SPR).

## Per function

| address | size | runs | result | what made it |
|---|---|---|---|---|
| tu_0027C110 0x286110 | 0x780 | 4 | MATCH | `.b1 != 0` in the rank loop; /12 for game length 1; the pad loop with its own counter k, trig declared last; `u64` money clamp to 9999999 (StatePostBattle.c's twin) |
| tu_0027C110 0x288190 | 0x810 | 6 + pragma sweep | parked 99.6% | int / u32 cell inlines (no CSE across the two selections), `n = 0` after the size test, block-local double store |
| tu_0027C110 0x283830 | 0xD90 | 6 + pragma sweep | parked 99.3% | own labels D_005C1287 / D_005C1289; flag bit, index, flag bit order; b5 before the timer at the event ends; a block with its own o / t in event 2 |
| cmnparts 0x1AF330 | 0x5F0 | 2 | MATCH | func_001B0E20's y scaling (`* 640 / 480 * 448 / 512`) and divisor form as twins; the two constant UV words stored before both XYZ words (83.6% with packet order) |
| cmnparts 0x1AEAF0 | 0x700 | 1 | MATCH | 0x1AF330's sprite macro after two func_00104560 calls and func_00105910 with the 64-bit GIF tag constant chosen by g |

## Parked

- nonmatching/tu_0027C110/func_00288190.c: 99.6% (4 bad) - delay-slot fill of the first
  direction loop's `blez` (orig `k = 0`, ours the `out[0] = 0x50` store). Scheduling class.
- nonmatching/tu_0027C110/func_00283830.c: 99.3% (10 bad) - step 3's head: the b1 store of
  D_005C1287 after the money load (orig before) and the `D_005BE140 + j * 0x30` addu two slots
  earlier; one addu of step 0x18 likewise. Scheduling class.

## The `mov.s f13, f12` sweep (queue step 2)

`tools/scan_parked.py 'mov\.s' --also jal --max-bad 12` over all parked files, then
`'mov\.s|mfc1|mtc1|lwc1 +\$f1[2-9]' --max-bad 60` over the 81 parked files at 95%+: the only
hit is cmnparts func_001AFF60, whose residual is the delay-slot fill of `mov.s f21, f13` (a
callee-saved copy) against `daddu a2, s3` around `jal func_001AF990` - not a float argument on
the wrong side of int argument loads. The case the class was named after (PartsSugo6 0x291D20,
`mov.s f13, f12` before two func_0028CF00 calls) cannot be fixed this way: func_0028CF00 is a
matched static definition in PartsSugo6.c, `(int, s16 *, s16 *, u8 *, f32 sx, f32 sy, int b,
int c)`, its floats already before the trailing ints. No change made.

## New idioms

In docs/decomp_guide.md §6 ("The board game's end, neighbours and events, tu_0027C110"):
int / u32 inline pair against cross-selection CSE; `n = 0` after the test; block-local double
store; `!= 0` on a bitfield test in a search loop; pad-loop counter and trig declaration order;
flag bit / index / flag bit order with the labels inside the turn block as own externs; a block
local to free a callee-saved register.

## Header changes

- include/tu_001A1EB0.h (new): `int func_001A5660 .. func_001A5C80(int ch)`,
  `int func_001A60E0(int c)`. Included by tu_001A1EB0.c, ScenePreBattle.c, tu_0019D020.c,
  tu_0027C110.c. tu_0030BFF0.c (harness lane's file, not touched) still declares
  `int func_001A5660(int ch)` itself (same type).
- src/tu_0027C110.c: T27Cell's `pad7[7]` is now `link[3]` / `fA` / `padB[3]`; T27Turn's
  `pad06` is `f06` (game length); new externs D_005C1287 (SgBits) / D_005C1289, the message
  pointers D_0039649C / A0 / A4 and D_00396554 .. D_003965C8, D_004E0BF4, D_004E5724;
  T27_CLAMP, t27_rand / t27_roll (copies of tu_00289490.c's t289_rand / t289_roll);
  `#include "macros.h"` (SPR). func_00286110 is static now (only caller func_00286D40).

## What remains per unit

- cmnparts (34 of 40 C): asm func_001AF1F0 (glyph set-up), func_001B04F0, func_001B1B30;
  parked func_001AF990 (83.2%), func_001AFF60 (97.5%), func_001B0150 (90.8%). static_scan
  proposed func_001B2820, but static it gets inlined into func_001B2840 (frame 0x50 -> 0x30):
  left global (it is in cmnparts.h too).

- tu_0027C110 (83 of 97 C): asm func_0027C110, 0x27CBB0, 0x27DF30, 0x27EBA0, 0x27FCE0 (FPU,
  queue step 4), 0x281420, 0x281FD0, 0x287030; parked 0x280520, 0x280960, 0x283830, 0x284FB0,
  0x285670, 0x288190.

## Where stopped

(filled in at the end of the batch)

## For the next review

- func_00288190: the pragma sweep ran after the 6-run cap (one extra run, the brief's last try).
  Same for func_00283830.
