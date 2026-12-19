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

## Part B

### Summary

- **Group 2 (six files, one `tools/promote_group.py` run, one configure, 38 s)**: tu_0022AB40,
  tu_00240BA0, tu_00240C90, tu_00248460, tu_00323850, tu_002AF810 - each its own unit with its
  file-map `.text` row, no data columns (`.sbss` 0x39C67C of tu_0022AB40 and `.bss` / `.data` /
  `.rodata` of tu_002AF810 stay extern / asm, as the promotion lists say). Every unit `match`,
  data OK, no parked file, no `LABELS:`. 29 functions to C, 0x9A0 bytes (0x3F0 + 0xF0 + 0x50 +
  0x260 + 0xE0 + 0x130); func_002AF950 (0xA70) stays `INCLUDE_ASM` for Part C. The six staging
  files are deleted. `tools/harness_all.py`: units 224, bad 0.
- **Linkage: no function made static.** `static_scan.py` named 17 candidates; 15 of them
  (tu_0022AB40's five mode functions, all five of tu_00240BA0 and of tu_00240C90) are entries of
  the mode table (tu_00100240's `.rodata` 0x374300, `rodata_00374300.rodata.s`), which splat
  printed as raw `.float` words, so the tool did not see them. Another unit's table holds their
  addresses: global. The other two (func_002AF8E0, func_002AF920) are called only by
  func_002AF950 (asm, same unit): global until Part C decides with func_002AF950 in C.
- **Tool fix** (`tools/static_scan.py`): a raw word of a data file that equals a function's
  address now counts as a table (`TBL ... :raw`); new `--tbl-statics` lists every `static` C
  function whose address is in a data table: **110 today, 102 of them mode-table entries** made
  static by earlier batches (e.g. tu_00278E50, tu_0027C110). They match all the same (the table
  is raw words, nothing to relocate); not changed here.

### Per-function table

| unit | functions | bytes | how |
| --- | --- | ---: | --- |
| tu_0022AB40 | func_0022AB40, func_0022ABF0, func_0022AC80, func_0022AED0, func_0022AEF0, func_0022AF20 | 0x3F0 | promoted (batch 270) |
| tu_00240BA0 | func_00240BA0, func_00240C50 / C60 / C70 / C80 | 0xF0 | promoted |
| tu_00240C90 | func_00240C90 / CA0 / CB0 / CC0 / CD0 | 0x50 | promoted |
| tu_00248460 | func_00248460 (static), func_002484A0, func_00248590, func_00248600, func_00248670 | 0x260 | promoted |
| tu_00323850 | func_00323850, func_003238C0 | 0xE0 | promoted |
| tu_002AF810 | func_002AF810 / 830 / 860 / 8A0 / 8E0 / 920 (6 of 7) | 0x130 | promoted; func_002AF950 asm |

### Step 2 (prototypes) and the two questions of the item

- `tools/proto_sweep.py --reverse` for the group: two disagreements, both applied with
  `--apply ... --batch 263`:
  - **func_00182550** (sc_ctrl.c: `u8 d`): **REVERTED** - with `u8 d`, tu_00248460's
    func_002484A0 falls to 98.3%. tu_00248460.c keeps its `int d` view with the tool's
    "keeps its view ... (batch 263)" comment.
  - **func_0022AF20** (tu_0022AB40: `u8 k`; tu_00278E50.c said `int k`): **KEPT** - tu_00278E50
    stays clean with `void func_0022AF20(u8 k);`.
- **func_002AF8A0** (pointer type, not a sweep case): tu_00151020.c's declaration is now the
  definition's `QVec *pos` (both callers pass `&o->f90`, a QVec of types.h).
  `mwcc_try.py src/tu_00151020.c --data`: every function MATCH, data OK;
  `tools/check_parked.sh nonmatching/tu_00151020`: 96.7 / 99.6 / 89.6 / 97.8%, unchanged.
  No shared header for tu_002AF810 (one other C caller per function; left local).
- tu_001E2F60.c's `QVec *func_002AF810(int k)` already equals the definition.

### Idioms

None new: batch 270's notes name only known ones for these six files (the volatile
mode-request store, a same-unit callee static above its caller, pointer locals, ascending
switch cases).

### Timing

| group | files | first edit -> commit start | commit script |
| --- | --- | --- | --- |
| 2 | six files + two prototype changes + one declaration + the `static_scan.py` fix | 22:41:41 UTC -> about 22:50 UTC (~8 min; `promote_group.py` 38 s: configure split 13 s + copy-back 4 s; `proto_sweep --apply` 9 s; `harness_all.py` ~30 s; the raw-word check of the static candidates and the tool fix ~4 min) | this commit's time in `git log` is the end; its `timing:` line is in the final report |

### What remains (Part C)

- func_002AF950 (0xA70, tu_002AF810): `tools/card.py` first, three runs without improvement,
  then park; with it in C, decide func_002AF8E0 / func_002AF920's linkage (static only if the
  unit stays clean).
- Then what item 261 Part C left.

### For the next review (Part B)

- `static_scan.py` missed tables printed as raw words; fixed. The 102 mode-table functions made
  static before (`static_scan.py --tbl-statics`) could go back to global for faithfulness - no
  byte changes either way; a decision for the main session, not urgent.

## Part C

### Summary

