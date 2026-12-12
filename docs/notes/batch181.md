# Batch 181 (real build): tu_0033BE60 promoted, then tu_002081B0 and tu_002ECBE0

## Summary

- Step 1: the `.bss` rows of the file map corrected first (alone: sha1 OK, 47.547% unchanged);
  `staging/tu_0033BE60.c` (batch 180) promoted as a new C unit, 17 of 23 C (+17 functions,
  0x3000 bytes), sha1 OK at the first build (47.818%, 3155 functions); func_00289970 /
  func_0028AD50 got one shared declaration in sugoroku.h; six same-unit callees static.
- Step 2: `staging/tu_002081B0.c` and `staging/tu_002ECBE0.c` (batch 182) promoted as two new
  C units, 11 of 11 and 6 of 6 (+17 functions, 0x10B0 bytes), sha1 OK at the first build
  (47.964%, 3172 functions); two new headers `include/tu_002081B0.h` / `include/tu_002ECBE0.h`
  replace eight callers' local copies; tu_00212E40.h keeps its `int` returns (u8 breaks six
  functions).
- Step 4 (tu_0033BE60's remaining functions): **func_0033EB00 MATCH** (0x550, written from
  scratch, 8 runs) and **func_0033E6E0 MATCH** (parked 98.1%, 1 run: the k >= 4 branch falls
  through to the one `return 0` at the end); the unit's `.data` row 0x36E7E0-0x36E800 (the five
  floats of func_0033E6E0) now comes from the C object. **48.073%, 3174 functions**, 19 of 23
  C. func_0033D680 74.5% -> 98.7% (parked, one register pair left), func_0033DA40 (0x710,
  from scratch) parked at 88.5% (12 runs).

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

## Step 2: tu_002081B0 and tu_002ECBE0

### The promotion

