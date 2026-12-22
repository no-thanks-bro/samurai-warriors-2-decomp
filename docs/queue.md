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

Last checkpoint: after batch 302 (2026-12-21; 78.689%, 4707 functions, 238 C units;
`tools/verify.sh --clean` PASS). Stopped after it on the user's word; nothing is running.
The five rounds since the process changes are measured in the last sections of
`docs/process_review.md`. Nothing waits outside the build (`staging/` holds no file):
every point of progress is a new match - 267 functions are left (`tools/next.py`).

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
- Next: 293 Part A (real build) and 304 Part A (harness) together. Real-build lane: 293 →
  295. Harness lane: 304 → 306. The next checkpoint is after 293, 295, 304 and 306.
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
- A fresh function is taken with a model: its twin (`tools/next.py`), a matched sibling of
  its own unit, or a C function that calls the same callees (a grep of the callee across
  `src/`). With such a model 8 of 8 matched in the rounds of batches 283–302 (0.6–2.8M
  each); without one 0 of 3 (2–3.5M each).
- A from-scratch report ends `NEEDS FABLE: yes — boundary`: write the decision under a
  promotion item (`--only docs/queue.md` commit) before launching it. If the user names a
  number of rounds or batches, write it here at the start.
**This sitting (user, 2026-12-22): one round only - items 293, 295, 304 and 306, then the
checkpoint and the full handoff; the next round is not started.**
Next free batch numbers: **297** (real-build lane, odd numbers), **308** (harness lane).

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

### [x] 293 | real build | the card names a function's models, then fresh functions of tu_00151020

Needs nothing but this lane's order (one real-build agent at a time). Units of this
item: tu_00151020 (the harness lane stays out).

- [x] Part A: the tool steps 1–3 below (no decomp; a short test of each in the notes;
  every unit must still pass). First: standing line 3.
- [x] Part B: func_0015EE50 (tu_00151020, 0xD20) from the asm - `tools/card.py` first.
  It calls func_0015DF70, func_00156EB0, func_00154380 and func_0015AEF0, all matched in
  batches 298 / 289: the unit's pad-field macros, views and inlines are its forms
  (`docs/notes/batch289.md`, Parts B / C). When it is C, look at the linkage of the
  functions it calls (`tools/static_scan.py`; func_00156350 stays global).
