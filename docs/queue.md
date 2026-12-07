# Work queue

Written by the main session (Fable) a few batches ahead; refilled at every checkpoint.
Agents: do **your** item exactly as written, following `docs/agent_brief.md`.
`tools/commit_batch.sh` ticks `[ ]` → `[x]` when a batch is committed — do not edit this
file by hand.

Two lanes run side by side: one **real-build** agent and one **harness-only** agent.
Items of a lane are done top to bottom. An item with "Needs" may start only when the
batches it names are ticked.

**CHECKPOINT** lines are for the main session: stop launching, do the full review
(`docs/playbook.md` §4), refill this queue, report to the user.
A checkpoint comes after every **4 batches** (two pairs) — the user set this on 2026-11-28.

Last checkpoint: after batch 124 (2026-12-07; batches 121–124 are in `git log`).
**This sitting** (user, 2026-12-07): at most 4 or 5 checkpoint intervals, then the main
session stops by itself with the full handoff — so the last batch of the sitting is 136
at the latest (132 if the usage looks tight); the user may say stop earlier.
Next free batch number: **133** (real-build lane; 134 is taken), then 135.

---

## Real-build lane

### [x] 125 | real build | merge tu_0020ABD0's group A, tu_0023C8C0's small functions

Needs: 123 and 126 ticked.

