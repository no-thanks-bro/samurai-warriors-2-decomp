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

Last checkpoint: after batch 307 (2026-12-22; 89.576%, 4787 functions, 238 C units;
`tools/verify.sh --clean` PASS). Stopped after it on the user's word (two rounds);
nothing is running. The nine rounds since the process changes are measured in the last
sections of `docs/process_review.md`. Nothing waits outside the build (`staging/` holds
no file): every point of progress is a new match - 187 functions are left
(`tools/untried.py`: 7 never tried, 172 parked, 8 others).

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
- Next: 309 Part A (real build) and 320 Part A (harness) together. Real-build lane: 309 →
  311. Harness lane: 320 → 322. The next checkpoint is after 309, 311, 320 and 322.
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
  seven parts; the unit's own functions were). With a model 28 of 28 matched in the
  rounds of batches 283–310; without one 0 of 3. In the rounds of batches 301–318 all 24
  fresh functions matched, each in one session.
- **A sibling of nearly the same size is written as a copy of the matched one** (the
  report names it: "0.93 / 0.99 by opcodes"); the second of such a pair cost 0.2–0.3M
  (batch 303 Part D, batch 305 Part D).
- **A lane that ends its round early starts its next item at once** when the user has
  named more than one round; with one round it rests (playbook §3).
- **A study's last part and the apply part**: the main session writes an apply part into
  the running real-build item as soon as a study part reports a fix file whose unit the
  study has left; fix files of the study's current unit wait.
- **A lead a report names for a function of the item's own unit becomes a part of that
  item at once** (round of batches 297–310: three such parts, three matches, 0.2–0.5M
  each). A part stopped by its form cap two instructions short, with the next step
  named, gets one more session (310 Part B → Part D).
- **A parked function whose sibling matched after it was parked is written again as a
  copy of that sibling** (batch 295 Part E: 46.4% to MATCH in two runs).
- The two lanes both edit this file: a part's tick can land in the other lane's commit.
  That is harmless; trust the `RESULT:` line and `git log`.
- A from-scratch report ends `NEEDS FABLE: yes — boundary`: write the decision under a
  promotion item (`--only docs/queue.md` commit) before launching it. If the user names a
  number of rounds or batches, write it here at the start.
Next free batch numbers: **313** (real-build lane, odd numbers), **326** (harness lane).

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

### [x] 309 | real build | parked sweeps, then tu_00147B30: one parked function with a twin and its two fresh ones

Needs nothing but this lane's order (one real-build agent at a time). A fresh function
goes `tools/card.py` first (its "same unit" and "nearest parked" lines name the model)
and gets at most ten runs; a parked one three forms at most (not matched: the best
version over the parked file, the next step in its header). Every loop end is looked at
for `slt at` first: such a test is written `n > i`, without the rotateloops pragma
(`docs/notes/batch305.md`, Part B). Units of this item: tu_00147B30, and in Part A the
units of the parked files the sweep matches (the harness lane's units of items 320 / 322
are left out of the sweep).

- [x] Part A (tools, no new decomp by hand): `tools/sweep_parked.py --class order --min
  85` and `--class code,flow --min 95`, one seed each (batch 307 Part E ran order / regs
  above 95%: 2 of 17 order files matched, 0 of 11 regs); what matches goes in, a table
  of the rest in the notes. Then the two parked Stage files that `docs/parked_triage.md`
  lists as 100% and `WAITS` (func_00195130, func_001954B0): read what they wait for and
  put them in if it is there now. Then `docs/parked_triage.md` rebuilt.
- [x] Part B: func_0014DDB0 (tu_00147B30, 0x5E0, parked at 78.3%): written again as a
  copy of its twin func_0014DBB0 (in the build since batch 305 Part A: the enum second
  name, `!(hi < idx)`, the key order idx, n, cnt, q); its two tables follow the unit's
  `.rodata` range directly - widen it to 0x376DF0 (`docs/notes/batch305.md`, Part A).
- [x] Part C: func_0014EAC0 (tu_00147B30, 0x9D0, fresh).
- [x] Part D: func_00149B00 (tu_00147B30, 0x3C60, fresh - the largest function left):
  ten runs, then `| CONTINUE` once if it stands above 85%; a second continuation only
  above 95%.
