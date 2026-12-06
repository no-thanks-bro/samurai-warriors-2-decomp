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

Last checkpoint: after batch 96 (2026-12-06; batches 93–96 are in `git log`). **Stopped
there on the user's request — nothing is running.** First when the user says "continue":
launch 97 and 98 together.
Next free batch number: **103**.

---

## Real-build lane

### [x] 97 | real build | apply the register study's fixes, its next candidates, parked functions with a lead

1. Apply the fix files of batch 96 (`staging/fixes/`, table in `docs/notes/batch96.md`
   "Fix files"; re-run each file's check command first). Four are MATCH — StateShop
   0x2E0BD0 (0xC60), Stage 0x194420 (0x160), ScenePreBattle 0x2DAAA0 (0x260), SeManager
   0x245560 (0x1B0): apply each as its head says (`tools/apply_variant.py <unit> <fix
   file> fix`), delete its parked file and comment. Two are NOT A MATCH — StatePreBattle
   0x231C50 (96.2%), cmnparts 0x1AF990 (83.2%): they replace the `//== best` version of
   their parked files. Expected: +4 functions, +4,560 bytes.
2. Guide §6: the block "Register numbering: declaration order and later webs (batch 96)"
   with the recipe for a swapped pair, and the qualifiers its "For the next review" lists
   (batch 84's block, "Declaration order of locals", batch 91's block; batch 91's note
   "declaration order of i changed nothing" is wrong).
3. Tools (small): `tools/verify.sh staging/X.c` must not fail with "No functions" on a
   staging file whose functions are all parked (`docs/notes/batch94.md` "For the next
   review"); move `scratch_web/regs.py` and `scratch_web/classify.py` (batch 96's notes,
   "Scratch tools") into `tools/` with a usage line each — skip this if `scratch_web/`
   is gone.
4. Parked functions that now have a tested rule or a concrete lead — as budget allows,
   in this order, **at most 4 runs each**:
   - the rule's next candidates (`docs/notes/batch96.md` "Other parked functions with a
     register-only diff"): tu_00332E20 0x335220 (0x150, s0 / s2), RelayCamera 0x343800
     (0x1A0, s6 / s7 and two `or` operand orders), Stage 0x194F50 (0x1E0, t0 / t2);
   - StatePreBattle 0x231C50 (0x410): the two copy-back ideas of batch 96's "Residuals"
     (one run);
   - StatePostBattle 0x22BEA0 (0x540): the enum-typed 0 / 1 index of guide §6 "StgAmbient
     0x21FE00" (batch 93 named it as the likely fix, not tried);
   - the three functions batch 94 parked, each with an untried lead in
     `docs/notes/batch94.md` "Parked functions": font 0x146370 (0x40), font 0x1471D0
     (0x2F0), tu_0021DBE0 0x21DBE0 (0x3F0, 97.6%);
   - MiniMap 0x21CC70 (0xDE0, parked 60.2%: only the registers differ — after the first
     call of func_00191070 the original never uses `v0` as a temporary;
     `docs/notes/batch95.md`): one look with batch 96's rule, at most 3 runs; if nothing
     moves, write into the notes what the `v0` gap looks like (a study candidate).
5. Then, as templates, the asm functions of C units that keep a constant-init loop guard
   (list in `docs/notes/batch90.md` "Other functions with the same loop shape"; sizes
   from `config/functions.csv`): sc_ctrl 0x187F60; Field 0x18CF00, 0x18DE30; tu_00196E60
   0x197070; tu_00236970 0x2374F0, 0x238780; tu_00304880 0x304AB0 — smallest first.

Do NOT touch `staging/tu_00257480.c` (batch 98 is writing it).
Commit: `tools/commit_batch.sh build 97 "<what>" staging/fixes`.

### [ ] 99 | real build | promote tu_00257480, font's five glyph draws, large functions

Needs: 97 and 98 ticked.

1. Promote `staging/tu_00257480.c` with `tools/promote.py`, following the promotion list
   of `docs/notes/batch98.md`. Decision (main session): if batch 98 corrected the unit's
   boundary (for example took in tu_00258A10 / tu_00258DC0), use its corrected
   `config/file_map.csv` rows; the sha1 gate is the judge — fall back to the file map's
   narrower rows if the build does not match, and say so in the notes. Copy its idioms
   into guide §6.
2. font.c's five glyph draws, as templates (`docs/notes/batch94.md` "What remains": all
   five have the same shape — a FontCtx with rec, code, x, y, w, h, pri, col[4], n; they
   use D_0047C0A0 and D_00361EA0): 0x144830 (0x400) first, then its siblings from its
   file: 0x144C30 (0x430), 0x144340 (0x4F0), 0x145C30 (0x6A0), 0x145060 (0xBD0).
