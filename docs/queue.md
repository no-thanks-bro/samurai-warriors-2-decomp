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

Last checkpoint: after batch 310 (2026-12-22; 83.357%, 4735 functions, 238 C units;
`tools/verify.sh --clean` PASS). Stopped after it on the user's word (one more round);
nothing is running. The seven rounds since the process changes are measured in the last
sections of `docs/process_review.md`. Nothing waits outside the build (`staging/` holds
no file): every point of progress is a new match - 239 functions are left
(`tools/next.py`: 31 never tried, 200 parked, 8 others).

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
- Next: 301 Part A (real build) and 312 Part A (harness) together. Real-build lane: 301 →
  303. Harness lane: 312 → 314. The next checkpoint is after 301, 303, 312 and 314.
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
  rounds of batches 283–310; without one 0 of 3.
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
**This sitting (user, 2026-12-22): two rounds - items 301, 303, 312 and 314, a checkpoint,
four more items, then the checkpoint and the full handoff; a third round is not started.**
Round one (301, 303, 312, 314) ended with the checkpoint after batch 303 (2026-12-22); round two is 305, 307, 316 and 318.

Next free batch numbers: **309** (real-build lane, odd numbers), **320** (harness lane).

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

### [x] 301 | real build | one fresh function and the parked ones of three units that now have a model

Needs nothing but this lane's order (one real-build agent at a time). Each part: its
function(s) with the named lead; a fresh function goes `tools/card.py` first and at most
ten runs, a parked one three forms at most (not matched: the best version over the
parked file, the next step in its header). Read the diff at each step and the compiler's
stages (`tools/regwhatif.py --keep`, `--passes`) for an order or numbering miss. Units of
this item: tu_0027C110, tu_00260250, tu_0019E2E0 (the harness lane stays out). First
part: standing line 3.

- [x] Part A: func_00281FD0 (tu_0027C110, 0x1700, fresh - the unit's last untried
  function): model func_00281420 of the same unit, matched in batch 299 Part C - it uses
  the same two messages D_003964A8 / D_003964AC (`T27_PAY`, `t27_b5`, the sell steps), the
  enum index for "the record's address made again", and the pad inlines `t27_on` /
  `t27_ok` / `t27_oktrig` / `t27_human` (`docs/notes/batch299.md`, Part C;
  `docs/notes/batch297.md`, Part C).
- [x] Part B: func_00267350 (tu_00260250, 0xCE0, parked at 87.6%): written again as a
  copy of its twin func_00264A70 (matched in batch 299 Part D: the same draw at the other
  screen place) with its own constants - not a patch of the parked file. The twin's u8
  inlines close the `slt v1` / `slt at` difference its header lists
  (`docs/notes/batch299.md`, Part D).
- [x] Part C: func_00280960 (tu_0027C110, 0x400, 95.3%), then func_00280520 (0x440,
  95.5%) - one lead: the original loads the board size once and tests it twice; pass the
  size as an argument of the unit's `t27_cells` / `t27_cellsu` inlines, as func_0032AD30
  (tu_00329680) does with `t329_cells(D_005C127A.size, k)` (`docs/notes/batch310.md`,
  Part C, lead 2).
- [x] Part D: func_00285670 (tu_0027C110, 0x2D0, 89.0%), then func_00284FB0 (88.6%) -
  the same lead as Part C (size loaded twice; in the second a square read twice), and
  the pad inlines of batch 297 Part C, which read the same pad byte (lead 3).
- [x] Part E: func_001A0580 (tu_0019E2E0, parked at 91.1%): four separate small misses,
  three with a lead not tried - in the header of its parked file
  (`docs/notes/batch297.md`, Part E).