1. Merge `staging/tu_0020ABD0.c` (batch 126: the unit's 44 functions under 0x260) into
   `src/tu_0020ABD0.c`, following the promotion list of `docs/notes/batch126.md`, as
   item 123 step 1 (same decision for a boundary finding). `tools/check_parked.sh`
   once. Idioms into guide §6.
2. tu_0023C8C0 (a C unit, 1 of 23 functions is C, nobody tried the rest): directly in
   `src/tu_0023C8C0.c`, "draft all, compile once" — 0x23C8C0 0x30, 0x240B70 0x30,
   0x2401F0 0x40, 0x23F180 0xA0, 0x23C8F0 0xB0, 0x23EA10 0xF0, 0x23F090 0xF0, 0x23EF90
   0x100, 0x23DCA0 0x130, 0x23E660 0x130, 0x23F220 0x1D0, 0x23E790 0x280. The unit's
   ten larger functions (0x3F0–0xD00) are not part of this item.
3. As budget allows: tu_0020ABD0's larger functions as templates, in this order —
   0x20B8A0 0x260, 0x20BF40 0x260, 0x20FE90 0x290, 0x20CFF0 0x2D0 (the
   70%-after-3-runs rule applies; batch 123 matched three such functions of
   tu_001F6F20 in 3–5 runs each once the unit's small functions were C).

Commit: `tools/commit_batch.sh build 125 "<what>" staging/tu_0020ABD0.c`
(add `staging/nonmatching/tu_0020ABD0` if the group has parked files).

### [ ] 127 | real build | promote the file around tu_0025A2A0 (group 1), tu_00161620's small functions

Needs: 125 and 128 ticked.

1. Promote `staging/tu_00258A10.c` (batch 128: group 1, 0x258A10–0x25ADF0), following
   the promotion list of `docs/notes/batch128.md`. Decision (main session): batch 128
   checks whether the file-map rows 0x258A10–0x25CDA0 (13 rows, 88 functions) are one
   source file; if its notes say so, merge those rows into one C unit named
   tu_00258A10 as batch 107 did (`docs/notes/batch107.md` section 1: the merge alone
   first — sha1 OK and the same progress number — then the staging functions; fall
   back to the narrowest merge that matches). If the notes say the rows are separate
   files, promote each row that has matching functions as its own unit with
   `tools/promote.py`. The sha1 gate is the judge.
2. tu_00161620 (a C unit, 1 of 22 functions is C, nobody tried the rest): directly in
   `src/tu_00161620.c`, "draft all, compile once" — 0x161F20 0x80, 0x161620 0x90,
   0x1616B0 0xE0, 0x1622C0 0x120, 0x162C90 0x130, 0x1617E0 0x140, 0x162870 0x160,
   0x163BB0 0x180, 0x163780 0x1C0, 0x164400 0x1D0, 0x1645D0 0x240, 0x163510 0x270,
   0x163940 0x270, 0x1629D0 0x2C0.
3. As budget allows: the unit's next larger functions as templates — 0x161FA0 0x320,
   0x1631E0 0x330, 0x163D30 0x360, 0x164090 0x370 (the 70%-after-3-runs rule applies).

Commit: `tools/commit_batch.sh build 127 "<what>" staging/tu_00258A10.c`
(add `staging/nonmatching/tu_00258A10` if the group has parked files).

**CHECKPOINT after 127 and 128 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 129 | real build | merge tu_001E2F60's group A, tu_002BBF00's large functions

Needs: 127 and 130 ticked.

1. Merge `staging/tu_001E2F60.c` (batch 130: the unit's 47 functions under 0x200) into
   `src/tu_001E2F60.c`, following the promotion list of `docs/notes/batch130.md`, as
   batch 123 did (`docs/notes/batch123.md` item 1; `INCLUDE_RODATA` lines for tables
   inside the `.rodata` range, guide §5). Decision (main session): a boundary finding
   of batch 130 is handled as in batch 107 (the merge of the rows alone first, sha1 OK
   and the same progress number; fall back to the old rows). `tools/check_parked.sh`
   once. Idioms into guide §6.
   **Decision (main session) on batch 130's boundary finding** (`docs/notes/batch130.md`
   "Unit boundary"): confirmed — the unit becomes 0x1E2F60–0x1EA370 (the file-map row
   tu_001EA080 with its 3 functions is the end of this file; `config/units.csv` and
   the `.text` rows as the notes give them). First the widening alone (sha1 OK and
   the same progress number), then the staging functions with func_001E2FB0 /
   func_001E3010 static; fall back to the old rows if the widening does not match.
   `.data`: the row 0x369090–0x3690F0 (the two handler tables) goes to tu_001E2F60;
   D_003690F0 (0x3690F0–0x369110, read by StateConfig and PartsSugo6) keeps a row of
   its own and stays in the data asm — its owner is not decided here. func_001E6A60
   matches only with func_001E6640's C above it: both stay `INCLUDE_ASM` (their files
   go to `nonmatching/tu_001E2F60/` with that note).
2. tu_002BBF00's large functions as templates, in the order batch 121 suggested
   (`docs/notes/batch121.md` "What remains"): 0x2BCC40 0x4B0 (two of its three callers
   are C), 0x2BDFE0 0x480, 0x2C1570 0x500, 0x2BDA50 0x590 (calls the C 0x2BD6C0). The
   70%-after-3-runs rule applies; a function that is one difference short after 6
   runs is parked there. Not in this item: 0x2BC070, 0x2BD0F0, 0x2BE460, 0x2BEE40,
   0x2BFA60, and 0x2C04C0 (parked 98.9%, no retry).

Commit: `tools/commit_batch.sh build 129 "<what>" staging/tu_001E2F60.c`
(add `staging/nonmatching/tu_001E2F60` if the group has parked files).

### [ ] 131 | real build | merge group 2 of tu_00258A10's file, tu_00196E60's small functions

Needs: 129 and 132 ticked.

1. Merge `staging/tu_00258A10.c` (batch 132: group 2, 0x25ADF0–0x25CDA0) into the unit
   item 127 made of the file (`src/tu_00258A10.c`, or the row units item 127 chose —
   `docs/notes/batch127.md`), following the promotion list of `docs/notes/batch132.md`.
   `tools/check_parked.sh` once. Idioms into guide §6.
2. tu_00196E60 (a C unit, 0x196E60–0x197AB0, 4 of 33 functions are C, nobody tried the
   rest; `.bss` 0x4DDFC0–0x4E02AA by the file map): directly in `src/tu_00196E60.c`,
   "draft all, compile once" — 0x196E60 0x20, 0x196E80 0x20, 0x196EA0 0x20, 0x196EC0
   0x20, 0x196EE0 0x90, 0x196F70 0x10, 0x196F80 0x20, 0x196FA0 0x10, 0x196FB0 0x50,
   0x197000 0x10, 0x197010 0x50, 0x197060 0x10, 0x197210 0x90, 0x1972A0 0x30, 0x1972D0
   0x50, 0x197320 0x50, 0x197370 0x70, 0x1973E0 0x20, 0x197400 0x170, 0x197570 0x40,
   0x1975B0 0x30, 0x1975E0 0x40, 0x197690 0x100, 0x197790 0xC0, 0x197850 0x10, 0x197860
   0x120, 0x197980 0x50, 0x1979D0 0x40, 0x197A10 0xA0. The asm unit after it,
   tu_00197AB0 (43 functions, 0x197AB0–0x19A520, then sc_ubase), may be the same source
   file: write what you see (a static callee, shared `.bss`, a register kept across a
   call) under "Unit boundary" in the notes; do not merge in this item.

Commit: `tools/commit_batch.sh build 131 "<what>" staging/tu_00258A10.c`
(add `staging/nonmatching/tu_00258A10` if the group has parked files).

**CHECKPOINT after 131 and 132 are both ticked (every 4 batches).**

---

## Harness-only lane

### [x] 126 | harness-only | tu_0020ABD0's group A: the 44 untried functions under 0x260 (staging)

The C unit **tu_0020ABD0** (0x20ABD0–0x210220) has 2 of its 57 functions in C; nobody
tried the rest. Work as batches 110 / 118 did (`docs/notes/batch118.md`: copy
`src/tu_0020ABD0.c` into your scratch directory at the start; the new file
`staging/tu_0020ABD0.c` takes its types from it). Group A, the 44 functions under
0x260: 0x20ABD0 0x80, 0x20B060 0x200, 0x20B260 0x1E0, 0x20B750 0x150, 0x20BB00 0x90,
0x20BB90 0x20, 0x20C1A0 0xC0, 0x20C260 0x60, 0x20C2C0 0x90, 0x20C350 0xE0, 0x20C430
0x160, 0x20C590 0xC0, 0x20C650 0x1B0, 0x20C800 0xD0, 0x20C8D0 0x1D0, 0x20CAA0 0x150,
0x20CBF0 0x100, 0x20CCF0 0xC0, 0x20CDB0 0x240, 0x20D600 0x240, 0x20D840 0x50, 0x20D8D0
0x60, 0x20D970 0x20, 0x20D990 0x20, 0x20D9B0 0x30, 0x20D9E0 0x20, 0x20DA00 0x90,
0x20DA90 0xF0, 0x20DB80 0xC0, 0x20DC40 0x220, 0x20DE60 0x50, 0x20DEB0 0x120, 0x20DFD0
0x130, 0x20E100 0x40, 0x20EC00 0x240, 0x20EE40 0x1F0, 0x20F030 0x110, 0x20F140 0x1A0,
0x20F690 0x230, 0x20F8C0 0xF0, 0x20F9B0 0x180, 0x20FB30 0x40, 0x20FB70 0x40, 0x210120
0x100. Not in this group (group B, later): 0x20AC50 0x410, 0x20B440 0x310, 0x20B8A0
0x260, 0x20BBB0 0x390, 0x20BF40 0x260, 0x20CFF0 0x2D0, 0x20D2C0 0x340, 0x20E140 0xAC0,
0x20F2E0 0x3B0, 0x20FBB0 0x2E0, 0x20FE90 0x290. "Draft all, compile once", smallest
first. Run `tools/loop_guards.py --unit tu_0020ABD0` first (0x20AC50 and 0x20BBB0 were
named as loop-guard candidates once). Check both ends of the unit as
`docs/agent_brief.md` §5 says (file map: low confidence; tu_0020A1F0 before it and
tu_00210220… after it are asm).

Notes → `docs/notes/batch126.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 126 "<what>" staging/tu_0020ABD0.c`
(add `staging/nonmatching/tu_0020ABD0` if the group has parked files).

### [x] 128 | harness-only | the file around tu_0025A2A0: boundary and group 1, 0x258A10–0x25ADF0 (staging)

New file `staging/tu_00258A10.c`. The 13 file-map rows 0x258A10–0x25CDA0 (88
functions) are probably one source file: tu_00258A10 and tu_00258DC0 share the `.bss`
D_005A4FF0 / D_005BD9C0 with tu_00259330, tu_002595C0, tu_00259B30, tu_0025A0E0 and
tu_0025A2A0 (`docs/notes/batch98.md`; the file map's `.data` row of the C unit
tu_00257480 before it, 0x36C6C0–0x36C708, reaches into tu_0025A2A0's data — so look at
that start too; after it is tu_0025CDA0, asm). **First** settle the boundary with the
evidence of `docs/notes/batch106.md` "Unit boundary" (a static callee needed by
callers in several rows, `.bss` / `.sbss` in reverse text order across the rows, a
table mixing rows, a register kept across a call) and write it under "Unit boundary";
report `NEEDS FABLE: yes — boundary` only if the file is wider than 0x258A10–0x25CDA0
or the rows turn out to be separate files. File-map data rows of tu_0025A2A0:
`.rodata` 0x38AD40–0x38BBE0, `.sdata` 0x39C128–0x39C138, `.sbss` 0x39C6F0, `.bss`
0x5A4F60–0x5BDC00 (check with `tools/refs.py` / `tools/rodata_range.py`).
Group 1 (45 functions): 0x258A10 0x160, 0x258B70 0x230, 0x258DA0 0x20, 0x258DC0 0x60,
0x258E20 0x1C0, 0x258FE0 0x70, 0x259050 0x180, 0x2591D0 0x20, 0x2591F0 0x20, 0x259210
0xC0, 0x2592D0 0x60, 0x259330 0x150, 0x259480 0x140, 0x2595C0 0x1F0, 0x2597B0 0x170,
0x259920 0x20, 0x259940 0x20, 0x259960 0xF0, 0x259A50 0xC0, 0x259B10 0x20, 0x259B30
0x50, 0x259B80 0x1D0, 0x259D50 0xF0, 0x259E40 0x280, 0x25A0C0 0x20, 0x25A0E0 0x40,
0x25A120 0xA0, 0x25A1C0 0x70, 0x25A230 0x70, 0x25A2A0 0x20, 0x25A2C0 0x20, 0x25A2E0
0xF0, 0x25A3D0 0xB0, 0x25A480 0x130, 0x25A5B0 0x140, 0x25A6F0 0x20, 0x25A710 0x40,
0x25A750 0xB0, 0x25A800 0x70, 0x25A870 0x100, 0x25A970 0x20, 0x25A990 0x40, 0x25A9D0
0x110, 0x25AAE0 0x70, 0x25AB50 0x2A0. The repeated shapes (a 0x20 function followed by
two or three small ones, several times) look like sibling families — one macro or one
shared static helper per family. "Draft all, compile once". Group 2 (0x25ADF0–0x25CDA0,
43 functions) is a later item. Run `tools/loop_guards.py` on the rows first.

Notes → `docs/notes/batch128.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 128 "<what>" staging/tu_00258A10.c`
(add `staging/nonmatching/tu_00258A10` if the group has parked files).

**CHECKPOINT after 127 and 128 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [x] 130 | harness-only | tu_001E2F60's group A: the 47 untried functions under 0x200 (staging)

The C unit **tu_001E2F60** (0x1E2F60–0x1EA080, between tu_001DEA00 (asm) and
StateConfig (a C unit); file map: `.data` 0x369060–0x369090, `.rodata`
0x37AFA0–0x37AFC0, `.sbss` 0x39C5C8–0x39C5E0, `.bss` 0x582630–0x582950) has 1 of its 70
functions in C; 0x1E3580 is parked (`nonmatching/tu_001E2F60/`), nobody tried the
rest. Work as batch 124 did for tu_001F6F20 (`docs/notes/batch124.md`: copy
`src/tu_001E2F60.c` into your scratch directory at the start; the new file
`staging/tu_001E2F60.c` takes its types from it). Group A, the 47 functions under
0x200: 0x1E2F60 0x50, 0x1E2FB0 0x60, 0x1E3010 0x80, 0x1E3090 0x70, 0x1E3100 0x40,
0x1E3140 0x30, 0x1E3170 0x30, 0x1E31A0 0x40, 0x1E31E0 0x50, 0x1E3230 0x60, 0x1E37F0
0x80, 0x1E3870 0x90, 0x1E3900 0x70, 0x1E3970 0x60, 0x1E39D0 0x1C0, 0x1E3B90 0x90,
0x1E4150 0x150, 0x1E42A0 0x70, 0x1E4310 0x60, 0x1E4370 0x160, 0x1E4730 0x1F0, 0x1E5160
0xD0, 0x1E5460 0x1D0, 0x1E5630 0x110, 0x1E5740 0x110, 0x1E5AB0 0xE0, 0x1E5B90 0x100,
0x1E5C90 0xD0, 0x1E6010 0x70, 0x1E6390 0x170, 0x1E6500 0x140, 0x1E6640 0x170, 0x1E6A60
0x130, 0x1E6B90 0xB0, 0x1E6C40 0x1B0, 0x1E6DF0 0x110, 0x1E6F00 0x140, 0x1E8540 0x100,
0x1E8640 0xB0, 0x1E86F0 0x150, 0x1E8840 0x160, 0x1E89A0 0x80, 0x1E8A20 0xA0, 0x1E8AC0
0x30, 0x1E8AF0 0x40, 0x1E8B30 0x40, 0x1E91C0 0x50. Not in this group (group B,
later): 0x1E3290 0x2F0, 0x1E3580 0x270 (parked), 0x1E3C20 0x2C0, 0x1E3EE0 0x270,
0x1E44D0 0x260, 0x1E4920 0x2F0, 0x1E4C10 0x550, 0x1E5230 0x230, 0x1E5850 0x260,
0x1E5D60 0x2B0, 0x1E6080 0x310, 0x1E67B0 0x2B0, 0x1E7040 0x360, 0x1E73A0 0x6E0,
0x1E7A80 0x280, 0x1E7D00 0x320, 0x1E8020 0x270, 0x1E8290 0x2B0, 0x1E8BE0 0x5E0,
0x1E9210 0x210, 0x1E9420 0x660, 0x1E9A80 0x600. "Draft all, compile once", smallest
first. Run `tools/loop_guards.py --unit tu_001E2F60` first. Check both ends of the
unit as `docs/agent_brief.md` §5 says (file map: low confidence, "data interleaves:
bss, rodata" at its start).

Notes → `docs/notes/batch130.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 130 "<what>" staging/tu_001E2F60.c`
(add `staging/nonmatching/tu_001E2F60` if the group has parked files).

### [ ] 132 | harness-only | the file around tu_0025A2A0, group 2: 0x25ADF0–0x25CDA0 (staging)

Needs: 127 ticked (group 1 is in the build then; read `docs/notes/batch128.md` and
`batch127.md` for the file's facts, its unit name and its types; copy the unit's
`src/` file into your scratch directory at the start).

New file `staging/tu_00258A10.c` with group 2 of the file, the 43 functions
0x25ADF0–0x25CDA0: 0x25ADF0 0x20, 0x25AE10 0x20, 0x25AE30 0xB0, 0x25AEE0 0xC0, 0x25AFA0
0x20, 0x25AFC0 0x20, 0x25AFE0 0xB0, 0x25B090 0xC0, 0x25B150 0xB0, 0x25B200 0xF0,
0x25B2F0 0x20, 0x25B310 0x40, 0x25B350 0xC0, 0x25B410 0x80, 0x25B490 0x70, 0x25B500
0x20, 0x25B520 0x40, 0x25B560 0xC0, 0x25B620 0x70, 0x25B690 0xD0, 0x25B760 0x2D0,
0x25BA30 0x200, 0x25BC30 0x190, 0x25BDC0 0xD0, 0x25BE90 0xE0, 0x25BF70 0xB0, 0x25C020
0x180, 0x25C1A0 0x210, 0x25C3B0 0x100, 0x25C4B0 0x70, 0x25C520 0xC0, 0x25C5E0 0x130,
0x25C710 0x70, 0x25C780 0xF0, 0x25C870 0x120, 0x25C990 0x40, 0x25C9D0 0x70, 0x25CA40
0x120, 0x25CB60 0x60, 0x25CBC0 0x90, 0x25CC50 0x90, 0x25CCE0 0x70, 0x25CD50 0x50
(plus whatever group 1 left untried, listed in `docs/notes/batch128.md` "What
remains", as budget allows). Sibling families of group 1 come first (stamp each from
its matched sibling). "Draft all, compile once".

Notes → `docs/notes/batch132.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 132 "<what>" staging/tu_00258A10.c`
(add `staging/nonmatching/tu_00258A10` if the group has parked files).

**CHECKPOINT after 131 and 132 are both ticked (every 4 batches).**

### [ ] 134 | harness-only | tu_00197AB0 from scratch (staging), boundary to tu_00196E60

(Launched early, beside batch 127: it needs nothing.)

New file `staging/tu_00197AB0.c` for the asm unit between tu_00196E60 (a C unit,
0x196E60–0x197AB0, 4 of its 33 functions are C — `src/tu_00196E60.c` for shared types;
copy it into your scratch directory at the start, queue item 131 will work in that
file later) and sc_ubase (a C unit, 0x19A520–0x19AD10): text 0x197AB0–0x19A520, 43
functions — 0x197AB0 0x160, 0x197C10 0x140, 0x197D50 0xD0, 0x197E20 0x1F0, 0x198010
0x80, 0x198090 0x80, 0x198110 0x60, 0x198170 0x180, 0x1982F0 0x150, 0x198440 0x90,
0x1984D0 0x30, 0x198500 0x110, 0x198610 0x1F0, 0x198800 0x340, 0x198B40 0xE0, 0x198C20
0x1F0, 0x198E10 0xB0, 0x198EC0 0x120, 0x198FE0 0x70, 0x199050 0x80, 0x1990D0 0x50,
0x199120 0x220, 0x199340 0xC0, 0x199400 0x80, 0x199480 0x90, 0x199510 0x90, 0x1995A0
0x1C0, 0x199760 0x80, 0x1997E0 0x100, 0x1998E0 0x120, 0x199A00 0x100, 0x199B00 0x70,
0x199B70 0xB0, 0x199C20 0xE0, 0x199D00 0x80, 0x199D80 0xA0, 0x199E20 0x110, 0x199F30
0x120, 0x19A050 0xA0, 0x19A0F0 0x1E0, 0x19A2D0 0xF0, 0x19A3C0 0xB0, 0x19A470 0xB0.
File map: `.rodata` 0x3777D0–0x3779E0 (8 items; check with `tools/refs.py` /
`tools/rodata_range.py`); tu_00196E60's `.bss` row is 0x4DDFC0–0x4E02AA. The file
map's confidence is low at both ends: **first** settle whether this is part of
tu_00196E60's source file (or of sc_ubase's) with the evidence of
`docs/notes/batch106.md` "Unit boundary" (a static callee needed across the row
border, `.bss` / `.sbss` in reverse text order across the rows, a table mixing rows,
a register kept across a call) and write it under "Unit boundary"; report
`NEEDS FABLE: yes — boundary` if it is part of a neighbour's file (the staging file
is still this one, with its types taken from the src copy). Run
`tools/loop_guards.py --unit tu_00197AB0` first. "Draft all, compile once", smallest
first; 0x198800 (0x340) last.

