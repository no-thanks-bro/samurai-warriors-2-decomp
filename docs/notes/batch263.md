# Batch 263 (real build): promote the thirteen files of batch 270 (queue item 263)

## Part A

### Summary

- **Step 0**: the rows tu_00217F50 and tu_00353EC0 stay asm rows (no unit). Their parked
  attempts are standalone files now, batch 255's way (tu_0033A640):
  `staging/nonmatching/tu_00217F50/func_00217F50.c` and
  `staging/nonmatching/tu_00353EC0/func_00353EC0.c` got the head of the staging file (comment,
  includes, types, externs, helpers), the `//@` tag and the `best` version (no `//==` line);
  the header says STANDALONE since batch 263, the row a unit then needs and the new re-run line.
  `staging/tu_00217F50.c` and `staging/tu_00353EC0.c` are deleted. `tools/check_parked.sh`:
  `OK 15.0% [standalone]` and `OK 91.3% [standalone]`, the scores they had against the staging
  files.
- **Group 1 (seven files, one `tools/promote_group.py` run, one configure)**: tu_001029F0
  (main), tu_00143B50, tu_00147B20, tu_00217CC0, tu_00223410, tu_00245B50, tu_0028CC60 - each
  its own unit with its file-map `.text` row, no data. Every unit `match`, data OK, no parked
  file, no static candidate, no `LABELS:`; 11 functions, 0x4C0 bytes
  (0x60 + 0x30 + 0x10 + 0x290 + 0x60 + 0x40 + 0xF0).
- **Fix files (standing line 3)**: the four of batch 288 Part A applied with
  `tools/apply_variant.py ... fix`; each unit's `--data` all MATCH / OK: func_00278FD0
  (tu_00278E50, 0x1470), func_00327EA0 (tu_00327170, 0x500), func_00348540 (tu_00348540,
  0x3A0), func_002C2AA0 (tu_002C2160, 0x3A0) - 0x20B0 bytes. tu_00278E50's `.rodata` column
  widened to **0x38C150**-0x38C320 (`tools/rodata_range.py tu_00278E50`: the three new tables
  0x38C150 / 0x38C1C0 / 0x38C220 used only by func_00278FD0; `--data`: `layout .rodata OK 6
  items from 0x38c150`). The four parked files and the four fix files are deleted.
  (The other files in `staging/fixes/` are batch 288 Part B's, not committed yet - untouched.)
- **Header lines (standing line 3)**: batch 288 Part A's four lead lines pasted under the first
  line of `nonmatching/StateConfig/func_001EB700.c`, `nonmatching/tu_001A1EB0/func_001A6FD0.c`,
  `nonmatching/tu_001A1EB0/func_001A7580.c`, `nonmatching/tu_00332E20/func_003372D0.c`;
  `tools/check_parked.sh` on them: 98.6 / 97.8 / 98.4 / 98.1%, unchanged.
- Total of the part: 15 functions to C, 0x2570 bytes; nothing parked.

### Per-function table

| function | unit | size | how |
| --- | --- | ---: | --- |
| main | tu_001029F0 | 0x60 | promoted (batch 270) |
| func_00143B50 | tu_00143B50 | 0x30 | promoted |
| func_00147B20 | tu_00147B20 | 0x10 | promoted |
| func_00217CC0 / func_00217D00 | tu_00217CC0 | 0x40 / 0x250 | promoted |
| func_00223410 / func_00223430 | tu_00223410 | 0x20 / 0x40 | promoted |
| func_00245B50 / func_00245B60 | tu_00245B50 | 0x10 / 0x30 | promoted |
| func_0028CC60 / func_0028CCA0 | tu_0028CC60 | 0x40 / 0xB0 | promoted |
| func_00278FD0 | tu_00278E50 | 0x1470 | fix file (study 288), `.rodata` from 0x38C150 |
| func_00327EA0 | tu_00327170 | 0x500 | fix file (study 288) |
| func_00348540 | tu_00348540 | 0x3A0 | fix file (study 288) |
| func_002C2AA0 | tu_002C2160 | 0x3A0 | fix file (study 288) |

### Step 2 (prototypes) for the group

`tools/proto_sweep.py --reverse`: no disagreement for any function of the seven units. Every
other declaration has the definition's types: PartsSugo6.c (func_0028CC60, func_0028CCA0),
tu_0025CDA0.c (func_00217CC0, func_00217D00 - its T25CEl / T25CImg are the same layout as
T217El / T217Img; the struct views stay local, as decided), tu_00100240.c (func_00147B20,
func_00245B50), tu_0015FE20.c (func_00245B60), staging/tu_0022AB40.c (func_00223410 /
func_00223430, group 2). Only the stale "(asm)" comments at the declarations in PartsSugo6.c
and tu_0025CDA0.c were changed. `tools/harness_all.py`: units 218, bad 0.

### Idioms (batch 270's notes, the two of the promoted units)

Appended to `docs/guide/idioms.md` (6923-6928) with one line each in `docs/guide/index.md`
(`[flow]` and `[referent]`; `tools/guide_index.py --check`: INDEX OK):
- a call-until-true loop tested at the top: `for (;;) { if (f()) break; g(); }` (main);
- two stack locals in swapped slots: the declaration order decides (func_00217D00).
The other two "new" idioms of batch 270 are func_00353EC0's (parked, not promoted): they stay
in batch 270's notes and its parked file.

### Timing

| group | files | first edit -> commit start | commit script |
| --- | --- | --- | --- |
| 1 | seven files + step 0 + four fix files + four header lines | about 22:33 UTC -> about 22:41 UTC (~8 min; `promote_group.py` 33 s: configure split 12 s + copy-back 3 s, seven `promote.py`, `--data`, static scan; `harness_all.py` 38 s) | this commit's time in `git log` is the end; its `timing:` line is in the final report |

### What remains (Parts B and C)

- Part B: the six files of the second bullet (tu_0022AB40, tu_00240BA0, tu_00240C90,
  tu_00248460, tu_00323850, tu_002AF810 - 6 of 7) as one group, and the two prototype
  questions (func_00182550's fourth parameter, func_002AF8A0's pointer type).
- Part C: func_002AF950 (0xA70), then what item 261 Part C left.
- Backlog (batch 270): tu_00217CC0 -> tu_002179F0's tail, tu_00223410 -> im_main's tail,
  tu_0028CC60 -> PartsSugo6's head (joins, not done); tu_00245B50 / tu_00143B50 possible tails
  of SeManager.c / the unit before.

### For the next review

- Nothing blocked. The group of seven plus four fixes and the rodata change went through one
  configure; the fix files of a study need nothing but `apply_variant.py`, `--data` and the
  row change its notes name.
