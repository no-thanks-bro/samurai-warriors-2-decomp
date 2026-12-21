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

Last checkpoint: after batch 298 (2026-12-20; 77.218%, 4696 functions, 238 C units;
`tools/verify.sh --clean` PASS).
**This sitting (2026-12-20, the user: "continue for 1 more round and then stop"): one round =
the four items 287, 289 (real build) and 300, 302 (harness); then the checkpoint, the full
handoff and stop.**
The four rounds since the process changes are measured in the last sections of
`docs/process_review.md`. Nothing waits outside the build (`staging/` holds no file):
every point of progress is a new match - 278 functions are left (`tools/next.py`).

How the lanes run (playbook §2):
- Workers are launched with `subagent_type: "decomp-worker"` (12k tokens of fixed context
  instead of 53k).
- **An item runs as its parts, one fresh session per part** (`- [ ] Part A: ...` lines; a
  session ticks its own part line as its last edit; `tools/commit_batch.sh` ticks the item
  when no part is open). The launch message names the part. Parts of one item run one
  after the other. All parts of item N write `docs/notes/batchN.md` (a section per part).
- **Size of a part: one function** (a fresh one, or a parked one with its lead); two only
  when they share the lead. A part with three functions ran 86–93 turns in the round of
  batches 283–298 (1.6–2.3M each); one function ran 41–90. A tools part is at most three
  small steps. A session of 100 turns costs four times one of 50.
- The checkpoint count is in **items** (batches), as always: every 4 — the user's number.
- One real-build session at a time; one harness session at a time. **The two lanes never
  work in the same unit at the same time** (a fix file is checked against the unit as it
  is in `src/`): the queue gives each lane its own units.
- Next: 287 Part A (real build) and 300 Part A (harness) together. Real-build lane: 287 →
  289. Harness lane: 300 → 302. The next checkpoint is after 287, 289, 300 and 302.
- A study's fix files (`staging/fixes/`) and improved parked versions
  (`staging/improved/`) are put in by a real-build part of their own
  (`tools/check_fixes.py --apply`; the fix file's header names every edit outside the
  function): when two or more wait and the real-build session is free, write an
  "apply" part into the item that is running (as Parts A, E of item 257 were; 45–55
  turns for four or five fix files) - tell that session to leave untracked files in
  those two folders alone (they belong to the running study). After the last study part
  of a round, a last apply part or a short apply item.
- What a study's report changes for a waiting real-build item is written into that item
  at once (`--only docs/queue.md` commit), as "Changed by study N: ...". A part that
  turns out too large is split the same way before it is launched.
- Study parts are written from named leads (a function, its miss, the next form), and a
  fresh function is taken with its twin (`tools/next.py`) or its matched sibling.
- A from-scratch report ends `NEEDS FABLE: yes — boundary`: write the decision under a
  promotion item (`--only docs/queue.md` commit) before launching it. If the user names a
  number of rounds or batches, write it here at the start.
Next free batch numbers: **293** (real-build lane, odd numbers), **304** (harness lane).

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

### [x] 287 | real build | fresh large functions, one a part

