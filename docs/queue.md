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

Last checkpoint: after batch 294 (2026-12-20; 76.115%, 4682 functions, 238 C units;
`tools/verify.sh --clean` PASS).
**This sitting (2026-12-20, the user: "continue for 1 more round and then stop"): one round =
the four items 283, 257 (real build) and 296, 298 (harness); then the checkpoint, the full
handoff and stop. Item 287 is not part of it.**
The three rounds since the process changes are measured in the last sections of
`docs/process_review.md`. **Nothing waits outside the build any more** (`staging/` holds no
file): from here on every point of progress is a new match - 292 functions are left (71
untried, about 4 kB each; 213 parked, about 1 kB each; `tools/next.py`).

How the lanes run (playbook §2):
- Workers are launched with `subagent_type: "decomp-worker"` (12k tokens of fixed context
  instead of 53k).
- **An item runs as its parts, one fresh session per part** (`- [ ] Part A: ...` lines; a
  session ticks its own part line as its last edit; `tools/commit_batch.sh` ticks the item
  when no part is open). The launch message names the part. Parts of one item run one
  after the other. All parts of item N write `docs/notes/batchN.md` (a section per part).
  A part should stay near 50 turns (a session of 100 turns costs four times one of 50):
  an "as budget allows" step is a part of its own; one from-scratch function is a part.
- The checkpoint count is in **items** (batches), as always: every 4 — the user's number.
- One real-build session at a time; one harness session at a time (the studies share the
  parked files).
- Next: 283 Part A (real build) and 296 Part A (harness) together. Real-build lane: 283 →
  257 → 287. Harness lane: 296 → 298. The next checkpoint is after 283, 257, 296 and 298.
- A study's fix files (`staging/fixes/`) and improved parked versions
  (`staging/improved/`) are put in by the next real-build item's first part (standing
  line 3 of that lane). When the real-build lane has no part left before a checkpoint or a
  stop, write a short apply item (as items 279 and 285 were: one session, 40–50 turns).
- What a study's report changes for a waiting real-build item is written into that item
  at once (`--only docs/queue.md` commit), as "Changed by study N: ...". A part that
  turns out too large is split the same way before it is launched (item 281).
- Study parts are written from named leads (a function, its miss, the next form). No
  sweeps of one form over look-alike files: four of four such parts matched next to
  nothing.
- A from-scratch report ends `NEEDS FABLE: yes — boundary`: write the decision under a
  promotion item (`--only docs/queue.md` commit) before launching it. If the user names a
  number of rounds or batches, write it here at the start.
Next free batch numbers: **289** (real-build lane, odd numbers), **300** (harness lane).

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

### [x] 283 | real build (tools) | the small tools the rounds of batches 261–294 asked for

Needs nothing but this lane's order (one real-build agent at a time). No decomp; every
unit must still pass after each step (`tools/verify.sh`). A short test of each tool in the
notes. First (Part A, standing line 3): whatever waits in `staging/fixes/` and
`staging/improved/`.

- [x] Part A: steps 1–3 (the fix-file tools).
- [x] Part B: steps 4–6 (the try / sweep / check tools).
- [x] Part C: steps 7–10 (promotion tools, the tidy pass, the brief).

1. `tools/check_fixes.py [--apply] <fix file>...` — what the scratch `chk.sh` of study 288
   and batches 279 / 281 / 285 did by hand (`docs/notes/batch279.md`): put each fix file
   into a copy of its unit (`tools/apply_variant.py`), run `tools/mwcc_try.py --data` on
   the copy, print one line per fix file (MATCH / the score / a clash with something the
   unit defines). `--apply` writes the checked copies over `src/`, deletes the fix files
   and their parked files, and drops the old "PARKED ... nonmatching/X.c" comment block
   above each function that matches now. One line for it in `docs/agent_brief.md` (the
   fix-file step) and in standing line 3 of this lane.
2. `tools/apply_variant.py`: without `--func-only` it no longer copies the parked file's
   long header comment into the unit; it refuses an option it does not know (given `-I`
   it wrote nothing and said nothing - study 294 Part D).
