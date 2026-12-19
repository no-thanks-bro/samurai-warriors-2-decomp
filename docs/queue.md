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

Last checkpoint: after batch 259 (2026-12-19; 71.424%, 4437 functions, 205 C units). After
it, on the user's word, the process review (`docs/process_review.md`) and its tooling ran:
batches 271, 273, 277, 275 (real build) and 286 (study) — no decomp; `tools/verify.sh
--clean` PASS at the same number on 2026-12-19. **This sitting (2026-12-19, the
user: "Okay, start, but only one round, then stop and report"): one round = the four
items 261, 263 (real build) and 288, 282 (harness), part by part - then the checkpoint,
the full handoff, a stop and the report on what the process changes brought.**

How the lanes run from here (playbook §2):
- Workers are launched with `subagent_type: "decomp-worker"` (12k tokens of fixed context
  instead of 53k).
- **An item runs as its parts, one fresh session per part** (`- [ ] Part A: ...` lines; a
  session ticks its own part line as its last edit; `tools/commit_batch.sh` ticks the item
  when no part is open). The launch message names the part. Parts of one item run one
  after the other. All parts of item N write `docs/notes/batchN.md` (a section per part).
- The checkpoint count is in **items** (batches), as always: every 4 — the user's number.
- One real-build session at a time; one harness session at a time while more than about
  ten staging files wait (31 wait now).
- Next: 261 Part A (real build) and 288 Part A (harness) together. Real-build lane: 261 →
  263 → 265 → 267 → 269 → 257. Harness lane: 288 → 282 → 284. The first checkpoint is
  after 261, 263, 288 and 282: `tools/verify.sh --clean`, then `tools/agent_cost.py` on
  the sessions' transcripts against the baseline in `docs/process_review.md` §4 — the
  report to the user says what the changes brought.
- A from-scratch report ends `NEEDS FABLE: yes — boundary`: write the decision under a
  promotion item (`--only docs/queue.md` commit) before launching it — a new item 279 for
  batch 282. If the user names a number of rounds or batches, write it here at the start.
Next free batch numbers: **281** (real-build lane, odd numbers), **290** (harness lane).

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
   (each file names its unit and function; `tools/apply_variant.py`, the unit must still
   pass, the parked file goes), in the same commit as its group or in one of its own. A
   fix file's notes may name a data range its unit then needs (batch 288 Part A:
   func_00278FD0 - tu_00278E50's `.rodata` starts at 0x38C150 with its three jump
   tables). The same part copies the "header lines" a study's notes list for parked files
   under `nonmatching/` into those files (study mode cannot commit them).

**Promotion in groups** (main session, checkpoint after batch 259): the rule — groups of four
to seven files, one configure and one commit each, which files go alone, the "Timing" notes —
is in `docs/agent_brief.md` §5 since batch 275.

### [x] 261 | real build | promote the other six files of batch 268

Needs: 259 ticked (one real-build agent at a time).

