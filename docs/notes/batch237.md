# Batch 237 (real build): batch 238's units promoted, then large functions

## Summary

- **Part 1: batch 238's four units promoted** (38 functions, 34 C, 3 parked, 1 untried) by the
  main session's decision: tu_0019AD10 (7 / 7 C, `.rodata` / `.data` / `.sdata` from C),
  tu_0019BA20 (8 / 10 C, `.rodata` 0x377B80-0x377BA0), tu_0019CBE0 (6 / 6 C) and **tu_0019D020**
  (0x19D020-0x19E2E0 = the file-map rows tu_0019D020 + tu_0019D310 joined, 13 / 15 C, `.rodata`
  0x377BA0-0x377BC0). **sha1 OK at the first build.**

## Part 1: the promotion

- `config/file_map.csv`: the two `.text` rows 0x19D020-0x19D310 / 0x19D310-0x19E2E0 joined into
  one tu_0019D020 row (15 funcs); `config/functions.csv`: tu_name of 0x19D310-0x19DA50 =
  tu_0019D020 (9). Then `tools/rodata_range.py --staging` gave exactly the decided ranges
  (AD10 0x377B00-0x377B80, BA20 0x377B80-0x377BA0, CBE0 none, D020 0x377BA0-0x377BC0 with all
  three strings `ok`).
- `config/units.csv`, after sc_ubase:
  ```
  tu_0019AD10,c,0x19AD10-0x19BA20,0x377B00-0x377B80,0x363270-0x3632A0,0x39BF90-0x39BFA8
  tu_0019BA20,c,0x19BA20-0x19CBE0,0x377B80-0x377BA0,,
  tu_0019CBE0,c,0x19CBE0-0x19D020,,,
  tu_0019D020,c,0x19D020-0x19E2E0,0x377BA0-0x377BC0,,
  ```
- configure, `tools/promote.py` for each (7 / 8 + 2 / 6 / 13 + 2), the three parked files
  `staging/nonmatching/<Unit>/` -> `nonmatching/<Unit>/` (re-run lines now name `src/` and
  `nonmatching/`), `--data` on the four units: every function MATCH, every data item OK
  (AD10: 2 `.data` + 3 `.sdata` + 2 jump tables; BA20: 1 jump table; D020: 3 strings).
  `ninja`: **sha1 OK at the first build**. The four staging files are deleted.
- `tools/static_scan.py`: 0 candidates in all four (AD10 6 static, BA20 5 static already).
- `harness_all`: units 150, bad 0, no LABEL line. `check_parked`: 215 files, OK 215 (MATCH 2 -
  the two Stage standalone ones, as before), the three moved files at their staging scores.
- Idioms of batch 238 copied into guide §6 ("The unit-name / placement rows 0x19AD10-0x19E2E0").
- tu_0019E2E0 stays a row of its own (decision).

## Part 2: one declaration of the unit's functions (`include/tu_0019D020.h`)

- New header `include/tu_0019D020.h` (15 prototypes, the definitions' types; types.h includes
  it at the top, as it does tu_00100DE0.h, so the unit's own definitions are checked against
  it). types.h's five lines (func_0019D120 / D260 / D310 / D340 / DA50) are comments now.
- **func_0019D1E0 / func_0019D220 are `u16 (int i)`** (the item's point): SceneTitle.c's `u8 i`
  copies are gone; its calls pass the u8 members `s.fA` / `s.fB` (lbu) - same code.
- Dropped local copies (17 in 11 units): sc_ctrl.c (D020 `void (u8 *, ..)`, D730 `void`),
  ItemModel.c (D730 `void`), PartsSugo6.c (D0B0 `void (void *, int)`), ScenePreBattle.c (D370),
  SceneTitle.c (D0B0 / D410 / D4B0 with `void *` / `u8`, D220 / D1E0 `u8`), tu_0016B1C0.c (D650),
  tu_001A1EB0.c (D550 / D650), tu_00245B90.c (D020 `void (u8 *, ..)`), tu_002C2160.c (D220 /
  D1E0 / D370), tu_002F9D10.c (D370 / D220 / D1E0), tu_00329680.c (D0B0 `void *buf`).
- MWCC refuses `u8[N]` for a `char *` parameter ("illegal implicit conversion"): 15 calls cast
  `(char *)` (sc_ctrl.c 2, tu_00245B90.c 8, SceneTitle.c 3, PartsSugo6.c 1, and the parked
  nonmatching/tu_00245B90/func_00247FA0.c 1).
- func_0019D730 is declared `int` (the asm returns the stored total in v0; its callers ignore it).
- `harness_all`: units 150, bad 0; `check_parked`: 215 files, every score as before.
