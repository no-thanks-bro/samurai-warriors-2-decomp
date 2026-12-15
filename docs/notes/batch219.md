# Batch 219 (real build): the rows 0x30BFF0-0x310490 join tu_00310490's unit (now tu_0030BFF0)

## Summary

Queue item 219. (in progress - step 1 committed first)

## Step 1: the merge alone

- `config/units.csv`: `tu_0030BFF0,c,0x30BFF0-0x31D9C0,0x398410-0x3986B0,,0x39C294-0x39C298` in
  place of `tu_00310490,c,0x310490-0x31D9C0,...` (same place: after tu_00300360).
- `config/file_map.csv`: the ten `.text` rows tu_0030BFF0 .. tu_00310000 (0x30BFF0-0x310490) and
  tu_00310490 (0x310490-0x31D9C0) joined into one row tu_0030BFF0 0x30BFF0-0x31D9C0 (109 funcs);
  the data rows renamed tu_0030BFF0: `.data` 0x36DFE0-0x36E280, `.rodata` 0x398410-0x398940,
  `.sdata` 0x39C290-0x39C294 (was tu_0030D340) and 0x39C294-0x39C2A0, `.bss` 0x5EC590-0x5EC5DC
  (was tu_0030C0C0). tu_0030B0B0 stays a row of its own (batch 218, "Unit boundary").
- `config/functions.csv`: tu_name of the 109 functions 0x30BFF0-0x31D9C0 set to tu_0030BFF0.
- `git mv`: `src/tu_00310490.c` -> `src/tu_0030BFF0.c` (INCLUDE_ASM paths renamed, 31
  `INCLUDE_ASM("asm/nonmatchings/tu_0030BFF0", ...)` lines in front of func_00310490),
  `nonmatching/tu_00310490/` -> `nonmatching/tu_0030BFF0/` (func_00315430.c, its re-run line),
  `include/tu_00310490.h` -> `include/tu_0030BFF0.h` (guard renamed; StatePostBattle.c,
  StatePreBattle.c, StateShop.c and the unit include the new name). `config/symbol_addrs.txt`:
  one comment.
- configure + ninja: **sha1 OK at the first build**, progress unchanged (59.772%, 3607
  functions). `tools/check_parked.sh nonmatching/tu_0030BFF0`: func_00315430 80.9% as before.
