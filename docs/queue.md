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

Last checkpoint: after batch 249 (2026-12-18; own verify PASS at 68.848%, 4214 functions, 171 C units; batches
243, 245, 247, 249 and 250, 252, 254, 256 are in `git log`). **Stopped there — the sitting
of 8 batches the user asked for is done; nothing is running.** Seven staging files wait
for their promotion (batches 254, 256: 61 matched functions that do not count yet), so
the next sitting opens with: launch 251 (real build), 258 and 260 (harness, different
staging files) together; 262 when 258 or 260 has reported, 264 when the other has; run
the first checkpoint's own `tools/verify.sh` as soon as 251 has reported (no real-build
agent runs then); write the decisions for 258 / 260 under item 253 and launch it; the
checkpoint's report when four batches have reported; 255 after 253 (needs 262, 264 and
their decisions); 257 after 255. A from-scratch report always ends `NEEDS FABLE: yes —
boundary`: write the decision under the promotion item (`--only docs/queue.md` commit)
before launching it. If the user names a number of rounds or batches for the sitting,
write it here at the start (8 batches = 251, 253, 255, 257 and 258, 260, 262, 264; the
queue holds exactly these).
Next free batch numbers: **263** (real-build lane, odd numbers), **272** (harness lane).

---

## Real-build lane

### [x] 251 | real build | promote the seven staging files of batches 254 and 256

Needs nothing more (254 and 256 are committed). The harness lane writes other staging
files meanwhile (items 258–264 name their rows).

1. Promote the staging files batches 254 and 256 wrote with `tools/promote.py` (guide §2),
   following their notes (`docs/notes/batch254.md`, `docs/notes/batch256.md`: promotion
   lists, "Unit boundary") and the main session's decisions under this item; without them
   each unit is its file-map row. The sha1 gate is the judge, fall back to the file map's
   rows. A `LABELS:` line of `tools/mwcc_try.py` on a staging file is settled before the
   promotion. Data ranges only where `tools/rodata_range.py <unit>` says every user is C;
   `.bss` / `.sbss` stay extern; `staging/nonmatching/<Unit>/` moves to `nonmatching/`;
   idioms into guide §6 (both notes list theirs); `tools/static_scan.py` /
   `tools/make_static.py` for each new unit.
2. Prototypes: the definition's type goes into a shared header only where
   `tools/harness_all.py` and `tools/check_parked.sh` stay the same; a unit that changes
   keeps its local view.
3. The join test batch 247 proposed (`docs/notes/batch247.md`, "For the next review"): the
   row tu_00211A80 (one function, 0x211A80/180, VU0) as the tail of `src/tu_00210B60.c` —
   unit 0x210B60–0x211C00, `.rodata` 0x37BCF0–0x37BD30 with D_0037BCF0 / D_0037BCF1 as
   file-scope `static const` data before the functions, func_00211A80 as `INCLUDE_ASM` (C
   only if it matches within two tries). sha1 OK = the join stays; else the rows stay as
   they are and the notes say what the linker put where.
4. As budget allows: what items 245–249 left (`docs/notes/batch249.md`, "What remains"),
   then the largest pools (`tools/untried.py`).

Decisions (main session, after batches 254 and 256 — their notes' promotion lists; do not
re-open them, the sha1 gate is the judge, the fallback is named). Order: the seven files
below, a commit after each.

- `staging/tu_002DB8E0.c` → unit **tu_002DB8E0** (0x2DB8E0–0x2DBD20), no data; the three
  springs func_002DB8E0 / func_002DBA40 / func_002DBAB0 static, the three wrappers global.
- `staging/tu_002DBD20.c` → unit **tu_002DBD20** (0x2DBD20–0x2DC210), no data (D_00377170
  stays extern). StateBattle.c's prototype of func_002DBF60 against the definition: one
  shared type only through the test of step 2.
- `staging/tu_002DC210.c` → unit **tu_002DC210** (0x2DC210–0x2DC670). First with the data
  column empty; then define D_0036D620 (`u16 [27][5]`) in C with `.data` 0x36D620–0x36D730
  if `tools/rodata_range.py` says only this unit uses it and the sha1 stays OK — else it
  stays extern.
- `staging/tu_002DC670.c` → unit **tu_002DC670** (0x2DC670–0x2DD390), `.rodata`
  0x38EC30–0x38EC50 (func_002DCFC0's jump table); D_0038EC20 stays extern (the whole row
  0x38EC20–0x38EC50 with `const QVec D_0038EC20` in C only as a second step, sha1 gate).
  func_002DCC40 (99.1%) and func_002DD150 (94.5%) stay `INCLUDE_ASM`, not retried.
  MotionManager.c's prototype of func_002DCFC0 and tu_00151020.c's of func_001B3410:
  through the test of step 2. None of the four files is StateShop.c's head.
- `staging/tu_00143B80.c` → unit **tu_00143B80** (0x143B80–0x144340), no data; the row
  tu_00143B50 stays its own row; `.bss` 0x47C080–0x47C0A0 stays extern; the seven static
  candidates of its promotion list through `tools/static_scan.py`; a new
  `include/tu_00143B80.h` (player type, the seven global prototypes, `u32 frame` for
  func_00143F80) replaces the local copies in PartsSugo6.c, SceneTitle.c, im_manager.c
  and tu_00106300.c only where the test of step 2 holds.
- `staging/tu_0029D080.c` → unit **tu_0029D080** (0x29D080–0x29DAD0), no data, all global.
  It is battle code (character special-move tests), not the board game.
- `staging/tu_0014FF00.c` → unit **tu_0014FF00** (0x14FF00–0x151020), **one row** (the
  split model tail / character head at 0x150660 is not proven — not tried); data columns
  empty (`.data` 0x362D80–0x362DC0 and `.bss` 0x47C0D0 belong to the parked func_00150080,
  which stays `INCLUDE_ASM`); prototypes into `include/model.h` (func_001504B0 keeps `int`)
  only where the test of step 2 holds.
- tu_00151020.c's prototype of func_0024D1D0 (returns `u16`, `docs/notes/batch254.md`): a
  comment at the prototype, nothing else — the rows tu_0024BF70 / tu_0024C7F0 have no
  staging file.

Notes → `docs/notes/batch251.md`.
Commit: `tools/commit_batch.sh build 251 "<what>" staging/<each promoted file>.c` (and the
`staging/nonmatching/<Unit>` directories that exist) — commit after each promotion.

### [ ] 253 | real build | promote the units of batches 258 and 260

Needs: 251, 258 and 260 ticked, and the main session's decisions under this item (written
when 258 and 260 have reported).

