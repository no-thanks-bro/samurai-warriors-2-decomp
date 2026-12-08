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

Last checkpoint: after batch 132 (2026-12-08; batches 129–132 are in `git log`).
**This sitting** (user, 2026-12-07): at most 4 or 5 checkpoint intervals, then the main
session stops by itself with the full handoff — so the last batch of the sitting is 136
at the latest (132 if the usage looks tight); the user may say stop earlier.
Next free batch number: **143**.

---

## Real-build lane

### [x] 133 | real build | promote tu_00197AB0, tu_001E2F60's tail and group B

Needs: 131 and 134 ticked.

1. Promote `staging/tu_00197AB0.c`, following the promotion list of
   `docs/notes/batch134.md`. Decision (main session): a new unit with
   `tools/promote.py` (the file map's row 0x197AB0–0x19A520), unless batch 134's notes
   ("Unit boundary") say that it is part of tu_00196E60's source file — then merge the
   two rows into the C unit tu_00196E60 as batch 107 did (`docs/notes/batch107.md`
   section 1: the merge alone first — sha1 OK and the same progress number — then the
   staging functions; fall back to two units if it does not match). The sha1 gate is
   the judge. Idioms into guide §6.
2. tu_001E2F60 (0x1E2F60–0x1EA370 since item 129): the three functions of the old
   tu_001EA080 row — 0x1EA2D0 0x50 and 0x1EA320 0x50 (a table dispatch through the
   extern tables D_00369090 / D_003690D0), 0x1EA080 0x250 — then group B as templates,
   smallest first, as many as the budget allows: 0x1E9210 0x210, 0x1E5230 0x230,
   0x1E44D0 0x260, 0x1E5850 0x260, 0x1E3EE0 0x270, 0x1E8020 0x270, 0x1E7A80 0x280,
   0x1E5D60 0x2B0, 0x1E67B0 0x2B0, 0x1E8290 0x2B0 (the 70%-after-3-runs rule applies;
   one difference short after 6 runs → parked). The unit's parked functions are not
   part of this item.

Commit: `tools/commit_batch.sh build 133 "<what>" staging/tu_00197AB0.c`
(add `staging/nonmatching/tu_00197AB0` if the unit has parked files).

### [ ] 135 | real build | merge tu_00147B30's group A, large functions left in tu_0020ABD0 / tu_00161620

Needs: 133 and 136 ticked.

1. Merge `staging/tu_00147B30.c` (batch 136: the unit's 53 functions under 0x200) into
   `src/tu_00147B30.c`, following the promotion list of `docs/notes/batch136.md`, as
   batch 125 did (`docs/notes/batch125.md`: the skeleton step when `tools/promote.py`
   refuses a src that has C bodies; `INCLUDE_RODATA` lines for tables inside the
   `.rodata` range, guide §5). A boundary finding of batch 136 is handled as in batch
   107 (the rows alone first; fall back to the old rows). `tools/check_parked.sh`
   once. Idioms into guide §6. After the merge, one shared declaration for
   `func_0014D930` (this unit's function; batch 133 found it declared with different
   argument types in different units — `docs/notes/batch133.md`): change it, run
   `tools/harness_all.py` + `tools/check_parked.sh`, keep it only if no unit and no
   parked score moves; otherwise each unit keeps its own.
2. Large functions as templates, in this order, as many as the budget allows:
   tu_0020ABD0 0x20BBB0 0x390, 0x20F2E0 0x3B0, 0x20AC50 0x410; tu_00161620 0x162DC0
   0x420, 0x1623E0 0x490 (the units' types and helpers are in place —
   `docs/notes/batch125.md`, `batch127.md`). The 70%-after-3-runs rule applies; one
   difference short after 6 runs → parked. Not in this item: 0x20E140 (0xAC0),
   0x161920 (0x600), and tu_0020ABD0's four parked functions.

Commit: `tools/commit_batch.sh build 135 "<what>" staging/tu_00147B30.c`
(add `staging/nonmatching/tu_00147B30` if the group has parked files).

**CHECKPOINT after 135 and 136 are both ticked (every 4 batches) — the sitting of
2026-12-07 / 08 stops there with the full handoff.** Items below are written ahead for
the next sitting and may be revised at its first checkpoint.

### [ ] 137 | real build | tu_00147B30's group B, tu_0023C8C0's large functions

Needs: 135 ticked.

1. tu_00147B30's group B, the six functions under 0x400, as templates: 0x1480E0 0x210,
   0x148B60 0x260, 0x14F4B0 0x270, 0x14F880 0x360, 0x14E750 0x370, 0x14E390 0x3C0
   (`docs/notes/batch136.md` "What remains"; the unit's types are in place after item
   135). Not in this item: 0x14DDB0 0x5E0, 0x148F30 0x650, 0x14EAC0 0x9D0, 0x149B00
   0x3C60, and the two parked functions.
2. tu_0023C8C0's large functions as templates, smallest first, as many as the budget
   allows: 0x23F910 0x3F0, 0x23DDD0 0x430, 0x23E200 0x460, 0x23EB00 0x490, 0x240230
   0x490, 0x2406E0 0x490, 0x23FD00 0x4F0, 0x23F3F0 0x520 (`docs/notes/batch125.md`; the
   unit's 13 small functions are C). Look for siblings among them before drafting
   (0x240230 / 0x2406E0 have the same size).
   The 70%-after-3-runs rule applies; one difference short after 6 runs → parked; a
   function at 98%+ whose residual is a merged or hoisted assignment gets one run
   with the two optimizer pragmas of guide §6 "batch 131" before it is parked.

Commit: `tools/commit_batch.sh build 137 "<what>"`.

### [ ] 139 | real build | apply the pragma / const sweep, merge tu_0027C110's group A

Needs: 137, 138 and 140 ticked.

1. Apply the fix files of batch 138 (`staging/fixes/`, table in `docs/notes/batch138.md`;
   re-run each file's check command first; MATCH → `tools/apply_variant.py`, delete the
   parked file; NOT A MATCH → the `//== best` of its parked file). A fix that changes a
   shared declaration (an extern made `const`) is kept only if `tools/harness_all.py`
   and `tools/check_parked.sh` show no other unit or parked score moving. Put the
   sweep's rule into guide §6.
2. Merge `staging/tu_0027C110.c` (batch 140) into `src/tu_0027C110.c`, following the
   promotion list of `docs/notes/batch140.md`, as batch 125 did. A boundary finding is
   handled as in batch 107. `tools/check_parked.sh` once. Idioms into guide §6.
3. As budget allows: tu_0027C110's next larger functions as templates — 0x280D60 0x250,
   0x2845C0 0x240, 0x286890 0x250, 0x286AE0 0x260, 0x286D40 0x290.

Commit: `tools/commit_batch.sh build 139 "<what>" staging/fixes staging/tu_0027C110.c`
(add `staging/nonmatching/tu_0027C110` if the group has parked files; leave
`staging/fixes` out if batch 138 left no fix file).

**CHECKPOINT after 139 and 140 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 141 | real build | merge tu_00332E20's small functions, tu_001E2F60's group B

Needs: 139 and 142 ticked.

1. Merge `staging/tu_00332E20.c` (batch 142) into `src/tu_00332E20.c`, following the
   promotion list of `docs/notes/batch142.md`, as batch 125 did. `tools/check_parked.sh`
   once. Idioms into guide §6.
2. tu_001E2F60's group B, what item 133 left (`docs/notes/batch133.md` "What remains"),
   smallest first as templates, as many as the budget allows.

Commit: `tools/commit_batch.sh build 141 "<what>" staging/tu_00332E20.c`
(add `staging/nonmatching/tu_00332E20` if the group has parked files).

---

## Harness-only lane

### [x] 134 | harness-only | tu_00197AB0 from scratch (staging), boundary to tu_00196E60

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

### [x] 136 | harness-only | tu_00147B30's group A: the 53 untried functions under 0x200 (staging)

The C unit **tu_00147B30** (0x147B30–0x14FF00, after font (a C unit) and before
tu_0014FF00 (asm); file map: `.data` 0x362D30–0x362D80, `.rodata` 0x376D50–0x376DE8)
has 2 of its 65 functions in C; nobody tried the rest. Work as batch 126 did for
tu_0020ABD0 (`docs/notes/batch126.md`: copy `src/tu_00147B30.c` into your scratch
directory at the start; the new file `staging/tu_00147B30.c` takes its types from
it). Group A, the 53 functions under 0x200: 0x147B30 0x20, 0x147B50 0x20, 0x147B70
0x20, 0x147B90 0x1A0, 0x147D30 0x40, 0x147D70 0x10, 0x147D80 0x1E0, 0x147F60 0x20,
0x147F80 0x20, 0x147FA0 0x10, 0x147FB0 0x50, 0x148000 0x80, 0x148080 0x50, 0x1480D0
0x10, 0x1482F0 0x30, 0x148320 0x20, 0x148340 0x100, 0x148440 0xC0, 0x148500 0x20,
0x148520 0x1A0, 0x1486C0 0x80, 0x148740 0x40, 0x148780 0x40, 0x1487C0 0x30, 0x1487F0
0x40, 0x148830 0x80, 0x1488B0 0xC0, 0x148970 0x20, 0x148990 0xA0, 0x148A30 0x40,
0x148A70 0x60, 0x148AD0 0x90, 0x148E80 0xB0, 0x149580 0xF0, 0x149670 0x110, 0x149780
0x140, 0x1498C0 0xA0, 0x149960 0x90, 0x1499F0 0x100, 0x149AF0 0x10, 0x14D760 0x20,
0x14D780 0x1B0, 0x14D930 0x160, 0x14DA90 0x120, 0x14DBB0 0x1C0, 0x14DD70 0x40, 0x14F490
0x20, 0x14F720 0x160, 0x14FBE0 0x40, 0x14FC80 0xA0, 0x14FD20 0x20, 0x14FD40 0xE0,
0x14FE20 0xE0. Not in this group (group B, later): 0x1480E0 0x210, 0x148B60 0x260,
0x148F30 0x650, 0x149B00 0x3C60, 0x14DDB0 0x5E0, 0x14E390 0x3C0, 0x14E750 0x370,
0x14EAC0 0x9D0, 0x14F4B0 0x270, 0x14F880 0x360. "Draft all, compile once", smallest
first. Run `tools/loop_guards.py --unit tu_00147B30` first. Check both ends of the
unit as `docs/agent_brief.md` §5 says (file map: low confidence).

Notes → `docs/notes/batch136.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 136 "<what>" staging/tu_00147B30.c`
(add `staging/nonmatching/tu_00147B30` if the group has parked files).

**CHECKPOINT after 135 and 136 are both ticked (every 4 batches) — the sitting of
2026-12-07 / 08 stops there with the full handoff.** Items below are written ahead for
the next sitting and may be revised at its first checkpoint.

### [ ] 138 | harness-only | study: optimizer pragmas and `const` tables over the parked functions

A study (scratch in `scratch_sweep/`; copy `src/`, `include/` and `nonmatching/` there
first — the real-build lane edits them while you work). Three levers that each
matched a function that was "one difference short" in batches 122–131, tried so far
only where they were found:

- **an optimizer pragma around one function** (guide §6 "batch 131"):
  `#pragma opt_dead_assignments off` kept identical moves at the end of two arms that
  ours merged into the join (tu_002BBF00 0x2BD0F0, 98.7% → MATCH);
  `#pragma opt_loop_invariants off` kept a recomputation inside an inner loop
  (0x2BFA60). Others to try: `opt_lifetimes`, `opt_dead_code`, `opt_strength_reduction`,
  `opt_unroll_loops`, `opt_propagation`, `opt_common_subs` (take the names the compiler
  accepts — test each once with `tools/od.sh`);
- **a `.rodata` table declared `const`** (batch 129: tu_002BBF00 0x2C1570, 76% → 96%
  with nothing else changed — the loads move before the stores);
- **declaration order** for functions whose only difference is spill offsets or which
  locals spill (batch 122: spill homes and slots follow the declarations; batch 126:
  a permutation run fixed 5 of 15 register-only misses).

Step 1: a sweep script (in scratch; describe it in the notes): for every file under
`nonmatching/` (107 files; `tools/check_parked.sh` gives the list and the scores),
compile its best variant once per pragma (the pragma switched off before the function
and back on after it) and record the score against the plain score. Step 2: for every
parked function that reads an extern `.rodata` object (`tools/refs.py`), one compile
with that extern `const`. Step 3: for the parked functions at 97% and more whose
header names spill offsets or a register pair, one `//%%perm` run over the
declarations (at most 2 runs each, at most 10 functions). Every MATCH and every gain
of 2 points or more is checked in the unit (`tools/mwcc_try.py … --variants`) and
written as a fix file `staging/fixes/<Unit>__func_XXXXXXXX.c` (MATCH or NOT A MATCH
with the new score). A `const` extern in a shared header is only proposed, with the
list of units that include it — item 139 tests it.

Notes → `docs/notes/batch138.md`: the table (function, plain score, best pragma /
`const` / order score), the rule in two or three sentences for guide §6, what did not
move.
Commit: `tools/commit_batch.sh study 138 "<what>" staging/fixes` (leave
`staging/fixes` out if there is no fix file).

### [ ] 140 | harness-only | tu_0027C110's group A: accessors and small functions (staging)

The C unit **tu_0027C110** (0x27C110–0x2889A0; file map: `.data` 0x36C9B0–0x36CB10,
`.rodata` 0x38C320–0x38C9A0, `.bss` 0x5BE120–0x5BE144) has 1 of its 97 functions in
C; nobody tried the rest. Work as batch 126 did for tu_0020ABD0
(`docs/notes/batch126.md`: copy `src/tu_0027C110.c` into your scratch directory at
the start; the new file `staging/tu_0027C110.c` takes its types from it). Group A,
71 functions: the run of 59 accessors 0x2876C0–0x288170 (each 0x20–0x90, most of them
sibling pairs of 0x20 + 0x30 — list them with `tools/funcasm.py --unit tu_0027C110`;
one macro or one line per family) and 0x283810 0x20, 0x286FD0 0x20, 0x286FF0 0x40,
0x287680 0x40, 0x287610 0x70, 0x285E50 0xA0, 0x284ED0 0xE0, 0x285EF0 0x110, 0x286000
0x110, 0x2836D0 0x140, 0x281E80 0x150, 0x285C70 0x1E0. Not in this group: the unit's
25 functions of 0x240–0x1700. "Draft all, compile once". Run
`tools/loop_guards.py --unit tu_0027C110` first. Check both ends of the unit as
`docs/agent_brief.md` §5 says (file map: low confidence; before it tu_0027B5C0, after
it tu_002889A0…, both asm).

Notes → `docs/notes/batch140.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 140 "<what>" staging/tu_0027C110.c`
(add `staging/nonmatching/tu_0027C110` if the group has parked files).

**CHECKPOINT after 139 and 140 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 142 | harness-only | tu_00332E20's small functions (staging)

The C unit **tu_00332E20** (0x332E20–0x337D30; file map: `.data` 0x36E650–0x36E7C0,
`.rodata` 0x398FD0–0x399400, `.sdata` 0x39C2B0–0x39C2F0, `.sbss` 0x39C7D8–0x39C7F0,
`.bss` 0x5EC810–0x5F2B32) has 6 of its 56 functions in C; 0x335220 (94.0%) and
0x335830 are parked (`nonmatching/tu_00332E20/` — not part of this item). Work as
batch 126 did (`docs/notes/batch126.md`; copy `src/tu_00332E20.c` into your scratch
directory at the start; new file `staging/tu_00332E20.c`). The 35 functions: 0x335A40
0x10, 0x333620 0x20, 0x3340D0 0x20, 0x334DD0 0x20, 0x335570 0x20, 0x335590 0x20,
0x335F70 0x20, 0x3351F0 0x30, 0x336700 0x30, 0x336730 0x30, 0x336760 0x30, 0x336790
0x30, 0x3367F0 0x30, 0x336DB0 0x30, 0x336F10 0x30, 0x337D00 0x30, 0x333560 0x40,
0x333910 0x40, 0x334510 0x40, 0x335EE0 0x40, 0x336820 0x40, 0x336860 0x40, 0x332E20
0x50, 0x3351A0 0x50, 0x335E90 0x50, 0x335F20 0x50, 0x335F90 0x50, 0x336D60 0x50,
0x3335A0 0x80, 0x336DE0 0x80, 0x333720 0xA0, 0x336E60 0xB0, 0x333640 0xE0, 0x333310
0x1B0, 0x335370 0x200; then, as budget allows, 0x3355B0 0x280, 0x3376F0 0x300,
0x3379F0 0x310 as templates. Not in this item: the unit's ten functions of
0x380–0x880. "Draft all, compile once". Run `tools/loop_guards.py --unit tu_00332E20`
first (0x33603C has the `= {0}` clear loop of batch 80).

Notes → `docs/notes/batch142.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 142 "<what>" staging/tu_00332E20.c`
(add `staging/nonmatching/tu_00332E20` if the group has parked files).

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

- **Open units that are still almost all asm** (found at the checkpoint after batch 120
  with `tools/funcasm.py --unit <unit>`: units that entered the build in batch 10 for
  one or two VU0 functions and were never worked through). Functions still asm /
  total after batch 131: tu_0027C110 96 / 97 (items 140 / 139), tu_00147B30 63 / 65
  (51 wait in staging for item 135; group B: item 137), tu_00332E20 50 / 56 (items
  142 / 141), tu_001E2F60 31 / 73 (the tail and group B: item 133, the rest item 141),
  tu_0023C8C0 10 / 23 (item 137), tu_0020ABD0 8 / 57 (item 135), tu_002BBF00 4 / 24
  (0x2BC070 0xA50, 0x2BE460 0x960, 0x2BEE40 0x880 untried, 0x2C04C0 parked),
  tu_00161620 3 / 22 (item 135). Done: tu_00258A10 88 / 88, tu_00196E60 33 / 33,
  tu_001DDC50, tu_001F6F20 (two parked), tu_002488C0. Two ways work: a staging group
  of the 40–50 smallest functions and its merge in the next real-build batch, and —
  for a unit's 10–15 small functions, and for its large ones once the small ones are
  C — directly in the build as a real-build item's later steps. After items 137–142:
  the unopened tu_001DEA00 (80 functions, 0x4560, after tu_001DE8B0; tu_001DE8B0's 4
  and tu_001DD9B0's 4 small functions with it), tu_0024A2C0 (after tu_002488C0; its
  func_0024A440 reads that unit's D_0059AB28), then the other unopened units of the
  bullet "A from-scratch unit followed by its promotion" below; real-build fillers:
  the very large functions of tu_0027C110, tu_00147B30 (0x149B00 is 0x3C60),
  tu_002BBF00.
- From batches 129–136: parked — tu_00197AB0 (batch 134, in `staging/nonmatching/`
  until item 133) 0x197C10 (97.5%, a branch delay slot; 0x198C20 matches only with it
  as static C above), 0x199120 (98.5%, load order), 0x199510 (55.6%, operand order);
  tu_00147B30 (batch 136) 0x14DBB0 (78.6%: one more sign extension of `b1`) and
  0x147B90 (45.1%: 0x14DBB0's loop as an inline with constant arguments — solve
  0x14DBB0 first). Levers found: an optimizer pragma around one function, a `.rodata`
  table declared `const` (both in item 138's study), a sparse switch that becomes a
  jump table only when its empty cases are listed, `volatile` reads for per-arm
  reloads (0x25C020's plain spelling is not found — a miniature question). Header
  candidates: `func_0030C330` (tu_002BBF00.c and ScenePreBattle.c), `D_0036DFA0`
  (tu_00300360.c and tu_00196E60.c), Stage.c's type conflicts with tu_00196E60
  (`docs/notes/batch131.md`), `func_0025C9D0` (`int k` in tu_00151020.c, `u8 k` in the
  definition). Look in ScenePreBattle.c for siblings of tu_002BBF00's three untried
  large functions (0x2BD0F0 was related to func_002D4CE0 but not a copy).
- From batches 125–130: parked — tu_0020ABD0 0x20B750 (78.3%: a global loaded before
  an inline LCG), 0x20D840 (88.2%), 0x20F690 (94.2%), 0x210120 (85.9%); tu_001E2F60
  (batch 130, in `staging/nonmatching/` until item 129) 0x1E39D0 (99.1%, argument
  order), 0x1E4730 (95.1%, scheduling), 0x1E6640 (89.9%; 0x1E6A60 matches only with
  its C above it), 0x1E4150 (85.4%), 0x1E4370 (70.8%, drafted only). A declaration
  permutation run is the best first try for a register-only difference (batch 126:
  5 of 15 fixes). Header candidates: `func_0025CD50` (SecretsScene.c and
  tu_00161620.c declare it; a `tu_00258A10.h`), `func_0016B260` (three units), the two
  views of the camera record (types.h `Rec0F0` / `Rec240` against tu_00161620's
  `T161Rec` / `T161Cam`; StateBattle.c casts at its calls), Chara 0x176 (u16, read
  through `T258_F176`), the `mode_req` inline's fourth copy (`t23_mode_req`), a header
  for tu_0020ABD0; type conflicts left in place: `func_0020FBB0`, `func_001FC110`
  (void in StgTexture.c, int in tu_0020ABD0.c and tu_001F6F20.c), `func_0018C740`,
  `func_002F3990` (u8 in HorseModel.c, int in tu_001E2F60's staging file). Open: the
  owner of D_003690F0 (`.data` 0x3690F0–0x369110, read by StateConfig and PartsSugo6).
  Chore: `tools/check_parked.sh` reads the first number of a header that says
  "75.5% -> 94.2%".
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
