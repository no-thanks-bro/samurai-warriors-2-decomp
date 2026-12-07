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

Last checkpoint: after batch 120 (2026-12-07; batches 117–120 are in `git log`).
**This sitting** (user, 2026-12-07): at most 4 or 5 checkpoint intervals, then the main
session stops by itself with the full handoff — so the last batch of the sitting is 136
at the latest (132 if the usage looks tight); the user may say stop earlier.
Next free batch number: **129**.

---

## Real-build lane

### [x] 121 | real build | apply the pair study, promote tu_002488C0, tu_002BBF00's small functions

Needs: 122 ticked.

1. Apply the fix file of batch 120, `staging/fixes/tu_001DB650__func_001DD0D0.c`
   (`docs/notes/batch120.md` "Fix files": re-run its check command first; MATCH →
   `tools/apply_variant.py`, drop the `INCLUDE_ASM` line with its PARKED comment and
   prototype, delete the fix file and `nonmatching/tu_001DB650/func_001DD0D0.c`). Copy
   the block "For guide §6" of those notes into guide §6.
2. Promote `staging/tu_002488C0.c`, following the promotion list of
   `docs/notes/batch122.md`. Decision (main session): a new unit with
   `tools/promote.py`, unless batch 122 found that it is part of a neighbour's source
   file (sc_sysmsg is the C unit before it) — then merge the contiguous file-map rows as
   batch 107 did (`docs/notes/batch107.md` section 1). The sha1 gate is the judge.
3. tu_002BBF00 (a C unit since batch 10, but only 1 of its 24 functions is C and
   nobody tried its small ones): directly in `src/tu_002BBF00.c`, "draft all, compile
   once", smallest first — 0x2C0460 0x30, 0x2BC010 0x60, 0x2C1A70 0x70, 0x2BBF90 0x80,
   0x2BEDC0 0x80, 0x2BBF00 0x90, 0x2C1E50 0x150, 0x2BCAC0 0x180, 0x2C1FA0 0x1C0,
   0x2C0190 0x2D0, 0x2C1AE0 0x370, 0x2BD6C0 0x390, 0x2BF6C0 0x3A0. Types: the unit's
   file and `nonmatching/tu_002BBF00/func_002C04C0.c` (the pre-battle message window,
   `docs/notes/batch117.md`). The larger ones (0x2BCC40 0x4B0, 0x2C1570 0x500, …) are
   not part of this item.
4. As budget allows, the study's lever on its next members, one `--variants` run each
   (at most 2): tu_00300360 0x301530 (92.0%: dep / d / vn numbered before the short FP
   temps — `docs/notes/batch120.md` "Members") and tu_00236970 0x236C40 (two
   strength-reduced IVs swapped in s0 / s1: declaration orders that include the loop
   counters).

Commit: `tools/commit_batch.sh build 121 "<what>" staging/fixes staging/tu_002488C0.c`
(add `staging/nonmatching/tu_002488C0` if the unit has parked files).

### [x] 123 | real build | merge tu_001F6F20's staging group, tu_001DDC50's remainder

Needs: 121 and 124 ticked.

