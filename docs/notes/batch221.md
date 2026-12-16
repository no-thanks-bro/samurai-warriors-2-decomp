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
- Committed as part 1 (d75ebb4). **Its message says "0xA70 bytes" - wrong: the 20 C functions
  are 0xAE0 bytes** (0x27B5C0-0x27C110 = 0xB50 minus func_0027BC30's 0x70).

## Step 1(b): tu_00278E50 = 0x278E50-0x27B5C0 (the file map's row)

- `config/units.csv` `tu_00278E50,c,0x278E50-0x27B5C0,0x38C260-0x38C320,,` (after
  tu_00268030, before tu_0027B5C0); configure; `tools/promote.py tu_00278E50` (14 functions,
  12 C, the giants 0x278FD0 / 0x27A620 INCLUDE_ASM); `staging/tu_00278E50.c` deleted. Harness
  `--data`: 12 / 12 MATCH, both C jump tables (0x38C260, 0x38C2E0) data OK. The `.rodata`
  range is the tool's (batch 220): jtbl_0038C2A0 of the asm func_0027A620 lies inside it and
  moves into its INCLUDE_ASM file; the three tables 0x38C150-0x38C260 of the asm func_00278FD0
  stay asm data. `.sbss` D_0039C6F4 / D_0039C6F8 extern.
- Header: `func_002B6AE0` / `func_002B6B50` / `func_002B6D50` moved from the unit's local list
  into `include/SceneStageSel.h` (beside func_002B6C40; SceneStageSel.c defines them, global).
  SceneStageSel.c 35/35, StateShop.c 39/39, guide header table row updated.
- Linkage: `tools/static_scan.py tu_00278E50` listed all 12 C functions (the state table at
  0x374300 holds them as plain words, no relocation); `tools/make_static.py` made them static
  (as StateShop.c's handlers). `tools/harness_all.py`: 126 units, 0 bad;
  `tools/check_parked.sh`: 199 OK, 0 BROKEN, every score = its header.

## Step 3: tool chore - mwcc_try.py per-compile timeout

- `tools/mwcc_try.py`: `compile_one` catches `subprocess.TimeoutExpired` (subprocess.run has
  killed the compiler) and returns a `TIMEOUT: ...` message instead of raising - before, the
  exception came out of `ThreadPoolExecutor.map` and the `--variants` run died without its
  table (batch 220's `pragma_variants.py --set all` run). A `--variants` version that times out
  prints `NAME TIMEOUT  (the compile did not finish in N s)`, the others print as usual; in the
  default / `--data` mode it is a COMPILE ERROR line with the TIMEOUT message. New option
  `--timeout SEC` (default 120, the old fixed value). Tested with `--timeout 0` (one TIMEOUT line,
  then the normal run 92.0%). `tools/pragma_variants.py`'s docstring and guide §6 (its entry)
  say so; `--timeout 60` with `--set all`.
- `tools/store_decode.py` calls `compile_one` too: a timeout there now gives "no object" instead
  of an exception (same as a compile error).
