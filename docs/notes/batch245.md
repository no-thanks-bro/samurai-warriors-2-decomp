# Batch 245 (real build): promote the four staging files of batch 246

## Summary

Queue item 245, in the item's order (a commit after each promotion).

- **saveload.c** joins the row tu_0031FBB0: the four SaveLoad.f94 callbacks
  (func_0031FBB0 / FBE0 / FC10 / FC20) at the top of `src/saveload.c`, the unit's text range
  0x31FBB0-0x323850 (data columns as they were). 41 of 42 C (func_003205E0 still parked).
  sha1 OK at the first build.

## Tool steps (item 6, from batch 243's notes)

- `tools/promote.py`: the NON-MATCHING comment is written in the short form of the src files,
  `/* func_X: NON-MATCHING (84.7%[, <why>]), best attempt in nonmatching/<Unit>/func_X.c */`
  (function `short_why`: the staging path and the doubled parentheses dropped, the score
  first, "best" dropped). The diff class is still added by hand from the parked file's header.
- `tools/static_scan.py`: `staging/*.c` only with `--staging`. Without it nothing is lost: a
  staging unit's functions are still asm in the build, so their calls are in the asm index.
- `tools/rodata_range.py --staging`: the cause of "no .rodata" for tu_0031DDD0 was the text
  range, not the jump table: the tool took the range from the file map's row named like the
  file (tu_0031DDD0, 0x31DDD0-0x31DFC0, the first of four rows), so func_0031EB60 (row
  tu_0031E7F0) counted as another unit's function and its jump table was left out. Now a
  staging file whose tags reach past its row gets the range of all the rows the tags cover:
  `tu_0031DDD0: rodata 0x398BA0-0x398BC0 ... jtbl_00398BA0 ok used by func_0031EB60` - the
  range `mwcc_try.py --data` reports.

## Promotion 1: tu_0031FBB0 joins saveload.c

- `config/units.csv`: `saveload,c,0x31FBB0-0x323850,0x398D20-0x398E00,,` (was 0x31FC30-).
- `config/file_map.csv`: the `.text` rows tu_0031FBB0 + saveload.c are one row
  (0x31FBB0-0x323850, evidence column says why); `config/functions.csv`: the four functions'
  tu_name is `saveload.c`.
- `src/saveload.c`: the four definitions directly above func_0031FC30, on the unit's own
  `SaveLoad *` (the staging file's `T31FBSl` was a view of the same 0x98 block); the four old
  prototypes (`void func_0031FBB0();` ... `void func_0031FC20(void);`) dropped - the
  definitions stand above their users (func_00320D20, func_00321440, func_00323280 store
  their addresses in `s->f94`). `#include "tu_001A1EB0.h"` for func_001A60E0 (same type as
  the staging file's local line); D_004E18C5 is types.h's.
- `mwcc_try.py --data`: 41/41, no `LABELS:`; `ninja` sha1 OK; `tools/static_scan.py
  saveload`: no candidate (the four have their address taken).

## Promotion 2: tu_0031DDD0 (one unit of four rows)

- `config/units.csv`: `tu_0031DDD0,c,0x31DDD0-0x31EF00,0x398BA0-0x398BC0,,` after
  BriefingCmnParts. `config/file_map.csv`: the four `.text` rows tu_0031DDD0 / tu_0031DFC0 /
  tu_0031E250 / tu_0031E7F0 are one row, the `.rodata` row 0x398BA0-0x398BC0 (the jump table)
  is named tu_0031DDD0; `config/functions.csv`: tu_name of the nine functions of the three
  later rows is tu_0031DDD0.
- configure + `tools/promote.py tu_0031DDD0`: 14/14 C, `--data` 14/14 with
  `.rodata size 0x20 @ 0x398ba0 OK`, no `LABELS:`; **sha1 OK at the first build** (the join and
  the jump table from C directly). The row markers of the staging file stay in the source.
- `tools/static_scan.py tu_0031DDD0` (staging file deleted first): no candidate besides the
  already static func_0031E250 (all others have callers in other units).
- **Header** `include/tu_0031DDD0.h` (new) with the 13 globals and the incomplete
  `typedef struct TddRec TddRec` (the unit's view of the sc_ubase record is `struct TddRec {..}`
  now). First try with the definitions' types as they were: two units changed -
  tu_00245B90's func_00246080 79.6% (its `u8 side` copy of func_0031E7F0 gives the caller's
  `andi`; the definition said `int a`) and tu_002E9440's func_002EB920 94.0% (two extra `andi`
  after the calls of func_0031DE70, whose definition said `u16`). Both definitions take the
  callers' widths with the same code: `int func_0031DE70` (the `lhu` zero-extends anyway) and
  `u8 a` in func_0031E7F0 (only stored with `sb`; no `andi` at the entry). Then
  `tools/harness_all.py` 163 units bad 0 and `tools/check_parked.sh` identical to the run
  before (226 files): kept. The seven users dropped their local copies (tu_002E9440.c,
  SeManager.c, StateBattle.c, sc_ctrl.c, tu_00245B90.c, tu_00343F40.c); sc_ctrl.c casts
  `(TddRec *)inf`, tu_00245B90.c `(TddRec *)r` (same code). SeManager's standalone parked
  func_00245190.c keeps its own `u32` copies.
- `ev_config.h` got the 13 ev_config prototypes the staging file had copied from the
  definitions (only tu_0031DDD0.c calls them; ev_config.c includes the header and dropped its
  local copies of func_00217670 / func_00217980 / func_00216C50), `sc_ctrl.h` got
  `void func_00182770(int a)`. `TddEv` stays the unit's local view of ev_config.c's state (the
  decision). harness_all / check_parked unchanged again; `ninja` sha1 OK.

