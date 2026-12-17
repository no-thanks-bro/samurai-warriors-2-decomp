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