Notes → `docs/notes/batch134.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 134 "<what>" staging/tu_00197AB0.c`
(add `staging/nonmatching/tu_00197AB0` if the unit has parked files).

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

- **Open units that are still almost all asm** (found at the checkpoint after batch 120
  with `tools/funcasm.py --unit <unit>`: units that entered the build in batch 10 for
  one or two VU0 functions and were never worked through). Functions still asm /
  total after batch 123: tu_0027C110 96 / 97 (0xC890; about twenty 0x20–0x30 accessors
  near 0x2876C0), tu_001E2F60 69 / 70 (items 130 / 129; group B = its 22 functions of
  0x200 and more), tu_00147B30 63 / 65 (0x83D0; one function of 0x3C60), tu_0020ABD0
  55 / 57 (items 126 / 125; group B = 11 functions of 0x260 and more), tu_00332E20
  50 / 56, tu_00196E60 29 / 33 (item 131; tu_00197AB0 after it, 43 functions 0x2A70,
  is asm and may be the same file), tu_0023C8C0 22 / 23 (item 125 takes the 12 small
  ones), tu_00161620 21 / 22 (item 127 takes the 14 small ones), tu_002BBF00 10 / 24
  (all large; item 129 takes four). Done: tu_001DDC50 11 / 11, tu_001F6F20 43 / 45
  (two parked). Two ways work: a staging group of the 40–50 smallest functions and its
  merge in the next real-build batch (124 → 123: 39 functions), and, for a unit's
  10–15 small functions, directly in the build as a real-build item's second step
  (batch 121: 13 of 13; batch 123: 10 of 10 plus three large ones in 3–5 runs each).
  Order after items 125–132: tu_0027C110's small half (staging), tu_00147B30's small
  half (staging), tu_00197AB0 (staging, with the boundary to tu_00196E60), tu_00332E20,
  tu_001E2F60's group B and tu_0020ABD0's group B as real-build templates. Unopened:
  tu_001DEA00 (80 functions, 0x4560, after tu_001DE8B0), tu_0024A2C0 (after
  tu_002488C0; its func_0024A440 reads that unit's D_0059AB28).
- From batches 121–124: parked — tu_001F6F20 0x1F6F20 (99.0%, one `addu` operand order,
  9 runs) and 0x1F8580 (95.2%: the original reloads x and z after the `> 0` tests);
  the pair study's lever did not move tu_00300360 0x301530 (48 forms) or tu_00236970
  0x236C40 (24 forms) — both wait for a study of the FP side / compiler IVs. New
  levers worth one `//%%perm` run on parked functions whose only difference is spill
  offsets or which locals spill: spill homes and slots are laid out in declaration
  order (batch 122), a copy through an inline against a declared block local (batch
  123, 0x1F7160). Header candidates: `mode_req` / `mode_step` have a third copy
  (tu_001DDC50's `tdc_mode_req` / `tdc_mode_step`) — one inline in types.h;
  `func_0018C890` (tu_0018C480.c) is declared locally in two units with two types;
  tu_002488C0's conflicts with effect.c (`int side` against `u8 k` for func_00249D30 /
  D60 / E00, `Fx59AB28` against `T24Rec`, func_001CEFA0 missing from effect.h,
  func_0016B230 in three units; effect.c's comment on func_0016B230 names the wrong
  unit). Chores: `config/file_map.csv` line 813 (SeManager.c's `.bss` row
  0x59AA90–0x5A1C04) covers tu_002488C0's D_0059AB28 — split it when the map is next
  corrected; `rodata_range.py` words an extern that has an `INCLUDE_RODATA` line both
  as "keep it an extern" and "ok".
- From batches 117–120: parked — tu_002BBF00 0x2C04C0 (98.9% after its 12-run cap; two
  forms, each one difference short: a loop counter's second web, or a goto loop's
  closing test inverted in a middle else-if arm — `docs/notes/batch117.md`);
  tu_00300360 0x301530 (92.0%, FPR numbering; lead in `docs/notes/batch120.md`, item
  121 step 4) and 0x30AFA0 (97.0%, 3 more runs changed nothing); tu_001D5740 0x1D5740
  (95.7%) / 0x1D5B10 (83.3% best form). The pair study (batch 120) gave a rule — a
  value still over the degree limit when the allocator reaches it is coloured first;
  a local escapes when the loop counters and short temps are numbered before it — and
  one match; its lever is worth one `--variants` run (declaration orders that include
  the loop counters) on any parked function whose original gives a parameter the
  lowest s-register. Not reached by it: large groups with spills (ScenePreBattle
  0x2D0970, tu_00236970 0x2374F0 — the spill choice, a possible next study), the
  parameter's spill slot (tu_00257480 0x257A50, ObjAction 0x2B9B40 — a slot-order
  question), operand order (tu_00300360 0x309C20 / 0x30A990, RelayCamera). Scan list
  of 16 register-only parked functions: `docs/notes/batch120.md` "Scan". Leads from
  batch 119: a callee prototype that is too wide (`int` for a byte the callee masks)
  costs a saved register in the caller — scan asm callees that pass an argument
  register unmasked to a masking callee; the materialised `||` (an assignment, then
  `if (!v) v = …`) for parked functions with `xori; sltiu; bnez` where ours has `beq`.
  Header candidates: `D_0039C4A4` (MotionManager.c and tu_00300360.c), `T301_MICRO20`
  as a vu0.h macro when a second unit needs it, `func_002CEE80` into
  ScenePreBattle.h when 0x2C04C0 matches, `D_004FC4AC` once `Obj4F5940` has a type.