- [x] Part C: func_00159A80 (tu_00151020, 0x1470), the same way.
- [x] Part D: func_0015C640 (tu_00151020, 0x1930; twin func_0015AEF0 in the same unit).
- [x] Part E (apply; the main session launches it between two other parts, once study
  304 Part C has reported - MotionManager is the study's unit until then): standing
  line 3 - `tools/check_fixes.py --apply` on what waits in `staging/fixes/` (tu_001B5390
  func_001B75D0, MotionManager func_001769A0 and what Part C left), the idioms of
  `docs/notes/batch304.md` Parts A-C into the guide. An untracked file in
  `staging/fixes/` or `staging/improved/` belongs to the running study.

1. `tools/card.py`: a line "same unit" - the matched functions of the function's own
   unit that share its caller or three or more of its callees (batch 300 Part B: the
   unit's own func_001BABD0 was the model, not the named twin).
2. `tools/card.py`: a line "same callees" - C functions of other units that call the
   function's rarest callees (batch 287 Part B: ScenePreBattle.c func_002CDBF0 was found
   by a grep of `func_0030C190(` across `src/`).
3. `tools/case_stores.py --base W:ADDR`: maps the folded `%lo(D_X)` stores to records
   without a made-up `--reg` (`docs/notes/batch300.md`, Part A).

Notes → `docs/notes/batch293.md`.
Commit: `tools/commit_batch.sh build 293 "<what>"` — a commit per part.

### [x] 295 | real build | fresh functions, one a part

Needs: 293 ticked (one real-build agent at a time). Each part: one function from the
asm, `tools/card.py` first - write it in the form of the model the card names (twin,
same unit, same callees); at most ten runs; read the diff at each step and the
compiler's stages (`tools/regwhatif.py --keep`) for an order or preheader miss. Units of
this item: tu_002691D0, tu_001D34B0, tu_0019E2E0.

- [x] Part A: func_0026F750 (tu_002691D0, 0xCD0; twin func_001AEAF0 in cmnparts.c).
- [x] Part B: func_001D37B0 (tu_001D34B0, 0x1850; twin func_002561A0 in ItemModel.c).
- [x] Part C: func_0019F230 (tu_0019E2E0, 0x1150; twin func_0017C2F0).
- [x] Part E: func_0026EBA0 (tu_002691D0, 0xBB0, parked at 46.4%): written again as a
  copy of its sibling func_0026F750 (matched in Part A, `docs/notes/batch295.md`) with
  its own constants - not a patch of the parked file; at most six runs.
- [x] Part D (apply; the main session launches it between two other parts, once study
  306 Part C has reported - tu_0027C110 is the study's unit until then): standing
  line 3 - `tools/check_fixes.py --apply` on what waits in `staging/fixes/` (tu_00260250
  func_00265BD0; tu_0025CDA0 func_0025F040 - its header names two edits: `extern const u8
  D_00378000[];` in the unit and the `.rodata` range 0x38BBE0-0x38BC40 in
  `config/units.csv`; tu_0027C110 func_0027EBA0 - the parked func_0027C110.c also
  defines `T27E`, so `tools/check_parked.sh` on the unit afterwards; tu_0027C110
  func_0027C110 - the unit's row in `config/units.csv` needs the `.data` range
  0x36C9B0-0x36C9F0, the function stays global; `staging/improved/` too), the idioms of `docs/notes/batch304.md` Part D and
  `docs/notes/batch306.md` into the guide. `tools/check_fixes.py --apply` drops a comment
  directly below a fix file's header (batch 293 Part E): put it back by hand.

Notes → `docs/notes/batch295.md`.
Commit: `tools/commit_batch.sh build 295 "<what>"` — a commit per part.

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

### [x] 304 | harness-only (study) | fresh functions from the asm, one a part

Needs nothing but this lane's order (one harness session at a time). Each part: one
function of a C unit that is still `INCLUDE_ASM` and was never tried - `tools/card.py`
first; write it in the form of its model (the twin, a matched sibling of its unit, a C
function that calls the same callees - grep the callee across `src/` when the card
names none); a store-blast switch goes through `tools/case_stores.py --draft` and the
model's inlines; at most ten runs; checked standalone against the unit
(`tools/mwcc_try.py`, then `tools/check_fixes.py` on the fix file). Matched →
`staging/fixes/<Unit>__func_XXXXXXXX.c`; its header opens with one short sentence of
what the function does, then names every edit outside the function (a data range, a
linkage, a prototype). Not matched → `staging/improved/<Unit>__func_XXXXXXXX.c` with what
is left and the next step in its header. Units of this item: tu_001B5390, MotionManager,
tu_00260250 (the real-build lane stays out).

- [x] Part A: func_001B75D0 (tu_001B5390, 0x16E0; twin func_001BDA90 in the same unit;
  its only user is func_001B8CB0, matched in batch 300 in the unit's func_001BABD0 form).
- [x] Part B: func_001769A0 (MotionManager, 0xD00; twin func_0021CC70 in MiniMap.c,
  matched in batch 302: its macro reads the float arguments before the record pointer).
- [x] Part C: func_00178CC0 (MotionManager, 0xC30; twin func_00205150 in tu_00204B00.c).
- [x] Part D: func_00265BD0 (tu_00260250, 0x1780; twin func_0028DA20 in PartsSugo6.c).

Notes → `docs/notes/batch304.md`.
Commit: `tools/commit_batch.sh study 304 "<what>" staging/fixes/<each fix file>
staging/improved/<each file>` — a commit per part.

### [x] 306 | harness-only (study) | three parked functions that are close, one a part

Needs: 304 ticked (one harness session at a time). Each part names its function, what
is left and the next step; three forms at most. Copy the parked file to `scratch_b306/`;
keep the compiler's stages (`tools/regwhatif.py --keep DIR`, also on a miniature of the
block) and read them before writing a form: a lead about "which comes first" is checked
in `codegen_entry` before it is tried (study 302 Part A's lead had the direction
backwards). Matched → `staging/fixes/`; better → `staging/improved/`; no gain → one
header line in the notes.

- [x] Part A: func_0025F040 (tu_0025CDA0, 0xE70, 99.8%): one thing left - the comma
  condition takes the address of `e`, which gives the original's registers but a 16-byte
  stack slot (frame 0xD0 against 0xC0). Next: a pointer to the flag
  (`docs/notes/batch302.md`, Part E), the pragma sweep on the off_stmt version. If it
  matches, the fix file's header names the unit's `.rodata` range 0x38BBE0-0x38BC40.
- [x] Part B: func_0027EBA0 (tu_0027C110, 0xBE0, 93.5%, the original's 759
  instructions): the path store of the pop block is scheduled differently in both "take
  back" arms, the "no" arm loads the board size before the record stores, one s0 / s1
  pair - the stages of the pop block first (`docs/notes/batch300.md`, Part D).
- [x] Part C: func_0027C110 (tu_0027C110, 0xAA0, 66.8% with the original's 677
  instructions in place): first the one load pair of the trig arm (ord[turn] before the
  board-size byte), then `tools/regwhatif.py` can name the renumbering of the five
  s-registers (the camera block pointer `&D_005C1310` is numbered last) -
  `docs/notes/batch300.md`, Part C. Lead of Part B (its miss was register numbering too,
  `docs/notes/batch306.md`, Part B): first drop the locals that hold a shared address -
  the counter straight into getter / setter inlines, the player's block pointer as an
  inline at each use.

Notes → `docs/notes/batch306.md`.
Commit: `tools/commit_batch.sh study 306 "<what>" staging/fixes/<each fix file>
staging/improved/<each file>` — a commit per part.

**CHECKPOINT after four batches have reported since the last one (every 4 batches).**
Items below may be revised at the checkpoint.

---

## Backlog

Moved to `docs/backlog.md` (process review of 2026-12-19: agents read this file whole).
Agents do not read it; the main session searches it when it writes an item.