- [x] Part A: steps 1 and 2 for the six files below — one group, `tools/promote_group.py`
  (the pilot: write the "Timing" table) — then two matches that wait: the fix file
  `staging/fixes/tu_00332E20__func_00335220.c` (study 286) and the version `direct_ocf`
  in func_002C04C0's parked file (batch 277: a MATCH with `#pragma
  opt_optimizecontrolflow off` around the function; `tools/apply_variant.py`).
- [x] Part B: step 3 (a), the prototype sweep.
- [x] Part C: step 3 (b), the three large functions (`tools/card.py` first; a miss that
  `tools/wall.py` calls `[regs]` goes to `tools/regwhatif.py` before any sweep; at most
  three runs each without improvement, then park).

Steps 1 and 2 of this lane's standing lines (notes `docs/notes/batch268.md`).
3. As budget allows, in this order:
   (a) **The prototype sweep.** Batch 259 gave func_001DE8F0's callers the definition's
   `u8` parameters (they said `int`), and the parked func_0027BC30 (92.0%) matched with no
   change of its own (`docs/notes/batch259.md`, promotion 12). Write
   `tools/proto_sweep.py`: for every C definition in `src/` with a `u8` / `s8` / `u16` /
   `s16` parameter or return type, list the units (and parked files) whose own prototype
   of it says `int` or another wider type. Then callee by callee: give the callers the
   definition's type and run `tools/harness_all.py` and `tools/check_parked.sh` — a unit
   that stops matching keeps its view (a comment at the prototype, as batch 259 did for
   func_0016E910), a parked file whose score rises is listed, one that reaches MATCH goes
   into its unit (`tools/apply_variant.py`). A commit per ten callees or so; the list of
   score changes in the notes.
   (b) The three large functions batch 268 did not reach, as templates
   (`tools/gen_variants.py`; a twin search in `src/` first), smallest first: func_001D5310
   (0x430), func_00196450 (0x640), func_001A7EA0 (0x9C0).

Decisions (main session, after batch 268: every file its own unit with the range below,
no join now, `.bss` / `.sbss` extern, parked functions `INCLUDE_ASM` and not retried, a
caller's differing struct view stays local, the sha1 gate is the judge). The six files
are plain: **one group — this batch is the pilot of the promotion in groups**; its
"Timing" table is what the next checkpoint reads first.

- `staging/tu_001A1CA0.c` → **tu_001A1CA0** (0x1A1CA0–0x1A1EB0; func_001A1CA0 92.0%
  `INCLUDE_ASM`); `staging/tu_001A7980.c` → **tu_001A7980** (0x1A7980–0x1A7B50);
  `staging/tu_001A7B50.c` → **tu_001A7B50** (0x1A7B50–0x1A7EA0); `staging/tu_001A7EA0.c` →
  **tu_001A7EA0** (0x1A7EA0–0x1A8A00; func_001A7EA0 `INCLUDE_ASM` until step 3);
  `staging/tu_001A8A00.c` → **tu_001A8A00** (0x1A8A00–0x1A9210; the twins of
  tu_001A9210.c's func_001A9210 / func_001A9920 — its own unit, the join into
  tu_001A9210.c is a backlog candidate); `staging/tu_001D5280.c` → **tu_001D5280**
  (0x1D5280–0x1D5740; func_001D5310 `INCLUDE_ASM` until step 3).
- The row **tu_001A0380** (both functions parked, 62.2% / 71.1%): **leave
  `staging/tu_001A0380.c` and `staging/nonmatching/tu_001A0380` where they are** - batch
  280 showed the row is part of the file tu_0019E2E0 (four rows), and item 269 promotes
  that file and moves these parked attempts with it.

Notes → `docs/notes/batch261.md`.
Commit: `tools/commit_batch.sh build 261 "<what>" staging/<each promoted file>.c` (and the
`staging/nonmatching/<Unit>` directories that exist) — one commit per group (the rule at the top of this lane).

### [x] 263 | real build | promote the thirteen files of batch 270

Needs: 261 ticked (one real-build agent at a time).

- [x] Part A: step 0, then steps 1 and 2 for the seven files of the first bullet below
  (one group).
- [x] Part B: steps 1 and 2 for the six files of the second bullet (one group), and the
  two prototype questions of the third bullet.
- [x] Part C: first the fix files that wait in `staging/fixes/` (study 288 Part B's six,
  and Part C's if they are committed by then) with the header lines its notes list -
  standing line 3 of this lane; then step 3 (func_002AF950: `tools/card.py` first, three
  runs without improvement, then park). Item 261 Part C left nothing.

0. `staging/tu_00217F50.c` and `staging/tu_00353EC0.c` (all functions parked; committed
   with the handoff of 2026-12-19) are not promoted: deal with them as the last decision
   below says, as part 0 of this batch.

Steps 1 and 2 of this lane's standing lines (notes `docs/notes/batch270.md`).
3. As budget allows: func_002AF950 (0xA70, tu_002AF810 — a template, `tools/gen_variants.py`,
   a twin search in `src/` first), then what item 261 step 3 left.

Decisions (main session, after batch 270 — its notes' promotion lists and "Unit boundary"
sections: every file its own unit with
its file-map row, no join now, `.bss` / `.sbss` extern, `.rodata` / `.data` from C only
where `tools/rodata_range.py` says every user is C and the sha1 stays OK, parked functions
`INCLUDE_ASM` and not retried, differing struct views stay local, the sha1 gate is the
judge). Order: the thirteen files below, in two groups (the rule at the top of this lane).

- `staging/tu_001029F0.c` → **tu_001029F0** (main); `staging/tu_00143B50.c` →
  **tu_00143B50**; `staging/tu_00147B20.c` → **tu_00147B20**; `staging/tu_00245B50.c` →
  **tu_00245B50**; `staging/tu_00223410.c` → **tu_00223410** (im_main.c's tail is a
  backlog candidate); `staging/tu_00217CC0.c` → **tu_00217CC0** (tu_002179F0.c's tail is a
  backlog candidate); `staging/tu_0028CC60.c` → **tu_0028CC60** (PartsSugo6.c's head is a
  backlog candidate; PartsSugo6.c keeps its `PsWork.img` view).
- `staging/tu_0022AB40.c` → **tu_0022AB40**; `staging/tu_00240BA0.c` → **tu_00240BA0**;
  `staging/tu_00240C90.c` → **tu_00240C90** (not joined with tu_00240BA0);
  `staging/tu_00248460.c` → **tu_00248460**; `staging/tu_00323850.c` → **tu_00323850**;
  `staging/tu_002AF810.c` → **tu_002AF810** (6 of 7; func_002AF950 `INCLUDE_ASM` until
  step 3).
- func_00182550's fourth parameter (`u8 d` in sc_ctrl.c, `int` in the staging file) and
  func_002AF8A0's pointer type (`void *` in tu_00151020.c, `QVec *` at the definition): the
  definition's type through the test of step 2, else local views.
- The rows **tu_00217F50** (func_00217F50 parked at 15.0%, func_002181C0 hand-written VU0,
  not attempted) and **tu_00353EC0** (its one function parked at 91.3%) stay asm rows: no
  unit. Make them standalone parked files the way batch 255 did with tu_0033A640
  (`docs/notes/batch255.md`, part 8): the parked file under `staging/nonmatching/<row>/`
  gets the head of the staging file (includes, types, externs, helpers) and its best
  version, and the staging `.c` file is deleted.

Notes → `docs/notes/batch263.md`.
Commit: `tools/commit_batch.sh build 263 "<what>" staging/<each promoted file>.c` (and the
`staging/nonmatching/<Unit>` directories that exist) — one commit per group.

### [x] 279 | real build | put in the eleven fix files of study 288 Part C

Needs: 263 ticked (one real-build agent at a time). A short wrap-up of this round's
results, not a promotion item: it does not count towards the checkpoint interval.

Standing line 3 of this lane for what waits in `staging/fixes/` (study 288 Part C,
`docs/notes/batch288.md`, section "Part C": eleven fix files - func_003372D0,
func_0028A960, func_003283A0, func_0024F6B0, func_00236C40, func_00159190, func_00335830,
func_002970C0, func_00343710, func_00346AF0, func_0020D840), and the header lines and the
two improved versions that section lists for parked files under `nonmatching/`
(func_00343800 99.0%, func_001A1CA0 93.1%, four unchanged). func_003372D0 and
func_0028A960 go into units batch 263 Part C changed after the fixes were written: check
each against the unit as it is now. One commit for all that hold; a fix that does not
hold stays in `staging/fixes/` and the notes say why. Nothing else in this item.

Notes → `docs/notes/batch279.md`.
Commit: `tools/commit_batch.sh build 279 "<what>" staging/fixes`.

**CHECKPOINT after four batches have reported since the last one (every 4 batches).**
Items below may be revised at the checkpoint.

### [ ] 265 | real build | promote tu_00114ED0 (batch 272) and the files of batch 274

Needs: 263 ticked (one real-build agent at a time).

- [ ] Part A: tu_00114ED0 (alone), its file-map label fix, its header and the callers'
  prototypes, the guide line — the first block of decisions below.
- [ ] Part B: the five files of batch 274 — the second block of decisions.

Steps 1 and 2 of this lane's standing lines (notes `docs/notes/batch272.md`, `docs/notes/batch274.md`).
3. As budget allows: what items 261 / 263 left.

Decisions (main session, after batch 272; the sha1 gate is the judge):

- `staging/tu_00114ED0.c` → unit **tu_00114ED0** (0x114ED0–0x118010, the whole file-map
  row tu_00114ED0_gs_cdvd as one unit — confirmed: calls cross it end to end, one shared
  `.sbss` block). First with the data columns empty; then `.rodata` 0x374840–0x374850 from
  C if `tools/rodata_range.py` says every user is C (fallback: empty). `.data`, `.sbss`
  and `.bss` stay extern. func_00117000 static (required for func_001171B0); the five
  parked functions (0x115580, 0x115C60, 0x1166C0, 0x1169D0, 0x116C10) are `INCLUDE_ASM`
  and not retried.
- `config/file_map.csv`: D_0035D6F8 (0x35D6F8–0x35D754) is the movie library's
  configuration record, so the row's `.data` probably starts at 0x35D754 — move the border
  only as a label fix, if the sha1 stays OK; else leave it and say so in the notes.
- The caller prototypes that differ (SeManager.c, tu_0017BFE0.c, tu_00100840.c, file.c —
  the promotion list of `docs/notes/batch272.md`): the definition's type through the test
  of step 2 (a new `include/tu_00114ED0.h`); a unit that changes keeps its local view.
- The guide gets the line batch 272 proposes: a caller stuck near 98% with a same-file
  callee — try the callee `static` before a pragma sweep.

Decisions (main session, after batch 274 — its notes' promotion lists and "Unit boundary"
sections; every file its own unit, the sha1 gate is the judge, parked functions
`INCLUDE_ASM` and not retried, `.bss` / `.sbss` extern). Order: tu_00114ED0 first and
alone, then the five files below by the rule at the top of this lane (tu_001145F0 and
tu_00118670 are plain: one group; the other three carry a fallback or data: each alone).

- `staging/tu_00118010.c` → unit **tu_00118010** (0x118010–0x1181C0: the rows
  tu_00118010_sound, tu_00118150 and tu_001181A0_sound as one unit, as staged; fallback:
  the three rows). It is **not** joined to tu_00114ED0 now (the evidence is split —
  `docs/notes/batch274.md`; a backlog candidate).
- `staging/tu_001145F0.c` → unit **tu_001145F0** (0x1145F0–0x114ED0; func_00114840 93.7%
  `INCLUDE_ASM`).
- `staging/tu_001181C0.c` → unit **tu_001181C0** (0x1181C0–0x118310) with its `#pragma
  no_branch_likely off` and the three `config/symbol_addrs.txt` lines at 0x39BE80 its
  promotion list names; if the sha1 does not hold, the row stays asm and the notes say what
  differed.
- `staging/tu_00118310.c` → unit **tu_00118310** (0x118310–0x118670); `.data`
  0x35E050–0x35E0F0 from C as a second build (fallback: extern). The file map's `.data` row
  that is 0x10 too wide: a label fix only, if the sha1 stays OK.
- `staging/tu_00118670.c` → unit **tu_00118670** (0x118670–0x119208).

Notes → `docs/notes/batch265.md`.
Commit: `tools/commit_batch.sh build 265 "<what>" staging/<each promoted file>.c` (and the
`staging/nonmatching/<Unit>` directories that exist) — one commit per group (the rule at the top of this lane).

### [ ] 267 | real build | promote the two files of batch 276

Needs: 265 ticked (one real-build agent at a time; tu_00114ED0 must be in the build).

Steps 1 and 2 of this lane's standing lines (notes `docs/notes/batch276.md`).
3. As budget allows: the largest pools (`tools/untried.py`); the files of batches 278 / 280
   are item 269's.

Decisions (main session, after batch 276 — its notes' promotion lists and "Unit boundary"
sections; the sha1 gate is the judge; parked functions `INCLUDE_ASM` and not retried;
`.bss` / `.sbss` extern; differing struct views of the callers stay local):

- `staging/tu_0017DAE0.c` → unit **tu_0017DAE0** (0x17DAE0–0x180FF0, its own row — not
  joined with tu_0017D360.c or tu_00180FF0.c: no shared static, no shared data), data
  columns empty; the giant func_0017DAE0 `INCLUDE_ASM`; the six static functions of its
  promotion list through `tools/static_scan.py`; the new extern labels its list names.
- `staging/tu_0017B170.c` → unit **tu_0017B170** (0x17B170–0x17BFE0, the file-map row
  tu_0017B170_gs_dma, its own file), data columns empty; func_0017B170 (74.4%)
  `INCLUDE_ASM`; all functions global.
- func_00115160 becomes `int` at its definition in `src/tu_00114ED0.c` (batch 276 checked
  that it still matches there) and in the header item 265 made — through the test of
  step 2; if anything changes, tu_0017B170.c keeps a local `int` view.

Notes → `docs/notes/batch267.md`.
Commit: `tools/commit_batch.sh build 267 "<what>" staging/<each promoted file>.c` (and the
`staging/nonmatching/<Unit>` directories that exist) — one commit per group (the rule at the top of this lane).

### [ ] 269 | real build | promote the files of batches 278 and 280

Needs: 267 ticked (one real-build agent at a time). The decisions for both batches are
below.

- [ ] Part A: the two files of batch 278 with their symbol lines, the types.h tests and
  the `.bss` label fix — the first block of decisions.
- [ ] Part B: the two files of batch 280 — the second block of decisions.

Steps 1 and 2 of this lane's standing lines (notes `docs/notes/batch278.md`, `docs/notes/batch280.md`).
3. As budget allows: the largest pools (`tools/untried.py`).

Decisions (main session, after batch 278 - its notes' promotion lists and "Unit boundary"
sections; the sha1 gate is the judge; parked functions `INCLUDE_ASM` and not retried;
`.bss` / `.sbss` / `.data` extern; each file alone — three of the four carry a fallback,
a symbol line or data):

- `staging/tu_0034A6A0.c` → unit **tu_0034A6A0** (0x34A6A0–0x34B300, its own row), data
  columns empty (D_0037816D / D_003781DD are offsets into the shared rows table: extern);
  func_0034AB30 (97.9%) `INCLUDE_ASM`; func_0034A960 static, func_0034A6A0 through
  `tools/static_scan.py`. The stale comment at tu_0025CDA0.c's prototype of func_0034B2C0
  goes.
- `staging/tu_0034B300.c` → unit **tu_0034B300** (0x34B300–0x34D1E0: the rows tu_0034B300
  and tu_0034CB00 as one unit, as staged - the join rests on shared data only, no call
  crosses, so the fallback gives the same bytes: the two rows as two units, every function
  global); data columns empty; func_0034CC10 (94.9%) and func_0034C1E0 (59.9%)
  `INCLUDE_ASM`; func_0034B300 and func_0034B680 static only if `tools/static_scan.py`
  agrees while func_0034C1E0 is asm (an asm caller needs the global name - else global).
- `config/symbol_addrs.txt`: `fptodp = 0x124CC8` and `_dpfle = 0x143B50` (MWCC's runtime
  names, called by func_0034C150's double compare; tu_00143B50 is a C unit after item 263,
  so 0x143B50 then has two names - if the link or the sha1 does not hold with the alias,
  func_0034C150 goes back to `INCLUDE_ASM` and the notes say what differed).
- types.h's stage tables D_00399710 / D_00399860 as `QVec []` (batch 278: func_0034CC10
  94.9% → 96.0%): only through the test of step 2 with `&D_00399710[k]` at the
  `u8 [][16]` users; if any unit or parked score changes, types.h stays and the parked
  file keeps a local view. func_0034CC10 stays parked either way.
- `int func_0034CB00(void);` and `int func_0034C1E0(void);` (declared in StatePreBattle.c
  and tu_0023C8C0.c) into types.h through the test of step 2; `func_0011BAB0` stays local.
- `config/file_map.csv`: the `.bss` border 0x5F3BB4 → 0x5F3BB0 (SpbCam's first word) as a
  label fix only, if the sha1 stays OK; else leave it and say so in the notes.

Decisions (main session, after batch 280 - its notes' promotion lists and "Unit boundary"
sections; the same rules):

- `staging/tu_0019E2E0.c` → unit **tu_0019E2E0** (0x19E2E0–0x1A1CA0: the rows tu_0019E2E0,
  tu_0019F230, tu_001A0380 and tu_001A0B20 as one unit - calls cross all four; fallback:
  the file map's rows, every function global), data columns empty (the row's `.data` /
  `.sdata` belong to the two giants and stay asm data). func_0019E7D0 (95.7%),
  func_001A0380 and func_001A0580 (batch 268's, 62.2% / 71.1%) `INCLUDE_ASM`, the giants
  func_0019F230 and func_001A0B20 `INCLUDE_ASM`. `staging/tu_001A0380.c` is superseded:
  delete it; its parked files `staging/nonmatching/tu_001A0380/` go to
  `nonmatching/tu_0019E2E0/` with this promotion (item 261 leaves them where they are).
  It is **not** joined to tu_0019D020.c now (a backlog candidate: func_0019E7D0 is the
  twin of its func_0019DA50).
- func_001A1B40's `n` is `u32` at the definition; StatePostBattle.c's `int n` prototype
  changes only where the test of step 2 holds, else it keeps its local view.
  func_0019F230's prototype (two views among its callers) is decided when it is written.
- `staging/tu_00337D30.c` → unit **tu_00337D30** (0x337D30–0x339C10, its own row);
  `.rodata` 0x399400–0x399420 from C (jtbl_00399400 only - the other two tables go with the
  parked functions; fallback: empty); `.data` 0x36E7C0–0x36E7E0 from C as a second build
  (fallback: extern). func_00338910 / func_00339300 (99.5% each, one shared miss)
  `INCLUDE_ASM` and not retried here - they are a study candidate (backlog). All global.

Notes → `docs/notes/batch269.md`.
Commit: `tools/commit_batch.sh build 269 "<what>" staging/<each promoted file>.c` (and the
`staging/nonmatching/<Unit>` directories that exist) — one commit per group (the rule at the top of this lane).

### [ ] 257 | real build | header steps and the smallest untried functions

Needs: 269 ticked (one real-build agent at a time).

- [ ] Part A: step 1 (the header steps).
- [ ] Part B: step 2 (`tools/card.py` first; `tools/next.py` for the order if a twin
  ranks one of them higher), then step 3.

1. Header steps, each one judged by `tools/harness_all.py` + `tools/check_parked.sh`
   staying the same and the sha1 line (a unit that changes keeps its local view; say so in
   the notes): the local copies of tu_00104290's GIF-tag / packet functions (MiniMap.c,
   tu_001B5390.c, tu_001FEBA0.c, tu_00250FD0.c, tu_002691D0.c, im_manager.c, ...) into
   `include/tu_00104290.h`; a new `include/tu_0030B0B0.h` for the prototypes nine callers
   keep locally (`docs/notes/batch249.md`, header step 5 — the definitions' types; a caller
   whose pointer type differs keeps its view); `D_0039C568` (three local `extern int`
   copies) into the header of its owner; func_0027FCE0's prototype (tu_00329680.c's copy)
   into a new `include/tu_0027C110.h`.
2. The smallest untried functions inside C units (`tools/untried.py --list --max 0x900`),
   smallest first, a template (`tools/gen_variants.py`) from the second run on, at most
   five runs each, then park: MiniMap 0x21ABF0 (0x410), PartsSugo6 0x299220 (0x430) and
   0x2916A0 (0x4B0 — it inlines ps_badge; when it is C, take the `D_0039C140` line out of
   `config/symbol_addrs.txt` and check the sha1), tu_002691D0 0x2691D0 (0x4D0), ModelSugo6
   0x2E6990 (0x510, the unit's last asm function), effect 0x1D0F10 (0x570).
3. As budget allows: what items 251–255 left.

Notes → `docs/notes/batch257.md`.
Commit: `tools/commit_batch.sh build 257 "<what>"` — commit after each step that holds.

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

### [x] 288 | harness-only (study) | the register leads of `tools/regwhatif.py`

Needs nothing (one harness session at a time). Why: batch 277 ran the colouring check
over the 51 parked files `docs/parked_triage.md` calls `[regs]` (same instructions, other
registers): 26 get a "renumber" verdict (which virtual registers must swap or move), 7
are "order only", 13 "graph differs", 4 have no single change
(`docs/notes/batch277.md`, "Check 2" and the list under "For the next review", best
first). A renumber verdict says which virtuals; which C gives that numbering is the work
(`docs/guide/index.md`, the `[regs]` group: declaration order, order of first use, a
local reused or split, the coalescing forms of study 286).

- [x] Part A: the first nine of the 26 renumber leads (the order of batch 277's list),
  func_002C2AA0 among them (swap r74 / r76 — batch 277's check 1).
- [x] Part B: the next nine.
- [x] Part C: the last eight, then the seven "order only" ones; first one run each for
  the two leads Part B's notes name (the fabs statement form on func_003372D0, the reused
  `top` form on func_0028A960).

For each function: copy its parked file to `scratch_b288/`, `tools/regwhatif.py` on it,
then at most **three** source forms aimed at the named virtuals (`tools/mwcc_try.py
--brief`; one `--variants` sweep with many copies is one form). Matched →
`staging/fixes/<Unit>__func_XXXXXXXX.c` (for a function of a staging file: into that
staging file in place of its placeholder, checked with `tools/verify.sh staging/<file>.c`).
Not matched → one line into the parked file's header (the verdict and what was tried) and
on to the next; no fourth form. **Decision (main session, after Part A):** for a parked
file under `nonmatching/` (study mode does not commit that path) the line goes into the
notes instead, in a list "Header lines for the real-build lane" (file → line); the
real-build lane copies them (its standing line 3). Files under `staging/nonmatching/` you
edit yourself, as Part A did. "Graph differs" functions are not touched. Per part, say
in the notes: functions tried, matched, the forms that worked (one line each, for
`docs/guide/index.md`), tool calls used.

Notes → `docs/notes/batch288.md`.
Commit: `tools/commit_batch.sh study 288 "<what>" staging/fixes/<each fix file>` (staging
mode with the staging files instead, when a part changed one) — a commit per part.

### [ ] 282 | harness-only | the row tu_001B2E80 (staging), then two functions of tu_0024BF70 / tu_0024C7F0

- [x] Part A: step 1 (the row tu_001B2E80).
- [ ] Part B: step 2 (func_0024C240 and func_0024CA70).

Needs nothing (one harness agent at a time while more than about ten staging files wait).
The standing lines at the top of this lane (borders, checks, notes, commit) are part of
this item.

1. The asm row tu_001B2E80 (0x1B2E80–0x1B4A30) between `src/cmnparts.c` and `src/Bullet.c`
   (types from both; mostly VU0 - `include/vu0.h`, the VU0 idioms of guide §6), 6 functions,
   2 of 0x400 and more, not in `config/units.csv`:
   1B2E80/110 1B2F90/390 1B3320/F0 1B3410/620 1B3A30/60 1B3A90/FA0
   The four under 0x400 first; then 0x1B3410 as a template (`tools/gen_variants.py`, a twin
   search in `src/` and `staging/` first, at most five runs, then park); the giant 0x1B3A90
   stays a placeholder (`INCLUDE_ASM` in the staging file's place) unless a twin is found.
2. With budget to spare: the two functions batch 254 did not attempt, as templates, at most
   five runs each - func_0024C240 (0x5B0, row tu_0024BF70) and func_0024CA70 (0x760, row
   tu_0024C7F0). These rows have no staging file: batch 254 parked 0x24BF70 (90.4%) and
   0x24C7F0 (61.6%) as standalone files (`docs/notes/batch254.md` says where and why;
   func_0024D1D0 matches only with 0x24C7F0 static above it). Put a result beside them the
   same way and say in the notes what a later promotion of the two rows would need.

**CHECKPOINT after four batches have reported since the last one (every 4 batches).**
Items below may be revised at the checkpoint.

### [ ] 284 | harness-only | study: two stores the original keeps in source order (func_00338910 / func_00339300)

Needs: 282 ticked (one harness agent at a time for now), and item 269 **not** running (it
promotes `staging/tu_00337D30.c`; if 269 is ticked already, this is a fix-file study on
`src/tu_00337D30.c` instead: results as `staging/fixes/tu_00337D30__func_XXXXXXXX.c`).

Batch 280 parked func_00338910 and func_00339300 at 99.5% with one shared miss
(`staging/nonmatching/tu_00337D30/`, `docs/notes/batch280.md`, "Parked"): the source is
`m = D_005C1228[0] + money; money = CLAMP(m); D_005C1228[0] = 0;` - the original stores the
money before the `lui` of D_005C1228 (so the store fills the then-branch's delay slot,
`b; sw`), ours schedules the `lui` first (`b; nop`). The likely cause: in the original the
money store and the `sh` of D_005C1228 may alias, so they keep source order.

1. Copy the two parked files to `scratch_b284/` and work there. The lead: a declaration of
   D_005C1228 (or of the record the money lives in) that makes the two stores may-alias
   without changing the loads - the same type for both lvalues, one of them through a
   pointer to the other's type, D_005C1228 as a member of the record's own struct, a union
   view. Batch 280 tried: an if / else clamp, D_005C1228 as a scalar and as a member of the
   board block at 0x30E8, a volatile store, the money through an `int` pointer - do not
   repeat those. About 25 harness runs for the pair.
2. Scan for further members: parked files (`nonmatching/`, `staging/nonmatching/`) whose
   header or diff shows a `b; nop` against the original's `b; sw` / `b; sh`, or two stores
   in swapped order near a join block. List them; try the form that worked on the two
   highest-scoring ones.
3. If both functions match: put them into `staging/tu_00337D30.c` in place of their
   placeholders (then the unit's `.rodata` is 0x399400–0x399470 - all three jump tables -
   say so in the notes for item 269) and commit in `staging` mode; else `study` mode with
   the notes. A rule that held goes into the notes as a guide §6 line for the next
   real-build item to copy.

Notes → `docs/notes/batch284.md`.

---

## Backlog

Moved to `docs/backlog.md` (process review of 2026-12-19: agents read this file whole).
Agents do not read it; the main session searches it when it writes an item.