- From batches 113–116: parked — StatePostBattle 0x22DAF0 (74.4% after 7 runs: the
  original computes the seen-bit address and mask a second time for the store, and
  reloads a value after a struct copy; when it is promoted `D_004E584B`, `D_005EC594` /
  `596` / `598` / `59C` move to types.h and `func_0031FE60(int)` to saveload.h);
  tu_00236970 0x238A50 (91.4% after its cap), 0x2374F0 (96.9%), 0x2391A0 (97.1%);
  ScenePreBattle 0x2D0970 (89.1%, 3 more runs changed nothing) — the last three are
  members of the pair study (item 120); tu_00300360 0x309C20 / 0x30A990 / 0x30AFA0
  (99.0 / 98.6 / 97.0%); tu_001D5740 0x1D5740 (95.7%, the last two stores of each
  branch in the wrong order) and 0x1D5B10 (77.8%, a table address built in another
  order). Stage 0x195130 / 0x1954B0 match only standalone; in the unit they need
  func_00194F50 (parked 87.3%) as C above them — retry all three together when someone
  has an idea for 0x194F50. Idioms worth a scan of parked headers: a `volatile` local
  where the original reloads a stack variable whose address was passed out (batch 115
  fixed a sibling at once: grep "reload"); the `||` chain of early returns (`beqz at;
  nop; b epilogue` in the middle) and a load written before a return test that fills
  its delay slot (batch 116); a header prototype with `int` where the callee takes a
  pointer keeps the cast argument in a saved register (batch 114: effect.h, fixed in
  batch 115) — the argument-load study below has one more known case now.
  tu_001DD9B0 (4 functions) after tu_001DB650 and tu_001D5280 (2 functions) before
  tu_001D5740 are small asm neighbours of the two new units — candidates for a
  harness group together.