- [x] Part E (apply, launched right after Part A): the three SceneStageSel fix files of
  study 320 Parts A / B, together in one `tools/check_fixes.py --apply`
  (`staging/fixes/SceneStageSel__func_002B1D00.c`, `__func_002B2F90.c`,
  `__func_002B05B0.c`); then the two comments of the unit that `docs/notes/batch320.md`
  names are edited by hand, and the idioms of its Parts A / B go into the guide (standing
  lines 1 and 3). Any other file in `staging/fixes/` or `staging/improved/` belongs to
  the running study and is left alone.
- [x] Part F (apply, launched between two function parts): the fix file of study 320 Part C,
  `staging/fixes/tu_0017DAE0__func_0017DAE0.c`, with `tools/check_fixes.py --apply` (no
  data range, no include); then the unit's head comment, which still calls the function
  asm, is edited by hand, and the idioms of `docs/notes/batch320.md` Part C go into the
  guide (the one on a duplicated expression also where the guide lists that class as
  open). Also `staging/fixes/tu_0030BFF0__func_0031B3D0.c`
  (study 320 Part D: stays global, its caller func_00315430 is asm; the unit's head
  comment by hand; the two idioms of Part D into the guide). Any other
  file in `staging/fixes/` or `staging/improved/` belongs to the running study.
- [x] Part G (apply, launched right after Part C): `staging/fixes/tu_001B5390__func_001BBBA0.c`
  (study 320 Part E) with `tools/check_fixes.py --apply`, and in the same commit the unit's
  `.rodata` range 0x377D50-0x377DD0 in `config/units.csv` (four jump tables; check the end
  with `tools/rodata_range.py`). Then the prototype of func_001B04F0: decision (main
  session) - the two floats before `u32 *out` in the definition and every caller, kept only
  if `tools/harness_all.py` and `tools/check_parked.sh` (the parked func_00268A00 calls it)
  stay the same or get better; otherwise leave it as it is. The five idioms of
  `docs/notes/batch320.md` Part E into the guide. Then, as a commit of its own,
  `staging/fixes/SceneCharaSel__func_002AC6E0.c` (study 322 Part A; no units.csv change):
  the duplicate `cs_slot` inline goes out of `nonmatching/SceneCharaSel/func_002AD970.c`
  in the same commit; with it `staging/fixes/tu_002691D0__func_00277A00.c` (study 322
  Part B; static; the unit is all C then) and
  `staging/fixes/StgAmbient__func_002210F0.c` (study 322 Part D: func_002211D0 then uses
  the new inline too and the old `amb_map` goes, by hand); the idioms of
  `docs/notes/batch322.md` Parts A / B / D into the guide. In the same commit
  func_00346ED0 (tu_00346AD0): its matching version is the first one in
  `nonmatching/tu_00346AD0/func_00346ED0.c` (batch 309 Part C) - put it in, checked with
  `tools/check_parked.sh` and the unit's `mwcc_try.py --data`.
  Any other file in `staging/fixes/` or
  `staging/improved/` belongs to the running study.

Notes → `docs/notes/batch309.md`.
Commit: `tools/commit_batch.sh build 309 "<what>"` — a commit per part.

### [ ] 311 | real build | the fix files of studies 320 / 322, and two list parts

Needs: 309 ticked. Units of this item: those of the fix files (never a unit the running
study is in), and in Parts A / B the units of the parked files they match.

- [x] Part A: `.rodata` tables declared without `const` in `include/` (D_0039B550,
  D_0039BE40, D_0039BE60, D_00378680 and what a search adds - batch 318 Part F matched
  func_00288190 by one `const`): for each table the parked functions that read it, one
  run each with the table const (the edit goes in only with a match, and then every unit
  that uses the table is checked). A table of the results in the notes.
- [ ] Part B: parked files that carry a `#pragma` (`grep -l "#pragma" nonmatching/`): one
  run each without it and with the newest form its header's residual points to (batch 305
  Part B: `opt_rotateloops off` had held two files at 87% and hidden the right form). At
  most twelve files, the highest scores first; a table in the notes.