## Promotion 3: tu_0031EF00

- `config/units.csv`: `tu_0031EF00,c,0x31EF00-0x31FBB0,,,` (data columns empty: D_00398BC0 is
  func_0031F0A0's and stays asm data). configure + `tools/promote.py tu_0031EF00` (the new short
  NON-MATCHING comment, the diff class added by hand): 6 of 9 C, func_0031F300 parked,
  func_0031F0A0 / func_0031F7A0 `INCLUDE_ASM`. `--data` 6/6, no `LABELS:`; sha1 OK at the first
  build.
- `staging/nonmatching/tu_0031EF00/func_0031F300.c` -> `nonmatching/tu_0031EF00/` (a variants
  file; header and re-run line now against `src/tu_0031EF00.c`): check_parked 77.7% as before.
- `tools/static_scan.py tu_0031EF00`: four candidates (func_0031EF00, func_0031F290,
  func_0031F5B0, func_0031F640) - **not applied**: the decision says all functions global for
  now (func_0031EF00 is called by the two asm functions func_0031F300 / func_0031F7A0 of the
  unit, which would link to a static too - a later batch can try it when 0x31F300 is retried).
- Guide §6: the block "The battle event glue and special objects before saveload.c" (batch
  246's idioms, plus the header-width rule of promotion 2).

## Promotion 4: tu_0031D9C0 becomes the tail of tu_0030BFF0.c

- `config/units.csv`: `tu_0030BFF0,c,0x30BFF0-0x31DD00,...` (data columns as they were).
  `config/file_map.csv`: the `.text` row tu_0031D9C0 joined tu_0030BFF0's row (111 funcs), the
  `.rodata` row 0x398940-0x398B80 (the icon table D_00398940) is named tu_0030BFF0 now (asm data
  while func_0031D9C0 is asm); `config/functions.csv`: tu_name of func_0031D9C0 / func_0031DC50
  is tu_0030BFF0.
- configure warned that the two functions lie in tu_0030BFF0 without lines in the file; they
  went to the end of `src/tu_0030BFF0.c` by hand (promote.py works on a fresh skeleton only): a
  prototype and the NON-MATCHING comment + `INCLUDE_ASM` of func_0031D9C0, then func_0031DC50
  (the staging file's text, `T31D_*` macros not needed there - they are only in the parked
  body, which now uses the file's `T315_*`). `--data` 108/108; sha1 OK at the first build.
- The parked `func_0031D9C0.c` moved to `nonmatching/tu_0030BFF0/` (a variants file: its head
  got the icon record `T31DIcon` and `extern const T31DIcon D_00398940[]`, the body the file's
  `T315_*` macros; header and re-run line against `src/tu_0030BFF0.c`): 84.7% as before.
- **types.h's `u8 alpha` (the decision's test)**: with `int alpha` in types.h and without
  tu_0030BFF0.c's `#define` rename, two units change - SceneCharaSel func_002AB6A0 97.5% (the
  batch 77 reason) and tu_002BBF00 func_002C1E50 72.0%. So types.h keeps `u8 alpha` and
  tu_0030BFF0.c keeps its `#define func_0031DC50 t315_func_0031DC50_u8` trick (the definition's
  own `int` prototype after the `#undef`). Reverted; harness_all 164 units bad 0.
- `tools/static_scan.py tu_0030BFF0`: only func_00312030, which stays global (batch 213: static
  gives func_00312670 84.2%). func_0031DC50 has callers in nine units; func_0031D9C0 is asm.

## Item 7: func_0031F0A0 (tu_0031EF00) MATCH

- 0x1F0, the 0x23B object's step: while its character stands still, once flag 0x10000 (the
  unit's f84 bit 1, func_0020DA00); then on the unit's flag 0x40000 func_0020D9E0, sound 0x219
  (func_002EB0E0 with the entry index `e - D_004F5940`), a random point of the table
  D_00398BC0 (x of one random record, z of another; the LCG on SPR 0x15C), func_001914B0 to a
  world point, the direction to the character's position with y = 0, vu0Normalize, the effect
  func_00303D30(D_0039C4F0 + 0xB50, &pos, &dir, 3.0f) gets the unit's f79 in its f96, 0xB4
  frames of rest.
- 4 compile runs (`gen_variants.py`, 6 + 12 versions): the declaration order of the locals
  (stack slots: d 0x20, pos 0x30, xz 0x48 = `TefXZ xz; QVec pos; QVec d;`), and two misses:
  - the table's `.z`: a direct `D_00398BC0[n].z` folds the +4 into a second `%lo`; the original
    keeps one base and `lwc1 4(v0)` - a **cast view** `((const TefPt *)(const u8 *)D_00398BC0)[n]`
    (the "cast view keeps the offset in the displacement" rule of the game state);
  - the second seed: the original computes it from the first seed's register before the stack
    store of x; `xz.p.x = ..; xz.p.z = ..;` stores x first and reloads the seed (the store may
    alias the SPR word). Holding x in a local over the second random value matched:
    `f32 x = T(rand() % 10).x; xz.p.z = T(rand() % 10).z; xz.p.x = x;`.
- New in src/tu_0031EF00.c: `TefU.f79`, the view `TefFx` (Eff's s16 f96) and the local
  prototype of func_00303D30 (tu_00300360.c defines it on `Eff *` / `T302Fx *`), `TefPt` +
  `extern const TefPt D_00398BC0[10]` (asm data: the rodata column stays empty), `extern TefE
  D_004F5940[]`, `tu_002E9440.h` for func_002EB0E0, the inline `tef_rand` (sc_ctrl.c's
  sc_rand). tu_0031EF00 7 of 9 C. `tools/static_scan.py tu_0031EF00`: five candidates now -
  left global, as decided.