3. As budget allows: StateShop 0x2DD770 (0xD40, 88 calls), SceneCharaSel 0x2AC6E0
   (0xE40, VU0, 10 calls; func_002A76E0 with batch 81's prototype), ScenePreBattle
   0x2D3850 (0x10A0, VU0; it has the matrix copy from a `.data` template, the shape that
   is not solved — if that copy is the only miss after 4 runs, park it with that note).

A large function that is still below 70% after 3 runs is parked there (batch 95: two
VU0 functions of MiniMap took 6 runs each and ended at 60%).
Do NOT touch `staging/tu_00234E40.c` (batch 100 is writing it).
Commit: `tools/commit_batch.sh build 99 "<what>" staging/tu_00257480.c`
(add `staging/nonmatching/tu_00257480` if the unit has parked files).

**CHECKPOINT after 99 and 100 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 101 | real build | promote tu_00234E40, large functions of open units

Needs: 99 and 100 ticked.

1. Promote `staging/tu_00234E40.c` with `tools/promote.py`, following the promotion list
   of `docs/notes/batch100.md` (a corrected boundary: the same decision as in item 99).
   Copy its idioms into guide §6.
2. As templates, as budget allows: what item 99 did not reach of its lists; then
   SceneCharaSel 0x2A9410 (0x8A0, FPU); ScenePreBattle 0x2D0070 (0x900), 0x2D0970
   (0xA70), 0x2CDBF0 (0x1290) (`docs/notes/batch67.md`). The 70%-after-3-runs rule of
   item 99 applies.

Batch 102 (study) works on scratch copies; nothing of it is in your paths.
Commit: `tools/commit_batch.sh build 101 "<what>" staging/tu_00234E40.c`
(add `staging/nonmatching/tu_00234E40` if the unit has parked files).

---

## Harness-only lane

### [ ] 98 | harness-only | tu_00257480 from scratch (staging)

New file `staging/tu_00257480.c` for the unit after ItemModel: text 0x257480–0x258A10,
11 functions (0x257480 0xA0, 0x257520 0x70, 0x257590 0xC0, 0x257650 0x2F0, 0x257940
0x110, 0x257A50 0xB20, 0x258570 0x1A0, 0x258710 0x50, 0x258760 0x160, 0x2588C0 0x80,
0x258940 0xD0; `grep -n tu_00257480 config/file_map.csv`: `.data` 0x36C6C0–0x36C708,
rodata 0x389D80–0x38AD40, `.sbss` 0x39C6D4–0x39C6F0, `.bss` 0x5A42E0–0x5A4F60). The file
map's confidence is low: check the boundary first as `docs/agent_brief.md` §5 says — the
next units tu_00258A10 (3 functions, to 0x258DC0) and tu_00258DC0 (4 functions, to
0x2591D0) are tiny and may be part of it; if they are, take them in and say so. Batch 92
confirmed the start (ItemModel ends at 0x257480, `docs/notes/batch92.md` "Unit
boundary"; ItemModel is in the build since batch 93 — `src/ItemModel.c`). func_00257650
has the matrix copy from a `.data` template (the shape that is not solved,
`docs/notes/batch68.md` / `batch69.md`): if that copy is the only miss after 4 runs, park
it with that note. Run `tools/loop_guards.py --unit tu_00257480` first. All small
functions "draft all, compile once", then 0x257A50 as a template.

Notes → `docs/notes/batch98.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 98 "<what>" staging/tu_00257480.c`.

### [ ] 100 | harness-only | tu_00234E40 from scratch (staging)

New file `staging/tu_00234E40.c` for the unit between StatePreBattle and tu_00236970
(both are C units — look in `src/StatePreBattle.c`, `src/tu_00236970.c` and their
headers for shared types, and check who calls whom): text 0x234E40–0x236970, 18
functions (0x234E40 0x80, 0x234EC0 0xC0, 0x234F80 0x80, 0x235000 0xA0, 0x2350A0 0x280,
0x235320 0x210, 0x235530 0x140, 0x235670 0x330, 0x2359A0 0x1D0, 0x235B70 0x90, 0x235C00
0x60, 0x235C60 0x1B0, 0x235E10 0x50, 0x235E60 0x4C0, 0x236320 0x240, 0x236560 0x3E0,
0x236940 0x10, 0x236950 0x20; `grep -n tu_00234E40 config/file_map.csv`: `.data`
0x369FD0–0x36A7F0, `.sdata` 0x39C104–0x39C110, `.sbss` 0x39C688–0x39C698, `.bss`
0x598CA0–0x5990E0; no rodata row — find its literals with `tools/rodata_range.py`).
The file map's confidence is medium: check both ends first as `docs/agent_brief.md` §5
says. Run `tools/loop_guards.py --unit tu_00234E40` first. All small functions "draft
all, compile once", then 0x235E60 (0x4C0) as a template.

Notes → `docs/notes/batch100.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 100 "<what>" staging/tu_00234E40.c`.

**CHECKPOINT after 99 and 100 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 102 | harness-only | study: header prototypes and the order of a caller's argument loads

A study (about 25 harness runs plus small `tools/od.sh` compiles; scratch in
`scratch_args/`; copy the member files and `include/*.h` there first — batch 101 edits
`src/SceneCharaSel.c`, `src/ScenePreBattle.c` and headers while you work). Batch 87's
result (guide §6 "Batch 87"): **the prototype a caller sees decides the order in which
it loads the call's arguments** — an `(int)` cast of a pointer argument is evaluated
before the plain arguments; a `u8` parameter moves a pass-through byte. Batch 93 added:
an asm callee can take more arguments than its C callers pass (func_0021EB30 reads
`a1`; `docs/notes/batch93.md`).

Step 1, in miniature with `tools/od.sh`: which parameter types and argument spellings
change the load order (pointer vs int, an `(int)` cast at the call, u8 / s16 / enum
parameters, a K&R declaration against a prototype, a struct member against a local, a
float between ints). Step 2: a scan — the C call sites that pass `(int)`-cast pointers,
and the parked callers whose diff is the order of argument loads
(`tools/scan_parked.py`; SceneCharaSel 0x2AF680 (0x190) is one: "a call's argument
order"); for each, read the callee's entry code to see its real parameter types. Step 3:
one `--variants` run per member with the corrected prototype, at most 4 runs per member.
A prototype in a shared header is changed only in your scratch copy; say in the notes
which header line the real-build agent should change and which units it must re-check
(`tools/harness_all.py`, `tools/check_parked.sh`).

Result: fix files `staging/fixes/<Unit>__func_XXXXXXXX.c` for what matches (an attempt
that only improves goes there too, marked NOT A MATCH). Notes →
`docs/notes/batch102.md`: the rule (or the list of what does not matter), the prototype
changes, members solved, residuals.
Commit: `tools/commit_batch.sh study 102 "<what>" staging/fixes` (leave `staging/fixes`
out if there is no fix file).

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

- At most two promotions per real-build batch.
- From batches 93–96: MiniMap 0x218550 (0x6C0, VU0, parked 60.9% — leads in its parked
  file: int return of func_00191070, a helper that takes the map pointer for the draw,
  the level byte in a form MWCC does not CSE) and 0x21CC70 (0xDE0, parked 60.2%, queue
  item 97 takes one look); StateShop 0x2E3720 (88.4%: batch 96's rule does not reach it —
  its swap is in hoisted compiler values of one loop preheader; idea: write the preheader
  values as source variables in the original's order); cmnparts 0x1AF990 (83.2% with
  batch 96's fix file; untried: make the code's web later so fn stays one web); the
  register-only parked functions batch 96 listed and item 97 does not take (StgTexture
  0x1FCB90, tu_00151020 0x152B30, Bullet 0x1B4B70, ModelSugo6 0x2E64B0, sc_ctrl
  0x18B130, StatePreBattle 0x233120 — temps, batch 84's recipe rather than batch 96's);
  header candidates: `D_004E3070` (MiniMap.c local extern, cmnparts' CpTex member),
  `SHOP_INFO2B` / `ShopGsOff` (StateShop.c only).
- Study candidate: **"shifted by one register" — MWCC skips `v0` as a temporary after a
  call** (MiniMap 0x21CC70, `docs/notes/batch95.md`); look for the same gap in other
  parked large functions first (`tools/scan_parked.py`), a study only with 3+ members.
- From batches 89–92: MiniMap 0x2191D0 (parked 93.6%: the order of one scissor word's
  terms; the volatile pins of 0x219F60 may stand for a spelling not yet found);
  `D_005C5418` is declared locally in StatePreBattle.c and StatePostBattle.c (a header
  candidate); the file map's `.data` row of ItemModel should end at 0x36C630 (D_0036C630
  is read only by tu_001B2E80) — correct it when that data moves into C; Field 0x18E410
  (parked 95.3%, prologue scheduling only) and StateShop 0x2DEA60 (parked 92.8%, a `b`
  with a filled delay slot + colouring); units not yet in C that keep a loop guard are
  listed in `docs/notes/batch90.md` (0x30BFF0 of tu_0030BFF0 is matched there in a
  minimal file).
- A from-scratch unit followed by its promotion in the next real-build batch is the
  best-paying pattern (batches 78 → 81, 82 → 83, 86 → 87: 55 functions, each promoted
  without a code change). Every named unit is open now; the next ones are unnamed
  `tu_*` units — prefer units next to a finished one (same family, shared types).
  Unopened units next to a C unit, 6+ functions (2026-12-06): tu_001DB650 (31 functions,
  0x2360, after StateBattle) and tu_001D5740 (20, 0x2D30, before it); tu_002488C0 (20,
  0x1A00, after sc_sysmsg); tu_00143B80 (14, 0x7C0, before font); tu_0029D080 (13, 0xA50,
  PartsSugo6 / SceneTitle); tu_00221B50 (12, 0x1720, before im_main; has the matrix
  template trap 0x221C40); tu_0015FFD0 (11, 0x1140, StateInitialize); tu_002EC250 (16,
  0x990, after FlagModel); tu_00342260 (15, 0x14B0) / tu_00343F40 (24, 0x2B90) around
  RelayCamera; tu_002DC670 (8, 0xD20, before StateShop); tu_002AF810 (7, 0xBB0,
  SceneCharaSel / SceneStageSel); the tiny tu_00217CC0 / tu_00217F50 (2 + 2 functions)
  before MiniMap.
- MiniMap's remainder (20 of 25 are C after batch 95): 0x21A820 (parked 97.5%) and its
  sibling 0x21ABF0 (0x410) share one FPU-colouring block — solve it once for both;
  0x2191D0, 0x218550 and 0x21CC70 are parked (above).
- StgAmbient's remainder (0x21FE00 matches since batch 93): 0x21EB30 (0xA20, the matrix-template trap);
  parked 0x21F9B0 (99.6%, one `mtc1` before a store instead of after), 0x2210F0 (96.2%,
  the filled `b` delay slot). 0x220860 matches since batch 91.
- Large functions of open units, as templates (good real-build filler): StatePostBattle
  0x22DAF0 (0x1AD0, the update, three jump tables — last); SceneCharaSel 0x2A9410
  (0x8A0, FPU); ScenePreBattle 0x2CDBF0, 0x2D0070, 0x2D0970, then the very large ones
  (`docs/notes/batch67.md`); tu_00147B30 0x14EAC0 (0x9D0, VU0 / FPU, has the vector
  template copy).
- VU0 functions beyond items 89 / 93 (ordinary large-function work since batch 80):
  SceneStageSel 0x2B1D00 (0x1290) / 0x2B2F90 (0x14D0) (both call func_002A76E0),
  ScenePreBattle 0x2D5580, SceneTitle's group starting with 0x2A7270 (0x29DE40,
  0x29E680, 0x29ECB0, 0x29F470, 0x2A11B0, 0x2A1970), MotionManager's 11 large ones.
- The colouring rule of batch 84, parked functions its notes name as the same class and
  nobody tried: Bullet 0x1B4B70, Stage 0x1941E0, StateConfig 0x1EB700 (stores with
  swapped base registers), StgTexture 0x1FE330 (FPU `min.s`), tu_00332E20 0x335830 (FPU
  `msub`). A retry needs a test first that shows the rule on that function.
- Parked, open subclasses (do not retry without a new idea): the value to rank first
  feeds the block's own branch (StatePreBattle 0x233120 — batch 87's `bne` operand /
  evaluation-order result in guide §6 "Batch 87" is an untried idea for it); a constant
  assignment in the switch block (StateTreasures 0x1EED10, 99.5%); a preset flag
  (StgTexture 0x1FCB90); StateShop 0x2E3720 (88.4%, a cyclic shift of five t-registers
  in a loop preheader) / 0x2DF380 (69.9%) / 0x2DF5C0 (76.4% with func_002DEA30 static) /
  0x2E18F0 (91.4%); SceneCharaSel 0x2AABA0 (97.7%: the original keeps the u16 index in
  an s-register and recomputes the table slot after a call) / 0x2AD970 (load after a
  branch); ScenePreBattle 0x2D9EA0 / 0x2CF4C0 / 0x2D1A40 (register pressure
  across the block); StatePostBattle 0x22BD20 (CSE of a duplicated division);
  tu_001E2F60 0x1E3580; RelayCamera 0x343710 / 0x343800, ModelSugo6 0x2E64B0, Field
  0x18D840; Stage 0x191570; SceneStageSel 0x2B5960 (63.8%, structure).
- cmnparts: 0x1AFF60 reaches 97.5% when func_001AF990's float parameters sit between its
  ints (batch 79; not applied because func_001AF990 is asm, parked 67.6%). When
  func_001AF990 is matched, use that parameter order there and in both callers.
- `= {0}` clear loop (batch 80; PartsSugo6 0x29B0B0 matched with it in batch 83): the
  same loop is in PartsSugo6 0x29967C and tu_00332E20 0x33603C.
- Template double copy, more members (`docs/notes/batch68.md`, `batch69.md`): the matrix
  shape — ScenePreBattle 0x2D48F0 (72.7%, third copy open), 0x2D3850, tu_002BBF00
  0x2C04C0, StgAmbient 0x21EB30 — a small second study; five hits in asm-only units
  (tu_00208EC0 0x2096E0, tu_00221B50 0x221C40, tu_00257480 0x257650, tu_0034B300
  0x34B680, tu_00352ED0 0x353990).
- SceneMugenSel is complete; optional: "%4d" / "%2d" (0x398E18 / 0x398E20) from C with
  the range 0x398E18–0x398E70 (`docs/notes/batch71.md`).
- Older units: PartsSugo6's remaining 21 (`docs/notes/batch55.md`), cmnparts' remainder,
  ModelSugo6's last 4, effect's remainder, sc_ctrl's last 32 (incl. 0x1851C0),
  tu_002BBF00's 0x2BCC40 / 0x2BD0F0 / 0x2C1570, Field, StgTexture 8, tu_00332E20,
  SceneTitle's LZ family / 0x2A9360.
- More study candidates for a harness-only slot: the matrix triple copy; "argument left
  in a register" prototypes in older units (batch 71 found sc_ctrl's `func_00183090`
  declared with one parameter instead of two); the reread of `D_004E2F70` (a `GameState`
  member at 0x44C0 — sc_ctrl 0x18AAF0 is parked on it); functions that should be
  `static` (batches 81 and 83: three callers matched only once their same-unit callee
  was static C — scan the C units for global functions with no caller outside the unit
  and no address in a table, and check their parked callers); `lui; sw; mtc1` vs
  `lui; mtc1; sw` (StgAmbient 0x21F9B0, if a second function shows it).
- Small chores: the file map's `.bss` boundary SceneTitle / SceneCharaSel is wrong by
  0xF8 (the work block starts at 0x5C1B00, batch 70) — correct `config/file_map.csv`
  when one of the two units next defines data; rewrite each parked file's score line
  from `tools/check_parked.sh` (several headers differ from the measured score, batches
  79 and 84); `tools/local_protos.py` for the next header clean-up (e.g. `func_001B4EF0`
  declared in five C files with five types; the inlines `mode_req` / `mode_step` /
  `spo_dd` exist in StateBattle, StatePreBattle, StatePostBattle, StateTreasures and
  Field — one copy in types.h; the table externs Field.c and MiniMap.c share); other
  units' views of MiniMap's work block (sc_ctrl ScMap / ScMapBuf, ScenePreBattle
  PbRec290, StatePreBattle SpbPlF) could share `MnMap` through MiniMap.h; StateConfig's
  `D_00582990` is probably StateTreasures' `TrList` shape; `ShopBits` in types.h carries
  StateShop's name (cosmetic).