3. `tools/check_parked.sh --unit <Unit> <file>`: checks a parked file that is not under
   `nonmatching/<Unit>/` (a study's file in `staging/improved/`).
4. `tools/mwcc_try.py --opdiff`: a diff over the mnemonics only (difflib), for a large
   function whose instruction count differs by one or two (`docs/notes/batch261.md`,
   Part C).
5. `tools/gen_variants.py`: a part used inside a `//%%perm` item must add its key to the
   version's name (two versions got one name in study 288 Part C) — or the tool refuses.
6. `tools/regwhatif.py`: on a parked file it takes the best-scoring version when no
   `--version` is given (as `tools/wall.py` does), not `best` or the first one; its usage
   text says how to run it on a variants file outside `nonmatching/<Unit>/` (`regwhatif.py
   src/<Unit>.c func_X --variants FILE --version NAME`); and one line in
   `docs/guide/procedure.md` for `[order]` misses: the PCode stages `--keep DIR` saves
   (codegen entry, before / after scheduling) show which statement the store or the `lui`
   came from - the deciding tool of study 294 Part B.
7. `tools/promote_group.py`: a static candidate whose only caller is an asm function of the
   same unit is printed as "stays global (asm caller)"; the usage text says that a
   file-map row with a suffix needs the full unit row; `--join` for several `.text` rows
   that become one unit (what `docs/notes/batch265.md`, Part B, did by hand), with a
   warning when a parked file it moves is BROKEN afterwards (a join that supersedes
   another staging file breaks that file's parked attempts - batch 269 Part B).
8. `tools/card.py` skips files that vanish while it scans `src/` (it crashed on the
   commit check's `src/tmp*.c`); `tools/verify.sh staging/<file>.c` fails when a staging
   file's `//@` tags and placeholders are not in address order; `tools/wall.py` marks a
   triage row whose file matches and waits for its promotion, so it does not read as stale.
9. A tidy pass over `src/` (comments only): "PARKED ... nonmatching/X.c" blocks that name a
   file which no longer exists, and "(asm)" marks on callees that are C now.
10. `docs/agent_brief.md`, the harness part, three lines: a promotion list that needs a
   second name at one address says "linker-only name" (a `// ld:` line, batch 265 - splat
   refuses two names at one address; also the way to name a C function's address, batch
   269); a "static candidate" is checked with `tools/refs.py` (asm callers in other
   units), not only against the C callers; a better-but-not-matching version of a parked
   file under `nonmatching/` is committed as `staging/improved/<Unit>__func_XXXXXXXX.c`.

Notes → `docs/notes/batch283.md`.
Commit: `tools/commit_batch.sh build 283 "<what>"` — a commit after each step that holds.

### [x] 257 | real build | header steps and the smallest untried functions

Needs: 283 ticked (one real-build agent at a time).

- [x] Part A: only standing line 3: what waits in `staging/fixes/` and
  `staging/improved/` (`tools/check_fixes.py --apply`; study 296 Parts A and B left four
  fix files and two improved versions - func_00354B20 brings its jump table, so
  SceneLoading's `.rodata` range grows to 0x39B5E0, see its header), the study's forms
  into `docs/guide/index.md`, the triage rebuilt. No header step in this part.
- [x] Part B: step 2, the first two functions (MiniMap 0x21ABF0, PartsSugo6 0x299220).
- [x] Part C: step 2, PartsSugo6 0x2916A0 and ModelSugo6 0x2E6990.
- [x] Part D: step 2, effect 0x1D0F10; then step 3.
- [x] Part E: only standing line 3: the five fix files that git tracks in
  `staging/fixes/` - func_002CBBD0, func_001EED10 (study 296 Part C), func_0015DF70,
  func_00156EB0 (study 298 Parts A / B: both into `src/tu_00151020.c` together;
  func_00156350 loses its `static` first - func_00156EB0 only matches with it global,
  `docs/notes/batch298.md`, Part B - and the unit's comment says that it stays global
  although `tools/static_scan.py` lists it) and func_002F9D10 (study 298 Part C: alone,
  its unit row needs the `.rodata` range 0x38F960-0x38F9E0 for the jump table); study
  296 Part C's header line for func_0023FD00; the studies' forms into the guide; the
  triage rebuilt. An untracked file there belongs to the running study: leave it.
- [x] Part F: what study 298 Part D left in `staging/fixes/` or `staging/improved/`;
  then step 1 (the header steps), as far as about 50 turns go - say in the notes which
  header steps are left.

1. Header steps, each one judged by `tools/harness_all.py` + `tools/check_parked.sh`
   staying the same and the sha1 line (a unit that changes keeps its local view; say so in
   the notes): the local copies of tu_00104290's GIF-tag / packet functions (MiniMap.c,
   tu_001B5390.c, tu_001FEBA0.c, tu_00250FD0.c, tu_002691D0.c, im_manager.c, ...) into
   `include/tu_00104290.h`; a new `include/tu_0030B0B0.h` for the prototypes nine callers
   keep locally (`docs/notes/batch249.md`, header step 5 — the definitions' types; a caller
   whose pointer type differs keeps its view); `D_0039C568` (three local `extern int`
   copies) into the header of its owner; func_0027FCE0's prototype (tu_00329680.c's copy)
   into a new `include/tu_0027C110.h`; func_001A0580 (declared in ItemModel.c,
   StatePostBattle.c, tu_0017D360.c, all `int (int p, int n, int f)`) into types.h;
   func_00118160 / func_001181A0's prototypes into a header of tu_00118010.
2. The smallest untried functions inside C units (`tools/untried.py --list --max 0x900`),
   `tools/card.py` first, a template (`tools/gen_variants.py`) from the second run on, at
   most eight runs each, then park: MiniMap 0x21ABF0 (0x410), PartsSugo6 0x299220 (0x430)
   and 0x2916A0 (0x4B0 — it inlines ps_badge; when it is C, take the `D_0039C140` line out
   of `config/symbol_addrs.txt` and check the sha1), ModelSugo6 0x2E6990 (0x510, the
   unit's last asm function), effect 0x1D0F10 (0x570).
3. One run each on the three parked files of `src/tu_002691D0.c` that start `h =
   &D_00583100; r = &h->r[k];` - func_00276CA0 (87.1%), func_00277330 (85.0%),
   func_00277A00 (48.5%) - with `r` taken from the symbol before `h` (the form that
   matched their three siblings, `docs/notes/batch294.md`, Part A). No second form.

Notes → `docs/notes/batch257.md`.
Commit: `tools/commit_batch.sh build 257 "<what>"` — commit after each step that holds.

**CHECKPOINT after four batches have reported since the last one (every 4 batches).**
Items below may be revised at the checkpoint.

### [ ] 287 | real build | fresh large functions, one a part

Needs: 257 ticked (one real-build agent at a time). Each part: one function from the
asm, `tools/card.py` first, a twin's shape where the card names one, at most ten runs,
then park (the lead in the parked file's header). First part: standing line 3.

- [ ] Part A: func_001B1B30 (cmnparts, 0xAD0; twin func_002A9410 in SceneCharaSel.c).
- [ ] Part B: func_002BC070 (tu_002BBF00, 0xA50; twin func_0034D1E0).
- [ ] Part C: func_0027C110 (tu_0027C110, 0xAA0; twin func_00330AD0 in tu_00329680.c).

Notes → `docs/notes/batch287.md`.
Commit: `tools/commit_batch.sh build 287 "<what>"` — a commit per part.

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

### [x] 296 | harness-only (study) | named leads of the round of batches 269–294

Needs nothing but this lane's order (one harness session at a time). Every lead below
names its function, its miss and the next form; three forms each at most (one
`--variants` sweep with many copies is one form), no sweep over other files.

Rules for every part: copy the parked file to `scratch_b296/`; `tools/regwhatif.py` on it
with `--keep DIR` and read the PCode stages it saves (codegen entry, before / after
scheduling: which statement the misplaced store, load or `lui` came from - the deciding
tool of study 294 Part B); then the forms (`tools/mwcc_try.py --brief`). Matched →
`staging/fixes/<Unit>__func_XXXXXXXX.c` (its header names every edit it needs outside the
function). Better but not a match → the whole parked file with the new version and its
header line as `staging/improved/<Unit>__func_XXXXXXXX.c`. No gain → one line (what was
tried) in a list "Header lines for the real-build lane" in the notes (study mode does not
commit `nonmatching/`). Per part, say in the notes: functions tried, matched, the forms
that worked (one line each, for `docs/guide/index.md`), tool calls used.

- [x] Part A: the separate-symbol rule of study 294 Part B (every tail word through its
  own symbol, not the block view; the stores in the natural order) on func_001A50E0
  (tu_001A1EB0, 86.2%, the same tail miss as its two matched siblings), func_00298390
  (PartsSugo6, 95.2%, "lui / constant scheduling of six stores") and func_00354B20.
- [x] Part B: func_0019D730 (tu_0019D020, 98.0%; one miss left: the rate = 100 constant
  is folded into 100.0f where the original converts it from s0 - rate set in both
  branches of the flag test, or through an inline), func_002191D0 (MiniMap, 98.8%; what
  is left is in `docs/notes/batch294.md`, Part B), func_0034CC10 (tu_0034B300, 96.0%; the
  stick-byte select, the pad-stick helper lead of `docs/notes/batch269.md`, Part A).
- [x] Part C: the nearest `order` files, read through their PCode stages: func_002CBBD0
  (tu_002C2160, 99.9%; study 292 Part B's three forms did not move it - do not repeat
  them), func_001EED10 (StateTreasures, 99.5%), func_0023FD00 (tu_0023C8C0, 99.0%).

Notes → `docs/notes/batch296.md`.
Commit: `tools/commit_batch.sh study 296 "<what>" staging/fixes/<each fix file>
staging/improved/<each file>` — a commit per part.

### [x] 298 | harness-only (study) | fresh functions from the asm, one a part

Needs: 296 ticked (one harness session at a time). Why: a parked function cost 0.67M
token equivalents in the round of batches 269–294, more than a fresh one of its size; and
nothing waits in `staging/` any more. Each part: one function of a C unit that is still
`INCLUDE_ASM` and was never tried, from the asm - `tools/card.py` first (its twin, its
callees' prototypes, the unit's types), the unit's own view of the types, at most ten
runs (`tools/regwhatif.py` at each `[regs]` step, `--brief` for the class), checked
standalone against the unit (`tools/mwcc_try.py`, then `--data` on a copy of the unit
with the function in place). Matched → `staging/fixes/<Unit>__func_XXXXXXXX.c`. Not
matched → the best version as a new parked file `staging/improved/<Unit>__func_XXXXXXXX.c`
with the lead in its header (the real-build lane puts it under `nonmatching/<Unit>/`).

- [x] Part A: func_0015DF70 (tu_00151020; the shape of func_00156450, which it calls -
  `docs/notes/batch269.md`, Part D, has the forms that matched that one).
- [x] Part B: func_00156EB0 (tu_00151020; the same shape).
- [x] Part C: func_002F9D10 (tu_002F9D10, 0xEB0; twin func_0034D1E0 in tu_0034D1E0.c,
  similarity 0.60 - the best twin among the untried).
- [x] Part D: func_0018B1B0 (sc_ctrl; it calls func_0018AAF0 and func_0018ADD0, static C
  since batch 285 - `docs/notes/batch294.md`, Part D, has the unit's forms).

Notes → `docs/notes/batch298.md`.
Commit: `tools/commit_batch.sh study 298 "<what>" staging/fixes/<each fix file>
staging/improved/<each file>` — a commit per part.

**CHECKPOINT after four batches have reported since the last one (every 4 batches).**
Items below may be revised at the checkpoint.

---

## Backlog

Moved to `docs/backlog.md` (process review of 2026-12-19: agents read this file whole).
Agents do not read it; the main session searches it when it writes an item.
