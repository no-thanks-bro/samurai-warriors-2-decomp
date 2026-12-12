# Batch 181 (real build): tu_0033BE60 promoted, then tu_002081B0 and tu_002ECBE0

## Summary

- Step 1: the `.bss` rows of the file map corrected first (alone: sha1 OK, 47.547% unchanged);
  `staging/tu_0033BE60.c` (batch 180) promoted as a new C unit, 17 of 23 C (+17 functions,
  0x3000 bytes), sha1 OK at the first build (47.818%, 3155 functions); func_00289970 /
  func_0028AD50 got one shared declaration in sugoroku.h; six same-unit callees static.
- (in progress)

## Step 1: tu_0033BE60

### The file map's `.bss` rows (the main session's decision), alone first

- `0x5EC810-0x5F2B32 tu_00332E20` -> `0x5EC810-0x5F2B30`.
- `0x5F2B32-0x5F3150 tu_0033BE60` -> `0x5F2B30-0x5F2C50` (the T33Ai block D_005F2B30, 0x120
  bytes, and D_005F2C44 of func_0033EB00).
- New row `0x5F2C50-0x5F3150 unknown_005F2C50`: batch 180's notes name no owner. D_005F2C50
  (the only label in it, 0x500 bytes) is used by tu_00212E40 (func_002158E0 / 5B50 / 66E0),
  tu_00341980 (func_00341980) and tu_00341D40 (func_00341D40 / 1F40); by the `.bss` order
  (text order: tu_0033BE60 0x5F2B30 ... RelayCamera 0x5F3150) the owner is tu_00341980 or
  tu_00341D40 - for the from-scratch batch of those rows to settle.
- configure only reads the `.text` rows, so this is bookkeeping: configure + `ninja` sha1 OK,
  progress 47.547% unchanged.

### The promotion

- `config/units.csv` after tu_00332E20: `tu_0033BE60,c,0x33BE60-0x33F050,,,`
  (`tools/rodata_range.py --staging`: no `.rodata`; all data extern).
- configure, `tools/promote.py tu_0033BE60`: 23 functions, 17 C, 6 INCLUDE_ASM (parked
  func_0033C5A0 / C8C0 / D680 / E6E0; unwritten func_0033DA40 / EB00).
- `git mv` of the four parked files to `nonmatching/tu_0033BE60/`, check lines pointing at
  `src/`; `tools/check_parked.sh`: 98.5 / 98.5 / 74.5 / 98.1%, as their headers say.
- `mwcc_try.py --data` 17/17 MATCH; `ninja` sha1 OK at the first build: **47.818%, 3155
  functions (+17)**. `staging/tu_0033BE60.c` deleted.

### Prototypes

- **func_00289970** (tu_00289490, asm) returns the place of player j in the rank order it
  writes (the asm: `v0` = the index of a0 in a1[0..3], 4 when a0 >= 4). PartsSugo6.c and
  tu_0027C110.c had `void func_00289970(int n, int *out)` (they drop the result); now one
  declaration `int func_00289970(int j, int *ord)` in `include/sugoroku.h` (all three units
  include it), the three local copies dropped.
- **func_0028AD50** (tu_00289F90, asm): `u32 func_0028AD50(void)` moved to sugoroku.h too
  (only tu_0033BE60 calls it from C).
- `tools/harness_all.py`: 100 units clean; `tools/check_parked.sh`: all 168 parked scores
  unchanged.

### Linkage (step 3 for this unit)

`tools/static_scan.py tu_0033BE60`: nine functions without a user outside the unit (BEB0,
BF40, BFB0, C020, C250, C2D0, C320, C400, CBE0). All nine static: func_0033C1F0 30.4%,
func_0033C400 72.8%, func_0033CBE0 75.1%. One at a time: func_0033BEB0 static breaks
func_0033C1F0 (its caller), func_0033C2D0 static breaks func_0033C400; the other seven alone
are fine, but together func_0033CBE0 drops to 98.2% - leave-one-out: it is the pair BF40 +
BFB0 (either alone static is fine). Kept: **BF40, C020, C250, C320, C400, CBE0 static**;
BEB0, C2D0, BFB0 global (a comment in the unit says why). The four parked scores do not move
with either choice of the pair.