- From batches 109–112: parked — tu_00236970 0x2391A0 (97.1%, a swapped register pair:
  a load pair around a store to the same object, both values feed the next compare),
  0x238A50 (86.5%, item 115 gives it 3 runs); SceneCharaSel 0x2AC6E0 (68.5% after 3
  runs: its first loop is a register-allocation problem; the unit's `.rodata` range
  starts at 0x38D8F0 now); tu_001DB650 0x1DBC10 (97.4%, scheduling of the /44 magic
  constant and one nop) and 0x1DD0D0 (82.9%: parameters get the low registers,
  accumulators the high ones — batch 96's open case, a clean small sample). **Study
  candidate** with 3+ members now: "swapped pair / parameters coloured first"
  (0x1DD0D0, 0x2391A0, ObjAction 0x2B9B40, the RelayCamera pair below). tu_002BBF00
  0x2C04C0 (0x10B0) is not a twin of ScenePreBattle 0x2D3850 (item 117 has it as a
  template). tu_001DD9B0 (0x1DD9B0–0x1DDC50, 4 functions, called only from tu_001C3350)
  may be the rest of tu_001DB650's file — no hard evidence; test it when the unit is
  in the build. Idioms worth a scan of the parked files: a stray `nop` before a loop
  or after a `b` is an inline helper of the original (batch 112: a do-while count with
  `i = n = 0`; `if (f) return MIN(..); return 7;`); an extern `.rodata` table declared
  `const` is loaded once before a loop (batch 111: 57% → 82% on 0x238A50); an enum
  loop written `k <= 10` gives `slti at` (batch 109). D_0039C288 (`.sdata`,
  `{NULL, func_00308700}`) sits in tu_002F9D10's file-map row but belongs to
  tu_00300360 (also read by tu_0024EDC0 0x2500A0). Chore: `staging/nonmatching/`
  holds empty or old directories (`tu_00302200`, `StgAmbient`, `font`, `tu_0021DBE0`) —
  the next real-build item may look and remove what is empty or already in
  `nonmatching/`.
- From batches 105–108: the unit **tu_00300360**'s front still has 23 functions nobody
  tried (0x3003E0–0x301FC0: 0x3003E0 0x100, 0x300590 0x150, 0x3006E0 0x1C0, 0x3008A0
  0xE0, 0x300980 0x1C0, 0x300B80 0x100, 0x300C80 0x60, 0x300CE0 0x50, 0x300D30 0x120,
  0x300E50 0x130, 0x300F80 0x460, 0x3013E0 0x130, 0x301510 0x20, 0x301530 0x230,
  0x301760 0xB0, 0x301810 0x220, 0x301B80 0xC0, 0x301C40 0x140, 0x301D80 0xD0, 0x301E50
  0x50, 0x301EA0 0x60, 0x301F00 0xC0, 0x301FC0 0x240) — a harness group after items
  110 / 112; parked there: 0x3037D0 (98.2%), 0x306150 (94.3%, one extra copy of the
  size parameter). The boundary evidence that found this file (static callee needed,
  `.bss` / `.sbss` in reverse text order across file-map units, a table mixing units)
  is a cheap scan for other wrongly split files: the group around tu_0025A2A0
  (0x258A10–0x25CDA0, below) is the next candidate. Matrix study (batch 108): the
  grouped **vector** copy of StgAmbient 0x21EB30 and tu_00221B50 0x221C40 has a
  candidate form that is not proven (`docs/notes/batch108.md` "Not solved") — a short
  follow-up; tu_0034B300 0x34B680 has the matrix shape B (unit not open). The alignment
  rule (objects of 16+ bytes count as 16-aligned; a 4-aligned array member at offset
  16 / 32 / 48 is copied word by word) may explain parked functions with an unexpected
  `lwc1/swc1` row copy or `lq/sq`. tu_00236970: parked 0x2384D0 (97.1%); three
  prototypes wait for a header (`docs/notes/batch107.md`). `nonmatching/Stage/
  func_00195130.c` and `func_001954B0.c` show MATCH standalone but 87.3% in their
  headers — one look in the unit.
- From batches 101–104 (the temps study and what the real build left): batch 102's
  results for the register-only parked list of the bullet "From batches 93–96" below —
  sc_ctrl 0x18B130 needs its callees func_0018ADD0 / 0x18AAF0 / 0x18AC90 as static C
  above it first (0x18AAF0 is itself parked on the reread of `D_004E2F70`); StateShop
  0x2E3720 is not a register problem (the original reaches n628 through its own symbol
  D_005C5A58 — externs / data labels); RelayCamera 0x343710 / 0x343800: the `or` operand
  order is tied to the sums' colouring, lead = rule C's exception (a two-definition
  operand goes first); tu_00332E20 0x335220 is explained (the call result is numbered at
  its definition) but the code order cannot change; Bullet 0x1B4B70 / StgTexture
  0x1FCB90 did not move in 30 miniature forms each; scan leads not tried: tu_00151020
  0x152B30 (5 bad), StatePreBattle 0x231C50 (10 bad). Parked in tu_00236970 by batch
  103: 0x236970 (96.9%, the entry test reads a0, ours the s0 copy), 0x236C40 (92.3%, two
  strength-reduced IVs in swapped s-registers), 0x2374F0 (91.6%, s0 / s1 of dir / goal),
  0x238780 (70.1%). ScenePreBattle 0x2D0970 (89.1%, item 107 gives it 3 runs). The
  spill slot of a **parameter** is still open (ObjAction 0x2B9B40 89.7%, tu_00257480
  0x257A50 99.4%): the merge form of batch 98 works for a local (StgTexture 0x1FDAA0
  matched) but a parameter has one definition only. tu_00302200 0x3037D0 (98.2%: MWCC
  does not fold the frame offset into a stack-array read inside a vu0 `"r"` operand) —
  a small `tools/od.sh` question. Lead from 0x2374F0: the holes in the original's stack
  frame give the locals' real sizes (`int k[2]`, `u16 c[2]`) — try it on parked
  functions whose frame offsets are off by 4 or 8. One look: `tools/check_parked.sh`
  reports `nonmatching/Stage/func_00195130.c` and `func_001954B0.c` as MATCH standalone
  (they probably only match outside the unit — a linkage / unit-context question).
  Header candidates: ObjAction.c's `ActSlot`, `act_on` and its record for
  `include/ObjAction.h` (tu_00302200 copies them); `T302Hdr` is types.h's `Rec2081F0`;
  `D_00398E00` (floor prices, now in types.h) has no confirmed owner.
- From batches 97–100: MiniMap 0x21CC70 is parked at 95.7% since batch 97 (five same-unit
  callees made static closed the `v0` gap); its last 10 bad need func_0021A820 /
  func_0021ABF0 as static C above it (both parked on one FPU-colouring block), the other
  42 are the two MN_ARROW heads (index / base schedule, 8 spellings tried). The rule
  behind it — a temp stays out of `v0` when a static callee defined above never writes
  `v0` — is in guide §6 "Batch 97": check the same-unit callees' linkage in other parked
  functions with a "shifted by one register" diff. tu_00257480 0x257A50 (0xB20, 99.4%:
  only the 16-byte stack slot of parameter pb; `docs/notes/batch98.md`). tu_0021DBE0
  0x21DBE0 (97.6%) is still open after batch 97. tu_00258A10 and tu_00258DC0 belong to
  the group around tu_0025A2A0 (they share its `.bss` D_005A4FF0 / D_005BD9C0 with
  tu_00259330, tu_002595C0, tu_00259B30, tu_0025A0E0 — probably one file
  0x258A10–0x25CDA0, 80+ functions; a from-scratch candidate once its boundary is
  checked). The file map's `.data` row of tu_00257480 (0x36C6C0–0x36C708) reaches into
  tu_0025A2A0's data.
- Next study after item 102 (written out in the queue of the checkpoint after batch 96,
  `git show 4c47656:docs/queue.md`, item 102): **header prototypes and the order of a
  caller's argument loads** — batch 87's rule (the prototype a caller sees decides the
  order of its argument loads; an `(int)` cast of a pointer argument is evaluated
  first; a `u8` parameter moves a pass-through byte), batch 93's (an asm callee can take
  more arguments than its C callers pass); one known member (SceneCharaSel 0x2AF680),
  so scan for members first.