0. First, a tool fix batch 264 asks for (`docs/notes/batch264.md`, "For the next review"):
   `tools/mwcc_try.py`'s compile-check-only path (a file whose functions are all parked)
   races on a cold compiler cache — two threads copy the compiler into the same
   `/tmp/mwcc_cc/<cc>` directory in a fresh container. Call `cc_exe(c)` once before the
   thread pool in `compile_check_only` (or an equivalent fix), check it with
   `tools/verify.sh staging/tu_0033A640.c` in a fresh container, and commit the fix
   together with the four paths batches 264 and 268 left untracked for this reason
   (`staging/tu_0033A640.c`, `staging/nonmatching/tu_0033A640`, `staging/tu_001A0380.c`,
   `staging/nonmatching/tu_001A0380`) as part 0 of this batch.

Steps 1 and 2 as in item 251 (notes `docs/notes/batch258.md`, `docs/notes/batch260.md`).
3. As budget allows: what item 251 left, then the largest pools (`tools/untried.py`).

Decisions (main session, after batches 258 and 260 — their notes' promotion lists and
"Unit boundary" sections; do not re-open them, the sha1 gate is the judge, the fallback is
named). Order: the eight files below, a commit after each. `.bss` / `.sbss` stay extern
everywhere; a parked function stays `INCLUDE_ASM` and is not retried unless a line below
says so; a caller's differing struct view of a parameter stays local.

- `staging/tu_0023A040.c` → unit **tu_0023A040** (0x23A040–0x23AA00, the file-map row; its
  own file, not DistantView.c's head), `.rodata` 0x37C4C0–0x37C518 from C (fallback: the
  data column empty). func_0023A0C0 static (required); the ten static candidates of the
  promotion list through `tools/static_scan.py`. A new `include/tu_0023A040.h` (the 17
  global prototypes) replaces the local copies in saveload.c and tu_00106300.c only where
  the test of step 2 holds.
- `staging/tu_0023BAE0.c` → unit **tu_0023BAE0** (0x23BAE0–0x23C8C0, its own row — not
  DistantView.c's tail, not tu_0023C8C0.c's head), no data, all ten global. func_0023C070
  (89.4%) is `INCLUDE_ASM`; its one lead (a spelling that makes the compiler hoist
  `&D_004C90A0` instead of a declared pointer) gets at most three runs, then it stays
  parked. A new `include/tu_0023BAE0.h` (the 10 prototypes) replaces the local copies in
  sc_ctrl.c, tu_00245B90.c and tu_00343F40.c only where the test of step 2 holds. One
  shared type for the message block D_004C90A0 is not part of this item.
- `staging/tu_0017C2F0.c` → unit **tu_0017C2F0** (0x17C2F0–0x17CEA0 — the file-map row
  without its last function), `.rodata` 0x3771C0–0x377220 from C (fallback: empty).
- `staging/tu_0017CEA0.c` → unit **tu_0017CEA0** (0x17CEA0–0x17D360: func_0017CEA0 and
  the rows tu_0017CF00 and tu_0017D0C0 as one unit — confirmed; fallback: the file map's
  rows with every function global), no data. func_0017CF00 / func_0017D0C0 static through
  `tools/static_scan.py` (func_0017CF00's only caller func_0017CFA0 is parked and stays
  `INCLUDE_ASM` — it is static only if the build takes that). func_0017D2C0 returns `u32`:
  a new `include/tu_0017CEA0.h` (T17Grid / T17Node, the three global prototypes) replaces
  MotionManager.c's local ones only where the test of step 2 holds; else MotionManager.c
  keeps its `void` view.
