# Batch 203 - one unit 0x313FD0-0x31D9C0: tu_00313FD0 + tu_00314CC0 + tu_00315070 + tu_00315390 (real build)

Real-build agent (queue item 203). Scratch: `scratch_b203/` (git-ignored).

## Summary

- **Step 1, the merge alone: sha1 OK at the first build, progress unchanged (55.120%, 3458
  functions).** The four file-map rows are one C unit `tu_00313FD0` (0x313FD0-0x31D9C0, 51
  functions); `src/tu_00315390.c` became `src/tu_00313FD0.c` with the 18 functions of the three
  front rows as `INCLUDE_ASM` lines above the old code.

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

## 5. Tool chore (step 5)

- `tools/commit_batch.sh staging`: only `staging/<Unit>.c` paths are checked as staging units;
  a path below a folder of `staging/` (`staging/fixes/*.c`, `staging/nonmatching/...`) is
  committed as a plain extra path (batch 202 reported that its fix files failed the check).
  Tested with the script's `case` on the three path kinds; `bash -n` clean.
