# Batch 235 (real build): the label check in the harness; the promotions of batches 234 and 236

## Summary

- **Step 0, the label check (`tools/mwcc_try.py`)**: under a MATCH / MATCH* function whose
  relocated references aim at other labels than the original's, mwcc_try prints one
  `LABELS: +off SYM (its address) where the original has ADDR[, and N more]` line (default,
  `--data` and `--variants` runs). Report only: score, status, exit code unchanged.
  `tools/harness_all.py` shows it as a `LABEL <unit> ...` line (not counted as bad). All 138
  units of the build were silent before the promotions, and so are the nine staging files of
  batches 234 / 236 and all 141 units after part 1. Guide §3 has the line.
- **Part 1: batch 234's three units promoted** (51 functions, 0x21A0 bytes, all C, nothing
  parked): tu_00100240 (mode loop, 6), tu_00100840 (CD read queue, 10), tu_00100DE0 (display /
  vsync / DMA, 35). sha1 OK at the first build.
- **Part 1, step 2 (prototypes)**: two new headers with the definitions' types,
  `include/tu_00100DE0.h` (types.h includes it) and `include/tu_00100840.h` (with `sceCdlFILE`);
  26 local copies in 18 units and four types.h lines dropped; `harness_all` 141/141 and
  `check_parked` 211/211 with every score the same as before.

## Step 0: how the label check works

