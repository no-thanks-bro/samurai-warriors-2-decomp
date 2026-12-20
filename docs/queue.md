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

Last checkpoint: after batch 290 (2026-12-20; 74.409%, 4636 functions, 232 C units;
`tools/verify.sh --clean` PASS). **This sitting (2026-12-20, the user: "continue for 1
more round and then stop"): one round = the four items 269, 281 (real build) and 292, 294
(harness), part by part - then the checkpoint, the full handoff, a stop and the report.**
The two rounds since the process changes are measured in the last sections of
`docs/process_review.md`.

How the lanes run (playbook §2):
- Workers are launched with `subagent_type: "decomp-worker"` (12k tokens of fixed context
  instead of 53k).
- **An item runs as its parts, one fresh session per part** (`- [ ] Part A: ...` lines; a
  session ticks its own part line as its last edit; `tools/commit_batch.sh` ticks the item
  when no part is open). The launch message names the part. Parts of one item run one
  after the other. All parts of item N write `docs/notes/batchN.md` (a section per part).
  A part should stay near 50 turns (a session of 100 turns costs four times one of 50):
  an "as budget allows" step is a part of its own, never the tail of a promotion part.
- The checkpoint count is in **items** (batches), as always: every 4 — the user's number.
- One real-build session at a time; one harness session at a time (the studies share the
  parked files).
- Next: 269 Part A (real build) and 292 Part A (harness) together. Real-build lane: 269 →
  281 → 283 → 257. Harness lane: 292 → 294. The next checkpoint is after 269, 281, 292
  and 294.
- A study's fix files (`staging/fixes/`) are put in by the next real-build part (standing
  line 3 of that lane). When the real-build lane has no part left before a checkpoint or a
  stop, write a short apply item (as item 279 was: one session, about 40 turns).
- What a study's report changes for a waiting promotion item is written into that item
  at once (`--only docs/queue.md` commit), as "Changed by study N: ...".
- A from-scratch report ends `NEEDS FABLE: yes — boundary`: write the decision under a
  promotion item (`--only docs/queue.md` commit) before launching it. If the user names a
  number of rounds or batches, write it here at the start.
