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
