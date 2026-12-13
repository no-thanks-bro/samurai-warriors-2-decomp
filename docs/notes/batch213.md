# Batch 213 (real build): the rows 0x310490-0x313FD0 join tu_00313FD0's unit (now tu_00310490)

## Summary

Queue item 213 (in progress).

## Step 1: the merge alone

- `config/units.csv`: `tu_00310490,c,0x310490-0x31D9C0,0x398670-0x3986B0,,` in place of
  `tu_00313FD0,c,0x313FD0-0x31D9C0,0x398670-0x3986B0,,` (between tu_00300360 and
  BriefingCmnParts).
- `config/file_map.csv`: the `.text` rows tu_00310490 (0x310490-0x312030), tu_00312030,
  tu_003126C0, tu_00312BE0 and tu_00313FD0 (0x313FD0-0x31D9C0) joined into one row tu_00310490
  0x310490-0x31D9C0 (78 funcs); the `.rodata` rows 0x398410-0x3985F0 (tu_00310490) and
  0x3985F0-0x398940 (tu_00313FD0) joined as tu_00310490 0x398410-0x398940; the `.data` row
  0x36DFE0-0x36E280 and the `.sdata` row 0x39C294-0x39C2A0 (was tu_003126C0) renamed
  tu_00310490.
- `config/functions.csv`: tu_name of the 78 functions 0x310490-0x31D9C0 set to tu_00310490.
- `src/tu_00313FD0.c` -> `src/tu_00310490.c` (git mv), the INCLUDE_ASM paths renamed, 27
  `INCLUDE_ASM("asm/nonmatchings/tu_00310490", ...)` lines in front of func_00313FD0;
  `nonmatching/tu_00313FD0/` -> `nonmatching/tu_00310490/` (func_00315430.c, its re-run line).
- configure + ninja: sha1 OK at the first build, progress unchanged (57.666%, 3521 functions).