- At most two promotions per real-build batch.
- From batches 93–96: MiniMap 0x218550 (0x6C0, VU0, parked 60.9% — leads in its parked
  file: int return of func_00191070, a helper that takes the map pointer for the draw,
  the level byte in a form MWCC does not CSE) and 0x21CC70 (0xDE0, parked 60.2%, queue
  item 97 takes one look); StateShop 0x2E3720 (88.4%: batch 96's rule does not reach it —
  its swap is in hoisted compiler values of one loop preheader; idea: write the preheader
  values as source variables in the original's order); cmnparts 0x1AF990 (83.2% with
  batch 96's fix file; untried: make the code's web later so fn stays one web); the
  register-only parked functions batch 96 listed and item 97 does not take (StgTexture
  0x1FCB90, tu_00151020 0x152B30, Bullet 0x1B4B70, ModelSugo6 0x2E64B0, sc_ctrl
  0x18B130, StatePreBattle 0x233120 — temps, batch 84's recipe rather than batch 96's);
  header candidates: `D_004E3070` (MiniMap.c local extern, cmnparts' CpTex member),
  `SHOP_INFO2B` / `ShopGsOff` (StateShop.c only).
- Study candidate: **"shifted by one register" — MWCC skips `v0` as a temporary after a
  call** (MiniMap 0x21CC70, `docs/notes/batch95.md`); look for the same gap in other
  parked large functions first (`tools/scan_parked.py`), a study only with 3+ members.
- From batches 89–92: MiniMap 0x2191D0 (parked 93.6%: the order of one scissor word's
  terms; the volatile pins of 0x219F60 may stand for a spelling not yet found);
  `D_005C5418` is declared locally in StatePreBattle.c and StatePostBattle.c (a header
  candidate); the file map's `.data` row of ItemModel should end at 0x36C630 (D_0036C630
  is read only by tu_001B2E80) — correct it when that data moves into C; Field 0x18E410
  (parked 95.3%, prologue scheduling only) and StateShop 0x2DEA60 (parked 92.8%, a `b`
  with a filled delay slot + colouring); units not yet in C that keep a loop guard are
  listed in `docs/notes/batch90.md` (0x30BFF0 of tu_0030BFF0 is matched there in a
  minimal file).