- `staging/tu_0017D360.c` → unit **tu_0017D360** (0x17D360–0x17DAE0, its own row, not
  tu_0017DAE0's head), no data, global. types.h's `GsPlayer.f04` stays `s16`; the unit
  keeps its local view T17DGs and its local callee prototypes.
- `staging/tu_00180FF0.c` → unit **tu_00180FF0** (0x180FF0–0x181470, its own row; whether
  it is tu_0017DAE0's tail is decided when that row is opened), no data, all four global.
- `staging/tu_00181470.c` → unit **tu_00181470** (0x181470–0x181970, its own row — not
  joined with tu_00181970: no calls between them, no shared static), data columns empty;
  func_00181470 (89.6%) `INCLUDE_ASM`, so it stays global. The `.sbss` row
  0x39C4E0–0x39C4EC of `config/file_map.csv`: split it at 0x39C4E8 (the second part is
  Field.c's D_0039C4E8) only as a label fix, if the sha1 stays OK; else leave it and say
  so in the notes.
- `staging/tu_00181970.c` → unit **tu_00181970** (0x181970–0x181EC0, its own row, not
  sc_ctrl.c's head), no data, all six global. func_00181A00's four parameter type names
  (T1BFE / ScBe / T20AE / T181E) stay local views.

Notes → `docs/notes/batch253.md`.
Commit: `tools/commit_batch.sh build 253 "<what>" staging/<each promoted file>.c` (and the
`staging/nonmatching/<Unit>` directories that exist) — commit after each promotion.

**CHECKPOINT after four batches of the sitting have reported (every 4 batches).**
Items below may be revised at the checkpoint.

### [ ] 255 | real build | promote the units of batches 262 and 264

Needs: 253, 262 and 264 ticked, and the main session's decisions under this item.

Steps 1 and 2 as in item 251 (notes `docs/notes/batch262.md`, `docs/notes/batch264.md`).
3. As budget allows: what items 251 / 253 left, then the largest pools.

Decisions (main session, after batches 262 and 264 — their notes' promotion lists and
"Unit boundary" sections; do not re-open them, the sha1 gate is the judge, the fallback is
named). Order: the seven files below, then the join test, a commit after each. `.bss` /
`.sbss` stay extern everywhere; a parked function stays `INCLUDE_ASM` and is not retried;
a caller's differing struct view of a parameter stays local; static candidates go through
`tools/static_scan.py`.

- `staging/tu_00221B50.c` → unit **tu_00221B50** (0x221B50–0x223270, its own row). First
  with the data columns empty; then, as a second build, `.data` 0x369BA0–0x369F60 and
  `.sdata` 0x39C0EC from C if `tools/rodata_range.py` says every user is this unit and the
  sha1 stays OK — else they stay extern. func_00222750 static (required). types.h's
  func_00222FF0 becomes `int` and the `#define` rename around the include goes — only
  where the test of step 2 holds (else the rename stays). func_00249EB0 / func_00249F50 /
  func_00223250: the T24Obj / T221Fx views stay local, no shared tag now.
- `staging/tu_0015FFD0.c` → unit **tu_0015FFD0** (0x15FFD0–0x161110, its own row — not
  tu_00151020.c's tail, not StateInitialize.c's head), `.rodata` 0x376E40–0x376E60 from C
  (fallback: empty); `.sdata` 0x39BF70–0x39BF78 from C only as a second build (sha1 gate),
  else extern. The address-taken entries are static only if `src/StateInitialize.c`'s way
  carries over (look how its entries reach their table); else global. func_001C5F00: try
  an `int` return at its definition in StateDemo.c through the test of step 2; if anything
  changes, this unit keeps its local `int` view.
- `staging/tu_00339C10.c` → unit **tu_00339C10** (0x339C10–0x33A180), no data.
- `staging/tu_0033A180.c` → unit **tu_0033A180** (0x33A180–0x33A640), no data.
- `staging/tu_0033AAC0.c` → unit **tu_0033AAC0** (0x33AAC0–0x33B5C0), `.rodata`
  0x399470–0x3994A0 from C (fallback: empty).
- `staging/tu_0033B5C0.c` → unit **tu_0033B5C0** (0x33B5C0–0x33BAB0), no data;
  func_0033B6D0 (57.3%) `INCLUDE_ASM`.
- `staging/tu_001D34B0.c` → unit **tu_001D34B0** (0x1D34B0–0x1D5280, its own row — not
  effect.c's tail, not joined with tu_001D5280), data columns empty; func_001D34B0 (95.1%)
  and the giant func_001D37B0 `INCLUDE_ASM`; every caller keeps its prototype view
  (func_001D37B0's `void` / `int` views are settled when it is C).
- The row **tu_0033A640** (one function, parked at 69.0%) stays an asm row: no unit. Move
  `staging/tu_0033A640.c` and `staging/nonmatching/tu_0033A640` to where batch 254 put the
  standalone attempts of tu_0024BF70 / tu_0024C7F0 (`docs/notes/batch254.md`), so nothing
  of it is left in `staging/`. One definition of the D_004CA840 square view (T339Map /
  T33A6Map) is made when that function is C, not now.
- Join test (as item 251 step 3): the one-function row tu_00221AA0 (0x221AA0–0x221B50)
  as the tail of `src/StgAmbient.c` — unit 0x21E350–0x221B50, func_00221AA0 as
  `INCLUDE_ASM` (C only if it matches within two tries). sha1 OK = the join stays; else
  the rows stay as they are and the notes say why.

Notes → `docs/notes/batch255.md`.
Commit: `tools/commit_batch.sh build 255 "<what>" staging/<each promoted file>.c` (and the
`staging/nonmatching/<Unit>` directories that exist) — commit after each promotion.

### [ ] 259 | real build | promote the six files of batch 266 and six of batch 268

Needs: 255, 266 and 268 ticked (one real-build agent at a time).

Steps 1 and 2 as in item 251 (notes `docs/notes/batch266.md`, `docs/notes/batch268.md`).
3. As budget allows: what items 251–255 left, then the largest pools.

Decisions (main session, after batches 266 and 268 — their notes' promotion lists and
"Unit boundary" sections; do not re-open them, the sha1 gate is the judge, the fallback is
named). Order: the twelve files below, a commit after each. Every file becomes **its own
unit** with the range its notes give; a row that is "probably the tail / head" of a
neighbouring C unit is **not** joined now (a join pays only when a function needs the
neighbour's statics — the candidates go to the backlog). `.bss` / `.sbss` stay extern;
`.rodata` from C where `tools/rodata_range.py` says every user is C (fallback: the data
column empty); a parked function stays `INCLUDE_ASM` and is not retried; a caller's
differing struct view of a parameter stays local; static candidates through
`tools/static_scan.py`; the two sweep pragmas of batch 266 (func_0016BBE0, func_0018C280)
stay as they are.

- Batch 266: `staging/tu_0015FB70.c` → **tu_0015FB70** (0x15FB70–0x15FE20);
  `staging/tu_0015FE20.c` → **tu_0015FE20** (0x15FE20–0x15FFD0);
  `staging/tu_00164810.c` → **tu_00164810** (0x164810–0x1652F0, the rows tu_00164810 and
  tu_00164C10 as one unit; fallback: the two rows); `staging/tu_0016BB80.c` →
  **tu_0016BB80** (0x16BB80–0x16BDA0); `staging/tu_0016E910.c` → **tu_0016E910**
  (0x16E910–0x16E9E0); `staging/tu_0018BC80.c` → **tu_0018BC80** (0x18BC80–0x18C480, the
  five rows as one unit; fallback: the file map's rows with every function global).
- func_0016E910 takes a third, float parameter that tu_00167600.c's prototype leaves out:
  add it there only where the test of step 2 holds; else a comment at that prototype. The
  other prototype disagreements of batch 266's notes (func_0015FB70, 0x15FD50, 0x164F30,
  0x18BC80): the definition's type through the test of step 2, else local views.
- Batch 268, first half: `staging/tu_001961E0.c` → **tu_001961E0** (0x1961E0–0x196C20;
  func_00196450 stays `INCLUDE_ASM`, not attempted); `staging/tu_00196C20.c` →
  **tu_00196C20** (0x196C20–0x196D40); `staging/tu_00196D40.c` → **tu_00196D40**
  (0x196D40–0x196E60); `staging/tu_001C5DE0.c` → **tu_001C5DE0** (0x1C5DE0–0x1C5F00; its
  `.data` row stays extern); `staging/tu_001DD9B0.c` → **tu_001DD9B0** (0x1DD9B0–0x1DDC50);
  `staging/tu_001DE8B0.c` → **tu_001DE8B0** (0x1DE8B0–0x1DEA00, one row of four, not
  split; `.rodata` 0x37AF20–0x37AF50 from C).
- func_001DE8F0's last two parameters are `u8` (four C units declare `int`): change the
  four prototypes only where the test of step 2 holds; a unit that changes keeps its view.

Notes → `docs/notes/batch259.md`.
Commit: `tools/commit_batch.sh build 259 "<what>" staging/<each promoted file>.c` (and the
`staging/nonmatching/<Unit>` directories that exist) — commit after each promotion.

### [ ] 261 | real build | promote the other six files of batch 268 and the files of batch 270

Needs: 259 and 270 ticked, and the main session's decisions for batch 270 under this item.

Steps 1 and 2 as in item 251 (notes `docs/notes/batch268.md`, `docs/notes/batch270.md`).
3. As budget allows: the three large functions batch 268 did not reach, as templates
   (`tools/gen_variants.py`; a twin search in `src/` first), smallest first: func_001D5310
   (0x430), func_00196450 (0x640), func_001A7EA0 (0x9C0).

Decisions (main session, after batch 268; the rules of item 259's decisions hold here
too: every file its own unit, no join now, the sha1 gate is the judge).

- `staging/tu_001A1CA0.c` → **tu_001A1CA0** (0x1A1CA0–0x1A1EB0; func_001A1CA0 92.0%
  `INCLUDE_ASM`); `staging/tu_001A7980.c` → **tu_001A7980** (0x1A7980–0x1A7B50);
  `staging/tu_001A7B50.c` → **tu_001A7B50** (0x1A7B50–0x1A7EA0); `staging/tu_001A7EA0.c` →
  **tu_001A7EA0** (0x1A7EA0–0x1A8A00; func_001A7EA0 `INCLUDE_ASM` until step 3);
  `staging/tu_001A8A00.c` → **tu_001A8A00** (0x1A8A00–0x1A9210; the twins of
  tu_001A9210.c's func_001A9210 / func_001A9920 — its own unit, the join into
  tu_001A9210.c is a backlog candidate); `staging/tu_001D5280.c` → **tu_001D5280**
  (0x1D5280–0x1D5740; func_001D5310 `INCLUDE_ASM` until step 3).
- The row **tu_001A0380** (both functions parked, 62.2% / 71.1%) stays an asm row: no
  unit. Move `staging/tu_001A0380.c` and `staging/nonmatching/tu_001A0380` to where batch
  254 put the standalone attempts of tu_0024BF70 / tu_0024C7F0 (`docs/notes/batch254.md`),
  so nothing of it is left in `staging/`.

Notes → `docs/notes/batch261.md`.
Commit: `tools/commit_batch.sh build 261 "<what>" staging/<each promoted file>.c` (and the
`staging/nonmatching/<Unit>` directories that exist) — commit after each promotion.

### [ ] 257 | real build | header steps and the smallest untried functions

Needs: 261 ticked (one real-build agent at a time).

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

### [x] 258 | harness-only | the memory-card row and the row after DistantView.c (staging)

Needs nothing; a second harness agent may write other staging files at the same time.
The standing lines at the top of this lane (borders, checks, notes, commit) are part of
this item.

Two asm rows around `src/DistantView.c` (0x23AA00–0x23BAE0), 38 functions, one of 0x400
and more, none in `config/units.csv`.

- tu_0023A040_memcard (after `src/tu_00236970.c`; Sony's libmc is called from here — the
  SDK's usual types; `src/saveload.c` is the main caller): 23A040/40 23A080/40 23A0C0/30
  23A0F0/80 23A170/50 23A1C0/10 23A1D0/30 23A200/30 23A230/30 23A260/50 23A2B0/150
  23A400/B0 23A4B0/1F0 23A6A0/40 23A6E0/30 23A710/70 23A780/30 23A7B0/30 23A7E0/30
  23A810/80 23A890/10 23A8A0/10 23A8B0/10 23A8C0/40 23A900/40 23A940/50 23A990/30
  23A9C0/40
- tu_0023BAE0_gs (before `src/tu_0023C8C0.c`; say whether it is DistantView.c's tail):
  23BAE0/190 23BC70/140 23BDB0/50 23BE00/50 23BE50/220 23C070/7F0 23C860/10 23C870/20
  23C890/10 23C8A0/20. The large 0x23C070 last, as a template (`tools/gen_variants.py`)
  with budget to spare.

### [x] 260 | harness-only | the small rows before sc_ctrl.c, 0x17C2F0–0x17DAE0 and 0x180FF0–0x181EC0 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.
The standing lines at the top of this lane (borders, checks, notes, commit) are part of
this item.

Seven asm rows between `src/tu_0017BFE0.c` and `src/sc_ctrl.c` (types from both and from
`include/sc_ctrl.h`), 19 functions, 3 of 0x400 and more, none in `config/units.csv`. The
row between them, tu_0017DAE0 (12 functions, 0x3510, the giant 0x17DAE0), is **not** part
of this item — only say whether your rows are its head or tail.

- tu_0017C2F0: 17C2F0/BB0 17CEA0/60; tu_0017CF00: 17CF00/A0 17CFA0/120; tu_0017D0C0:
  17D0C0/200 17D2C0/A0; tu_0017D360: 17D360/780
- tu_00180FF0: 180FF0/1D0 1811C0/250 181410/10 181420/50; tu_00181470: 181470/430
  1818A0/D0; tu_00181970: 181970/90 181A00/80 181A80/160 181BE0/E0 181CC0/10 181CD0/1F0

The sixteen under 0x400 first; 0x181470, 0x17D360 and 0x17C2F0 as templates
(`tools/gen_variants.py`) with budget to spare, in that order.

**CHECKPOINT after four batches of the sitting have reported (every 4 batches).**
Items below may be revised at the checkpoint.

### [x] 262 | harness-only | two single rows: tu_0015FFD0 and tu_00221B50 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.
The standing lines at the top of this lane (borders, checks, notes, commit) are part of
this item.

Two asm rows, 23 functions, 4 of 0x400 and more, none in `config/units.csv`.

- tu_0015FFD0 (between `src/tu_00151020.c` and `src/StateInitialize.c` — types from both;
  say whether it is the tail of the one or the head of the other): 15FFD0/10 15FFE0/10
  15FFF0/10 160000/390 160390/280 160610/110 160720/C0 1607E0/20 160800/8E0 1610E0/10
  1610F0/20
- tu_00221B50 (between `src/StgAmbient.c` and `src/im_main.c`): 221B50/80 221BD0/70
  221C40/670 2222B0/4A0 222750/C0 222810/750 222F60/90 222FF0/50 223040/40 223080/60
  2230E0/170 223250/20

The nineteen under 0x400 first; the four large ones (0x2222B0, 0x221C40, 0x222810,
0x160800) as templates with budget to spare, smallest first.

### [x] 264 | harness-only | the rows 0x339C10–0x33BAB0 and the small functions of tu_001D34B0 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.
The standing lines at the top of this lane (borders, checks, notes, commit) are part of
this item.

Six asm rows, 22 functions, 2 of 0x400 and more, none in `config/units.csv`.

- Five rows before `src/tu_0033BAB0.c` (after `src/tu_00332E20.c` comes the row
  tu_00337D30 with three functions of 0x900 and more — **not** part of this item, only
  say whether your rows belong to it) — tu_00339C10: 339C10/E0 339CF0/490; tu_0033A180:
  33A180/60 33A1E0/190 33A370/270 33A5E0/60; tu_0033A640: 33A640/480; tu_0033AAC0:
  33AAC0/30 33AAF0/A0 33AB90/2C0 33AE50/340 33B190/2A0 33B430/190; tu_0033B5C0:
  33B5C0/110 33B6D0/3E0
- tu_001D34B0 (between `src/effect.c` and `src/tu_001D5740.c`; types from
  `include/effect.h`; say whether it is effect.c's tail): 1D34B0/240 1D36F0/C0 1D5000/150
  1D5150/80 1D51D0/20 1D51F0/20 1D5210/70 — the giant 1D37B0/1850 stays a placeholder
  (`INCLUDE_ASM` in the staging file's place), not attempted.

The twenty under 0x400 first; 0x33A640 and 0x339CF0 as templates with budget to spare.

### [x] 266 | harness-only | eleven small rows: 0x15FB70–0x16E9E0 and 0x18BC80–0x18C480 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.
The standing lines at the top of this lane (borders, checks, notes, commit) are part of
this item.

Eleven asm rows, 36 functions, none of 0x400 and more, none in `config/units.csv`. Most
are a few functions between two C units: for each row say whether it is the tail of the
unit before it, the head of the unit after it, or a file of its own (calls, shared private
data, `.rodata` / `.sbss` order) — the staging file is named after the row either way, a
neighbour's `src/` file is not edited (take its types from it).

- Between `src/tu_00151020.c` and the staged tu_0015FFD0 (`staging/tu_0015FFD0.c`, the
  title-screen state; `docs/notes/batch262.md` says tu_0015FE20 is another small state) —
  tu_0015FB70: 15FB70/20 15FB90/1A0 15FD30/20 15FD50/D0; tu_0015FE20: 15FE20/10 15FE30/10
  15FE40/F0 15FF30/80 15FFB0/20
- Between `src/tu_00161620.c` and `src/tu_001652F0.c` — tu_00164810: 164810/40 164850/2D0
  164B20/30 164B50/C0; tu_00164C10: 164C10/60 164C70/60 164CD0/260 164F30/3C0
- Between `src/tu_0016B970.c` and `src/Weapon.c` — tu_0016BB80: 16BB80/50 16BBD0/10
  16BBE0/110 16BCF0/40 16BD30/70
- Between `src/Weapon.c` and `src/tu_0016E9E0.c` — tu_0016E910: 16E910/D0
- Between `src/sc_ctrl.c` and `src/tu_0018C480.c` (types from `include/sc_ctrl.h`) —
  tu_0018BC80: 18BC80/120; tu_0018BDA0: 18BDA0/40 18BDE0/3C0; tu_0018C1A0: 18C1A0/40
  18C1E0/40 18C220/10; tu_0018C230: 18C230/50 18C280/40; tu_0018C2C0: 18C2C0/50 18C310/70
  18C380/70 18C3F0/10 18C400/80

### [x] 268 | harness-only | thirteen small rows: 0x1961E0–0x196E60, 0x1A0380–0x1A9210, 0x1C5DE0, 0x1D5280, 0x1DD9B0, 0x1DE8B0 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.
The standing lines at the top of this lane (borders, checks, notes, commit) are part of
this item.

Thirteen asm rows, 41 functions, 5 of 0x400 and more, none in `config/units.csv`. For each
row say whether it is the tail of the unit before it, the head of the unit after it, or a
file of its own — the staging file is named after the row either way, a neighbour's `src/`
file is not edited (take its types from it).

- Between `src/Stage.c` and `src/tu_00196E60.c` — tu_001961E0: 1961E0/70 196250/140
  196390/C0 196450/640 196A90/10 196AA0/180; tu_00196C20: 196C20/120; tu_00196D40:
  196D40/70 196DB0/B0
- Before `src/tu_001A1EB0.c` (the rows tu_0019E2E0, tu_0019F230 and tu_001A0B20 around
  them have only large functions and are **not** part of this item) — tu_001A0380:
  1A0380/200 1A0580/5A0; tu_001A1CA0: 1A1CA0/160 1A1E00/B0
- Between `src/tu_001A1EB0.c` and `src/tu_001A9210.c` — tu_001A7980: 1A7980/50 1A79D0/D0
  1A7AA0/B0; tu_001A7B50: 1A7B50/210 1A7D60/140; tu_001A7EA0: 1A7EA0/9C0 1A8860/1A0;
  tu_001A8A00: 1A8A00/710 1A9110/100
- Between `src/ModelManager.c` and `src/StateDemo.c` — tu_001C5DE0: 1C5DE0/20 1C5E00/20
  1C5E20/20 1C5E40/20 1C5E60/20 1C5E80/20 1C5EA0/20 1C5EC0/20 1C5EE0/20
- Between the staged tu_001D34B0 (`staging/tu_001D34B0.c`, not to be edited;
  `docs/notes/batch264.md`, "Unit boundary: tu_001D34B0") and `src/tu_001D5740.c` —
  tu_001D5280: 1D5280/90 1D5310/430
- Between `src/tu_001DB650.c` and `src/tu_001DDC50.c` (the group pool's load / save / end
  / start quartet, the same shape as the staged `staging/tu_00180FF0.c`) — tu_001DD9B0:
  1DD9B0/120 1DDAD0/140 1DDC10/10 1DDC20/30
- Between `src/tu_001DDC50.c` and `src/tu_001DEA00.c` — tu_001DE8B0: 1DE8B0/40 1DE8F0/A0
  1DE990/40 1DE9D0/30

The thirty-six under 0x400 first; the five large ones (0x1D5310, 0x1A0580, 0x196450,
0x1A8A00, 0x1A7EA0) as templates (`tools/gen_variants.py`; a twin search in `src/` first)
with budget to spare, smallest first.

### [ ] 270 | harness-only | fifteen small rows from 0x1029F0 to 0x353EC0 (staging)

Needs nothing; a second harness agent may write other staging files at the same time.
The standing lines at the top of this lane (borders, checks, notes, commit) are part of
this item.

Fifteen asm rows, 44 functions, 1 of 0x400 and more, none in `config/units.csv`. For each
row say whether it is the tail of the unit before it, the head of the unit after it, or a
file of its own — the staging file is named after the row either way, a neighbour's `src/`
file is not edited (take its types from it).

- tu_001029F0 (between `src/file.c` and `src/tu_00102A50.c`; the game's main): 1029F0/60
- tu_00143B50 (before `src/tu_00143B80.c`): 143B50/30
- tu_00147B20 (between `src/font.c` and `src/tu_00147B30.c`): 147B20/10
- Between `src/tu_002179F0.c` and `src/MiniMap.c` — tu_00217CC0: 217CC0/40 217D00/250;
  tu_00217F50: 217F50/270 2181C0/390
- tu_00223410 (between `src/im_main.c` and `src/im_manager.c`): 223410/20 223430/40
- tu_0022AB40 (between `src/im_manager.c` and `src/StatePostBattle.c`): 22AB40/B0 22ABF0/90
  22AC80/250 22AED0/20 22AEF0/30 22AF20/10
- Between `src/tu_0023C8C0.c` and `src/tu_00240CE0.c` — tu_00240BA0: 240BA0/B0 240C50/10
  240C60/10 240C70/10 240C80/10; tu_00240C90: 240C90/10 240CA0/10 240CB0/10 240CC0/10
  240CD0/10
- tu_00245B50 (between `src/SeManager.c` and `src/tu_00245B90.c`): 245B50/10 245B60/30
- tu_00248460 (between `src/tu_00245B90.c` and `src/sc_sysmsg.c`): 248460/40 2484A0/F0
  248590/70 248600/70 248670/50
- tu_0028CC60 (before `src/PartsSugo6.c`; the row tu_0028AFD0 before it has two large
  functions and is **not** part of this item): 28CC60/40 28CCA0/B0
- tu_002AF810 (between `src/SceneCharaSel.c` and `src/SceneStageSel.c`): 2AF810/20
  2AF830/30 2AF860/40 2AF8A0/40 2AF8E0/40 2AF920/30 2AF950/A70
- tu_00323850 (between `src/saveload.c` and `src/SceneMugenSel.c`): 323850/70 3238C0/70
- tu_00353EC0 (between `src/tu_00352ED0.c` and `src/SceneLoading.c`): 353EC0/340

The forty-three under 0x400 first; 0x2AF950 as a template (`tools/gen_variants.py`; a
twin search in `src/` first) with budget to spare.

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

Older bullets (batches 60–216: parked functions with their leads, study candidates, header
candidates, chores) are in `docs/backlog_archive.md` — search it for a unit or function
name when an item is written; do not read it through.

- From batches 243–256 (the newest state; where an older bullet disagrees, this one
  holds): **in the build now** — all fourteen staging files of batches 242–248 and the four
  of 250 / 252: the new units tu_00102A50 (11 of 13), tu_00103060 (19 of 20), tu_0024A2C0
  (7 of 7), tu_0024D360 (7 of 7), tu_0024DAA0 (2 of 3), tu_0024DFE0 (7 of 8), tu_0031DDD0
  (14 of 14), tu_0031EF00 (8 of 9), tu_002105B0 (15 of 15), tu_00210B60 (9 of 11),
  tu_00190780 (21 of 23), tu_00104290 (57 of 57), tu_00106300 (13 of 13), tu_00106C80 (19
  of 19), tu_0030B0B0 (14 of 14); saveload.c got the row tu_0031FBB0, tu_0030BFF0.c the
  row tu_0031D9C0, tu_0020A1F0.c func_00210220. **Waiting in staging** (item 251):
  tu_002DB8E0 (6 of 6), tu_002DBD20 (4 of 4), tu_002DC210 (2 of 2), tu_002DC670 (6 of 8),
  tu_00143B80 (14 of 14), tu_0029D080 (13 of 13), tu_0014FF00 (16 of 17). Matched large
  functions of the sitting: MotionManager 0x178440, tu_002BBF00 0x2BEE40, tu_0027C110
  0x27FCE0, tu_0031EF00 0x31F0A0 / 0x31F7A0, tu_00210B60 0x2118E0 / 0x211270 (VU0, four
  template runs). Parked in this sitting (no retry without a new idea): MotionManager
  0x172DD0 (74.4%), tu_0030BFF0 0x31D9C0 (84.7%), tu_0031EF00 0x31F300 (77.7%),
  tu_00210B60 0x210B60 (21.5%) and 0x210E40 (10.2%; 34.7% with func_00210CD0 static),
  tu_00190780 0x1909B0 (90.5%) / 0x190B60 (82.9%, one missing `andi` each), PartsSugo6
  0x2970C0 (99.1% after four more runs — the `or` operand order; closed); in staging:
  0x2DCC40 (99.1%), 0x2DD150 (94.5%), 0x150080 (91.5%). The rows tu_0024BF70 /
  tu_0024C7F0 have no staging file: 0x24BF70 (90.4%) and 0x24C7F0 (61.6%) are parked as
  standalone files, 0x24D1D0 matches only with 0x24C7F0 static above it, 0x24C240 /
  0x24CA70 were not attempted. Untried: PartsSugo6 0x29B250 (its data lies past the
  unit's ranges); the smallest untried functions in C units are item 257's list. Join
  candidate: tu_00211A80 into tu_00210B60 (item 251 step 3). Header candidates: item 257
  step 1; effect.c keeps its `u64` view of func_001072F0; tu_00204B00.c keeps its `int
  func_002105B0` view, tu_00332E20.c its `T33Vec *func_002106B0`; tu_00190780's
  prototypes stay local until the Field.c merge. Build: `configure.py` gives a `.data`
  chunk at an address that is not 16-aligned its own section `.data.chunk` and drops the
  empty `.data` of asm text units from the linker script (`docs/build.md`, fixups item 4;
  accepted at the checkpoint — any C `.data` range that ends off 16 relies on it). File
  map: `.data` 0x35D6F8–0x35D6FC is the row gcclib_00107928; the `.bss` row
  0x43FC10–0x46FC20 is named tu_00104290 (likely owner, still extern). Groups of rows
  still unopened after items 258–264 (`tools/rows.py <start>-<end>` prints a group):
  0x1145F0–0x119208 (109 / 0x4C18, check the compiler class first), tu_0017DAE0 (12 /
  0x3510, the giant 0x17DAE0), tu_00337D30 (4 / 0x1EE0, three of 0x900 and more), the
  giant 0x1D37B0 of tu_001D34B0, tu_0024BF70 / tu_0024C7F0 (above), tu_001B2E80 (6, VU0),
  0x34A6A0–0x34D1E0 (16, mostly VU0), tu_0028AFD0 (2 large), tu_00164C10 (4), tu_00245B50,
  tu_00248460, and the rest of the list three bullets down.
- From batches 241–248 (the newest state; where an older bullet disagrees, this one
  holds): **waiting in staging** (items 243 / 245 / 247 promote them): tu_00102A50 (11 of
  13), tu_00103060 (19 of 20), tu_0024A2C0 (7 of 7), tu_0024D360 (7 of 7), tu_0024DAA0 (2
  of 3), tu_0024DFE0 (7 of 8), tu_0031D9C0 (1 of 2), tu_0031DDD0 (14 of 14), tu_0031EF00
  (6 of 9), tu_0031FBB0 (4 of 4), tu_00190780 (21 of 23), tu_00210220 (1 of 1),
  tu_002105B0 (15 of 15), tu_00210B60 (7 of 11). Parked in this sitting (no retry without
  a new idea): tu_0027C110 0x288190 (99.6%) and 0x283830 (99.3%), PartsSugo6 0x2970C0
  (99.1%) — scheduling / operand order; in staging: 0x102BA0 (94.3%, a padding nop before
  a label), 0x102FF0 (86.7%), 0x1038F0 (87.8%, two saved registers swapped), 0x24E240
  (99.1%; untried: u32 e / f / g declared at the top), 0x24DB00 (83.0%; cases 0–2 match
  only under `#pragma opt_propagation off` — fine as the final form if case 3 is solved),
  0x24A750 (44.3%), 0x31D9C0 (84.7%), 0x31F300 (77.7%), 0x1909B0 (90.5%) and 0x190B60
  (82.9%, one missing `andi 0xFF` in the inner loop), 0x210B60 (21.5%), 0x210E40 (34.7%
  with func_00210CD0 static). Not attempted: 0x24BF70 / 0x24C240 / 0x24C7F0 / 0x24CA70 /
  0x24D1D0 (item 254), 0x31F0A0 (item 245), 0x2118E0 / 0x211270 (item 247); VU0, left for
  later: 0x31F7A0, 0x211A80 (the row tu_00211A80; whether it joins tu_00210B60 is open).
  Untried from item 241's FPU list: PartsSugo6 0x29B250 (its `.data` 0x36CB20–0x36CB4C and
  `.sdata` 0x39C188–0x39C18E lie just past the unit's ranges and grow with it),
  MotionManager 0x172DD0 / 0x178440, tu_002BBF00 0x2BEE40, tu_0027C110 0x27FCE0. The
  float-before-ints sweep of the parked files found no member (class closed).
  Build: `config/symbol_addrs.txt` lists `D_0039C140` and `configure.py`'s
  add_unlinked_data_refs turns it into an absolute entry (PartsSugo6's ps_badge template,
  read by the asm func_002916A0) — accepted at the checkpoint (opt-in, sha1 OK); take the
  line out when func_002916A0 is C. Merge candidates, not done: tu_00190780 and
  tu_00191540 into Field.c (`docs/notes/batch248.md`, "Unit boundary" — it pays only when
  a function needs Field.c's statics). cmnparts func_001B2820 must stay global (static, it
  is inlined into func_001B2840). Groups of small rows still unopened after items 250–256
  (`tools/rows.py <start>-<end>` prints a group): 0x1145F0–0x119208 (109 / 0x4C18, check
  the compiler class first), 0x17C2F0–0x181EC0 before sc_ctrl.c (31 / 0x5BD0),
  0x337D30–0x33BAB0 (19 / 0x3D80), 0x23A040 / 0x23BAE0 (28 + 10), tu_00221B50 (12, 3
  large), tu_0015FFD0 (11, 1 large), tu_001D34B0 (8), and the rest of the list two bullets
  down.

- From batches 233–240 (the newest state; where an older bullet disagrees, this one
  holds): units new in the build: tu_00100240, tu_00100840, tu_00100DE0 (complete),
  tu_00208760, tu_00208B40, tu_00208D40, tu_00208EC0, tu_00209B20 (complete),
  **tu_0020A1F0** (the old tu_0020ABD0 with the row before it), tu_0019AD10, tu_0019CBE0
  (complete), tu_0019BA20 (8 of 10), tu_0019D020 (14 of 15),
  and the six fight-routine units tu_002B6E30, tu_002B75C0, tu_002B79A0, tu_002B8110,
  tu_002B8AF0, tu_002B9230 (complete). Parked in this
  sitting: tu_0034D1E0 0x351000 (97.0%, loop 2's register numbers); PartsSugo6 0x298590
  (96.6%, the prologue's materialised address);
  tu_0019BA20 0x19C3F0 (99.0%, the order of two induction steps) and 0x19C050 (82.8%);
  tu_0019D020 0x19D730 (96.0%); tu_002691D0 0x26EBA0 (46.4%, right logic; its twin 0x26F750
  untried — no retry without a new idea); MotionManager 0x177CB0 (69.6%, hoisted
  constants). SgPl (sugoroku.h) probably starts 8 bytes earlier, at 0x2E48.
  Groups of small rows still unopened after items 242–248: 0x104290–0x107928 (89 /
  0x3698), 0x1145F0–0x119208 (109 / 0x4C18, check the compiler class first),
  0x2DB8E0–0x2DD390 (20), tu_0014FF00 (17), tu_0030B0B0 (14), tu_00143B80 (14) and the
  rest of the list in the next bullet. tu_0019E2E0 (3) stays a row of its own.

- From batches 225–232 (where an older bullet disagrees, this one holds): eleven new units in the build — tu_002691D0 (0x2691D0–0x277F50, the rows
  tu_002691D0 and tu_0026A1B0 joined, 12 of 25 C), the six board-game units tu_002889A0
  (3 of 3), tu_00288B80 (2 of 2), tu_00288D20 (1 of 3), tu_002890D0 (4 of 4), tu_00289490
  (13 of 13), tu_00289F90 (13 of 16), and tu_00277F50 (0x277F50–0x278E50, 16 of 16),
  tu_003524F0 (0x3524F0–0x352680, the save block, 6 of 6), tu_00352680 (the effect pool, 6
  of 6), tu_00352ED0 (11 of 11). Parked in this sitting: tu_002691D0 0x26A520 (99.0%) and
  0x270910 (98.4%, one residue: v0 / v1 of the record pointer's multiply), 0x276CA0
  (87.1%) / 0x277330 (85.0%, its twin; `opt_rotateloops off` fixes the colouring but
  leaves the main loop unrotated), 0x277A00 (48.5%); tu_00289F90 0x28A820 / 0x28A960 /
  0x28ADB0 (93.6–94.0%); tu_00288D20 0x288DB0 / 0x288F40 (99.0%, twins, a `lui` after an
  `sh`); tu_00278E50 0x278FD0 (99.4%); sc_ctrl 0x188A20 (87.0%) and 0x183F40 (70.2%, 0x810:
  stat-block register numbering and the spill choice); tu_001A1EB0 0x1A36D0 (88.7%); tu_00348540 0x348540
  (97.8%). Untried large in tu_002691D0: 0x2691D0 0x4D0, 0x2696A0 0xB10 VU0, the pairs
  0x26EBA0 / 0x26F750, 0x26B840 / 0x26D1D0 (0x1990, VU0), 0x270C00 / 0x273AA0 (0x2EA0,
  VU0; the unit's `.rodata` 0x38BC80–0x38BCF8 is their jump tables).
  **Groups of small rows nobody opened** (the best source, `docs/playbook.md` §3; after
  items 234–240; functions / bytes): 0x24A2C0–0x24E980 after tu_002488C0.c (32 / 0x46C0,
  28 under 0x400; the giant 0x24AAE0 0x1490); 0x102A50–0x104290 pad / multitap, plus
  main 0x1029F0 (34 / 0x18A0); 0x104290–0x107928 (89 / 0x3698, all under 0x400);
  0x1145F0–0x119208 between library islands (109 / 0x4C18, 108 under 0x400; check the
  compiler class first); 0x210220–0x211C00 before tu_00211C00.c (28 / 0x19E0);
  0x190780–0x191540 after Field.c (23 / 0xDC0); 0x31D9C0–0x31FC30 before saveload.c (32 /
  0x2270); 0x2DB8E0–0x2DD390 before StateShop.c (20 / 0x1AB0); 0x337D30–0x33BAB0 (19 /
  0x3D80); 0x17C2F0–0x181EC0 before sc_ctrl.c (31 / 0x5BD0); tu_0030B0B0 (14 / 0xF40);
  tu_0014FF00 (17 / 0x1120); tu_0015FFD0 (11 / 0x1140); tu_00221B50 (12 / 0x1720);
  tu_00143B80 (14 / 0x7C0); tu_0029D080 (13 / 0xA50); 0x23A040 / 0x23BAE0 (28 + 10);
  tu_001D34B0 (8 / 0x1DD0); tu_001B2E80 (6, VU0); 0x34A6A0–0x34D1E0 (16, mostly VU0);
  tu_0028AFD0 (2 large; owner of `.bss` 0x5BE144–0x5C1294 and very likely of D_0038C9F0).
  File map: `unknown_0036FF30` (`.data` 0x36FF30–0x36FF90, used by Field.c and MiniMap.c)
  and `unknown_0039A2D0` have no checked owners. Header candidate: func_001D1480's
  definition type against the local prototypes of tu_00257480.c and tu_002F3C20.c. Tool
  ideas: `tools/rodata_range.py` could say "used by no other unit: define it in C" for an
  extern the C file itself declares; `tools/mwcc_try.py` could print a warning when two
  stores to separate labels carry one value (it masks the labels). Study idea: parked loops
  whose body has block-local pointers live across calls (study 232's idiom 1) are used up;
  the open class is a counter in the HIGHER register without such locals (tu_00167600
  func_00168AD0).

- From batches 217–224 (the newest state; where an older bullet below disagrees, this
  one holds): three new units in the build — tu_0027B5C0 (0x27B5C0–0x27C110, the row
  tu_0027C0C0 joined; 20 of 21 C), tu_00278E50 (12 of 14; `.rodata`
  0x38C260–0x38C320 from C) and tu_0034D1E0 (21 of 25; `.rodata` 0x39A190–0x39A270,
  `.data` 0x36FD00–0x36FD40 and `.sdata` 0x39C318–0x39C320 from C; "%d" stays the
  asm item D_00399FF0 because a unit has one range per section); the unit
  tu_00310490 is **tu_0030BFF0** now (0x30BFF0–0x31D9C0, 107 of 109 C; `.data`
  0x36E160–0x36E1A0 and `.sdata` 0x39C290 from C; `include/tu_0030BFF0.h`).
  Complete now: tu_0018C480, tu_002179F0, tu_0017BFE0, tu_003498E0. **Where the
  rest is** (`tools/untried.py` after batch 223): 843,424 bytes are not C yet —
  about 355,216 in rows nobody opened, 293,712 in 99 untried functions inside C
  units (4 under 0x400, 50 under 0x900 — item 225 has the lists; pools: tu_0027C110
  11 functions / 33,552 bytes, tu_00151020 8 / 32,480, PartsSugo6 18 / 30,576,
  MotionManager 10 / 28,592, tu_00260250 3 / 18,256, tu_00147B30 2 / 17,968,
  SceneTitle 7 / 17,104, tu_001B5390 3 / 16,608, sc_ctrl 8 / 12,336, SceneStageSel
  2 / 10,080, tu_00278E50 2 / 9,120, tu_001FEBA0 1 / 8,464, cmnparts 4 / 7,648,
  tu_0030BFF0 1 / 7,584, tu_002BBF00 3 / 7,216, tu_0034D1E0 2 / 6,464, effect 5 /
  5,024) and 194,496 in 201 parked functions. Parked in this sitting: tu_0016E9E0
  0x16ED30 (88.9%, colouring of the loop-body stores), Field 0x18E700 (91.7%, two
  ideas in its header), effect 0x1D1740 (96.6%, one loop's induction variable),
  sc_ctrl 0x183A20 (91.0%) and 0x188660 (93.7%, a materialised `sltu; bnez`),
  tu_0027B5C0 0x27BC30 (92.0%, a3 instead of a2), tu_0034D1E0 0x34FF80 (98.0%, one
  load order in the tail) and 0x34DEF0 (21.5%, one block of 45 stores), tu_00348540
  0x348540 (94.3%), SceneTitle's LZ family 0x2A9000 / 0x2A90F0 / 0x2A91E0 (56.7%,
  records only — no retry). Untried large in the new units: tu_00278E50 0x27A620
  0xF30 / 0x278FD0 0x1470, tu_0034D1E0 0x351000 0xC30 / 0x34D1E0 0xD10, tu_0030BFF0
  0x31B3D0 0x1DA0 (item 219 did not reach it). Study 224 gave four matches and
  three idioms (guide §6 "Register numbering": the order of the first definitions;
  one counter reused for two loops; the doubled guard); batch 223 found the
  reused-counter idiom points the wrong way for func_00168AD0 / func_001E44D0
  (there the original has the counter in the HIGHER register) — study 232's
  miniature. Header notes: tu_002ED2E0.c keeps a `u8 a` view of func_0031B090 (the
  shared `int a` costs func_002EFE30 three instructions); func_00315300 /
  func_00317F30 have different views in ScenePreBattle.c and tu_002ED2E0.c, so
  tu_0034D1E0.c keeps local prototypes; `D_0039C3C8` is declared in tu_001B5390.c
  and cmnparts.c (a header candidate); `ScBe` (sc_ctrl.c) is tu_0020ABD0.c's T20AE
  (one header type when a third unit needs it); func_0034F9B0 must stay global
  (static, its caller func_0034FA70 falls to 33.3%); `tools/static_scan.py` lists
  tu_001B5390's func_001BE520 (not touched); `#pragma opt_rebuildconditionals off`
  is around sc_ctrl's func_00186880 and func_001876E0 (maybe one region in the
  original); Field.c's prototype of func_0018F590 has tu_00236970's types. File
  map: the `.rodata` row `unknown_0039A2D0` (0x39A2D0–0x39B568) has no checked
  owners; tu_003498E0's `.rodata` 0x3996B0–0x399710 has only C users (item 225
  step 4). Tools: `tools/untried.py` (the count above), `tools/mwcc_try.py
  --timeout SEC` (a compile that hangs is one TIMEOUT line; `pragma_variants.py
  --set all --timeout 60`). From-scratch candidates after items 226 / 228 / 230
  (asm rows): tu_0017DAE0 (12 functions, 0x3510), tu_0034A6A0 / tu_0034B300 /
  tu_0034CB00 (16, mostly VU0, between tu_003498E0.c and tu_0034D1E0.c),
  tu_001D34B0 (8, 0x1DD0), tu_00337D30 (4, 0x1EE0), tu_001B2E80 (6, 5 VU0, before
  Bullet.c), tu_00221B50 (12), tu_0019BA20 (10), tu_0014FF00 (17), tu_0015FFD0
  (11), tu_00210B60 (11), tu_0030B0B0 (14 font / text wrappers before
  tu_0030BFF0.c), tu_002691D0 (2 functions, 0xFE0), tu_0028AFD0 (2 large
  functions after item 228's rows), tu_00164C10 (4), tu_00245B50 and tu_00248460.