- `config/units.csv`: `tu_002081B0,c,0x2081B0-0x208760,,,` after tu_00204B00 and
  `tu_002ECBE0,c,0x2ECBE0-0x2ED2E0,,,` between tu_002EC250 and tu_002ED2E0 (no `.rodata` -
  `tools/rodata_range.py --staging` for both; the `.sbss` / `.bss` of tu_002ECBE0 stay extern;
  no boundary change, batch 182's "Unit boundary").
- One configure, `tools/promote.py` for each: 11 functions, 11 C; 6 functions, 6 C (the macro
  `T2EC_DRAW` with a `//@` tag above each of its two invocations went through promote.py
  unchanged). `mwcc_try.py --data` 11/11 and 6/6; `ninja` sha1 OK at the first build:
  **47.964%, 3172 functions (+17)**. Both staging files deleted.

### Prototypes and headers

- **func_002081B0 / 81D0 / 81F0 / 82B0**: types.h already has the definitions' types (`u8 (int
  id, int k)`, `int (u16)`, `void *(u16)`, `u16 *(u16 *)`) - nothing to change. The two caller
  views stay: tu_00332E20.c's guarded `u8 func_002081B0(u16 id, int k)` (T_2081B0_U16; its
  callers pass a u16 unmasked) and tu_0024EDC0.c's renamed `int id` views of 81D0 / 81F0.
- **func_00208310 / func_00208340**: `include/tu_00212E40.h` says `int (T212Ent *e, u8 v)`, the
  definitions `u8 (u16 *e, u8 v)`. Tried `u8` in the header: tu_00211C00.c func_00211EC0 /
  func_002124A0 / func_00212950 (98.4 / 94.7 / 89.8%) and tu_00212E40.c func_00214840 /
  func_00214970 / func_00215780 (88.0 / 95.6 / 81.1%) break - their originals compare the
  result without the `andi`. Reverted: the header keeps `int` (a caller view; the callee's
  code cannot tell the two apart).
- **New `include/tu_002081B0.h`** (the rest, with the definitions' types): func_00208210 /
  8260 `int (int id)`, func_002082E0 / 8310 / 8340 `u8 (u16 *e, u8 v)`, func_00208390 `void
  (void *m, u16 *e)`, func_002084D0 `void (Obj70 *o, f32 f)`. Local copies dropped in
  StgTexture.c (8260, 82E0 / 8310 / 8340, and `extern void func_00208390(StMat *m, ...)`),
  tu_00196E60.c (8210), tu_00204B00.c (8390), tu_00300360.c (8390, 84D0), tu_00332E20.c
  (84D0), tu_0024EDC0.c (84D0). A file that includes tu_00212E40.h must not include it (the
  two `int` / `u8` copies of 8310 / 8340 would clash) - said in tu_002081B0.h's comment.
- **New `include/tu_002ECBE0.h`**: `void func_002ECBE0(void)`, `int func_002ECC40(u8 k, void
  *m)`, `void func_002ECD50(u32 idx)`, `void func_002ECDB0(u32 idx, void *m)`, `u32
  *func_002ECEE0 / ED0E0(u32 *p, void *v, u32 idx, f32 f)`. effect.c dropped its five copies
  (`int idx`, `FxView *v`, `Fx50 *v`), tu_00257480.c its four (`int idx`): same code.
- After the moves: `tools/harness_all.py` 102 units clean, `tools/check_parked.sh` all 168
  parked scores unchanged, `ninja` sha1 OK. Guide headers table: the two new headers and the
  sugoroku.h line.

### Linkage (step 3 for these units)

`tools/static_scan.py tu_002081B0 tu_002ECBE0`: no candidates - every function has a caller in
another unit (batch 182's notes said so too).

## Step 4: tu_0033BE60's remaining functions

| function | size | result | runs | what decided it |
| --- | --- | --- | --- | --- |
| func_0033EB00 | 0x550 | MATCH | 8 | see below |
| func_0033E6E0 | 0x420 | MATCH (was 98.1%) | 1 | the shared `return 0` |
| func_0033D680 | 0x3C0 | 98.7% (was 74.5%), parked | 7 | route loop `[(u32)k]`, a late local |
| func_0033DA40 | 0x710 | 88.5%, parked | 12 | see below |

### func_0033EB00 (the computer's move step), MATCH

The step of tu_0027C110.c's event machine for a computer player (the human's are its
func_00285C70 / 00285E50, the model for the shape): throw, plan (func_0033CBE0), walk one square
per 10 frames, plan the next leg at a planned square with steps left, then the square's event.
59.3% at the first run; what each step gave:

- The camera target copied with `vu0CopyVector(&D_005C1550, &v)` from a stack `QVec v`
  (59% -> 86.7%): written as a member copy MWCC kept v in registers; the copy's inline asm
  also makes every later access recompute its address (the original does).
- The 8-byte extern block `D_005C5C30` (two object pointers) went gp-relative: declare it with
  its full size (`u8 pad08[0x1F0 - 8]`).
- `else if ((u8)(f114 + f115) < D_005BE12A[0]) { f115 += f114; f114 = 0; ... }` (89.3%).
- The board position through an inline `t33_pos(&v, *q, D_005C127A.size)` whose two cell
  selections take an `int` and a `u32` square (two `int` ones are merged by MWCC: 87.5%), q
  (the pointer to the square byte) declared first: saved registers s2 / s1 / s0 = q / j / s
  (95.5%).
- The two step counters as members of the unit's block, `D_005F2B30.f114` / `.f115` (the
  labels say D_005F2C44 / D_005F2C45): stores to them keep the later load of
  `D_005F2B30.pl[j].next` below them (96.4%).
- The board size as the inline's last parameter (MATCH): as a parameter before the square, or
  read inside the inline, the size byte and the square swap registers (a0 / a1).

### func_0033E6E0, MATCH

Batch 180's best attempt with one change: the `k >= 4` branch ends with `if (roll < p) return 1;`
and the rest of the function sits in the `else`, so both paths share the function's last
`return 0;` (with its own `return 0;` MWCC if-converts the branch to `sltu v0`). Its five floats
(`f32 tbl[5]` initializer, `.data` 0x36E7E0, 0x14 bytes + padding) are now the C object's:
`config/units.csv` data column `0x36E7E0-0x36E800` (the file map's row); `ninja` sha1 OK.

### func_0033D680 (parked, 98.7%)

The route loop over `T33_GAME->f30EA[k]` (the sum of func_00288C90 over a route of
func_00288B30): the original indexes `D_005BE140 + k` afresh in each pass. **An `int` counter
with a `(u32)` index, `f30EA[(u32)k]`**, keeps MWCC from strength-reducing it (74.5% -> 84.5% with
a block-local `u32 r` and `f30EA[(int)r]`, 90.4% with `[(u32)k]` and the order bi, best, k, s,
bj - the original shares the register of k between the route loop and the third part). The third
and fourth parts keep their best distance in a separate local declared last (the original
numbers it after the hoisted f24 pointer): 98.7%. Left: in the "own a square of the three" loop
the address of `SG_GAME->pl[j].f11[k]` and the load of `sq[i]` have each other's registers
(a0 / a1); operand order, nested if, casts and other spellings did not move it.

### func_0033DA40 (parked, 88.5%)

The computer's choice of a square to buy (caller func_0032D360), five fallbacks over the
reachable squares (func_0028A060). Found (in order of gain): the route loop as in D680
(54% -> 55%), the money test written inside the loop (the hoisted `&pl[j]` is spilled with `sq`
at 0xA0, 72.7%), the first loop's best index its own local (spilled at 0xBC, 76.7%), the
price division computed again at each use - two forms that MWCC does not merge,
`t33_p3i(price)` (an `int` parameter) and `(u32)price / 3`, a third `(u32)(int)(u32)price / 3`
(a `u32` / `s16` parameter or `long` do not help: `long` is 64-bit here and calls
`__udivdi3`), the limit reusing `best`, the counter of the second part another local (88.0%),
`best <= money * 60 / 100` for `slt at` (88.5%). Left: the selection sort's swap - the
original loads `sq[i]` again after the inner loop, here the load from the loop top is kept
(swap inline, pointer params, `*(sq + i)`, loads through `bi`: no change); the pragmas
`opt_common_subs off` / `opt_propagation off` make it far worse (42% - 54%).

## Parked

- `nonmatching/tu_0033BE60/func_0033D680.c` 98.7% (updated; header says what was tried).
- `nonmatching/tu_0033BE60/func_0033DA40.c` 88.5% (new).
- `nonmatching/tu_0033BE60/func_0033E6E0.c` removed (matched).
- After all changes: `tools/harness_all.py` 102 units clean, `tools/check_parked.sh` 168 files
  OK (the two standalone Stage MATCH files as before), `tools/static_scan.py tu_0033BE60` the
  same three deliberately global functions.

## What remains

- tu_0033BE60: func_0033C5A0 / C8C0 (98.5%, owner-address scheduling), func_0033D680 (98.7%,
  one register pair), func_0033DA40 (88.5%, the sort's reload).
- Not reached this batch (budget): StateShop func_002DEA60 (92.8%) and tu_001E2F60
  func_001E8BE0 (75.9%), 3 runs each.

## For the next review

- The owner of `.bss` 0x5F2C50-0x5F3150 (`unknown_005F2C50` in the file map) is open:
  tu_00341980 or tu_00341D40.
- tu_00212E40.h keeps `int` returns for func_00208310 / 8340 (a caller view; `u8` breaks six
  functions) while tu_002081B0.h has the definitions' `u8` - a file must not include both.
- The `[(u32)k]` route-loop form is worth a try on other parked "strength-reduced loop" diffs.
