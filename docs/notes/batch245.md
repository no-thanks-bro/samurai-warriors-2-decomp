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