- [x] Part F (apply; the main session launches it between two other parts, once study
  312 Part E has reported - PartsSugo6 is the study's unit until then): standing line 3
  on the PartsSugo6 fix files of study 312, in two commits. First the plain ones in one
  group: func_002933F0 (Part A), func_002952B0 (Part D), func_0029B250 (Part B - its
  header names four edits made first: func_0028D090's float parameters before its
  trailing ints, func_0029A5C0 `static int`, `dpmul = 0x1251C0` in
  `config/symbol_addrs.txt`, the unit's `.data` end 0x36CB50 and `.sdata` end 0x39C190)
  and Part E's file if it has no data edit. Then alone, so that a sha1 miss names it:
  func_0029C7A0 (Part C - a wider `.rodata` range for its two jump tables, one
  `INCLUDE_RODATA` line for the shared vector `D_0038D300` and a type change on that
  extern; fallback: the function stays asm and the fix file waits, with the reason in
  the notes). Details: the fix files' headers and `docs/notes/batch312.md`. Then
  `tools/check_parked.sh` on the unit and the idioms of the notes into the guide. A fix
  file of MotionManager belongs to the running study.

Notes → `docs/notes/batch301.md`.
Commit: `tools/commit_batch.sh build 301 "<what>"` — a commit per part.

### [x] 303 | real build | three tool fixes, then fresh functions of tu_002691D0, one a part

Needs: 301 ticked (one real-build agent at a time). Parts B–D: one function from the
asm, `tools/card.py` first, at most ten runs. Their models are the unit's own matched
functions - the card's "same unit" and "nearest parked" lines; func_0026F750 and
func_0026EBA0 (the KO counters, `docs/notes/batch295.md`, Parts A / E) are the newest.
Units of this item: tu_002691D0.

- [x] Part A: the tool steps 1–3 below (no decomp; a short test of each in the notes;
  every unit must still pass), then `docs/parked_triage.md` rebuilt. First: standing
  line 3.
- [x] Part B: func_002696A0 (tu_002691D0, 0xB10).
- [x] Part C: func_0026B840 (tu_002691D0, 0x1990).
- [x] Part D: func_0026D1D0 (tu_002691D0, 0x19D0).

1. `tools/check_fixes.py --apply` still drops a comment that stands directly below the
   `//@` tag of a fix file (batch 297 Part F; batch 299 Part A fixed the one below the
   header).
2. `tools/card.py`, "nearest parked in the unit": a parked sibling that shares most of
   the function's callees is named whatever its branch similarity (batch 299 Part D:
   func_00267350 shared 6 of 7 callees and was shown only as "best 0.47").
3. `tools/check_parked.sh --unit U` without file names runs every parked file against U
   (163 false BROKEN lines): take the unit's own directory then.

- [x] Part E (apply; run first, before Part A): standing line 3 on study 314's fix
  files, one group: tu_001E2F60 func_001E73A0, im_manager func_00223EB0 (the unit's
  comments that go stale are listed in `docs/notes/batch314.md`, Part A), sc_ctrl
  func_00188660 and func_00188A20 (static candidates: `tools/static_scan.py`),
  tu_0033BE60 func_0033DA40 (stays global), tu_002ED2E0 func_002EE2A0 (static
  candidate; the unit's head comment goes stale), tu_0031EF00 func_0031F300. None needs
  an edit outside its function. Then `tools/check_parked.sh` on those units and the
  idioms of `docs/notes/batch314.md` Parts A-E into the guide. **Leave every
  MotionManager file in `staging/fixes/` / `staging/improved/` alone** (the running
  study's unit; Part F applies them).
- [x] Part F (apply; the main session launches it once study 314 Part F has reported):
  MotionManager func_00174ED0 (study 312 Part F - first the edit its header names: the
  draw-list type `Mm10` gets a float as its first word and moves above func_00174150
  with eight externs) and what study 314 Part F left for func_00172DD0; the idioms of
  `docs/notes/batch312.md` Part F and `docs/notes/batch314.md` Part F into the guide.

- [x] Part G (apply; the main session launches it between two other parts): the four
  SceneTitle fix files of study 316 Parts A-D in one group (func_0029E680, func_0029F470,
  func_0029ECB0, func_002A11B0). First the edits their headers name: the typedef `StV3`
  with the extern line of `D_0038D3D0` / `D_0038D430` and `st_fmax` move up in the unit;
  func_002A7610 takes its floats before the two trailing ints - in its definition and
  a prototype (no C function calls it yet; `docs/notes/batch316.md`, Part C). Then
  `tools/check_parked.sh` on the unit and the idioms of the notes into the guide. A fix
  file of cmnparts or tu_001652F0 belongs to the running study.

- [x] Part H (apply; the main session launches it between two other parts): standing
  line 3 on study 316's last fix files, two commits. First cmnparts in one group:
  func_001B04F0 (its prototype in `src/cmnparts.c` becomes `int ... u32 *out ...` first),
  func_001AF990 and func_001AFF60 (two prototype edits first; func_001AF990 static) -
  the exact lines are in the fix files' headers and `docs/notes/batch316.md`, Parts E /
  G; `staging/improved/cmnparts__func_001B0150.c` (96.8%) over its parked file. Then
  alone: tu_001652F0 func_00166280 - the unit's row in `config/units.csv` gets the
  `.rodata` range 0x376ED0-0x376EF0 (its jump table from C); the function stays global.
  Then `tools/check_parked.sh` on both units and the idioms of `docs/notes/batch316.md`
  Parts E-G into the guide.

Notes → `docs/notes/batch303.md`.
Commit: `tools/commit_batch.sh build 303 "<what>"` — a commit per part.

### [x] 305 | real build | study 318's fix files, then tu_002691D0: its two parked files and one giant (second round of the sitting)

Needs: 303 ticked (one real-build agent at a time). Units of this item: SceneTitle,
tu_001FEBA0, tu_002EC250, tu_00147B30, MotionManager, tu_0019E2E0 (Part A, all left by
study 318) and tu_002691D0. A file in `staging/` of tu_0027C110, tu_00300360 or
StateConfig belongs to the running study (318 Parts F / G) - item 307 applies those.

- [x] Part A (apply): standing line 3 on the fix files of study 318 Parts A-E, a commit
  per group, each promoted so that a sha1 miss names it (`docs/notes/batch318.md` has the
  exact rows and lines):
  1. SceneTitle func_002A1970 alone - first the unit's `config/units.csv` row gets the
     `.sdata` range 0x39C190-0x39C198 (Part A's notes; the build with it has not been run).
  2. tu_001FEBA0 func_001FF360 (static; brings `#include "vu0.h"` and one extern).
  3. tu_002EC250 func_002EC600, tu_00147B30 func_0014DBB0 and func_00147B90 - the new
     `.rodata` ranges of both units first (Part C's notes; three jump tables from C).
  4. MotionManager func_00177CB0 and tu_0019E2E0 func_001A0380 (no config change; both
     units are then all C - their head comments; `D_0037A34F` has two local externs).
  Then `tools/check_parked.sh` on those units and the idioms of the notes into the guide.
- [x] Part B: the parked func_00276CA0 (87.1%) and func_00277330 (85.0%) of tu_002691D0,
  three forms each at most: a value set in the main loop's for-init after the counter
  (batch 303 Part B's form - `docs/notes/batch303.md`, Parts B / C), then
  `tools/order_sweep.py` (batch 303 Part D) on the best version.
- [x] Part C: func_00270C00 (tu_002691D0, 0x2EA0, fresh): `tools/card.py` first; the
  models are func_0026B840 / func_0026D1D0 (batch 303 Parts C / D: start from a copy of
  the nearer one if the card's opcode similarity is above 0.8) and the unit's VU0
  inlines. At most ten runs, then `| CONTINUE` once if it stands above 90%.
- [x] Part D: func_00273AA0 (tu_002691D0, 0x2EE0, fresh): as Part C; look at Part C's
  result first (the two are neighbours of nearly the same size).

Notes → `docs/notes/batch305.md`.

### [ ] 307 | real build | fresh functions of four units, one a part; study 318's last files (second round of the sitting)

Needs: 305 ticked. Parts A-D: one never-tried function from the asm, `tools/card.py`
first (its "same unit" and "nearest parked" lines name the model), at most ten runs.
Units of this item: Bullet, ScenePreBattle, StgAmbient, tu_0020A1F0; Part E: what study
318 Parts F / G left.

- [x] Part A: func_001B3A90 (Bullet, 0xFA0).
- [x] Part B: func_002D5580 (ScenePreBattle, 0xBF0).
- [x] Part C: func_0021EB30 (StgAmbient, 0xA20).
- [ ] Part D: func_0020E140 (tu_0020A1F0, 0xAC0).
- [x] Part E (apply; the main session launches it between two other parts once study 318
  has ended): standing line 3 on what study 318 Parts F / G left for tu_0027C110
  func_00288190, tu_00300360 func_00309C20 and StateConfig func_001EB700; then
  `tools/order_sweep.py`, two seeds each, on the parked files above 95% that
  `docs/parked_triage.md` lists in class order or regs - a table of the results in the
  notes (does the tool pay off outside the function it was made for?).

Notes → `docs/notes/batch307.md`.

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

### [x] 312 | harness-only (study) | fresh functions from the asm, one a part

Needs nothing but this lane's order (one harness session at a time). Each part: one
function of a C unit that is still `INCLUDE_ASM` and was never tried - `tools/card.py`
first; write it in the form of its model (a matched or parked sibling of its unit first -
the card's "same unit" and "nearest parked" lines - then a C function that calls the same
callees, and only then the twin); a store-blast switch goes through `tools/case_stores.py
--draft` and the model's inlines; at most ten runs; checked standalone against the unit
(`tools/mwcc_try.py`, then `tools/check_fixes.py` on the fix file). Matched →
`staging/fixes/<Unit>__func_XXXXXXXX.c`; its header opens with one short sentence of
what the function does, then names every edit outside the function (a data range, a
linkage, a prototype, an `#include`). Not matched → `staging/improved/<Unit>__func_XXXXXXXX.c`
with what is left and the next step in its header. Units of this item: PartsSugo6,
MotionManager (the real-build lane stays out).

- [x] Part A: func_002933F0 (PartsSugo6, 0x6C0). The unit's newest match is
  func_00299650 (study 308 Part D: the two-level pad test, the `psp_clamp` noreorder
  clamp, a second pointer to the camera block - `docs/notes/batch308.md`, Part D).
- [x] Part B: func_0029B250 (PartsSugo6, 0x7C0).
- [x] Part C: func_0029C7A0 (PartsSugo6, 0x8E0).
- [x] Part D: func_002952B0 (PartsSugo6, 0x9F0).
- [x] Part E: func_00293B70 (PartsSugo6, 0xA20).
- [x] Part F: func_00174ED0 (MotionManager, 0x1AD0 - the unit's last untried function):
  models func_00174150, func_001718D0 and func_00173380 of the same unit, matched in
  study 308 (`docs/notes/batch308.md`, Parts A–C: a separate `int r` for each block, the
  five index forms, the rider select).

Notes → `docs/notes/batch312.md`.
Commit: `tools/commit_batch.sh study 312 "<what>" staging/fixes/<each fix file>
staging/improved/<each file>` — a commit per part.

### [x] 314 | harness-only (study) | parked functions with a lead from study 310's lists, one lead a part

Needs: 312 ticked (one harness session at a time). Each part names its function(s), what
is left and the form to try; three forms at most, then save the best version with the
next step and stop (a part that stops two or three instructions short says so in
`NEEDS FABLE`). Copy the parked file to `scratch_b314/`; keep the compiler's stages
(`tools/regwhatif.py --keep DIR`, `--passes`) and read them before writing a form. The
leads are written out in `docs/notes/batch310.md`, Part C. Matched → `staging/fixes/`;
better → `staging/improved/`; no gain → one header line in the notes.

- [x] Part A: func_001E73A0 (tu_001E2F60, 0x6E0, 96.6%), then func_00223EB0 (im_manager,
  0x2F0, 90.4%) - lead 1: the max.s / min.s clamp as one asm statement between `VU0_NR`
  and `VU0_RE`, as `psp_clamp` in `src/PartsSugo6.c` (the parked header's note that MWCC
  refuses an asm naming %0 twice is out of date).
- [x] Part B: func_00188660 (sc_ctrl, 93.7%), then its twin func_00188A20 (87.0%): no
  `#pragma opt_rebuildconditionals off`; `live` and the 0 / 1 index w as enum `?:`
  selects (batch 295 Part B's step; batch 299 Part B: an enum-typed local for a bound).
- [x] Part C: func_0033DA40 (tu_0033BE60, 0x710, 88.5%) - lead 4: the original loads
  sq[i] again after the sort's inner loop; a volatile read in the swap, as func_0033D680
  of the same unit.
- [x] Part D: func_002EE2A0 (tu_002ED2E0, 0x790, 91.7%) - lead 5: its slices through an
  inline like `tbf_sl(p, t, c, uv0, uv1, x, y, w, h, z)` of func_0030DCC0
  (tu_0030BFF0), which computes `x + w` and `y + h` in its body.
- [x] Part E: the member view `D_004DEAB0.f4310` (batch 295 Part C) on the three small
  parked functions whose own diff shows a miss at that read - func_0031F300
  (tu_0031EF00, 77.7%), func_001941E0 (Stage, 91.0%), func_00199120 (tu_00197AB0, 98.5%:
  the views of D_004E2DF0 and D_004E2DC4 both at once) - one run each, no other file.
- [x] Part F: func_00172DD0 (MotionManager, parked at 74.4%): its difference (3), the
  rider select, in the form func_00173380 needed (`docs/notes/batch308.md`, Part A);
  its hoisted loop start with a separate local for each block (Part B). Needs 312 Part F
  reported (the same unit).

Notes → `docs/notes/batch314.md`.
Commit: `tools/commit_batch.sh study 314 "<what>" staging/fixes/<each fix file>
staging/improved/<each file>` — a commit per part.

### [x] 316 | harness-only (study) | fresh functions from the asm, one a part (second round of the sitting)

Needs: 314 ticked (one harness session at a time). Launched before the checkpoint
because the harness lane finished its round early (playbook §3); it counts for the
sitting's second round. Every part exactly as the opening paragraph of item 312 says
(one never-tried function, `tools/card.py` first - its "same unit" and "nearest parked"
lines name the model -, at most ten runs, matched → `staging/fixes/`, not matched →
`staging/improved/` with the next step). Units of this item: SceneTitle, cmnparts,
tu_001652F0 (the real-build lane stays out).

- [x] Part A: func_0029E680 (SceneTitle, 0x630).
- [x] Part B: func_0029F470 (SceneTitle, 0x690; it and Part A share the twin
  func_00311390 of tu_0030BFF0.c - look at each other's result first).
- [x] Part C: func_0029ECB0 (SceneTitle, 0x7C0).
- [x] Part D: func_002A11B0 (SceneTitle, 0x7C0).
- [x] Part E: func_001B04F0 (cmnparts, 0x620).
- [x] Part F: func_00166280 (tu_001652F0, 0x9C0; its nearest matched functions are in
  tu_00151020.c - func_00156EB0 and the unit's pad-field macros, `docs/notes/batch289.md`).

- [x] Part G (a lead of Part E; three forms at most): func_001AF990 (cmnparts, parked at
  83.2%) - it has the register problem that func_001B04F0's first idiom closed, the form
  its own header names as untried (`docs/notes/batch316.md`, Part E; check against the
  unit together with Part E's fix file and its prototype edit). If it matches: one run
  each on the parked func_001AFF60 and func_001B0150 (90.8%), whose headers blame this
  callee not being static C.

Notes → `docs/notes/batch316.md`.
Commit: `tools/commit_batch.sh study 316 "<what>" staging/fixes/<each fix file>
staging/improved/<each file>` — a commit per part.

### [x] 318 | harness-only (study) | two fresh functions with a model, then parked functions with a lead (second round of the sitting)

Needs: 316 ticked (one harness session at a time). Fresh parts (A, B) as the opening
paragraph of item 312 says; parked parts (C-G) as the opening paragraph of item 314 says
(three forms at most, the compiler's stages first, matched → `staging/fixes/`, better →
`staging/improved/`). Units of this item: SceneTitle, tu_001FEBA0, tu_002EC250,
tu_00147B30, MotionManager, tu_0019E2E0, tu_0027C110, tu_00300360, StateConfig (the
real-build lane stays out).

- [x] Part A: func_002A1970 (SceneTitle, 0x1E30, fresh - the unit's last untried
  function): it reads the same table of curve points as func_0029E680, func_0029F470,
  func_0029ECB0 and func_002A11B0, matched in study 316 Parts A-D and in `src/` since
  batch 303 Part G - their types, macro and inlines (`docs/notes/batch316.md`).
- [x] Part B: func_001FF360 (tu_001FEBA0, 0x2110, fresh): it has two max.s / min.s clamp
  pairs - one asm statement between `VU0_NR` and `VU0_RE` each, as `psp_clamp`
  (`src/PartsSugo6.c`) and `e2_clamp` (`src/tu_001E2F60.c`); the unit's own matched
  functions (func_00201470 first) are the model for the rest.
- [x] Part C: the key-loop lead of study 316 Part F (a value gets a second name in a
  later block, `ty = type; switch (ty)` - `docs/notes/batch316.md`, Part F) on the three
  parked functions with the same key loop: func_002EC600 (tu_002EC250, 0x3A0, 88.8%), then func_0014DBB0
  (tu_00147B30, 0x1C0, 81.2%) and func_00147B90 (tu_00147B30, 0x1A0, 45.1%), two runs
  each.
- [x] Part D: func_00177CB0 (MotionManager, parked at 69.6% - the unit's last asm
  function): the lead in its header (study 314 Part F: the pointer assigned in two
  steps, loop variables shared by both passes; `docs/notes/batch314.md`, Part F).
- [x] Part E: func_001A0380 (tu_0019E2E0, parked at 62.2% - the unit's last asm
  function): its header's untried lead; the unit's player struct has the members it
  needs since batch 301 Part E (`docs/notes/batch301.md`, Part E). Below 60% after the
  first form: write it again from the asm in func_001A0580's forms.
- [x] Part F: func_00288190 (tu_0027C110, parked at 99.6% - the unit's last asm
  function): the forms that closed its siblings in batch 301 Parts C / D - the board
  size read through the board block (`D_005BE140 + 0x313F`) into a local, `t27_cellpos`,
  an int local before a `% 4` test, the enum index.
- [x] Part G: func_00309C20 (tu_00300360, 0x190, 99.0%, class regs), then func_001EB700
  (StateConfig, 0x470, 98.6%, class regs): first rule out a wrong value - compare every
  immediate, offset and symbol of the diff's rows, not only the registers (study 314
  Part D: a "register" miss was a wrong `y + 8`); then `tools/regwhatif.py --passes`.

Notes → `docs/notes/batch318.md`.
Commit: `tools/commit_batch.sh study 318 "<what>" staging/fixes/<each fix file>
staging/improved/<each file>` — a commit per part.

**CHECKPOINT after four batches have reported since the last one (every 4 batches).**
Items below may be revised at the checkpoint.

---

## Backlog

Moved to `docs/backlog.md` (process review of 2026-12-19: agents read this file whole).
Agents do not read it; the main session searches it when it writes an item.