- [ ] Part C (tools, no decomp by hand): the sweep of batch 309 Part A below its limits
  (func_0025D480 matched from 88.3% there): `tools/sweep_parked.py --class order --min 70`
  and `--class code,flow --min 85`, one seed each, only the files Part A of item 309 did
  not run (table in `docs/notes/batch309.md`) and none in a unit of items 322 / 324. What
  matches goes in; a better version goes over its parked file; the table in the notes.
- [x] Part D: func_00194F50 (parked, 87.3%): the 100% parked files func_00195130 and
  func_001954B0 wait only for it, so a match gives three functions. Its unit's matched
  siblings are the model; three forms, then the order sweep on the best one; matched:
  all three go in together.
- [x] Part E (apply, launched when study 322 has left the units):
  `staging/fixes/tu_0017CEA0__func_0017CFA0.c` (study 322 Part E; no units.csv change; the
  unit is all C then); `staging/fixes/StateConfig__func_001EA8C0.c` and
  `__func_001EAAB0.c` (the unit's last two); `staging/fixes/tu_0023C8C0__func_0023FD00.c`
  (study 322 Part F: `src/tu_0023C8C0.c` first gets the edit in the fix file's header, the
  `sed` line there); `staging/fixes/cmnparts__func_001B0150.c` and
  `staging/fixes/Bullet__func_001B4B70.c` (study 322 Part C: the same, each unit first gets
  the `sed` edit in its fix file's header); `staging/fixes/StatePostBattle__func_0022BD20.c`
  (study 322 Part G, no edit first). Two commits are fine. The idioms of
  `docs/notes/batch322.md` Parts C / E / F / G into the guide;
  `docs/parked_triage.md` rebuilt.
- [ ] Part F: the lead of batch 309 Part D: parked `[calls]` files whose compiled code has a
  `jal` to a `vu0.h` helper the original expands inline (the helper's asm as a statement
  macro, as `VU0_MULMATRIXUNROLLED`): find them with a scan of the parked diffs, take only
  files whose own diff shows that `jal`, six at most; and look at the largest functions
  left for one repeated block (one inline expanded N times) - a list in the notes.
- [x] Part G (apply, launched when study 322 has left the units): the fix files of study 322
  Part H (no edit outside the functions): `staging/fixes/tu_002C2160__func_002C44C0.c`,
  `tu_002C2160__func_002C4840.c`, `tu_001F5F00__func_001F6A10.c`,
  `tu_001652F0__func_00166C40.c`; its idioms into the guide; `docs/parked_triage.md`
  rebuilt.
- [x] Part H (apply, launched right after Part A: study 322 has ended): every fix file of
  study 322 Parts I, J and K that is in `staging/fixes/` then (Part I:
  `PartsSugo6__func_0029A6F0.c` - static, once the old prototype above func_0029A830 is
  removed; Part J: `MiniMap__func_00218550.c`; Part K: `tu_001652F0__func_00166FC0.c`, with
  the unit's `.rodata` range 0x376ED0-0x376F08 in `config/units.csv` in the same commit);
  edits as each fix file's header says; the idioms of those parts into the guide;
  `docs/parked_triage.md` rebuilt.
- [x] Part I (apply, launched between two other parts): the fix files of study 324 whose
  units it has left: `staging/fixes/StatePostBattle__func_0022DAF0.c` (Part A: one
  `#include`, no units.csv change); idioms into the guide; `docs/parked_triage.md` rebuilt.
- Apply parts: the main session writes them here as studies 320 / 322 report fix files
  (standing line 3).

Notes → `docs/notes/batch311.md`.
Commit: `tools/commit_batch.sh build 311 "<what>"` — a commit per part.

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

### [x] 320 | harness-only (study) | the five fresh functions outside tu_00147B30, one a part

Needs nothing but this lane's order (one harness session at a time). Each part: one
function of a C unit that is still `INCLUDE_ASM` and was never tried - `tools/card.py`
first; write it in the form of its model (a matched or parked sibling of its unit first -
the card's "same unit" and "nearest parked" lines - then a C function that calls the same
callees, and only then the twin); a store-blast switch goes through `tools/case_stores.py
--draft` and the model's inlines; every loop end with `slt at` is written `n > i`; at
most ten runs; checked standalone against the unit (`tools/mwcc_try.py`, then
`tools/check_fixes.py` on the fix file). Matched → `staging/fixes/<Unit>__func_XXXXXXXX.c`;
its header opens with one short sentence of what the function does, then names every
edit outside the function (a data range, a linkage, a prototype, an `#include`). Not
matched → `staging/improved/<Unit>__func_XXXXXXXX.c` with what is left and the next step
in its header. Units of this item: SceneStageSel, tu_0017DAE0, tu_0030BFF0, tu_001B5390
(the real-build lane stays out).

- [x] Part A: func_002B1D00 (SceneStageSel, 0x1290).
- [x] Part B: func_002B2F90 (SceneStageSel, 0x14D0; look at Part A's result first).
- [x] Part C: func_0017DAE0 (tu_0017DAE0, 0x1BE0 - the unit's first function).
- [x] Part D: func_0031B3D0 (tu_0030BFF0, 0x1DA0).
- [x] Part E: func_001BBBA0 (tu_001B5390, 0x1EF0; the unit's `t1b5_scr` / `T1B5_PT`
  corner code, the same as SceneTitle's `st_scr` / `ST_PT`).

Notes → `docs/notes/batch320.md`.
Commit: `tools/commit_batch.sh study 320 "<what>" staging/fixes/<each fix file>
staging/improved/<each file>` — a commit per part.

### [x] 322 | harness-only (study) | parked functions with a lead from the rounds of batches 301-318, one lead a part

Needs: 320 ticked (one harness session at a time). Each part names its function(s), what
is left and the form to try; three forms at most, then save the best version with the
next step and stop. Copy the parked file to `scratch_b322/`; keep the compiler's stages
(`tools/regwhatif.py --keep DIR`, `--passes`) and read them before writing a form; rule
out a wrong value and a missing `const` first (studies 314 Part D, 318 Part F). Matched →
`staging/fixes/`; better → `staging/improved/`; no gain → one header line in the notes.

- [x] Part A: func_002AC6E0 (SceneCharaSel, 0xE40, 68.5%): its two loops
  `for (i = 0; i < w->n; i++)` end with `slt at` in the original - write `w->n > i`, no
  rotateloops pragma (`docs/notes/batch305.md`, Part B).
- [x] Part B: func_00277A00 (tu_002691D0, 48.8% - the unit's last asm function): below
  60%, so written again from the asm in the forms of func_00276CA0 / func_00277330 (the
  digit loops with `n > j`) and func_00270C00 (the division in the loop head,
  `i++, a /= 10`) - `docs/notes/batch305.md`, Parts B / C.
- [x] Part C (launched after Part D: item 309 Part G edits cmnparts first): func_001B0150 (cmnparts, 0x100, 96.8%): its own parameter order, or a
  third place of the scales in func_001AF990's prototype (its header says it in full;
  func_001AFF60 must still match). Then func_001B4B70 (Bullet, 85.7% - the unit's last
  asm function): its parked file has its own types; move it to the unit's types
  (`BulletOwner *`, the forms of func_001B3A90 - `docs/notes/batch307.md`, Part A) first.
- [x] Part D: func_0021F9B0 (StgAmbient, 99.6%), then func_002210F0 (96.2%) - the unit's
  last two: the forms of func_0021EB30 (batch 307 Part C; the 16-byte vector template is
  one vector, not a matrix).
- [x] Part E: the `vu0CopyVector` lead of study 318 Part D on the parked loops whose
  header says constants are not hoisted and whose body has a 16-byte struct assignment
  (a grep of `nonmatching/` headers for "hoist"): one run each, four files at most.
- [x] Part F: the member lead of study 318 Part G on parked `[regs]` functions where two
  `lui`s of neighbouring `.bss` bytes are swapped (the bytes stored as members of one
  global, one value read into a local first): find them with a scan of the parked diffs,
  one run each, four files at most; func_001EA8C0 and func_001EAAB0 (StateConfig) first.
- [x] Part G: the reassignment idiom of study 320 Part C (`t = t * t; d = 12.0f * t;` - a
  duplicated expression the original does not share) on the parked function at 0x22BD20
  (StatePostBattle), then func_0033DA40: read each one's own diff first, and take the file
  only when the duplicated expression is its miss (`docs/notes/batch309.md`, Part F).
- [x] Part H: the `if (0) { ... }` form of batch 309 Part C (a block removed late: no label
  padding in its loop, an unused stack slot) on func_002C44C0, func_002C4840 and
  func_001F6A10, then the cause study 322 Part D found in func_002210F0 (its notes, "Part
  D") on func_00166C40: each one's own diff first, the file only when it shows that miss;
  three forms each.
- [x] Part I: func_0029A6F0 (PartsSugo6, parked at 39.7%): written again as a copy of its
  twin func_001EA8C0 (StateConfig, study 322 Part F: enum locals, flags as `? 1 : 0`).
- [x] Part J: func_00218550 (MiniMap): the untried lead of study 322 Part G (its notes, "Part
  G"); its own diff first.
- [x] Part K: func_00166FC0 (tu_001652F0, 72.4%, the unit's last asm function): the same
  misses as func_00166C40, which study 322 Part H matched (the key loop in an inline that
  returns) - the same forms.
- Parts E, F, G, H: no file of a unit that item 309 Part G edits (tu_001B5390, cmnparts,
  tu_00268030, SceneCharaSel, tu_002691D0, StgAmbient, tu_00346AD0) while that part is open.

Notes → `docs/notes/batch322.md`.
Commit: `tools/commit_batch.sh study 322 "<what>" staging/fixes/<each fix file>
staging/improved/<each file>` — a commit per part.

### [ ] 324 | harness-only (study) | the largest parked functions, one a part

Needs: 322 ticked (one harness session at a time). In studies 320 / 322 ten of eleven parked
functions matched, several from below 60%, when the function was read again against the
matched functions of its own unit instead of trying one form. So each part: read the parked
file's header and its own diff, `tools/card.py` for the matched siblings, and write the
function in the unit's present forms (types, inlines and macros of `src/<unit>.c` as it is
now; below about 75% from the asm, not patched). Look first for: a value or parameter order
that is wrong, a missing `const`, a `vu0.h` helper that became a `jal`, a struct assignment
that is `vu0CopyMatrix` / `vu0CopyVector`, enum locals, `? 1 : 0` flags, clamps as selects.
At most ten runs, more only while the score rises (say so in the notes). At about 60 tool
calls: save and `| CONTINUE`. Matched → `staging/fixes/`; better → `staging/improved/`.
Units of this item (the real-build lane's sweeps stay out): StatePostBattle, tu_00167600,
tu_00257480, SceneCharaSel, tu_001BF8E0, tu_002AF810, ScenePreBattle, tu_001E2F60.

- [x] Part A: func_0022DAF0 (StatePostBattle, 0x1AD0, 74.6%).
- [x] Part B: func_00167AD0 (tu_00167600, 0x1000, 71.3%).
- [ ] Part C: func_002AABA0 (SceneCharaSel, 0xB00, 97.7%; ours has two `lhu` more), with
  the forms of func_002AC6E0 (study 322 Part A).
- [ ] Part D: func_001C2770 (tu_001BF8E0, 0xAF0, 99.1%; two jumps and two blocks short).
- [ ] Part E: func_00257A50 (tu_00257480, 0xB20, 99.4%; only four stack slots differ: a
  local too many or too few, or the order of the locals).
- [ ] Part F: func_002AF950 (tu_002AF810, 0xA70, 81.1%).
- [ ] Part G: func_002D0970 (ScenePreBattle, 0xA70, 98.2%; ours has one `lbu` more).
- [ ] Part H: func_001E7040 (tu_001E2F60, 84.7%): the same key loop and last loop as
  func_00166FC0 (study 322 Part K; `src/tu_001652F0.c` or its fix file) - its forms.
- [ ] Part I: func_0022BEA0 (StatePostBattle, 0x540, 46.7%, the unit's last asm function):
  its caller func_0022DAF0 is C now and shows that it takes a second parameter
  (`docs/notes/batch311.md`, Part I) - written again from the asm in the unit's forms.

Notes → `docs/notes/batch324.md`.
Commit: `tools/commit_batch.sh study 324 "<what>" staging/fixes/<each fix file>
staging/improved/<each file>` — a commit per part.

**CHECKPOINT after four batches have reported since the last one (every 4 batches).**
Items below may be revised at the checkpoint.

---

## Backlog

Moved to `docs/backlog.md` (process review of 2026-12-19: agents read this file whole).
Agents do not read it; the main session searches it when it writes an item.