1. Merge `staging/tu_001F6F20.c` (batch 124) into `src/tu_001F6F20.c`, following the
   promotion list of `docs/notes/batch124.md` — a merge as batch 119 did it
   (`docs/notes/batch119.md` "Item 1: the merge"). Decision (main session): if batch
   124 reported that the file is wider than the unit (tu_001F5F00 before it is asm,
   SecretsScene after it is a C unit), widen the unit as batch 107 did (the merge of
   the rows alone first: sha1 OK and the same progress number; fall back to the old
   rows if it does not match). Run `tools/check_parked.sh` once after the merge. Copy
   the notes' new idioms into guide §6. Decision (main session) for the `.rodata`
   range 0x37B480–0x37B7B0 of the promotion list: the `INCLUDE_RODATA` lines are the
   first try (guide §4 has the macro's rules); if the three tables used only by C
   (D_0037B690 / 6E0 / 700) cannot be placed that way within two builds, keep their
   functions func_001F8DA0 / 0x1F8E60 / 0x1F8F10 as `INCLUDE_ASM` for now (their
   matching C goes to `nonmatching/tu_001F6F20/` with a note) and narrow the range to
   what gives sha1 OK. The staging group's parked files move to
   `nonmatching/tu_001F6F20/`.
2. tu_001DDC50 (a C unit, 0x1DDC50–0x1DE8B0, 1 of 11 functions is C, nobody tried the
   rest): directly in `src/tu_001DDC50.c`, "draft all, compile once" — 0x1DE860 0x20,
   0x1DE600 0x40, 0x1DE500 0x70, 0x1DE570 0x90, 0x1DE780 0xE0, 0x1DDC50 0x100, 0x1DDF60
   0x140, 0x1DE640 0x140, 0x1DDD50 0x210, then 0x1DE0A0 (0x460) as a template. Its asm
   neighbours are tu_001DD9B0 (4 functions, before it) and tu_001DE8B0 (0x1DE8B0 0x40,
   0x1DE8F0 0xA0, 0x1DE990 0x40, 0x1DE9D0 0x30, after it): if a function here matches
   only with one of theirs as static C above it, write that under "Unit boundary" in
   the notes and leave the rows as they are.
3. As budget allows (item 121 matched all of tu_002BBF00's small functions, so this
   replaces them): tu_001F6F20's three functions batch 124 did not reach — 0x1F8220
   0x360 (ten `.rodata` tables), 0x1F7160 0x440, 0x1F75A0 0x5A0 — as templates; the
   70%-after-3-runs rule applies.

Batch 126 (harness-only) writes `staging/tu_0020ABD0.c` and reads `src/tu_0020ABD0.c`
from a copy — do not touch that unit.
Commit: `tools/commit_batch.sh build 123 "<what>" staging/tu_001F6F20.c`
(add `staging/nonmatching/tu_001F6F20` if the group has parked files).

**CHECKPOINT after 123 and 124 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 125 | real build | merge tu_0020ABD0's group A, tu_0023C8C0's small functions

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
3. As budget allows: one of tu_0020ABD0's larger functions as a template — 0x20B8A0
   0x260, 0x20BF40 0x260, 0x20FE90 0x290, 0x20CFF0 0x2D0 (in this order; the
   70%-after-3-runs rule applies).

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

Commit: `tools/commit_batch.sh build 127 "<what>" staging/tu_00258A10.c`
(add `staging/nonmatching/tu_00258A10` if the group has parked files).

**CHECKPOINT after 127 and 128 are both ticked (every 4 batches).**

---

## Harness-only lane

### [x] 122 | harness-only | tu_002488C0 from scratch (staging)

New file `staging/tu_002488C0.c` for the unit after sc_sysmsg (a C unit,
0x2486C0–0x2488C0 — `src/sc_sysmsg.c` for shared types; check who calls whom): text
0x2488C0–0x24A2C0, 20 functions (0x2488C0 0x40, 0x248900 0x330, 0x248C30 0x460,
0x249090 0x310, 0x2493A0 0x320, 0x2496C0 0x2A0, 0x249960 0xD0, 0x249A30 0xA0, 0x249AD0
0xC0, 0x249B90 0x40, 0x249BD0 0x40, 0x249C10 0x60, 0x249C70 0xC0, 0x249D30 0x30,
0x249D60 0xA0, 0x249E00 0xB0, 0x249EB0 0xA0, 0x249F50 0x90, 0x249FE0 0xC0, 0x24A0A0
0x220; file map: `.data` 0x36C340–0x36C370 — check with `tools/refs.py`, find the
rest with `tools/rodata_range.py`). The file map's confidence is low at both ends
(before it sc_sysmsg, after it tu_0024A2C0): check them first as
`docs/agent_brief.md` §5 says, with the evidence of `docs/notes/batch106.md` "Unit
boundary" (a register kept across a call into the neighbour, a neighbour's static
callee, `.bss` / `.sbss` in reverse text order across the units, a table mixing units);
if the unit is part of a neighbour's file, say so under "Unit boundary" and report
`NEEDS FABLE: yes — boundary`. Run `tools/loop_guards.py --unit tu_002488C0` first. All
small functions "draft all, compile once", then 0x248C30 (0x460) as a template.

Notes → `docs/notes/batch122.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 122 "<what>" staging/tu_002488C0.c`
(add `staging/nonmatching/tu_002488C0` if the unit has parked files).

### [x] 124 | harness-only | tu_001F6F20's 44 untried functions (staging)

