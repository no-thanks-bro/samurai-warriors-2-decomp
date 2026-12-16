# Batch 221 (real build): promote the units of batch 220 (tu_0027B5C0, tu_00278E50)

## Summary

- Step 1: tu_0027B5C0 (+ the row tu_0027C0C0; 20 of 21 C) and tu_00278E50 (12 of 14 C, all
  static) promoted - parts 1 and 2.
- Step 2: sc_ctrl's 16 untried functions under 0x400: **14 MATCH (0x1C10 bytes)**, 0x183A20
  (91.0%) and 0x188660 (93.7%) parked with files. SceneTitle's LZ family 0x2A9000 / 0x2A90F0 /
  0x2A91E0 got their parked files (func_002A8F10's best text with their constants, 56.7% each;
  not retried) - part 3.
- MotionManager 0x177750 (0x240) MATCH - part 4.
- Step 3: `tools/mwcc_try.py --timeout` (a compile that does not finish is one TIMEOUT line).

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

## Step 2: sc_ctrl's 16 untried functions under 0x400

`tools/untried.py --list --max 0x400 --unit sc_ctrl`; the notes name no reason to skip any
(batch 40 lists them as eligible only; batch 33's 0x183090 table is `D_00378680` in types.h
now). Drafted from `tools/m2c.py --ctx` + `tools/funcasm.py`, first nine in one compile
(scratch put script), the rest one or two at a time; every fix through `tools/gen_variants.py`
files.

| function | size | result | what made it match |
|---|---|---|---|
| 0x183090 | 0xA0 | MATCH | `//%%perm` of the four declarations (71.8% -> MATCH with `t, i, r = 7, n = 0`) |
| 0x1836C0 | 0x1D0 | MATCH | UBaseRec indices from the offsets (0x1EC / 0x1EE / 0x217 / 0x201, stride 0x2C), labels in reverse chain order, `if (!= 2) ... else` |
| 0x183A20 | 0x350 | parked 91.0% | 9 runs; see below |
| 0x183D70 | 0x1D0 | MATCH | `(u32)` on every index (no strength reduction), 33.6% -> MATCH |
| 0x184840 | 0x2F0 | MATCH | `if (k != 2) return p[1]; else switch` with the 56 labels in reverse chain order |
| 0x184B30 | 0x1C0 | MATCH | first compile (the load chain; `ScBlk.f1BE8[0x40]` = the request queue) |
| 0x184CF0 | 0x1B0 | MATCH | the two request bytes through `((u8 *)&D_004C7840)[0x1CE8 / 0x1CEC]` |
| 0x1868B0 | 0x2D0 | MATCH | statement order of the cells (x, c5.x, z, ...; copies, then the cell stores), `wrap_h`, `vu0CopyVector`, `(u8)(p != NULL)` tests |
| 0x186C50 | 0x1D0 | MATCH | range test `x0 <= c.x && c.x <= x1 && ...` |
| 0x186F00 | 0x1F0 | MATCH | the same range test |
| 0x1876E0 | 0x380 | MATCH | `opt_rebuildconditionals off`, `live = a && b; if (live)`, int locals for the cell bytes, a 0x20 slot record |
| 0x187C30 | 0x1F0 | MATCH | buffers declared name, fmt; block-local `Unit88 *u` for `->info` |
| 0x188120 | 0x220 | MATCH | the same two, and `q = s + 8` before the lookup |
| 0x188660 | 0x3C0 | parked 93.7% | 7 runs; see below |
| 0x189590 | 0x1B0 | MATCH | `MAX(SC_LIM1000(v), 1)` on s16 locals, `f32 b, a` declared in that order |
| 0x189F80 | 0x1A0 | MATCH | `c` / `d` cells, `pt` (ScPt8) stored as one u64 |

