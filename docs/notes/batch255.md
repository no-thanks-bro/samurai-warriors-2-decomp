# Batch 255 (real build): promote the units of batches 262 and 264

## Summary

Queue item 255, in the order of the main session's decisions (a commit after each part).

- **Part 0: two things batch 253 found** (`docs/notes/batch253.md`, "For the next review").
  (a) `tools/mwcc_try.py --data` prints a **layout line** per data section name: the object's
  sections laid out the way the linker does it (object order, each at its own alignment) from
  the first one whose original address is known, against the original's addresses -
  `layout .rodata OK  3 items from 0x37c4c0: +0 +0x30 +0x50`, or one `GAP` line per item that
  would land elsewhere. In a `src/` unit a GAP whose start is a label in
  `asm/nonmatchings/<unit>/` names that asm item (`the asm item jtbl_X starts there (the build
  fills them)`). Report only (the word DIFF is never in it: `tools/harness_all.py` /
  `tools/verify.sh` unchanged). Checked: a scratch copy of `src/tu_0023A040.c` with the old
  1-byte `""` (`static const char s[1]`) gives `layout .rodata GAP s$234 here 0x37c50c (+0x4c),
  original 0x37c510 (+0x50): 4 bytes ...` - batch 253's build failure, now visible in the
  harness; the real file says `OK 3 items`. Over all 186 `src/` units: 57 layout lines, 52 OK,
  5 GAP (StatePostBattle, StateTreasures, tu_00197AB0, tu_001A1EB0, tu_001F6F20) - each GAP
  starts at an asm item of the unit (four jump tables of `INCLUDE_ASM` functions, one
  `INCLUDE_RODATA` item), so the model agrees with the build everywhere. Staging files: one
  line (tu_00118310 `.data` OK, 8 items); the others have at most one item per section.
  Guide §2 step 3 says how to read it (§5's "`--data` checks contents, not spacing" points
  there).
  (b) Guide §2 step 3: at every promotion the unit's row name in `config/file_map.csv` and
  its functions' `tu_name` in `config/functions.csv` are made equal to the unit's name
  (`tools/static_scan.py` finds a unit's functions by the tu_name).

## Promotion 1: tu_00221B50 (the swing trails, 12 / 12)

- `config/units.csv`: `tu_00221B50,c,0x221B50-0x223270,,0x369BA0-0x369F60,0x39C0EC-0x39C0F0`
  between StgAmbient and im_main. The file-map rows and the 12 tu_names were already
  `tu_00221B50`.
- configure + `tools/promote.py tu_00221B50`: 12 / 12, `--data` clean, no `LABELS:`; `ninja`
  sha1 OK at the first build (data columns empty).
- Linkage: func_00222750 static (was already). `tools/static_scan.py tu_00221B50` (staging file
  deleted first): func_00221B50, func_00221BD0, func_00221C40, func_002222B0, func_00222810 -
  all five static with `tools/make_static.py`, still 12 / 12. Global: func_00222F60 /
  func_00223080 / func_002230E0 (effect.c), func_00222FF0 (types.h), func_00223040 /
  func_00223250 (tu_002488C0.c).
- Header (step 2; baseline `tools/check_parked.sh` 239 OK / MATCH 2): **types.h's
  func_00222FF0 is `int` now** (it returns func_00221C40's result; tu_00257480.c's /
  tu_00258A10.c's callers ignore it) and the unit's `#define` rename around the include is gone.
  `tools/harness_all.py` 187 units bad 0, `tools/check_parked.sh` identical (239 OK / MATCH 2).
  func_00249EB0 / func_00249F50 / func_00223250: the T24Obj / T221Fx views stay local (decision).
- Second build: **`.data` 0x369BA0-0x369F60 and `.sdata` 0x39C0EC from C** (`tools/users.py`:
  D_00369BA0, D_00369F20, D_00369F50 (+ its word labels D_00369F54 / 58 / 5C) and D_0039C0EC
  are used by this unit's functions only; `tools/rodata_range.py` covers only `.rodata` - it
  says "no .rodata"). The seven definitions `T221Def D_00369BA0[7]`, the VU1 packet head
  `u32 D_00369F20[12]`, the start offset `T221VU D_00369F50` and `u32 D_0039C0EC = 4` are
  defined in address order where their externs were (initialisers written by a script from the
  asm data file: floats in the shortest decimal form that gives the same word). `--data`:
  all four `data OK`, `layout .data OK 3 items from 0x369ba0: +0 +0x380 +0x3b0`.

## Promotion 2: tu_0015FFD0 (the title-screen state, 11 / 11)

- `config/units.csv`: `tu_0015FFD0,c,0x15FFD0-0x161110,0x376E40-0x376E60,,0x39BF70-0x39BF78`
  between tu_00151020 and StateInitialize (its own row, as decided). File-map rows and the 11
  tu_names were already `tu_0015FFD0`.
- configure + `tools/promote.py tu_0015FFD0`: 11 / 11, `data OK` for jtbl_00376E40, no
  `LABELS:`; `ninja` sha1 OK at the first build.
- Linkage: **StateInitialize.c's way carries over**: its static entries reach their state table
  as raw words - the table is in `.rodata` 0x374300 (`asm/data/rodata_00374300.rodata.s`, e.g.
  0x374308 = 0x001613F0 StateInitialize's, 0x374328 = 0x00160390 this unit's init), written by
  splat as plain words with no symbol, so a static entry needs no relocation. `tools/static_scan.py
  tu_0015FFD0` listed nine candidates (the table is not a symbol use): func_0015FFE0,
  func_00160000 and the seven entries func_00160390 / 0610 / 0720 / 07E0 / 0800 / 10E0 / 10F0 -
  all nine static with `tools/make_static.py`, still 11 / 11, sha1 OK. Global: func_0015FFD0
  (saveload.c), func_0015FFF0 (types.h; StateBattle.c, StateDemo.c).
- func_001C5F00 (step 2, the test held): **`int` at its definition in StateDemo.c** (`return
  D_0039C516;` of a u8 extern - the same code) and declared in `include/StateDemo.h`; this unit
  includes StateDemo.h and dropped its local `int` copy. `tools/harness_all.py` 188 units bad 0,
  `tools/check_parked.sh` identical (239 OK / MATCH 2).
- Second build: **`.sdata` 0x39BF70-0x39BF78 from C** (`tools/users.py`: the four items are used
  by this unit only). `u32 D_0039BF70 = 0; u8 D_0039BF74 = 0; u8 D_0039BF75 = 1; u8 D_0039BF76 =
  0;` first went to `.sbss` (zero values: `data bss` lines); **`#pragma explicit_zero_data on` /
  `reset` around the four definitions** keeps them in `.sdata`: four `data OK`, `layout .sdata OK
  4 items from 0x39bf70: +0 +0x4 +0x5 +0x6`, sha1 OK (the pad byte 0x39BF77 comes from the
  section's size / the next chunk's alignment). New idiom, guide §5 "Defining variables in C".

## Promotion 3: tu_00339C10 (event mode 2: the side's square field, 2 / 2)

- `config/units.csv`: `tu_00339C10,c,0x339C10-0x33A180,,,` after tu_00332E20 (the row tu_00337D30
  between them stays asm), no data (D_004CA840 is `.bss` of the sc_ctrl.c row, extern). File-map
  row and tu_names were already `tu_00339C10`.
- configure + `tools/promote.py tu_00339C10`: 2 / 2, `--data` clean, no `LABELS:`.
  `ninja` sha1 OK at the first build. Linkage: func_00339C10 static (was already); func_00339CF0
  global (tu_0020A1F0.c's `void func_00339CF0(T20AE *e)` - its own view of the entry, stays
  local); `tools/static_scan.py`: no candidate.

## Promotion 4: tu_0033A180 (event mode 3: hunt the nearest record 0x1FA entry, 4 / 4)

- `config/units.csv`: `tu_0033A180,c,0x33A180-0x33A640,,,` after tu_00339C10, no data. File-map
  row and tu_names were already `tu_0033A180`.
- configure + `tools/promote.py tu_0033A180`: 4 / 4, `--data` clean, no `LABELS:`.
  `ninja` sha1 OK at the first build. Linkage: func_0033A180 / 1E0 / 370 static (were already);
  func_0033A5E0 global (tu_0020A1F0.c `(T20AE *, int)`, tu_002413E0.c `(T241E *, int)` - two
  views of one entry, both stay local); `tools/static_scan.py`: no candidate.

## Promotion 5: tu_0033AAC0 (event mode 5: the 5 x 5 map of 1000-unit squares, 6 / 6)

- `config/units.csv`: `tu_0033AAC0,c,0x33AAC0-0x33B5C0,0x399470-0x3994A0,,` after tu_0033A180 (the
  asm row tu_0033A640 between them), its `.rodata` from C as decided (`tools/rodata_range.py
  tu_0033AAC0`: `rodata 0x399470-0x3994A0`, jtbl_00399470 ok, used by func_0033B430). File-map
  rows and tu_names were already `tu_0033AAC0`.
- configure + `tools/promote.py tu_0033AAC0`: 6 / 6, `data OK @978 .rodata size 0x28 @ 0x399470`,
  no `LABELS:` (one item: no layout line).
  `ninja` sha1 OK at the first build. Linkage: func_0033AAC0 / AAF0 / AB90 / AE50 / B190 static
  (were already); func_0033B430 global (tu_0020A1F0.c `(T20AE *, int)`, tu_00241190.c `(T2411E *,
  int)` - local views stay); `tools/static_scan.py`: no candidate.

## Promotion 6: tu_0033B5C0 (event modes 0 and 1, 1 / 2)

- `config/units.csv`: `tu_0033B5C0,c,0x33B5C0-0x33BAB0,,,` after tu_0033AAC0, right before
  tu_0033BAB0, no data (D_005A2450 is ItemModel.c's `.bss`, D_0038C9F0 ModelSugo6.c's `.rodata`,
  both extern). File-map row and tu_names were already `tu_0033B5C0`.
- configure + `tools/promote.py tu_0033B5C0`: func_0033B5C0 C, func_0033B6D0 `INCLUDE_ASM`;
  `--data` clean, no `LABELS:`. `staging/nonmatching/tu_0033B5C0/` moved to
  `nonmatching/tu_0033B5C0/` (check_parked 57.3% against the src unit, as before; its header and
  re-run line now name `src/tu_0033B5C0.c`). Not retried (decision).
  `ninja` sha1 OK at the first build. Linkage: both global (tu_0020A1F0.c); `tools/static_scan.py`:
  no candidate.

## Promotion 7: tu_001D34B0 (battle helpers of the characters, 6 / 8)

- `config/units.csv`: `tu_001D34B0,c,0x1D34B0-0x1D5280,,,` after effect (its own row - not
  effect.c's tail, not joined with tu_001D5280), data columns empty. File-map row and tu_names
  were already `tu_001D34B0`.
- configure + `tools/promote.py tu_001D34B0`: 6 C, func_001D34B0 (95.1%, parked) and the giant
  func_001D37B0 (not attempted) `INCLUDE_ASM`; `--data` clean, no `LABELS:`.
  `staging/nonmatching/tu_001D34B0/` moved to `nonmatching/tu_001D34B0/` (check_parked 95.1%
  against the src unit, as before; header and re-run line name `src/tu_001D34B0.c`). Not retried.
- Prototypes (decision): every caller keeps its view - func_001D37B0 `void` (tu_00151020.c) /
  `int` (tu_00167600.c), func_001D36F0 `(Chara *)` / `(T1F2Chr *)`; settled when func_001D37B0
  is C.
- `ninja` sha1 OK at the first build. Linkage: all global (decision; tu_00151020.c, tu_00167600.c,
  tu_001F2180.c, tu_00277F50.c call them); `tools/static_scan.py`: no candidate.

## Part 8: the row tu_0033A640 stays asm; the join test tu_00221AA0 -> StgAmbient.c

- **tu_0033A640** (one function, parked at 69.0%): no unit, as decided. Batch 254's standalone
  attempts of tu_0024BF70 / tu_0024C7F0 live in `staging/nonmatching/<row>/` as standalone files
  (`#include "common.h"`, the types in the file, no staging/<row>.c), so the same here:
  `staging/nonmatching/tu_0033A640/func_0033A640.c` got the head of `staging/tu_0033A640.c`
  (includes, types, externs, helpers) and its best version (no `//==` line; header: STANDALONE
  since batch 255, re-run line without the staging file), and `staging/tu_0033A640.c` is deleted -
  no staging file of the row is left. `tools/check_parked.sh` on it: `OK 69.0% [standalone]`, the
  same score as against the staging file. (The item says "nothing of it is left in `staging/`";
  batch 254's place is under `staging/nonmatching/`, so the parked file stays there - the playbook
  line "kept as a standalone parked file (batch 254's way)" agrees.)
- **Join test (as item 251 step 3): the row tu_00221AA0 is StgAmbient.c's tail - the join
  stays.** `config/units.csv`: `StgAmbient,c,0x21E350-0x221B50,0x37BD90-0x37BE18,,` (was
  0x221AA0); `config/file_map.csv`: the StgAmbient.c `.text` row ends at 0x221B50, the row
  tu_00221AA0 is gone (it had no data rows); `config/functions.csv`: func_00221AA0's tu_name is
  `StgAmbient.c`. `src/StgAmbient.c` ends with `INCLUDE_ASM("asm/nonmatchings/StgAmbient",
  func_00221AA0);` (its head comment says the range). configure (no note, no warning), `--data`
  20 / 20 with `layout .rodata OK 2 items`, `ninja` **sha1 OK** at the first build.
- func_00221AA0 as C (at most two tries): **81.0%, parked** in `nonmatching/StgAmbient/func_00221AA0.c`
  (check_parked 81.0%). The GS fog-colour packet (slot 7's colour bytes, FOGCOL 0x3D at SPR
  0x158). Run 1 (4 forms): `*p++` words / indexed / u32 pointer stepped per qword 71.4%, `u64 *q`
  with `*q++` 81.0%; run 2 (5 forms): `q += 2` per qword 81.0% (three variants), the colour
  c[2]-first 66.7%, u32 steps 71.4%. The miss: the original builds the new pointer with three
  `addiu 0x10` (s0 + 0x10, + 0x10, + 0x10), ours folds the last two into one `+ 0x20`, which moves
  `sw zero, 4` and the 0xE / tag stores. Lead in the header: the qwords through inlines that
  return the advanced pointer (tu_00221B50.c's t221_w4 / t221_w2 form).

## Part 9 (step 3, as budget allowed): func_002DCC40 matched, func_002DD150 one more run

- **func_002DCC40** (tu_002DC670, parked by batch 254 at 99.1%): **MATCH**. One variants run of
  the two untried leads plus four more forms: the default kind `def` (a `u8` local) stored
  through `static inline u8 t2de_u8(int v) { return v; }` at **both** stores of the case
  "k && func_00277F50(c)" gives the original's `andi a0, s0, 0xFF` (100.0%); the wrapper at only
  the second store, an int copy and `(int)def & 0xFF` stay at 99.1%; the whole k-branch as an
  inline returning the kind 90.2% (int parameter) / 89.7% (u8). The body went into
  `src/tu_002DC670.c` in place of its `INCLUDE_ASM` (with the helpers t2de_lv1 / t2de_u8): 7 / 7,
  `--data` 2 / 2 with `layout .rodata OK 2 items`; `nonmatching/tu_002DC670/func_002DCC40.c`
  removed. Idiom in guide §6 (end of the batch 262 / 264 block).
- **func_002DD150** (same unit, 94.5%, register allocation): one run of six forms, none better -
  x as an int with or without an s16 cast at the calls 88.3%, the h[1] store through a second
  pointer 79.7%, the s16 wrapper around x 91.5% / around `e->f82 - 1` 94.5%, the min inline with
  int parameters 93.0%. Header updated (tries, two new untried ideas, its re-run line now points
  at `nonmatching/`, not the old staging path).

## Totals

- **43 functions** to matching C (4331 -> 4374), progress **70.176% -> 70.978%**, C units
  186 -> 193 (seven promotions; the StgAmbient join adds none). 10 commits, every one
  `VERIFY PASS` and `PUSH: OK` at the first try; sha1 OK throughout.
- Parked: new func_00221AA0 (81.0%, StgAmbient); carried from staging func_0033B6D0 (57.3%) and
  func_001D34B0 (95.1%); func_0033A640 (69.0%) a standalone file under `staging/nonmatching/`;
  func_002DCC40's parked file gone (matched). func_001D37B0 (the giant of tu_001D34B0) is asm,
  not attempted.
- Data defined in C for the first time: tu_00221B50 (`.data` 0x369BA0-0x369F60, `.sdata`
  0x39C0EC), tu_0015FFD0 (`.sdata` 0x39BF70-0x39BF78, with `#pragma explicit_zero_data`).
  Headers: `int func_00222FF0` (types.h), `int func_001C5F00` (StateDemo.h); both checked with
  `tools/harness_all.py` / `tools/check_parked.sh` unchanged.

## Timing of the faster `tools/verify.sh` (what the user asked about)

Every commit timed from the start of `tools/commit_batch.sh` to its `RESULT:` line (full
verify - build, sha1, progress, every unit - then commit and push), while the harness agent
(batch 278) worked at the same time:

| commit | part | seconds |
|---|---|---|
| 6913b6a | 0 (tools / guide) | 150 |
| bec9dd7 | 1 tu_00221B50 | 153 |
| afa38d0 | 2 tu_0015FFD0 | 161 |
| da643c1 | 3 tu_00339C10 | 162 |
| 51c5744 | 4 tu_0033A180 | 152 |
| 92f795b | 5 tu_0033AAC0 | 155 |
| 0b4932b | 6 tu_0033B5C0 | 159 |
| 6c9fb85 | 7 tu_001D34B0 | 163 |
| 1f8d48c | 8 join / standalone | 161 |
| d5a5c88 | 9 func_002DCC40 | 168 |

About **2.6 minutes per commit** (150-168 s, mean 159 s) against about **12 minutes** per
commit in batches 251 / 253: roughly 4.5 times faster, steady over the batch (the slow rise
follows the growing number of C units). No failure, no retry, no push trouble, no result that
differed from the agent's own checks before the commit. One small thing: while a commit's
`configure` regenerates `asm/`, a read of `asm/` (a Grep of mine) found it missing for a moment -
read-only tools should not read `asm/` during a commit (the brief's rule for `mwcc_try.py` on
`src/` covers the same window). The agent's own checks between commits were not faster: a
`ninja` after a header change still took about 2-3 minutes and `configure` about 70 s.

## What remains

- From this item: func_001D37B0 (asm, the giant), func_0033B6D0 57.3%, func_001D34B0 95.1%,
  func_00221AA0 81.0% (lead: the qwords through inlines that return the advanced pointer),
  func_0033A640 69.0% (standalone), func_002DD150 94.5% (two untried ideas in its header).
- Step 3 leftovers not touched this batch: func_0017CFA0 66.7%, func_00211A80 84.4%,
  func_00150080 91.5%; untried relatives SceneTitle 0x29E680 / 0x29F470 (of func_0029DE40),
  PartsSugo6 0x299650, tu_0027C110 0x287030, cmnparts 0x1B04F0.

## For the next review

- The `layout` line of `--data` works on all 186 + 7 units (GAP only where an asm item sits);
  every new promotion with data printed `layout ... OK` before its build, and every build matched.
- New idioms: `#pragma explicit_zero_data on` / `reset` keeps zero-initialised definitions in
  `.sdata`; `u8 inline(int)` around a u8 store gives the original's `andi 0xFF` (guide §5 / §6).
- The join test held (StgAmbient.c ends at 0x221B50); the row name / tu_name rule is in guide §2.
- The item's wording "nothing of it is left in `staging/`" for tu_0033A640 and batch 254's place
  for standalone files (`staging/nonmatching/<row>/`) disagree; batch 254's way was followed.
- Timing: see the table above - 2.5-2.8 min per commit with an agent in the other lane.