Next free batch numbers: **287** (real-build lane, odd numbers), **296** (harness lane).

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
   under `nonmatching/` into those files (study mode cannot commit them). The forms that
   worked, which a study's notes list per part, go into the guide like the idioms of
   line 1. Files in `staging/improved/` (a study's better version of a parked file) are
   copied over the parked file they name, checked with `tools/check_parked.sh`, and
   deleted from `staging/improved/`.

**Promotion in groups** (main session, checkpoint after batch 259): the rule — groups of four
to seven files, one configure and one commit each, which files go alone, the "Timing" notes —
is in `docs/agent_brief.md` §5 since batch 275.

### [x] 269 | real build | promote the files of batches 278 and 280

Needs nothing but this lane's order (one real-build agent at a time). The decisions for
both batches are below.

- [x] Part A: the two files of batch 278 with their symbol lines, the types.h tests and
  the `.bss` label fix — the first block of decisions.
- [x] Part B: the two files of batch 280 — the second block of decisions.
  Since study 284 `staging/tu_00337D30.c` is complete (4 of 4): its `.rodata` column is
  the full 0x399400–0x399470 (all three jump tables from C), and it has no parked files.
  Part A: since study 290 Part A `staging/tu_0034A6A0.c` is complete too (6 of 6;
  func_0034AB30 matches, no `INCLUDE_ASM` line and no parked file for it).
- [x] Part C: no decomp (standing line 3): the fix file that waits in `staging/fixes/`
  (func_00283830 of study 292 Part B: `--data` on `src/tu_0027C110.c` after it, a 26-case
  switch); the header lines study 290 lists for parked files under
  `nonmatching/` (`docs/notes/batch290.md`, Parts B and D), and study 292's: the line "no
  declaration-order sweep (regwhatif: graph differs, batch 292)" for the 26 files its
  table calls "graph differs" plus what its Parts B–D list (`docs/notes/batch292.md`);
  then `tools/check_parked.sh --triage` (the triage is stale by the functions matched
  since). Lines of a study part that is not committed yet are left for item 281.
- [x] Part D: step 3, in a session of its own.

Steps 1 and 2 of this lane's standing lines (notes `docs/notes/batch278.md`, `docs/notes/batch280.md`).
3. (Part D) The largest pool (`tools/untried.py`): one function, `tools/card.py` first,
   at most ten runs, then park. Not tu_002691D0 (study 294 Part A has its family).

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

### [x] 281 | real build | tu_001B2E80 into `src/Bullet.c`, and the row tu_0024C7F0 as a unit

Needs: 269 ticked (one real-build agent at a time).

- [x] Part A: no join yet - standing line 3 for all that waits in `staging/fixes/` and
  `staging/improved/`: the four fix files of study 292 Part C (func_001E39D0,
  func_0024E240, func_00182810, func_00331B60) and its two header lines - two of the
  fixes need an edit outside the function: func_001499F0's third parameter as a pointer
  in `include/model.h` with one call in `src/tu_00164810.c`, and the unit's own
  declaration of func_00165450 in `src/tu_0024DFE0.c` (`docs/notes/batch292.md`, Part C);
  the three fix files of study 294 Part A for `src/tu_002691D0.c` (func_00270910,
  func_0026A520, func_002691D0 - `docs/notes/batch294.md`); what study 294 Part B has
  committed by then. Every unit must still pass.
- [x] Part B: the join of `staging/tu_001B2E80.c` into `src/Bullet.c` (alone, not in a
  group) - the first decision below.
- [x] Part C: the rows tu_0024BF70 and tu_0024C7F0 as units, and the declarations of the
  second decision. **Changed by study 290 Part C:** both helpers match now, so both rows
  are promoted in full - tu_0024BF70 (2 of 2) and tu_0024C7F0 (3 of 3), five functions,
  no `INCLUDE_ASM` and no parked file left; the unit rows and the steps are in
  `docs/notes/batch290.md`, Part C, and they replace what the second decision below says
  about one C function.

Decisions (main session, checkpoint after batch 282; the sha1 gate is the judge):

- **tu_001B2E80 is the head of Bullet.c** (calls both ways, one object type, one record
  type, no data of its own - `docs/notes/batch282.md`, "Unit boundary: tu_001B2E80"). The
  unit row becomes `Bullet,c,0x1B2E80-0x1B5390,0x377D40-0x377D4C,,`; the recipe (file map
  and functions.csv, the includes, the one `Bullet` / `BulletOwner` type, the placeholders
  of func_001B3410 and func_001B3A90, the parked file's move to `nonmatching/Bullet/`) is
  that file's "Promotion list: staging/tu_001B2E80.c". Every function of Bullet.c that
  matched before must still match. Fallback when the joined unit does not hold: its own
  unit `tu_001B2E80,c,0x1B2E80-0x1B4A30,,,` between the rows cmnparts and Bullet. Study
  290 Part A matched func_001B3410 in the staging file (5 of 6 now): its callee
  func_001B2E80 is `static` there and **must stay static** in Bullet.c (the match depends
  on it); no parked file moves any more.
- **tu_0024C7F0 becomes a unit with one C function** (func_0024CA70; func_0024C7F0 and
  func_0024D1D0 stay `INCLUDE_ASM`): row `tu_0024C7F0,c,0x24C7F0-0x24D360,,,` with the
  rodata column empty, the body and the parked files' move as in `docs/notes/batch282.md`,
  Part B, "What a later promotion of the two rows needs". The row tu_0024BF70 stays asm
  (func_0024C240 matches only with func_0024BF70 static above it) - unless study 290 Part C
  matched func_0024BF70: then promote it by the same list. In `src/tu_00151020.c`: its
  doubled declaration block goes, and the `u16` return types of func_0024C240 /
  func_0024CA70 go in only where `tools/harness_all.py` and `tools/check_parked.sh` stay
  the same (standing line 2).

Notes → `docs/notes/batch281.md`.
Commit: `tools/commit_batch.sh build 281 "<what>" staging/tu_001B2E80.c staging/nonmatching`
— a commit per part.

### [ ] 285 | real build | put in what study 294 left (fix files, improved versions, header lines)

Needs: 281 ticked, and study 294 finished (all its parts ticked). A short wrap-up of the
round, one session, no decomp of its own.

Standing line 3 of this lane for everything in `staging/fixes/` and `staging/improved/`
(`docs/notes/batch294.md`, Parts B, C and D): the two fix files for `src/tu_001A1EB0.c`
(func_001A4F70, func_001A4E30 - their headers say where the three new externs
D_004E2FD4, D_004E2FD6 and D_004E2FD9 are declared); the improved parked versions
(MiniMap func_002191D0 98.8%, func_0019D730 98.0%, func_002E18F0 92.0%, func_001E5D60
89.5%) over their parked files; Part D's fix files for `src/sc_ctrl.c` if it committed
any (in the order and with the linkage their headers name); the header lines those parts
list for parked files under `nonmatching/`; the forms that worked into the guide; then
`tools/check_parked.sh --triage`. Every unit must still pass; a fix that does not hold
stays where it is and the notes say why.

Notes → `docs/notes/batch285.md`.
Commit: `tools/commit_batch.sh build 285 "<what>" staging/fixes staging/improved`.

**CHECKPOINT after four batches have reported since the last one (every 4 batches).**
Items below may be revised at the checkpoint.

### [ ] 283 | real build (tools) | the small tools the round of batches 261–282 asked for

Needs: 281 ticked (one real-build agent at a time). No decomp; every unit must still pass
after each step. A short test of each tool in the notes.

1. `tools/check_fixes.py [--apply] <fix file>...` — what the scratch `chk.sh` of study 288
   and batch 279 did by hand (`docs/notes/batch279.md`): put each fix file into a copy of
   its unit (`tools/apply_variant.py`), run `tools/mwcc_try.py --data` on the copy, print
   one line per fix file (MATCH / the score / a clash with something the unit defines).
   `--apply` writes the checked copies over `src/`, deletes the fix files and their parked
   files, and drops the old "PARKED ... nonmatching/X.c" comment block above each function
   that matches now. One line for it in `docs/agent_brief.md` (the fix-file step) and in
   standing line 3 of this lane.
2. `tools/mwcc_try.py --opdiff`: a diff over the mnemonics only (difflib), for a large
   function whose instruction count differs by one or two (`docs/notes/batch261.md`,
   Part C).
3. `tools/gen_variants.py`: a part used inside a `//%%perm` item must add its key to the
   version's name (two versions got one name in study 288 Part C) — or the tool refuses.
4. `tools/promote_group.py`: a static candidate whose only caller is an asm function of the
   same unit is printed as "stays global (asm caller)". `tools/apply_variant.py` without
   `--func-only` no longer copies the parked file's long header comment into the unit.
5. A tidy pass over `src/` (comments only): "PARKED ... nonmatching/X.c" blocks that name a
   file which no longer exists, and "(asm)" marks on callees that are C now.
6. From the round of batches 265–290: `tools/card.py` skips files that vanish while it
   scans `src/` (it crashed on the commit check's `src/tmp*.c`); `tools/promote_group.py`
   says in its usage text that a file-map row with a suffix needs the full unit row, and
   gets `--join` for several `.text` rows that become one unit (what
   `docs/notes/batch265.md`, Part B, did by hand); `tools/verify.sh staging/<file>.c`
   fails when a staging file's `//@` tags and placeholders are not in address order.
8. `tools/regwhatif.py` on a parked file takes the best-scoring version when no
   `--version` is given (as `tools/wall.py` does), not `best` or the first one.
7. `docs/agent_brief.md`, the harness part, two lines: a promotion list that needs a second
   name at one address says "linker-only name" (a `// ld:` line, batch 265 - splat refuses
   two names at one address); a "static candidate" is checked with `tools/refs.py` (asm
   callers in other units), not only against the C callers.

Notes → `docs/notes/batch283.md`.
Commit: `tools/commit_batch.sh build 283 "<what>"` — a commit after each step that holds.

### [ ] 257 | real build | header steps and the smallest untried functions

Needs: 283 ticked (one real-build agent at a time).

- [ ] Part A: step 1 (the header steps).
- [ ] Part B: step 2 (`tools/card.py` first; `tools/next.py` for the order if a twin
  ranks one of them higher). func_002691D0 is parked since batch 267 (94.8%; study
  294 Part A) - skip it.
- [ ] Part C: step 3.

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

### [x] 292 | harness-only (study) | `tools/regwhatif.py` over the parked files of the classes "order" and "code"

Needs nothing but this lane's order (one harness session at a time). Why: batch 277 ran
the register check
only over the 51 files `docs/parked_triage.md` calls `[regs]`; study 288 turned 21 of them
into matches for about a third of what a fresh function costs. The triage has two more
register / schedule classes that never went through the check: "order" (84 files) and
"code" (71 files).

- [x] Part A: no source forms. Run the capture and the check as batch 277 did
  (`docs/notes/batch277.md`, "Check 2": `tools/dk.sh --study`, `tools/regcapture.py`,
  `tools/regwhatif.py`) over the files of the two classes that score 95% and more. The
  notes get a table (file, score, verdict, the virtuals or the order it names), best
  first, and the counts per verdict.
- [x] Part B: the first six "renumber" / "order only" leads of that table.
- [x] Part C: leads 7–11 and 13 (the decision below).
**Decision (main session, after Part B - one match from six leads):** there is no Part D.
Part C takes leads 7–11 and 13 (lead 12, func_00254940, is left out: Part B's notes expect
nothing from it). For each lead, look first whether a store and a load of one block are
involved (the alias rule of study 284 that matched func_00283830: a byte-offset view of
the block). Where the instruction that sits one slot off is a value the compiler makes
itself (a loop index, a hoisted constant, a counter's `= 0`, a sign extension), **one**
form, then the header line - Part B found that no source form moves those. The functions
first meant for Part D (func_002374F0 and the four "registers agree, an instruction more
or less" files) are not tried: they are the class Part B could not move; they go to the
backlog.

Rules for Parts B–D: copy the parked file to `scratch_b292/`, `tools/regwhatif.py` on it,
then at most **three** source forms aimed at the verdict (`tools/mwcc_try.py --brief`; one
`--variants` sweep with many copies is one form). Matched →
`staging/fixes/<Unit>__func_XXXXXXXX.c` for a function of a C unit; into the staging file
in place of its placeholder for a function of a staging file (`tools/verify.sh
staging/<file>.c`). Not matched → one line (the verdict and what was tried): into the
parked file's header when it is under `staging/nonmatching/`; into a list "Header lines
for the real-build lane" in the notes when it is under `nonmatching/` (study mode does not
commit that path). No fourth form. Per part, say in the notes: functions tried, matched,
the forms that worked (one line each, for `docs/guide/index.md`), tool calls used.
The forms that worked in study 288, first: the value in a variable the compiler does not
forward-substitute (a second definition, a reused local, a named call argument), a
declaration swap, a constant in a declared local, the operand order of an asm statement,
`#pragma opt_arithtransformation off` for a one- or two-instruction leftover. From
studies 284 / 290 (`docs/guide/index.md` has them): for a "graph differs" verdict whose
virtuals are both set in the first block, a sweep over the order of the first block's
loads (MWCC schedules before it assigns registers); a shift or sum the front end hoists
out of a loop before a large constant - keep it in the loop through an assignment to a
variable; a value the original keeps out of v0 next to a call of a same-file function -
the callee's linkage; two stores that may alias keep source order (a byte-offset view of
the block, not a struct member).

Notes → `docs/notes/batch292.md`.
Commit: `tools/commit_batch.sh study 292 "<what>" staging/fixes/<each fix file>` (Part A:
the notes alone) — a commit per part.

### [x] 294 | harness-only (study) | four leads the round of batches 265–290 left

Needs: 292 ticked (one harness session at a time). The rules of item 292's Parts B–D
(scratch directory `scratch_b294/`, where a match and a header line go, the notes); the
run budget is the one each part names. **A version that is better but not a match** for a
parked file under `nonmatching/` is committed as `staging/improved/<Unit>__func_XXXXXXXX.c`
(the whole parked file with the new version and its header line; study mode commits
`staging/`), not left in the scratch directory - the real-build lane copies it over the
parked file (its standing line 3).

- [x] Part A: one cause, three functions of `src/tu_002691D0.c` - func_0026A520 (99.0%),
  func_00270910 (98.4%), func_002691D0 (94.8%): all miss only on the k * 0x2C temporaries
  of the record pointer in the set-up code, next to the nested `off = 0 / 0xC0` test
  (`docs/notes/batch267.md`, "Step 3"; the parked files' headers). A `tools/regwhatif.py`
  capture of the prologue first (`--keep`); then the test as a switch, an inline, a table;
  the order of the first block's loads. About 20 runs for the family; the form that
  matches one is tried on the other two at once.
- [x] Part B: func_002191D0 (MiniMap, 96.3%: the three locals in the original's order -
  `docs/notes/batch290.md`, Part B) and the pair func_001A4F70 (98.9%) / func_001A4E30
  (the `lui` pairing of the GameState word stores at the end of the battle resets -
  `docs/notes/batch284.md`). Three forms each.
- [x] Part C: the "index-first `addu`" form of study 286 (`docs/guide/index.md`) on the
  parked functions with a swapped address sum, best first, one run each on at most six:
  func_00254AB0 (97.7%), func_0019D730 (96.0%, an `and`), func_002E18F0 (91.4%),
  func_00202100 (89.4%), func_001E5D60 (88.9%), func_001A36D0 (88.7%) - the list of
  `docs/notes/batch290.md`, Part B.
- [x] Part D: the sc_ctrl chain. func_0018B130 (93.5%) matches when func_0018ADD0 is a
  static function above it (`docs/notes/batch290.md`, Part D); that needs func_0018ADD0
  (15.4%), func_0018AAF0 (8.2%) and func_0018AC90 (61.2%) as static C first - four
  functions, 0x3C0 bytes, small ones with low scores: write the three again from the asm
  (`tools/card.py` first; their parked files are old first drafts), at most eight runs
  each, then func_0018B130 on top. Results as fix files for `src/sc_ctrl.c` with the
  order and the linkage they need in their headers.

Notes → `docs/notes/batch294.md`.
Commit: `tools/commit_batch.sh study 294 "<what>" staging/fixes/<each fix file>` — a commit
per part.

**CHECKPOINT after four batches have reported since the last one (every 4 batches).**
Items below may be revised at the checkpoint.

---

## Backlog

Moved to `docs/backlog.md` (process review of 2026-12-19: agents read this file whole).
Agents do not read it; the main session searches it when it writes an item.