- New in src/sc_ctrl.c: `ScBlk.f1BE8`, the save / load chain prototypes, `ScLife` / `ScBat`,
  `ScNameId` (the unit info's name parts), `ScMsgW` widened (`f108`, `f134`), `ScRec20` /
  `ScGsDigits` (the three digits at D_004DEAB0 + 0x450B = D_004E2FBB..BD, past GameState's
  known end), `ScBe` (a battle entry, tu_0020ABD0.c's T20AE: f04 / f0C / f14 / f20 / fB8),
  `ScSlot` (func_0019A780's record), `extern f32 D_003772D0[]`, `sc_rand` / `sc_live` moved
  above their first user, `#include "vu0.h"` (wrap_h, vu0CopyVector) and `tu_00258A10.h`
  (func_0025C870). Headers: `tu_001DB650.h` func_001DC320, `SceneTitle.h` func_002A8B20,
  `types.h` Unit88 `f20` / `f42` / `f43` / `f46` (from pads).
- `tools/static_scan.py sc_ctrl` then `tools/make_static.py`: the ten new ones the scan listed
  are static (0x189590 / 0x189F80 were drafted static; 0x183090 and 0x184CF0 stay global:
  sc_ctrl.h / other units use them). `harness_all`: 126 units, 0 bad; `check_parked.sh`: 201 OK (+2), 0 BROKEN.
- **0x183A20 parked (91.0%)**: the loop and the fixed cases match (u32 m - an int m makes `i <
  m - 4` a conversion that LICM hoists into s7; `q = &s[i]`; declarations i, m, r, b first; the
  five cases as an if-chain); the random-digit loop's register colouring does not (the store
  pointer takes the base register in the original, a copy in ours). Tried in the file header.
- **0x188660 parked (93.7%)**: the second loop's grab-partner test is a materialised `sltu
  v1, zero, v1; bnez` in the original and the player index w sits in a0; six forms of each in
  the file header.
- SceneTitle: the LZ family's three files (0x2A9000 / 0x2A90F0 / 0x2A91E0) are func_002A8F10's
  best text with the window constants of B = 11 / 12 / 13 (one compile each to put the score in
  the header: 56.7%, the same picture). 0x2A7270 (VU0 / FPU) not reached.

## Step 2 (cont.): MotionManager 0x177750 (0x240) - MATCH (part 4)

- Never attempted before (batches 21 / 22 list it); the start-up twin of func_00177A20 (the
  same effect-pool loop), plus the two cameras (func_00179EC0, then `c->b230_0 = 0`), the 143
  characters (func_00164810 / func_00164850 with two 0x10-byte records each, D_004BCA00 /
  D_004BC110 - type `Mm10`) and the globals. `struct MmCam` moved up above it (its b230_0).
- Draft 95%; a `//%%perm` of the four declarations 97.2%; the camera loop's pointer before
  the counter (`c = ..., i = 0`) 97.9%; the character loop with explicit pointers `a` / `b`
  for the two records, initialised `h, a, i, b` and stepped `i, h, b, a` (the original's
  register and increment order): MATCH. 4 runs. MotionManager.c 40 / 40, `static_scan`: 0
  candidates (it is called from other units).

## Parked in this batch

- nonmatching/sc_ctrl/func_00183A20.c (91.0%), nonmatching/sc_ctrl/func_00188660.c (93.7%);
  the files of the LZ family (records, 56.7%).

## What remains of item 221

- SceneTitle 0x2A7270 (0x2E0, VU0 / FPU) is untried.
- Step 4 not started: Field 0x18E700 (91.7%, two ideas in its header), effect 0x1D1740
  (96.6%), effect 0x1D1480 / 0x1CAC20 (FPU) / 0x1C99C0 (VU0), tu_0030BFF0 0x315430 (80.9%),
  the giant 0x31B3D0.

## For the next review

- Part 1's commit message says "0xA70 bytes"; the 20 C functions are 0xAE0 bytes.
- `opt_rebuildconditionals off` is now around func_00186880 and func_001876E0 (and the parked
  0x188660): the original may have had one region over these; 0x1868B0 between them matches
  without it.
- `ScBe` (sc_ctrl.c) and tu_0020ABD0.c's T20AE / ScBat describe the same 0xC0 battle entry; a
  shared header type would be the next step when a third unit needs it.