Needs nothing but this lane's order (one real-build agent at a time). Each part: one
function from the asm, `tools/card.py` first, the twin's shape and inlines where the card
names one (a store-blast switch with a matched twin: `tools/case_stores.py --draft`, the
twin's inlines, one template for the per-record choice - `docs/notes/batch298.md`, Part
C), at most ten runs, then park (the lead in the parked file's header). When the new C
function does not match and its values sit in t-registers where the original has
s-registers, look at the linkage of its callees first (a callee made static while its
caller was asm - `docs/notes/batch298.md`, Part B). First part: standing line 3.
Units of this item: cmnparts, tu_002BBF00, tu_0025CDA0 (the harness lane stays out).

- [x] Part A: func_001B1B30 (cmnparts, 0xAD0; twin func_002A9410 in SceneCharaSel.c).
- [x] Part E (runs before Part B): only standing line 3 - the two fix files of study 300
  that git tracks: func_002ED2E0 (tu_002ED2E0; alone, its unit row needs the `.rodata`
  range 0x38F510-0x38F570 for the jump table) and func_001B8CB0 (tu_001B5390; no data;
  static if the unit still passes - `docs/notes/batch300.md`, Parts A / B); the study's
  forms into the guide. An untracked file in `staging/fixes/` or `staging/improved/`
  belongs to the running study: leave it.
- [x] Part B: func_002BC070 (tu_002BBF00, 0xA50; twin func_0034D1E0 - the twin of
  func_002F9D10, which matched at the first compile in that form).
- [x] Part C: func_002BE460 (tu_002BBF00, 0x960; twin func_002D6170 in ScenePreBattle.c).
- [x] Part D: func_0025F040 (tu_0025CDA0, 0xE70; twin func_0025E070 in the same unit).

Notes → `docs/notes/batch287.md`.
Commit: `tools/commit_batch.sh build 287 "<what>"` — a commit per part.

### [x] 289 | real build | four small tool steps, then fresh functions of tu_00151020

Needs: 287 ticked (one real-build agent at a time). Units of this item: tu_00151020.

- [x] Part A: the tool steps 1–4 below (no decomp; a short test of each in the notes;
  every unit must still pass).
- [x] Part B: func_00154380 (tu_00151020, 0x1290) from the asm - `tools/card.py` first;
  its twin is func_0015DF70 in the same unit (matched in batch 298 with func_00156EB0:
  the pad-field macros, the weapon-slot view and the four inlines above them are the
  unit's forms, `docs/notes/batch298.md`, Parts A / B). At most twelve runs, then park.
- [x] Part C: func_0015AEF0 (tu_00151020, 0x1350; twin func_001D5B60 in tu_001D5740.c),
  the same way.
- [x] Part D (an apply part; runs when the real-build session is free): only standing
  line 3 - study 302's fix files that git tracks: func_0018B1B0 (sc_ctrl),
  func_0021CC70 (MiniMap; no edit outside the function) and func_001D0F10 (effect). Changed by study 302: func_001D0F10 only goes in with
  func_001D1480 taking its float before its trailing int, `(u32 *p, FxHdr *h, f32 f, u32
  a)` - the definition line in `src/effect.c` first (before `tools/check_fixes.py
  --apply`; against the live unit the fix says CLASH), then the prototype and the call in
  `src/tu_00257480.c` and `src/tu_002F3C20.c` (`docs/notes/batch302.md`, Part B; each
  unit keeps its result). The study's forms into the guide. An untracked file in
  `staging/fixes/` or `staging/improved/` belongs to the running study: leave it.

1. `tools/case_stores.py`: every jump-table target is a successor of the block with the
   `jr`, so the entry block's constants reach the cases (they print as `?a3` / `?t0` now -
   `docs/notes/batch298.md`, Part C).
2. `tools/mwcc_try.py --version NAME`: one version of a variants file (as
   `tools/regwhatif.py` has it).
3. `tools/check_fixes.py --apply` keeps one line above each function it puts in: the
   first sentence of the fix file's header (what the function does), as a `/* ... */`
   comment; a fix file without a header gets none.
4. `tools/make_static.py --help` prints its usage (it takes `--help` as a file name now).

Notes → `docs/notes/batch289.md`.
Commit: `tools/commit_batch.sh build 289 "<what>"` — a commit per part.

### [ ] 291 | real build | a short session puts in what study 302 left, then its one-run leads

Needs nothing (no other real-build agent is running). Two short parts.

- [x] Part A: only standing line 3 - `staging/fixes/tu_00181470__func_00181470.c`
  (`tools/check_fixes.py --apply`; static if the unit still passes) and
  `staging/improved/tu_0025CDA0__func_0025F040.c` (99.8%, over its parked file); study
  302 Parts D and E: the header lines of the six files that gained nothing, the forms
  into the guide; the triage rebuilt.
- [ ] Part B: the five parked files that `docs/notes/batch302.md`, Part D, lists with
  the same 7/6 Y-product of the marker quad: one run each with the `(f32)` cast on the
  screen y inside the 1.1666666f product (the form that matched func_0018B1B0 and
  func_00181470), no second form. A match goes into its unit at once; a gain replaces
  the parked version; no gain is one header line.

Notes → `docs/notes/batch291.md`.
Commit: `tools/commit_batch.sh build 291 "<what>"` — a commit per part.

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

### [x] 300 | harness-only (study) | fresh functions from the asm, one a part

Needs nothing but this lane's order (one harness session at a time). Why: in the round
of batches 283–298 three of four fresh functions matched (2.7–3.8 kB each, 0.6–2.5M),
the one with a matched twin at the first compile. Each part: one function of a C unit
that is still `INCLUDE_ASM` and was never tried - `tools/card.py` first (its twin, its
callees' prototypes, the unit's types), the unit's own view of the types; a store-blast
switch with a matched twin goes through `tools/case_stores.py --draft` and the twin's
inlines; at most ten runs (read the diff at each step; `tools/regwhatif.py` only once
the code is the same); checked standalone against the unit (`tools/mwcc_try.py`, then
`tools/check_fixes.py` on the fix file). Matched → `staging/fixes/<Unit>__func_XXXXXXXX.c`
(its header names every edit outside the function: a data range, a linkage). Not matched
→ the best version as `staging/improved/<Unit>__func_XXXXXXXX.c` with the lead in its
header. Units of this item: tu_002ED2E0, tu_001B5390, tu_0027C110 (the real-build lane
stays out).

- [x] Part A: func_002ED2E0 (tu_002ED2E0, 0xF70; twin func_002CDBF0 in
  ScenePreBattle.c, similarity 0.48).
- [x] Part B: func_001B8CB0 (tu_001B5390, 0xB10; twin func_002A9410 in SceneCharaSel.c).
- [x] Part C: func_0027C110 (tu_0027C110, 0xAA0; twin func_00330AD0 in tu_00329680.c).
- [x] Part D: func_0027EBA0 (tu_0027C110, 0xBE0; twin func_0032D360 in tu_00329680.c;
  a second fix file for the unit reuses the head of Part C's by the same names).

Notes → `docs/notes/batch300.md`.
Commit: `tools/commit_batch.sh study 300 "<what>" staging/fixes/<each fix file>
staging/improved/<each file>` — a commit per part.

### [x] 302 | harness-only (study) | named leads of the round of batches 283–298

Needs: 300 ticked (one harness session at a time). Every part names its function, its
miss and the next form; three forms each at most. Rules as in study 296: copy the parked
file to `scratch_b302/`; for a miss of order or scheduling, keep the compiler's stages
(`tools/regwhatif.py --keep DIR`, also on a miniature of the block) and read them before
writing a form - when `after_register_allocation` already has the original's order, the
scheduler after it made the miss, and the form must change a register or a slot, not the
source order (`docs/notes/batch296.md`, Part C). Matched → `staging/fixes/`; better →
`staging/improved/`; no gain → one header line in the notes.

- [x] Part A: func_0018B1B0 (sc_ctrl, 92.8%, written in batch 298: the float constants
  7.5f / 1.1666666f of the draw block take each other's registers - assign `sy` twice so
  that 1.1666666f is numbered first, idioms.md "forward-substituted"; then the one
  scheduling pair of the loop-2 preheader).
- [x] Part B: func_001D0F10 (effect, 98.8%, written in batch 257: before its two
  func_001D1480 calls the original has `mov.s f12, f20` before the `jal` and `daddu a2,
  s5` in the delay slot, ours the other way round - the stages of the call first).
- [x] Part C: func_0034CC10 (tu_0034B300, 97.6%: the `daddiu 0x80` and the a0 / a1
  numbering; the pragma sweep was not run on it; MotionManager's asm func_001769A0 has
  the same select and may show the helper's shape) and func_0021CC70 (MiniMap, 96.8%:
  only the MN_ARROW head left - the index k * 0x29 first, the base `lui` late).
- [x] Part D: the three new rules of study 296 on the parked files whose own header
  names that miss - at most six files, one run each, no second form: `#pragma
  opt_serializeassignments on` where the header says "constant-store scheduling" or "lui
  kept next to its store"; an enum-typed local where it says a constant is folded into a
  conversion; the second read pinned after the first where it says "two luis" / "lui
  registers swapped". This is the last part of this kind: if it matches fewer than two,
  no rule is tried across files again.
  Before the rules, one named lead (study 302 Part A): func_00181470 (tu_00181470,
  89.6%) draws the same marker as func_0018B1B0 and its header names the same miss - one
  run with the `(f32)` cast on the screen y in the 1.1666666f product.
- [x] Part E: func_0025F040 (tu_0025CDA0, 0xE70, parked at 99.7% in batch 287 Part D:
  one `addiu` where the original has `daddiu` for the 0x3E fallback constant, and the
  comma condition's 16-byte stack slot) - the untried lead of its header first (`m = m &
  0xFF;` before the compare chain). If it matches, its fix file's header names the
  unit's `.rodata` range 0x38BBE0-0x38BC40.

Notes → `docs/notes/batch302.md`.
Commit: `tools/commit_batch.sh study 302 "<what>" staging/fixes/<each fix file>
staging/improved/<each file>` — a commit per part.

**CHECKPOINT after four batches have reported since the last one (every 4 batches).**
Items below may be revised at the checkpoint.

---

## Backlog

Moved to `docs/backlog.md` (process review of 2026-12-19: agents read this file whole).
Agents do not read it; the main session searches it when it writes an item.
