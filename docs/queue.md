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

Last checkpoint: after batch 306 (2026-12-22; 81.386%, 4721 functions, 238 C units;
`tools/verify.sh --clean` PASS). Stopped after it on the user's word (one round only);
nothing is running. The six rounds since the process changes are measured in the last
sections of `docs/process_review.md`. Nothing waits outside the build (`staging/` holds
no file): every point of progress is a new match - 253 functions are left
(`tools/next.py`: 42 never tried, 203 parked, 8 others).

How the lanes run (playbook §2):
- Workers are launched with `subagent_type: "decomp-worker"` (12k tokens of fixed context
  instead of 53k).
- **An item runs as its parts, one fresh session per part** (`- [ ] Part A: ...` lines; a
  session ticks its own part line as its last edit; `tools/commit_batch.sh` ticks the item
  when no part is open). The launch message names the part. Parts of one item run one
  after the other. All parts of item N write `docs/notes/batchN.md` (a section per part).
- **Size of a part: one function** (a fresh one, or a parked one with its lead). A tools
  part is at most three small steps.
- **A session that has not matched its function at about 60 tool calls stops**
  (`docs/agent_brief.md`): it saves the best version with what is left and the next step,
  commits, and its `RESULT:` line ends `| CONTINUE`. The main session then launches **one**
  fresh session for the same part with the same launch message plus the line "This part
  was started: go on from <the saved file>, its header names the next step." No second
  continuation: what is not matched then stays parked. (In the round of batches 287–302
  the five sessions of 88–115 turns cost 12.8M of 25.6M; two sessions of 55 turns cost about
  a third of one of 110.)
- The checkpoint count is in **items** (batches), as always: every 4 — the user's number.
- One real-build session at a time; one harness session at a time. **The two lanes never
  work in the same unit at the same time** (a fix file is checked against the unit as it
  is in `src/`): the queue gives each lane its own units.
- Next: 297 Part A (real build) and 308 Part A (harness) together. Real-build lane: 297 →
  299. Harness lane: 308 → 310. The next checkpoint is after 297, 299, 308 and 310.
