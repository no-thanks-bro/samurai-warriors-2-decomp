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

Last checkpoint: after batch 282 (2026-12-20; 73.229%, 4513 functions, 224 C units;
`tools/verify.sh --clean` PASS). The round before it was the first with the process changes
of `docs/process_review.md` (grouped promotion, parts, the lean worker type, the register
check); what they brought is in that file's last section. Stopped after it on the user's
word. **This sitting (2026-12-20, the user: "continue, one more round then stop and
report"): one round = the four items 265, 267 (real build) and 284, 290 (harness), part by
part - then the checkpoint, the full handoff, a stop and the report.**

How the lanes run (playbook §2):
- Workers are launched with `subagent_type: "decomp-worker"` (12k tokens of fixed context
  instead of 53k).
- **An item runs as its parts, one fresh session per part** (`- [ ] Part A: ...` lines; a
  session ticks its own part line as its last edit; `tools/commit_batch.sh` ticks the item
  when no part is open). The launch message names the part. Parts of one item run one
  after the other. All parts of item N write `docs/notes/batchN.md` (a section per part).
  A part should stay near 50 turns (a session of 100 turns costs four times one of 50).
- The checkpoint count is in **items** (batches), as always: every 4 — the user's number.
- One real-build session at a time; one harness session at a time while more than about
  ten staging files wait (12 wait now).
- Next: 265 Part A (real build) and 284 (harness) together. Real-build lane: 265 → 267 →
  269 → 281 → 283 → 257. Harness lane: 284 → 290 → 292. The next checkpoint is after 265,
  267, 284 and 290.
- A study's fix files (`staging/fixes/`) are put in by the next real-build part (standing
  line 3 of that lane). When the real-build lane has no part left before a checkpoint or a
  stop, write a short apply item (as item 279 was: one session, about 40 turns).
- A from-scratch report ends `NEEDS FABLE: yes — boundary`: write the decision under a
  promotion item (`--only docs/queue.md` commit) before launching it. If the user names a
  number of rounds or batches, write it here at the start.
Next free batch numbers: **285** (real-build lane, odd numbers), **294** (harness lane).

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
   line 1.

**Promotion in groups** (main session, checkpoint after batch 259): the rule — groups of four
to seven files, one configure and one commit each, which files go alone, the "Timing" notes —
is in `docs/agent_brief.md` §5 since batch 275.

### [x] 265 | real build | promote tu_00114ED0 (batch 272) and the files of batch 274

Needs nothing but this lane's order (one real-build agent at a time).

- [x] Part A: tu_00114ED0 (alone), its file-map label fix, its header and the callers'
  prototypes, the guide line — the first block of decisions below.
  Also, once: the forms that worked in study 288 (`docs/notes/batch288.md`, the list in
  each of its three parts) go into `docs/guide/idioms.md` and `docs/guide/index.md` (the
  `[regs]` group; `tools/guide_index.py --check`) — they were not copied when its fix
  files were put in, and studies 290 / 292 read them there.
- [x] Part B: the five files of batch 274 — the second block of decisions.
  First (standing line 3) the two fix files of study 284 for `src/tu_00288D20.c`
  (func_00288DB0, func_00288F40): they need one edit of the unit's board-size read as
  well - the steps are in `docs/notes/batch284.md`; its guide §6 line goes into the guide.

Steps 1 and 2 of this lane's standing lines (notes `docs/notes/batch272.md`, `docs/notes/batch274.md`).
3. Items 261 / 263 left nothing for this item.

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

### [x] 267 | real build | promote the two files of batch 276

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

**CHECKPOINT after four batches have reported since the last one (every 4 batches).**
Items below may be revised at the checkpoint.

### [ ] 269 | real build | promote the files of batches 278 and 280

Needs: 267 ticked (one real-build agent at a time). The decisions for both batches are
below.

- [ ] Part A: the two files of batch 278 with their symbol lines, the types.h tests and
  the `.bss` label fix — the first block of decisions.
- [ ] Part B: the two files of batch 280 — the second block of decisions.
  Since study 284 `staging/tu_00337D30.c` is complete (4 of 4): its `.rodata` column is
  the full 0x399400–0x399470 (all three jump tables from C), and it has no parked files.
  Part A: since study 290 Part A `staging/tu_0034A6A0.c` is complete too (6 of 6;
  func_0034AB30 matches, no `INCLUDE_ASM` line and no parked file for it).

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

### [ ] 281 | real build | tu_001B2E80 into `src/Bullet.c`, and the row tu_0024C7F0 as a unit

Needs: 269 ticked (one real-build agent at a time).

- [ ] Part A: the join of `staging/tu_001B2E80.c` into `src/Bullet.c` (alone, not in a group).
- [ ] Part B: the row tu_0024C7F0 as a unit, and the declarations of the second decision.
  **Changed by study 290 Part C:** both helpers match now, so both rows are promoted in
  full - tu_0024BF70 (2 of 2) and tu_0024C7F0 (3 of 3), five functions, no `INCLUDE_ASM`
  and no parked file left; the unit rows and the steps are in `docs/notes/batch290.md`,
  Part C, and they replace what the second decision below says about one C function.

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

Notes → `docs/notes/batch283.md`.
Commit: `tools/commit_batch.sh build 283 "<what>"` — a commit after each step that holds.

### [ ] 257 | real build | header steps and the smallest untried functions

