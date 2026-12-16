# Batch 221 (real build): promote the units of batch 220 (tu_0027B5C0, tu_00278E50)

## Summary

(in progress)

## Step 1(a): tu_0027B5C0 = 0x27B5C0-0x27C110

- The row change alone first: `config/file_map.csv` - the `.text` rows tu_0027B5C0
  (0x27B5C0-0x27C0C0) and tu_0027C0C0 (0x27C0C0-0x27C110) joined into one row tu_0027B5C0
  0x27B5C0-0x27C110 (21 funcs), the `.data` rows 0x36C820-0x36C990 / 0x36C990-0x36C9B0 into
  one row tu_0027B5C0 0x36C820-0x36C9B0; `config/functions.csv`: func_0027C0C0's tu_name
  tu_0027B5C0. configure + ninja: **sha1 OK**, progress unchanged (60.678%, 3642 functions).
- Then the C: `config/units.csv` `tu_0027B5C0,c,0x27B5C0-0x27C110,,,` (before tu_0027C110),
  configure, `tools/promote.py tu_0027B5C0` (21 functions, 20 C, func_0027BC30 parked),
  `staging/nonmatching/tu_0027B5C0/func_0027BC30.c` -> `nonmatching/tu_0027B5C0/` (header now
  says "against src/tu_0027B5C0.c"; `tools/check_parked.sh`: 92.0% as its header),
  `staging/tu_0027B5C0.c` deleted. Harness `--data`: 20 / 20 MATCH.
- No `.rodata`; `.data` D_0036C820 / D_0036C990 and `.sbss` D_0039C700 / D_0039C708 stay
  extern (batch 220's promotion list). `tools/static_scan.py tu_0027B5C0`: 13 global, 7 static
  (the seven of batch 220), no further candidates (the eight handlers are words of the asm
  table D_0036C990; five functions are called by tu_001DEA00.c, 0x27C0C0 is a word of
  tu_001DEA00's D_00368FD0).
- No header: tu_001DEA00.c keeps its local declarations (its own view `TdeScr *`; its
  func_0027B860 copy says `int k`, the definition `u16 k` - no conflict while each unit keeps
  its own).