The C unit **tu_001F6F20** (0x1F6F20–0x1FA130, before SecretsScene; `.rodata`
0x37B710–0x37B750 in `config/units.csv`) has only func_001F90B0 in C; nobody tried its
other 44 functions. Work as batches 110 / 118 did for tu_00300360
(`docs/notes/batch118.md`: copy `src/tu_001F6F20.c` into your scratch directory at the
start; the new file `staging/tu_001F6F20.c` takes its types and declarations from it):
0x1F6F20 0x190, 0x1F70B0 0xB0, 0x1F7160 0x440, 0x1F75A0 0x5A0, 0x1F7B40 0xF0, 0x1F7C30
0x140, 0x1F7D70 0x370, 0x1F80E0 0xB0, 0x1F8190 0x90, 0x1F8220 0x360, 0x1F8580 0x2F0,
0x1F8870 0x100, 0x1F8970 0x80, 0x1F89F0 0x2F0, 0x1F8CE0 0xC0, 0x1F8DA0 0xC0, 0x1F8E60
0xB0, 0x1F8F10 0xC0, 0x1F8FD0 0x60, 0x1F9030 0x80, 0x1F9120 0x70, 0x1F9190 0xA0,
0x1F9230 0xA0, 0x1F92D0 0x60, 0x1F9330 0x60, 0x1F9390 0x80, 0x1F9410 0x170, 0x1F9580
0x100, 0x1F9680 0x70, 0x1F96F0 0xD0, 0x1F97C0 0x30, 0x1F97F0 0x60, 0x1F9850 0x60,
0x1F98B0 0x60, 0x1F9910 0x60, 0x1F9970 0x130, 0x1F9AA0 0x110, 0x1F9BB0 0x110, 0x1F9CC0
0xC0, 0x1F9D80 0xA0, 0x1F9E20 0xA0, 0x1F9EC0 0x100, 0x1F9FC0 0x100, 0x1FA0C0 0x70.
"Draft all, compile once", smallest first; 0x1F7D70 (0x370), 0x1F8220 (0x360), 0x1F7160
(0x440) and 0x1F75A0 (0x5A0) last, the two large ones as templates. Run
`tools/loop_guards.py --unit tu_001F6F20` first. The file map's confidence is low at
both ends (before it tu_001F5F00, 11 functions, asm; after it SecretsScene, a C unit):
check them as `docs/agent_brief.md` §5 says; a finding goes under "Unit boundary" with
`NEEDS FABLE: yes — boundary`. Data: `tools/refs.py`, `tools/rodata_range.py`.

Notes → `docs/notes/batch124.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 124 "<what>" staging/tu_001F6F20.c`
(add `staging/nonmatching/tu_001F6F20` if the group has parked files).

**CHECKPOINT after 123 and 124 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 126 | harness-only | tu_0020ABD0's group A: the 44 untried functions under 0x260 (staging)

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

### [ ] 128 | harness-only | the file around tu_0025A2A0: boundary and group 1, 0x258A10–0x25ADF0 (staging)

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

**CHECKPOINT after 127 and 128 are both ticked (every 4 batches).**

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

- **Open units that are still almost all asm** (found at the checkpoint after batch 120
  with `tools/funcasm.py --unit <unit>`: units that entered the build in batch 10 for
  one or two VU0 functions and were never worked through). Functions still asm /
  total: tu_0027C110 96 / 97 (0xC890; about twenty 0x20–0x30 accessors near 0x2876C0),
  tu_001E2F60 69 / 70 (0x7120), tu_00147B30 63 / 65 (0x83D0; one function of 0x3C60),
  tu_0020ABD0 55 / 57 (items 126 / 125), tu_00332E20 50 / 56, tu_001F6F20 44 / 45
  (items 124 / 123), tu_00196E60 29 / 33 (0xC50, tiny functions; tu_00197AB0 after it,
  43 functions 0x2A70, is asm and may be the same file), tu_002BBF00 23 / 24 (item
  121), tu_0023C8C0 22 / 23 (item 125), tu_00161620 21 / 22 (item 127), tu_001DDC50
  10 / 11 (item 123). A staging group of the 40–50 smallest functions and its merge in
  the next real-build batch is the pattern (batches 110 → 111, 118 → 119). Order after
  items 121–128: tu_001E2F60 (two groups), tu_00196E60 + tu_00197AB0, tu_0027C110's
  small half, tu_00147B30's small half, tu_00332E20, group 2 of tu_00258A10's file
  (0x25ADF0–0x25CDA0, 43 functions), tu_0020ABD0's group B. Unopened: tu_001DEA00
  (80 functions, 0x4560, after tu_001DDC50 / tu_001DE8B0).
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