- **Fix files (standing line 3)**: the six of study 288 Part B applied with
  `tools/apply_variant.py src/<Unit>.c staging/fixes/<file>.c fix` (whole version, as Part A
  did): func_00351000 (tu_0034D1E0, 0xC30), func_003355B0 (tu_00332E20, 0x280), func_00152B30
  (tu_00151020, 0x270, with its `#pragma opt_arithtransformation off` push / pop), func_00205150
  (tu_00204B00, 0x7E0), func_001BFC90 (tu_001BF8E0, 0x3C4), func_0028A820 (tu_00289F90, 0x140) -
  **6 functions, 0x1E04 bytes**. `mwcc_try.py src/<Unit>.c --data` on each of the six units:
  every function MATCH, data / layout OK, exit 0 (the one compiler warning in tu_00151020.c,
  `r` not initialised at line 1534, is func_00156190's and was there before). The six parked
  files and the six fix files are deleted. No `config/units.csv` change.
- Study 288 Part C's five fix files (func_00236C40, func_0024F6B0, func_0028A960,
  func_003283A0, func_003372D0) were still uncommitted (untracked) when this part ran:
  not applied - they wait for the next real-build item.
- **Header lines**: batch 288 Part B's two lead lines pasted under the first line of
  `nonmatching/tu_001A1EB0/func_001A3FA0.c` and `nonmatching/tu_001E2F60/func_001E3290.c`.
  `tools/check_parked.sh` on them and on the remaining parked files of the six units: 16 OK,
  scores unchanged (95.3 / 94.7%; tu_00289F90's func_0028A960 94.0%, tu_00332E20's func_003372D0
  98.1%, ...), 0 BROKEN.
- **func_002AF950** (0xA70, tu_002AF810): `tools/card.py` (no twin at 0.40; the light set-up
  of tu_001E2F60's func_001E4920 is the closest relative), one template, 8 runs: 75.7% ->
  **81.1% parked** (82.1% with func_002AF8E0 / func_002AF920 static), three runs without a gain
  at the end (6, 7, the pragma sweep). `nonmatching/tu_002AF810/func_002AF950.c` (variants file
  against the unit, `tools/check_parked.sh`: OK 81.1%); the unit keeps its `INCLUDE_ASM` line
  with a NON-MATCHING comment. func_002AF8E0 / func_002AF920 stay **global** (an asm function
  calls them).

### Per-function table

| function | unit | size | runs | result |
| --- | --- | ---: | ---: | --- |
| func_00351000 | tu_0034D1E0 | 0xC30 | - | fix file (study 288 Part B) |
| func_003355B0 | tu_00332E20 | 0x280 | - | fix file |
| func_00152B30 | tu_00151020 | 0x270 | - | fix file (pragma push / pop in the unit) |
| func_00205150 | tu_00204B00 | 0x7E0 | - | fix file |
| func_001BFC90 | tu_001BF8E0 | 0x3C4 | - | fix file |
| func_0028A820 | tu_00289F90 | 0x140 | - | fix file |
| func_002AF950 | tu_002AF810 | 0xA70 | 8 | PARKED 81.1% (registers) |

### Parked: func_002AF950 - best 81.1%, [order] / registers only

The parked file's header has the whole story; in short:

- With **func_002AF8E0 / func_002AF920 static** the score is 82.1%: the original keeps
  `s = o + 0xD0` in t2 and the flag `lit` in t3 across both calls (the "static callee keeps
  registers" idiom). They must become static together with this function's match.
- Found on the way: the original's bits are **b19C_7** (bit 7) and **b19C_1** (bit 1) of
  Chara + 0x19C and bits 0 / 2 of the linked-model byte (MWCC numbers bitfields from bit 0); the
  bit 7 value goes through an `s8` local (the re-narrowing `dsll32 24; dsra32 24`); `f15A == 0 ||
  f15A == 1` must be `(k = o->f15A) == 0 || k == 1` (new idiom below); the bit 1 test must be a
  materialised `on = c != 0` (the `sltu`); the pl index an if / else (a ternary adds `andi`);
  descending declaration order gives the original's frame.
- Residual (`tools/regwhatif.py`: "no renumbering: the interference graph differs"): (1)
  `&D_00369B80` / `&a1` swapped in v0 / v1 in the vu0ScaleVector / vu0CopyVector of a1; (2) the
  bit 7 local c and the `e->fBC` value swapped (v1 / v0), which moves the four buff flags and the
  blend index one register; (3) FPR: the loop's step and x swapped (f4 / f3).
- Leads: c as a block-local of the else block, or the buff part as a static inline with its
  own locals (residual 2, about 60 of the 153 bad rows); a pointer local or a source-first
  inline / macro for `D_00369B80` (residual 1).

### Idioms

- New (appended to `docs/guide/idioms.md`, line in `docs/guide/index.md`, `guide_index.py
  --check` OK): *`x == 0 || x == 1` on a u8 field kept as two branches* (`beqz; li 1; bne`) - the
  plain spelling becomes `sltiu 2`, `!x || x == 1` adds `andi 0xFF`, `(k = o->f15A) == 0 || k ==
  1` with an `int k` keeps both compares.

### Timing

| step | what | time |
| --- | --- | --- |
| fix files | six `apply_variant.py`, six `--data`, deletes, two header lines, `check_parked.sh` (16 files) | 22:50 -> 22:53 UTC (~3 min) |
| func_002AF950 | card, template, 8 runs, regwhatif, park | 22:53 -> 23:04 UTC (~11 min) |
| commit | one `tools/commit_batch.sh build` for everything | this commit's time in `git log` is the end; its `timing:` line is in the final report |

### What remains / for the next review

- Study 288 Part C's five fix files (untracked now) go into the next real-build item once
  committed; func_0028A960 and func_003372D0's fix files were written against tu_00289F90 /
  tu_00332E20 while this part's Part B fixes were in the working tree (tu_00332E20 now has the
  `t33_w` / `T33_FABS` helpers at file scope - a fix file that defines them again will clash;
  check with `mwcc_try.py --variants` before applying).
- func_002AF950: no more runs unless a study takes lead (2); the item's "what item 261 step 3
  left" - item 261 Part C left nothing.
