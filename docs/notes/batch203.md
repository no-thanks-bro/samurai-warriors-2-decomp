# Batch 203 - one unit 0x313FD0-0x31D9C0: tu_00313FD0 + tu_00314CC0 + tu_00315070 + tu_00315390 (real build)

Real-build agent (queue item 203). Scratch: `scratch_b203/` (git-ignored).

## Summary

- **Step 1, the merge alone: sha1 OK at the first build, progress unchanged (55.120%, 3458
  functions).** The four file-map rows are one C unit `tu_00313FD0` (0x313FD0-0x31D9C0, 51
  functions); `src/tu_00315390.c` became `src/tu_00313FD0.c` with the 18 functions of the three
  front rows as `INCLUDE_ASM` lines above the old code.
- **Step 2, the promotion: 18 functions (0x13C0 bytes) of `staging/tu_00313FD0.c` (10) and
  `staging/tu_00314CC0.c` (8) MATCH in the unit at the first compile**, `.rodata` column
  0x398670-0x3986B0 (func_00315240's jump table), sha1 OK at the first build.
- **func_0031AA60 (0x5E0, parked 97.6% since batch 197) matched with no change** once the front
  functions were C: two of them (func_00314660 / 0x314810, also `pow(10.0, ...)` callers) change
  its register numbering (section 2, guide §6 new block).
- **Step 3: func_003183B0 (0x7A0) applied from batch 202's fix file - MATCH, static;
  func_0031A050 (0x880, the fix file's 81.0%) MATCH in one run** once the unit's rank table is
  declared as sized (y, h) rows (`extern T315Rank D_0036DFE0[16];`, T315Rank now `{ int y; int
  h; }`; func_0031A8D0 reads rows t * 4 + 2 / + 3 and still matches). The same source with the
  table unsized (`[]`) is batch 202's 69.9% - the size is what mattered.
- **21 functions added in all (0x13C0 + 0x5E0 + 0x7A0 + 0x880 = 0x29C0 bytes), progress 55.120%
  -> 55.603% (3479 functions).** The unit is 49 of 51 C: func_00315430 (parked 80.9%) and
  func_0031B3D0 (0x1DA0, not in this item, untried) are the two left in asm.
- Step 4 had nothing left to take (only those two are asm, both excluded by the item); step 5
  (the `commit_batch.sh staging` chore) done.

## 1. The merge (step 1)

- `config/units.csv`: `tu_00315390,c,0x315390-0x31D9C0,,,` -> `tu_00313FD0,c,0x313FD0-0x31D9C0,,,`
  (same place, between tu_00300360 and BriefingCmnParts).
- `config/file_map.csv`: the four `.text` rows joined into one row tu_00313FD0
  0x313FD0-0x31D9C0; the four `.rodata` rows 0x3985F0-0x398650 / -0x398670 / -0x3986B4 /
  -0x398940 joined into one row tu_00313FD0 0x3985F0-0x398940; the `.data` row 0x36DFE0-0x36E280
  renamed tu_00313FD0 (configure reads only the `.text` rows).
- `config/functions.csv`: tu_name of the 51 functions of 0x313FD0-0x31D9C0 set to tu_00313FD0.
- `src/tu_00313FD0.c` by a script (`scratch_b203/merge_src.py`): the old file moved away first,
  configure wrote the skeleton, then the old file with every `INCLUDE_ASM` path renamed and the 18
  front lines inserted above func_00315390; the function order compared with the skeleton's
  `INCLUDE_ASM` list (identical, 51 names).
- `nonmatching/tu_00315390/` -> `nonmatching/tu_00313FD0/` (re-run lines updated;
  `tools/check_parked.sh nonmatching/tu_00313FD0`: 80.9% / 97.6% as their headers).
- Name references: `include/tu_002C2160.h`'s comment and `config/symbol_addrs.txt`'s comment.
  Other units' C files still say `tu_00315390 (asm)` in comments next to their local prototypes
  (ScenePreBattle.c, tu_002C2160.c, tu_002ED2E0.c, tu_002F9D10.c, SceneMugenSel.c) - left as they
  are (comments only; the row name is the old file-map name).
- Harness 28/28 MATCH, `--data` clean; `ninja`: sha1 OK; progress 55.120% (no change).

## 2. The promotion (step 2)

- `scratch_b203/merge2.py`: the two staging files' function sections replace the 18
  `INCLUDE_ASM` lines (tu_00313FD0's 10, then tu_00314CC0's 8, text order); one copy of each
  shared thing: `T313_PX / PY / SY` -> the unit's `T315_PX / PY / SY`, `t313_time` and
  `t315_time` -> one `t315_time` at tu_00313FD0's place (func_00314A80 uses it above
  func_00314CC0); `T315Def` and `extern char D_00398668[]` were the unit's already. New in the
  head: `#include "SeManager.h"` (func_00244890), the types `T313Cnt`, `T313Glyph`, `T315I5`, the
  externs D_00398650 / 58 / 60, D_0036E1A0, `const` D_003985F0, D_00398318, D_004E3070, the
  prototypes of func_001A7AA0 / func_001A7980; the unit's four forward declarations of
  func_00315070 / 0x3150C0 / 0x315170 / 0x315300 dropped (defined above their users now);
  **`extern const T315Def D_00379F10[]`** (batch 202's finding; the old 28 still match).
- Harness 46/46 MATCH, `--data`: jtbl_00398670 OK.
- `.rodata`: `tools/rodata_range.py tu_00313FD0` proposes 0x3985F4-0x3986B0 - its first three
  items are splat labels inside the extern glyph table D_003985F0 (folded `%lo` offsets, guide
  §5: drop them) and the four 1-4 byte strings stay externs (8 apart in the original), so the
  column is **0x398670-0x3986B0** (the jump table only). D_003986B0 (colours) is used by
  tu_002F9D10.c too: extern. The const run 0x398318-0x398390 and the glyph strings
  0x3983B0-0x3983E8 lie in tu_00300360's map row with asm rows between: extern.
  `ninja`: sha1 OK at the first build.
- Linkage: `tools/static_scan.py tu_00313FD0` -> 0 candidates (36 global C defs, 10 static -
  func_00313FD0 / 0x314080 / 0x314500 / 0x314F00 came static from the staging files).
- `tools/loop_guards.py --unit tu_00313FD0`: 0 guarded loops.
- **func_0031AA60** (0x5E0): `tools/check_parked.sh nonmatching/tu_00313FD0` said `OK MATCH`
  for the parked file (header 97.6%). Applied with `tools/apply_variant.py` (version `best`, no
  change), the parked file deleted, harness 47/47. Why: a scratch copy of the unit with
  func_00314660 and func_00314810 put back to `INCLUDE_ASM` gives 97.6% (11 bad) again - the
  same diff as batch 197 (the digit count in a1, the original a2). Those two are the only other
  functions of the file that compute `pow(10.0, ...)` (double constants, litodp / dpdiv /
  dptoli); MWCC's file-level state from them changes the later function's register numbering
  (guide §6, block "tu_00313FD0"). `staging/tu_00313FD0.c` / `staging/tu_00314CC0.c` deleted.

## 3. The fix files of batch 202 (step 3)

| function | size | runs | what made it match |
|---|---|---|---|
| 0x3183B0 | 0x7A0 | 0 (applied) | batch 202's fix file as written: t315_rank moved above it, `T315Rgb` + `extern T315Rgb D_003986B0[]` into the unit's lists; the second plate through `q = p[1]`. `tools/static_scan.py` -> static (only func_00318B50 / 0x318C70 call it), still 48/48 |
| 0x31A050 | 0x880 | 1 (+1 unit check) | batch 202's best form with the table **declared** as rows of the unit: `T315Rank` = `{ int y; int h; }`, `extern T315Rank D_0036DFE0[16];`, rows `D_0036DFE0[n + i]` with `int n = t * 4;` (`T315_RK(i)`), the sprite inline `t315_spr` with `h + ya` in place (the plain form; the four two-definition / `h +=` forms of the fix file's "next try" were 29-42%) |

- The unit change first, alone: T315Rank (one 0x20-byte record per page) -> (y, h) rows, and
  func_0031A8D0's `D_0036DFE0[t].f10` / `.f18` -> `D_0036DFE0[t * 4 + 2].y` / `[t * 4 + 3].y`:
  harness 48/48 (func_0031A8D0 keeps its `sll 5` + `%lo(D_0036DFF0)`).
- Then `scratch_b203/t_a050.c` (template, 5 inline bodies): `one` MATCH, the rest 29-42%.
- Why batch 202 saw 69.9% for the declared rows: a scratch copy of the unit with
  `extern T315Rank D_0036DFE0[];` (unsized) gives exactly that, 69.9% (the record's h read
  after the sprite's stores); with `[16]` the h load stays before the stores as in the original.
  A scratch copy with the 10 front functions of tu_00313FD0's row back to `INCLUDE_ASM` still
  matches - here the merge does not matter, the extern's size does (guide §6).
- `nonmatching/tu_00313FD0/func_0031A050.c` (the fix file moved there first, as the queue said)
  is deleted again; both fix files are gone from `staging/fixes/`.
- Step 4 (large functions of the merged unit, smallest first): nothing is left that the item
  allows - the only asm functions are func_00315430 (parked 80.9%, excluded) and func_0031B3D0
  (0x1DA0, excluded). `tools/check_parked.sh nonmatching/tu_00313FD0` after all changes:
  func_00315430 80.9% (unchanged by the merge and the row type).

## 5. Tool chore (step 5)

- `tools/commit_batch.sh staging`: only `staging/<Unit>.c` paths are checked as staging units;
  a path below a folder of `staging/` (`staging/fixes/*.c`, `staging/nonmatching/...`) is
  committed as a plain extra path (batch 202 reported that its fix files failed the check).
  Tested with the script's `case` on the three path kinds; `bash -n` clean.

## Per-function table (all of this batch)

| address | size | from | runs here |
|---|---|---|---|
| 0x313FD0 .. 0x314A80 (10) | 0xCF0 | staging/tu_00313FD0.c (batch 202) | 1 (all at once) |
| 0x314CC0 .. 0x315300 (8) | 0x6D0 | staging/tu_00314CC0.c (batch 202) | 1 (all at once) |
| 0x31AA60 | 0x5E0 | nonmatching (batch 197, 97.6%) | 0 - matches unchanged in the merged unit |
| 0x3183B0 | 0x7A0 | staging/fixes (batch 202) | 0 - applied as written |
| 0x31A050 | 0x880 | staging/fixes (batch 202, 81.0%) | 1 variants run (5 forms) after the row type |

Parked: none new. Linkage: func_003183B0 made static (`tools/make_static.py`); the four static
functions of the staging files stay static; everything else global (other units call them).

## Promotion facts (for the record)

- `config/units.csv`: `tu_00313FD0,c,0x313FD0-0x31D9C0,0x398670-0x3986B0,,` (between tu_00300360
  and BriefingCmnParts).
- Data: all extern but func_00315240's jump table. `.data` D_0036DFE0 (now `T315Rank [16]`),
  D_0036E1A0 (func_003150C0's template), the rest as before; `.rodata` const D_00379F10 /
  D_003985F0, D_00398318 and the const run, D_00398650 / 58 / 60 / 68, D_003986B0.
- Type conflicts left as they were (same code): tu_002C2160.c `func_003149C0(T2C2Cnt *, ...)`
  vs the unit's `T313Cnt *`; ScenePreBattle.c `func_00315300(int b, ...)` (here `void *b`);
  tu_002ED2E0.c `func_003151F0(CpBuf *, QVec *pos, ...)` (here `f32 *pos`); tu_002ED2E0.c
  declares D_00379F10 non-const (`T2EDDef`).

## What remains in the unit

- func_00315430 (0x6C0, parked 80.9%: registers + D_0039C298's address form) and func_0031B3D0
  (0x1DA0, never tried; the biggest function of the file).
- The rows before the unit (tu_00310490 .. tu_00312BE0, maybe from tu_0030BFF0) are the same
  source file (batch 202) and join it when they are written (the queue's items 211+).

## For the next review

- **Two parked functions matched without a code change** in this batch: func_0031AA60 by the
  merge (earlier functions of the same file with the same double constant - file-level MWCC
  state), func_0031A050 by the extern's array size. Both are cheap checks for other parked
  register / load-order misses: (1) a unit whose same-file neighbours are still asm or in
  another row - re-run its parked files after each merge / promotion; (2) a parked function
  that reads an unsized extern table (`[]`) late, after stores - try the extern sized. A study
  of (2) over all parked files (sized vs unsized externs of the tables they read, one
  `check_parked` run each) could pay off.
- Comments in other units still name `tu_00315390` next to their prototypes (ScenePreBattle.c,
  tu_002C2160.c, tu_002ED2E0.c, tu_002F9D10.c, SceneMugenSel.c) - left alone (comments only).