- A from-scratch unit followed by its promotion in the next real-build batch is the
  best-paying pattern (batches 78 → 81, 82 → 83, 86 → 87: 55 functions, each promoted
  without a code change). Every named unit is open now; the next ones are unnamed
  `tu_*` units — prefer units next to a finished one (same family, shared types).
  Unopened units next to a C unit, 6+ functions (2026-12-06): tu_001DB650 (31 functions,
  0x2360, after StateBattle) and tu_001D5740 (20, 0x2D30, before it); tu_002488C0 (20,
  0x1A00, after sc_sysmsg); tu_00143B80 (14, 0x7C0, before font); tu_0029D080 (13, 0xA50,
  PartsSugo6 / SceneTitle); tu_00221B50 (12, 0x1720, before im_main; has the matrix
  template trap 0x221C40); tu_0015FFD0 (11, 0x1140, StateInitialize); tu_002EC250 (16,
  0x990, after FlagModel); tu_00342260 (15, 0x14B0) / tu_00343F40 (24, 0x2B90) around
  RelayCamera; tu_002DC670 (8, 0xD20, before StateShop); tu_002AF810 (7, 0xBB0,
  SceneCharaSel / SceneStageSel); the tiny tu_00217CC0 / tu_00217F50 (2 + 2 functions)
  before MiniMap.
- MiniMap's remainder (20 of 25 are C after batch 95): 0x21A820 (parked 97.5%) and its
  sibling 0x21ABF0 (0x410) share one FPU-colouring block — solve it once for both;
  0x2191D0, 0x218550 and 0x21CC70 are parked (above).