- A study's fix files (`staging/fixes/`) and improved parked versions
  (`staging/improved/`) are put in by a real-build part of their own
  (`tools/check_fixes.py --apply`, then `tools/check_parked.sh` on the unit's parked
  files; the fix file's header names every edit outside the function): when two or more
  wait and the real-build session is free, write an "apply" part into the item that is
  running (26–45 turns for one to three fix files) - tell that session to leave untracked
  files in those two folders alone (they belong to the running study). After the last
  study part of a round, a last apply part or a short apply item.
- What a study's report changes for a waiting real-build item is written into that item
  at once (`--only docs/queue.md` commit), as "Changed by study N: ...".
- Study parts are written from named leads: one function, its miss as the diff shows it,
  the next form. **One form is never tried across look-alike files** (seven of seven such
  parts matched next to nothing, the last one in batch 291): a file is taken only when
  its own diff shows the miss the form fixes.
- A fresh function is taken with a model, in this order: a matched sibling of its own
  unit (the "same unit" line of `tools/card.py`; a parked sibling counts too), a C
  function that calls the same callees, and only then the twin `tools/next.py` names (in
  the round of batches 293–306 the named twin of another unit was the model in none of
  seven parts; the unit's own functions were). With a model 17 of 17 matched in the
  rounds of batches 283–306; without one 0 of 3.
- **A parked function whose sibling matched after it was parked is written again as a
  copy of that sibling** (batch 295 Part E: 46.4% to MATCH in two runs).
- The two lanes both edit this file: a part's tick can land in the other lane's commit.
  That is harmless; trust the `RESULT:` line and `git log`.
- A from-scratch report ends `NEEDS FABLE: yes — boundary`: write the decision under a
  promotion item (`--only docs/queue.md` commit) before launching it. If the user names a
  number of rounds or batches, write it here at the start.
**This sitting (user, 2026-12-22): one more round - items 297, 299, 308 and 310, then the
checkpoint and the full handoff; the next round is not started.**
Next free batch numbers: **301** (real-build lane, odd numbers), **312** (harness lane).

---

## Real-build lane

Standing lines of this lane ("steps 1 and 2" in an item are these two):

1. Promote the staging files the item names with `tools/promote.py` (guide §2), following
   their notes (promotion lists, "Unit boundary") and the main session's decisions under
   the item. The sha1 gate is the judge; the fallback is the one the decision names, else
   the file map's rows. A `LABELS:` line of `tools/mwcc_try.py` on a staging file is
   settled before the promotion. Data ranges only where `tools/rodata_range.py <unit>`
   says every user is C; `.bss` / `.sbss` stay extern; `staging/nonmatching/<Unit>/` moves
   to `nonmatching/`; the row's name in `config/file_map.csv` and the functions' tu_name
   equal the unit's name; `tools/static_scan.py` / `tools/make_static.py` for each new
   unit (a function stays global when its unit stops matching with it static, or when an
   asm function calls it); the idioms the notes list go to the end of `docs/guide/idioms.md`,
   one line each in `docs/guide/index.md` (`tools/guide_index.py --check`).
2. Prototypes: the definition's type goes into the callers (or a shared header) only where
   `tools/harness_all.py` and `tools/check_parked.sh` stay the same; a unit that changes
   keeps its local view.
3. Fix files: the first part of every item also puts in what waits in `staging/fixes/`
   with `tools/check_fixes.py --apply` (batch 283: each fix file into a copy of its unit, one
   line each; the units whose fixes all match go over `src/`, the fix and parked files are
   deleted, the commit paths printed; a unit with a miss stays - run it on the fix files that
   hold), in the same commit as its group or in one of its own. A
   fix file's notes may name a data range its unit then needs (batch 288 Part A:
   func_00278FD0 - tu_00278E50's `.rodata` starts at 0x38C150 with its three jump
   tables). The same part copies the "header lines" a study's notes list for parked files
   under `nonmatching/` into those files (study mode cannot commit them). The forms that
   worked, which a study's notes list per part, go into the guide like the idioms of
   line 1. Files in `staging/improved/` (a study's better version of a parked file) are
   checked with `tools/check_parked.sh staging/improved/<Unit>__func_X.c` (the name says the
   unit; `--unit U` otherwise), copied over the parked file they name, and
   deleted from `staging/improved/`.

**Promotion in groups** (main session, checkpoint after batch 259): the rule — groups of four
to seven files, one configure and one commit each, which files go alone, the "Timing" notes —
is in `docs/agent_brief.md` §5 since batch 275.

### [x] 297 | real build | fresh functions with a model in their own unit, one a part

Needs nothing but this lane's order (one real-build agent at a time). Each part: one
function from the asm, `tools/card.py` first - write it in the form of the model the part
names (its inlines, views and macros are in the unit's source and in the notes named);
at most ten runs; read the diff at each step and the compiler's stages
(`tools/regwhatif.py --keep`) for an order or preheader miss. Units of this item:
tu_0019E2E0, tu_0027C110, tu_00260250 (the harness lane stays out). First part: standing
line 3.

- [x] Part A: func_001A0B20 (tu_0019E2E0, 0x1020, the officer's level-up): model
  func_0019F230 of the same unit, matched in batch 295 Part C - reuse its inlines, the
  two views of the character's record and the mode word as `D_004DEAB0.f4310`
  (`docs/notes/batch295.md`, Part C).
- [x] Part B: func_0027DF30 (tu_0027C110, 0xC70): models func_0027C110 and func_0027EBA0
  of the same unit, matched in study 306 - no local holds a shared address: the counter
  goes straight into getter / setter inlines, the player's block pointer is an inline at
  each use (`docs/notes/batch306.md`, Parts B / C).
- [x] Part C: func_0027CBB0 (tu_0027C110, 0x1380), the same models.
- [x] Part D: func_00262770 (tu_00260250, 0x1E70): models func_00265BD0 (matched in
  study 304 Part D, similarity 0.53), func_002645E0 and func_00260E80 of the same unit
  (`docs/notes/batch304.md`, Part D).

- [x] Part E: func_0019E7D0 (tu_0019E2E0, 0x7F0, parked at 95.7%): one lead, three forms
  at most - its header describes the miss that Part A closed in func_001A0B20: cast the
  record index to an enum so the compiler computes the record's address again
  (`docs/notes/batch297.md`, Part A). If it matches, one run of the same form on the
  parked func_001A0580 (70.8%) only if its own diff shows that miss.

- [x] Part F (apply; the main session launches it between two other parts): standing
  line 3 - `tools/check_fixes.py --apply` on the four fix files of study 308: the three
  MotionManager files (func_00173380 - its two `#include` lines go to the top of the
  unit; func_00174150; func_001718D0) and PartsSugo6 func_00299650 (no edit outside the
  function); `tools/check_parked.sh` on both units; the idioms of
  `docs/notes/batch308.md` into the guide. A comment directly below a fix file's header
  is dropped by `--apply`: put it back by hand. A file of another unit that appears in
  `staging/fixes/` or `staging/improved/` belongs to the running study 310.

Notes → `docs/notes/batch297.md`.
Commit: `tools/commit_batch.sh build 297 "<what>"` — a commit per part.

### [x] 299 | real build | three tool fixes, then fresh functions, one a part

Needs: 297 ticked (one real-build agent at a time). Parts B–D as in item 297 (one
function, the card first, the model named, at most ten runs). Units of this item:
tu_0027C110, tu_00260250.

- [x] Part A: the tool steps 1–3 below (no decomp; a short test of each in the notes;
  every unit must still pass). First: standing line 3.
- [x] Part B: func_00287030 (tu_0027C110, 0x5E0): models as in item 297 Part B.
- [x] Part C: func_00281420 (tu_0027C110, 0xA60), the same. Lead of batch 297 Part C: the
  unit's pad inlines `t27_on` / `t27_ok` / `t27_oktrig` / `t27_human` (the two-level pad
  test) probably fit - its asm reads the same pad byte; an inline nested four levels
  deep is called, not expanded (`docs/notes/batch297.md`, Part C).
- [x] Part D: func_00264A70 (tu_00260250, 0x1160): the unit's own matched functions (the
  card's "same unit" line), then the models of item 297 Part D.

1. `tools/check_fixes.py --apply` drops a comment that stands directly below a fix
   file's header comment (batch 293 Part E and batch 295 Part D put them back by hand):
   keep it.
2. `tools/card.py`: the "same unit" line also takes a function that has only two callees
   when both are shared (batch 304 Part A), and a new line "nearest parked in the unit"
   names a parked sibling with the same branches (batch 295 Part A: the parked
   func_0026EBA0 was the model). Its m2c draft fails for every asm function of
   MotionManager ("K&R-style function header is not supported: void
   func_0017A530(v)"): give the draft a context without that header.
3. `tools/regwhatif.py --passes`: the trace of the colouring passes with its `N=M`
   moves, as written out in `docs/notes/batch306.md`, Part C (the tool's verdict stops at
   "the interference graph differs").

Notes → `docs/notes/batch299.md`.
Commit: `tools/commit_batch.sh build 299 "<what>"` — a commit per part.

**CHECKPOINT after four batches have reported since the last one (every 4 batches).**
Items below may be revised at the checkpoint.

---

## Harness-only lane

Every item of this lane: report the borders (`NEEDS FABLE: yes — boundary`). Check first
which rows are one source file (calls both ways, shared private data, one string pool,
`.rodata` / `.sbss` order) and write one staging file per source file, named after its
first row; do not edit a neighbour's `src/` file. Run `tools/loop_guards.py --unit <unit>`
first; every function you park gets one `tools/pragma_variants.py` run first; list the
data the C functions use (`tools/rodata_range.py --staging`); a `LABELS:` line of
`tools/mwcc_try.py` is a wrong store / load order: fix it. Take the prototypes from the C
units' declarations (`include/`, then a grep over `src/`) and list every function whose
callers disagree. Notes → `docs/notes/batch<N>.md`, one promotion list and one "Unit
boundary" section per staging file. Commit: `tools/commit_batch.sh staging <N> "<what>"
staging/<each file you wrote>.c` (add the `staging/nonmatching/<Unit>` directories that
exist). Sizes are address/size in hex (`tools/rows.py <start>-<end>` prints them again).

### [x] 308 | harness-only (study) | fresh functions from the asm, one a part

Needs nothing but this lane's order (one harness session at a time). Each part: one
function of a C unit that is still `INCLUDE_ASM` and was never tried - `tools/card.py`
first; write it in the form of its model (a matched sibling of its unit first, then a C
function that calls the same callees - grep the callee across `src/` when the card names
none - and only then the twin); a store-blast switch goes through `tools/case_stores.py
--draft` and the model's inlines; at most ten runs; checked standalone against the unit
(`tools/mwcc_try.py`, then `tools/check_fixes.py` on the fix file). Matched →
`staging/fixes/<Unit>__func_XXXXXXXX.c`; its header opens with one short sentence of
what the function does, then names every edit outside the function (a data range, a
linkage, a prototype, an `#include`). Not matched → `staging/improved/<Unit>__func_XXXXXXXX.c`
with what is left and the next step in its header. Units of this item: MotionManager,
PartsSugo6 (the real-build lane stays out).

- [x] Part A: func_00173380 (MotionManager, 0x890): models func_001769A0 and
  func_00178CC0 of the same unit, matched in study 304 (`docs/notes/batch304.md`, Parts
  B / C: the unit's pad macros and views). The card's m2c draft fails in this unit until
  item 299 Part A - work from the asm.
- [x] Part B: func_00174150 (MotionManager, 0xD80), the same models.
- [x] Part C: func_001718D0 (MotionManager, 0xEC0), the same models.
- [x] Part D: func_00299650 (PartsSugo6, 0x5A0; twin func_001769A0 in MotionManager.c):
  it has the `daddiu 0x80` pad-stick select that func_001769A0 gives without the rebuild
  pragma, through the two-level pad test (`docs/notes/batch304.md`, Part B).

Notes → `docs/notes/batch308.md`.
Commit: `tools/commit_batch.sh study 308 "<what>" staging/fixes/<each fix file>
staging/improved/<each file>` — a commit per part.

### [x] 310 | harness-only (study) | parked functions with a new lead, one a part

Needs: 308 ticked (one harness session at a time). Each part names its function, what
is left and the next step; three forms at most (studies 306 Parts B / C ran about twenty
variants files each - when the third form has not matched, save the best version with
the next step and stop). Copy the parked file to `scratch_b310/`; keep the compiler's
stages (`tools/regwhatif.py --keep DIR`) and read them before writing a form. Matched →
`staging/fixes/`; better → `staging/improved/`; no gain → one header line in the notes.
Units of this item: tu_001D34B0, tu_0034B300, and the units Part C names.

- [x] Part A: func_001D34B0 (tu_001D34B0, parked at 95.1%): it has the life clamp that
  closed its sibling func_001D37B0 - the unit's `t1d3_life` inlines and the `v -=` form,
  enum `?:` selects instead of `#pragma opt_rebuildconditionals off`
  (`docs/notes/batch295.md`, Part B).
- [x] Part B: func_0034CC10 (tu_0034B300, 0x5D0, parked at 97.6%; it was dropped from
  study items - this is one new lead, so two forms at most): the `daddiu 0x80` select and
  the a0 / a1 numbering of `padn_ok`'s pointer - write the pad test as func_001769A0's
  two-level test, which has no such pointer and needs no pragma (`docs/notes/batch304.md`,
  Part B).
- [x] Part C (a list, no decomp, at most 30 tool calls): the parked functions whose
  matched sibling is newer than their parked file - for each parked file of
  `tools/next.py --state parked -n 0`, the unit's matched functions with similarity 0.5
  or more that were committed after the parked file (`git log -1 --format=%cs` on both).
  Write the table (function, score, sibling, similarity, what the sibling's form would
  change) into the notes; the next round's parts are written from it. Also list which of
  the 13 parked files that read `D_004E2DC0[0]` show a load-order miss at that read in
  their own diff (the member view `D_004DEAB0.f4310` of batch 295 Part C) and which
  parked files with the rebuild pragma are left with a register cycle (batch 295 Part
  B). Lists only - nothing is tried across files.

- [x] Part D (decision of the main session after Part B: one more session, two forms at
  most): func_0034CC10 from `staging/improved/tu_0034B300__func_0034CC10.c` (99.5%; only
  the two `daddiu 0x80` are left). The matched func_00299650 (PartsSugo6, study 308 Part
  D - in `staging/fixes/` or already in `src/PartsSugo6.c`) zero-extends the 0x80 inside
  the select's arm: write the stick result as it does - a nested u8 inline, or a u8
  local (`docs/notes/batch310.md`, Part B; `docs/notes/batch308.md`, Part D). Not
  matched after two forms: it stays parked with the 99.5% version.

Notes → `docs/notes/batch310.md`.
Commit: `tools/commit_batch.sh study 310 "<what>" staging/fixes/<each fix file>
staging/improved/<each file>` — a commit per part.

**CHECKPOINT after four batches have reported since the last one (every 4 batches).**
Items below may be revised at the checkpoint.

---

## Backlog

Moved to `docs/backlog.md` (process review of 2026-12-19: agents read this file whole).
Agents do not read it; the main session searches it when it writes an item.