Needs: 283 ticked (one real-build agent at a time).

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

### [x] 284 | harness-only | study: two stores the original keeps in source order (func_00338910 / func_00339300)

Needs nothing but this lane's order (one harness agent at a time for now), and item 269 **not** running (it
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

### [ ] 290 | harness-only (study) | the near misses that study 288 and batch 282 left

Needs: 284 ticked (one harness session at a time). Why: study 288 matched 21 parked
functions out of 33 leads with `tools/regwhatif.py` and at most three source forms each;
a few ended one step from a match, and its notes name the next form for each.

- [x] Part A: func_00343800 (99.0%, one `or` in the scissor word: the yh << 48 term as an
  s64 shifted local, the form that fixed its XYZ words - `docs/notes/batch288.md`, Part
  C), func_0034AB30 (99.4%, Part A), func_001B3410 (98.7%, a function of
  `staging/tu_001B2E80.c`; the f42 / f41 lead of `docs/notes/batch282.md`, "Parked"),
  func_001A1CA0 (93.1%, Part C).
- [x] Part B: the GS-word `or` form (an s64 shifted y local, an int x local -
  `docs/guide/index.md`) on other parked functions with an operand swap in a GS packet
  word: list them from `docs/parked_triage.md` (`[regs]` and "order", operand order) and
  the parked files' headers, then one run each on at most six, best score first.
- [x] Part C: the pair func_0024BF70 (90.4%) / func_0024C7F0 (61.6%), twins of one helper
  (`staging/nonmatching/tu_0024BF70/`, `staging/nonmatching/tu_0024C7F0/`;
  `docs/notes/batch254.md`, `docs/notes/batch282.md` Part B). `tools/regwhatif.py` on
  func_0024BF70 first; about 25 runs for the pair. When func_0024BF70 matches,
  func_0024C240 follows at once (it matches with func_0024BF70 static above it); when
  func_0024C7F0 matches, func_0024D1D0 does.
- [ ] Part D (added after Part A): a callee's linkage changes its caller's registers -
  func_001B3410 matched when its same-file callee became `static`, although the register
  check had said "graph differs" (`docs/notes/batch290.md`, Part A). List the parked
  `[regs]` files (`docs/parked_triage.md`; the 13 "graph differs" ones of
  `docs/notes/batch277.md` first) whose function calls a global function of its own unit
  that no other unit and no asm function calls (`tools/static_scan.py`); one run each with
  that callee static, on at most eight. A callee made static stays static only if every
  function of the unit still matches (a fix file then says so in its header).

Rules for every part (as in study 288): copy the parked file to `scratch_b290/`,
`tools/regwhatif.py` on it, then at most **three** source forms aimed at the verdict
(`tools/mwcc_try.py --brief`; one `--variants` sweep with many copies is one form; Part C
has its own budget). Matched → `staging/fixes/<Unit>__func_XXXXXXXX.c` for a function of
a C unit; into the staging file in place of its placeholder for a function of a staging
file (`tools/verify.sh staging/<file>.c`); beside the parked file for a row without a
staging file. Not matched → one line (the verdict and what was tried): into the parked
file's header when it is under `staging/nonmatching/`; into a list "Header lines for the
real-build lane" in the notes when it is under `nonmatching/` (study mode does not commit
that path). No fourth form. Per part, say in the notes: functions tried, matched, the
forms that worked (one line each, for `docs/guide/index.md`), tool calls used.

Notes → `docs/notes/batch290.md`.
Commit: `tools/commit_batch.sh study 290 "<what>" staging/fixes/<each fix file>` (staging
mode with the staging files instead, when a part changed one) — a commit per part.

**CHECKPOINT after four batches have reported since the last one (every 4 batches).**
Items below may be revised at the checkpoint.

### [ ] 292 | harness-only (study) | `tools/regwhatif.py` over the parked files of the classes "order" and "code"

Needs: 290 ticked (one harness session at a time). Why: batch 277 ran the register check
only over the 51 files `docs/parked_triage.md` calls `[regs]`; study 288 turned 21 of them
into matches for about a third of what a fresh function costs. The triage has two more
register / schedule classes that never went through the check: "order" (84 files) and
"code" (71 files).

- [ ] Part A: no source forms. Run the capture and the check as batch 277 did
  (`docs/notes/batch277.md`, "Check 2": `tools/dk.sh --study`, `tools/regcapture.py`,
  `tools/regwhatif.py`) over the files of the two classes that score 95% and more. The
  notes get a table (file, score, verdict, the virtuals or the order it names), best
  first, and the counts per verdict.
- [ ] Part B: the first six "renumber" / "order only" leads of that table.
- [ ] Part C: the next six.
- [ ] Part D: the next six.

Rules for Parts B–D: those of item 290 (three forms, where a match and a header line go).
The forms that worked in study 288, first: the value in a variable the compiler does not
forward-substitute (a second definition, a reused local, a named call argument), a
declaration swap, a constant in a declared local, the operand order of an asm statement,
`#pragma opt_arithtransformation off` for a one- or two-instruction leftover.

Notes → `docs/notes/batch292.md`.
Commit: `tools/commit_batch.sh study 292 "<what>" staging/fixes/<each fix file>` (Part A:
the notes alone) — a commit per part.

---

## Backlog

Moved to `docs/backlog.md` (process review of 2026-12-19: agents read this file whole).
Agents do not read it; the main session searches it when it writes an item.