- StgAmbient's remainder (0x21FE00 matches since batch 93): 0x21EB30 (0xA20, the matrix-template trap);
  parked 0x21F9B0 (99.6%, one `mtc1` before a store instead of after), 0x2210F0 (96.2%,
  the filled `b` delay slot). 0x220860 matches since batch 91.
- Large functions of open units, as templates (good real-build filler): StatePostBattle
  0x22DAF0 (0x1AD0, the update, three jump tables — last); SceneCharaSel 0x2A9410
  (0x8A0, FPU); ScenePreBattle 0x2CDBF0, 0x2D0070, 0x2D0970, then the very large ones
  (`docs/notes/batch67.md`); tu_00147B30 0x14EAC0 (0x9D0, VU0 / FPU, has the vector
  template copy).
- VU0 functions beyond items 89 / 93 (ordinary large-function work since batch 80):
  SceneStageSel 0x2B1D00 (0x1290) / 0x2B2F90 (0x14D0) (both call func_002A76E0),
  ScenePreBattle 0x2D5580, SceneTitle's group starting with 0x2A7270 (0x29DE40,
  0x29E680, 0x29ECB0, 0x29F470, 0x2A11B0, 0x2A1970), MotionManager's 11 large ones.
- The colouring rule of batch 84, parked functions its notes name as the same class and
  nobody tried: Bullet 0x1B4B70, Stage 0x1941E0, StateConfig 0x1EB700 (stores with
  swapped base registers), StgTexture 0x1FE330 (FPU `min.s`), tu_00332E20 0x335830 (FPU
  `msub`). A retry needs a test first that shows the rule on that function.
- Parked, open subclasses (do not retry without a new idea): the value to rank first
  feeds the block's own branch (StatePreBattle 0x233120 — batch 87's `bne` operand /
  evaluation-order result in guide §6 "Batch 87" is an untried idea for it); a constant
  assignment in the switch block (StateTreasures 0x1EED10, 99.5%); a preset flag
  (StgTexture 0x1FCB90); StateShop 0x2E3720 (88.4%, a cyclic shift of five t-registers
  in a loop preheader) / 0x2DF380 (69.9%) / 0x2DF5C0 (76.4% with func_002DEA30 static) /
  0x2E18F0 (91.4%); SceneCharaSel 0x2AABA0 (97.7%: the original keeps the u16 index in
  an s-register and recomputes the table slot after a call) / 0x2AD970 (load after a
  branch); ScenePreBattle 0x2D9EA0 / 0x2CF4C0 / 0x2D1A40 (register pressure
  across the block); StatePostBattle 0x22BD20 (CSE of a duplicated division);
  tu_001E2F60 0x1E3580; RelayCamera 0x343710 / 0x343800, ModelSugo6 0x2E64B0, Field
  0x18D840; Stage 0x191570; SceneStageSel 0x2B5960 (63.8%, structure).
- cmnparts: 0x1AFF60 reaches 97.5% when func_001AF990's float parameters sit between its
  ints (batch 79; not applied because func_001AF990 is asm, parked 67.6%). When
  func_001AF990 is matched, use that parameter order there and in both callers.
- `= {0}` clear loop (batch 80; PartsSugo6 0x29B0B0 matched with it in batch 83): the
  same loop is in PartsSugo6 0x29967C and tu_00332E20 0x33603C.
- Template double copy, more members (`docs/notes/batch68.md`, `batch69.md`): the matrix
  shape — ScenePreBattle 0x2D48F0 (72.7%, third copy open), 0x2D3850, tu_002BBF00
  0x2C04C0, StgAmbient 0x21EB30 — a small second study; five hits in asm-only units
  (tu_00208EC0 0x2096E0, tu_00221B50 0x221C40, tu_00257480 0x257650, tu_0034B300
  0x34B680, tu_00352ED0 0x353990).
- SceneMugenSel is complete; optional: "%4d" / "%2d" (0x398E18 / 0x398E20) from C with
  the range 0x398E18–0x398E70 (`docs/notes/batch71.md`).
- Older units: PartsSugo6's remaining 21 (`docs/notes/batch55.md`), cmnparts' remainder,
  ModelSugo6's last 4, effect's remainder, sc_ctrl's last 32 (incl. 0x1851C0),
  tu_002BBF00's 0x2BCC40 / 0x2BD0F0 / 0x2C1570, Field, StgTexture 8, tu_00332E20,
  SceneTitle's LZ family / 0x2A9360.
- More study candidates for a harness-only slot: the matrix triple copy; "argument left
  in a register" prototypes in older units (batch 71 found sc_ctrl's `func_00183090`
  declared with one parameter instead of two); the reread of `D_004E2F70` (a `GameState`
  member at 0x44C0 — sc_ctrl 0x18AAF0 is parked on it); functions that should be
  `static` (batches 81 and 83: three callers matched only once their same-unit callee
  was static C — scan the C units for global functions with no caller outside the unit
  and no address in a table, and check their parked callers); `lui; sw; mtc1` vs
  `lui; mtc1; sw` (StgAmbient 0x21F9B0, if a second function shows it).
- Small chores: the file map's `.bss` boundary SceneTitle / SceneCharaSel is wrong by
  0xF8 (the work block starts at 0x5C1B00, batch 70) — correct `config/file_map.csv`
  when one of the two units next defines data; rewrite each parked file's score line
  from `tools/check_parked.sh` (several headers differ from the measured score, batches
  79 and 84); `tools/local_protos.py` for the next header clean-up (e.g. `func_001B4EF0`
  declared in five C files with five types; the inlines `mode_req` / `mode_step` /
  `spo_dd` exist in StateBattle, StatePreBattle, StatePostBattle, StateTreasures and
  Field — one copy in types.h; the table externs Field.c and MiniMap.c share); other
  units' views of MiniMap's work block (sc_ctrl ScMap / ScMapBuf, ScenePreBattle
  PbRec290, StatePreBattle SpbPlF) could share `MnMap` through MiniMap.h; StateConfig's
  `D_00582990` is probably StateTreasures' `TrList` shape; `ShopBits` in types.h carries
  StateShop's name (cosmetic).
