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

## 5. Tool chore (step 5)

- `tools/commit_batch.sh staging`: only `staging/<Unit>.c` paths are checked as staging units;
  a path below a folder of `staging/` (`staging/fixes/*.c`, `staging/nonmatching/...`) is
  committed as a plain extra path (batch 202 reported that its fix files failed the check).
  Tested with the script's `case` on the three path kinds; `bash -n` clean.