Each relocation of the compiled function already gives the address the original used there
(the original's target minus our addend - the same numbers the MATCH* check uses). A symbol
whose own address is known - a splat label `func_` / `D_` / `jtbl_XXXXXXXX`, a name of
`config/symbol_addrs.txt`, a `//@`-tagged function of the file - must sit at exactly that
address; the first one (in the compiled function's order) that does not is printed. An alias
(a label inside an object written `sym + off`) compares by address, so it is silent. Section
symbols (our own literals and tables) and names with no known address are skipped (`--data`
checks those).

Test: sc_ctrl func_001851C0 with its chained float store swapped back to the order the build
rejected in batch 233 (`D_004E2FA0[0] = D_004E2FA4[0] = ...`):
```
  orig    MATCH    0 bad  comp 560  100.0%
  swapped MATCH    0 bad  comp 560  100.0%
    LABELS: +0x2a4 D_004E2FA4 (0x4e2fa4) where the original has 0x4e2fa0, and 1 more - ...
```
`tools/dk.sh python3 tools/harness_all.py` before the promotions: `units 138, bad 0`, no LABEL
line. On the staging files (the nine of 234 / 236): no LABEL line.

## Part 1: batch 234's units (tu_00100240, tu_00100840, tu_00100DE0)

- The main session's decision: three units. `config/units.csv`: three rows before `file`
  (`tu_00100240,c,0x100240-0x100840,,,`, `tu_00100840,c,0x100840-0x100DE0,,,`,
  `tu_00100DE0,c,0x100DE0-0x1023E0,,,`), no data ranges (everything stays extern, as the
  notes say).
- `config/file_map.csv`: the corrected rows of batch234.md "Unit boundary" (text split at
  0x100840; `.rodata` 0x374300-0x3746F0 tu_00100240 and 0x3746F0-0x374778 file.c - file.c's
  literals, its units.csv range; `.sbss` 0x39C380 tu_00100840 / 0x39C384- tu_00100DE0; `.bss`
  0x39C880-0x39C8D0 / 0x39C8D0-0x39D900) and every `tu_00100DE0_gs_dma` row renamed
  `tu_00100DE0`. `config/functions.csv`: tu_name of 0x100840-0x100DE0 = tu_00100840 (10), of the
  gs functions = tu_00100DE0 (35) - static_scan / users.py read it.
- configure, `tools/promote.py` for each (6 / 10 / 35 tagged, 0 INCLUDE_ASM), `harness_all`
  clean, `ninja` sha1 OK at the first build. The three staging files are deleted.
- static_scan: tu_00100240 0 candidates (5 static already), tu_00100840 0 (2 static),
  tu_00100DE0 1 candidate, func_00102040 - stays global (batch 234: as a static callee
  func_00102260 keeps its `lui 0x7000` across the call, 95.3%; the main session's decision).
- Header moves (step 2): `include/tu_00100DE0.h` (20 prototypes; types.h includes it at the
  top and its four lines for func_001013D0 / 00101440 / 00102090 / 00102380 are comments now;
  func_00102090 is the vsync counter, not a random number), `include/tu_00100840.h`
  (`sceCdlFILE` + 8 prototypes; file.c, tu_00100840.c, tu_00343F40.c include it). Changed types
  at callers, all the same code: func_00102330's `void *cb` (Field.c / tu_0020ABD0.c had a typed
  function pointer; they now pass the function to `void *`), func_00100A70 `int` (tu_00343F40.c
  had `void`), func_00100A90 / B60 / C30 / CD0 `void *` (file.c had `void`). Not in a header:
  func_00100DE0 (only the asm func_00117340 calls it) and func_00102040 (no other caller).
- Idioms of batch 234 copied into guide §6 ("The engine's front ...").

## Part 2: batch 236's units (tu_00208760, tu_00208B40, tu_00208D40, tu_00208EC0, tu_00209B20, tu_0020A1F0)

- The main session's decision: tu_0020A1F0 is the head of tu_0020ABD0.c - one unit
  **tu_0020A1F0** (0x20A1F0-0x210220, `.rodata` 0x37BC30-0x37BCF0 as before); the other five
  rows are units of their own. All direct, **sha1 OK at the first build**.
- `config/units.csv`: five rows after tu_002081B0 (`tu_00208760,c,0x208760-0x208B40,,,` ..
  `tu_00209B20,c,0x209B20-0x20A1F0,,,`, no data ranges: D_0037BBE0 / D_0037BC00 / D_0037BC18 /
  the `.data` template D_00369150 stay extern), and `tu_0020ABD0,...` became
  `tu_0020A1F0,c,0x20A1F0-0x210220,0x37BC30-0x37BCF0,,`. `config/file_map.csv`: the two `.text`
  rows joined into one tu_0020A1F0 row, the `.data` / `.rodata` rows of tu_0020ABD0 renamed;
  `config/functions.csv`: tu_name of the 57 functions = tu_0020A1F0.
- The five: `tools/promote.py` (6 / 2 / 2 / 7 / 5 tagged, nothing parked).
- The join (a script, as in batch 107): the old src/tu_0020ABD0.c with its INCLUDE_ASM and
  nonmatching paths renamed; T20AE got the staging file's `f6C` / `f74` (ints at 0x6C / 0x74,
  from pads), T20ALife `f6` / `f8` (s16 at 0x86 / 0x88); the staging names mapped onto the
  unit's (T20A1E -> T20AE, T20A1Life -> T20ALife, T20A1Bool -> T20ABool, t20a1_stop / state /
  rand16 -> t20a_*; the identical helpers kept once; the macros as T20A_RAND / T20A_RAND16);
  `#include "tu_00258A10.h"` for func_0025C3B0 (the staging file's local copy dropped); local
  prototypes func_00241AA0 / func_002561A0 / func_00278BB0 and the nine new functions; the 9
  functions inserted before func_0020ABD0. Function order = configure's fresh skeleton (66).
  One fix: func_0020D890 had no prototype in the old file (it is defined below its new
  caller func_0020A880) - added.
- `nonmatching/tu_0020ABD0/` -> `nonmatching/tu_0020A1F0/` (four parked files, their re-run lines
  renamed; scores unchanged: 78.3 / 88.2 / 97.1 / 85.9%). Comments in 12 other C files and
  types.h that named tu_0020ABD0(.c) now name tu_0020A1F0.
- **func_0020A1F0 MATCH** (batch 236 parked it at 93.2%): batch 240's lead, the player index as an
  enum-typed local set in an if / else, `T20ABool p; if (e->fB8 & 0x20) { p = T20A_FALSE; } else
  { p = T20A_TRUE; } t = T20A_E(p);`, **without** `#pragma opt_rebuildconditionals off`. One
  `--variants` run of 48 (pragma on / off x declarations x index form x the LCG as the inline or
  the comma expression): only the enum local without the pragma matched (both LCG forms); with
  the pragma every form stays 93.2%, an `int` local or the `?:` 90.7%. Its parked file deleted.
- static_scan / make_static: func_002087E0 (only the three wrappers call it), func_00208EC0
  (only func_00209910), and in tu_0020A1F0 the eight functions only func_0020AA80 calls
  (func_0020A1F0 .. func_0020A980) are static now; every unit and the four parked scores
  unchanged. func_0020AA80 stays global (tu_00339C10 / tu_0033A180 / tu_0033A640 call it).
- `harness_all` 146/146 clean, no LABEL line; `check_parked` 211 files, every score as before
  (the joined unit's four under their new path).
- Idioms of batch 236 copied into guide §6 ("The stage draw rows and the timed reactions ..."),
  with the enum-local form in place of "only the pragma keeps the branches".
- Not done (step 2 for these rows, optional in the notes): tu_00196E60.c's `void
  func_00208B50(u32 a, u32 b)` against the definition's `(u8 *ids, T208BFile *f)`, effect.c /
  tu_00204B00.c's `func_00208F90(void *p)` against `(QVec *v)`, Stage.c's `int` views of
  func_002090C0 - no shared header yet (no compile conflict; the same code).

| unit | functions | C | parked |
|---|---|---|---|
| tu_00208760 | 6 | 6 | 0 |
| tu_00208B40 | 2 | 2 | 0 |
| tu_00208D40 | 2 | 2 | 0 |
| tu_00208EC0 | 7 | 7 | 0 |
| tu_00209B20 | 5 | 5 | 0 |
| tu_0020A1F0 (joined) | 66 | 62 | 4 (the old tu_0020ABD0 ones) |
