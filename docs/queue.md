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

Last checkpoint: after batch 92 (2026-12-05; batches 89–92 are in `git log`). **Stopped
there on the user's request — nothing is running.** First when the user says "continue":
launch 93 and 94 together.
Next free batch number: **99**.

---

## Real-build lane

### [x] 93 | real build | promote ItemModel, two tool chores, large functions with a kept loop guard

1. `staging/ItemModel.c` → `src/ItemModel.c` with `tools/promote.py`, following the
   promotion list of `docs/notes/batch92.md` (all 19 functions match, nothing parked; row
   `ItemModel,c,0x254C10-0x257480,0x389D10-0x389D80,,`; linkage as its item 4 —
   func_00254FD0 stays global; `.data` / `.sbss` / `.bss` stay extern). Decision (main
   session) for its type conflicts (item 6: func_002EB0E0, func_003525B0, func_001FA780,
   D_004F5940): keep the local declarations; a shared one only if `tools/harness_all.py`
   + `tools/check_parked.sh` stay the same with it. Copy its idioms into guide §6,
   with the line of its "For the next review": a function that only its unit calls is not
   automatically `static`. Expected: +19 functions, +10,352 bytes, 67 C units.
2. Tools (both small, `docs/notes/batch91.md` "For the next review"):
   `tools/apply_variant.py` gets a mode that takes only the function from a fix file (not
   its head of comments and typedefs); `tools/loop_guards.py` must also find a guard
   whose `beqz` is more than 8 instructions after the `slti` (it misses 0x2E0BD0's).
3. As templates, in this order, as budget allows:
   - StateShop 0x2E2980 (0xC70): `docs/notes/batch91.md` "Part 2" describes its structure
     and what the parked sibling 0x2E0BD0 taught (enum main counter, init statements on
     the shift loops, a dedicated local per loop). At most 8 runs.
   - StgAmbient 0x21FE00 (0x9E0): two constant-init guards — enum counters (guide §6
     "Loop pragmas as plain C").
   - MiniMap 0x21B470 (0xAF0, sibling of the matched 0x21B220 — start from its loops).
   - MiniMap 0x218550 (0x6C0, VU0).

Do NOT retry StateShop 0x2E0BD0 (parked 97.2%; batch 96 studies its class). Do NOT touch
`staging/font.c` / `staging/tu_0021D*.c` (batch 94 is writing them).
Commit: `tools/commit_batch.sh build 93 "<what>" staging/ItemModel.c`.

### [ ] 95 | real build | promote font and the two small units, large functions

Needs: 93 and 94 ticked.

1. Promote what batch 94 wrote (`docs/notes/batch94.md`, one promotion list per unit):
   `staging/font.c` (10 functions match, 2 parked, 5 large draws stay asm), then
   `staging/tu_0021DBE0.c` (6 match, func_0021DBE0 parked 97.6%). Copy their idioms into
   guide §6.
   Decision (main session) on batch 94's two boundary corrections — both confirmed, the
   neighbours are plain asm units; use the corrected `config/file_map.csv` rows of its
   notes ("Unit boundary"): **font.c = 0x144340–0x147B20** (tu_00144340's six glyph draws
   are in font.c's draw table D_00376CE0; 17 functions; `.bss` rows tu_00143B80
   0x47C080–0x47C0A0 / font.c 0x47C0A0–0x47C0D0) and **tu_0021DBE0 = 0x21DBE0–0x21E350**
   (tu_0021DFD0 merged into it, 7 functions, the `.sbss` row 0x39C618–0x39C628 goes to
   tu_0021DBE0; there is no `staging/tu_0021DFD0.c`). The sha1 gate is the judge: if the
   build does not match with a widened row, fall back to the file map's narrower rows for
   that unit (batch 94's notes say the tu_0021DBE0 file splits with no code change) and
   say so in the notes.
2. As templates, as budget allows: what item 93 did not reach of its list; then MiniMap
   0x21CC70 (0xDE0, the update with 14 calls), SceneCharaSel 0x2AC6E0 (0xE40, VU0, 10
   calls; func_002A76E0 with batch 81's prototype), StateShop 0x2DD770 (0xD40, 88 calls),
   ScenePreBattle 0x2D3850 (0x10A0, VU0; it has the matrix copy from a `.data` template,
   the shape that is not solved — if that copy is the only miss after 4 runs, park it
   with that note).

Batch 96 (study) works on scratch copies of StateShop / Stage / StatePreBattle / cmnparts
functions; nothing of it is in your paths.
Commit: `tools/commit_batch.sh build 95 "<what>" staging/font.c staging/tu_0021DBE0.c`
(add `staging/nonmatching/<Unit>` for each of the units that has parked files).

**CHECKPOINT after 95 and 96 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 97 | real build | apply the register study's fixes, large functions of open units

Needs: 95 and 96 ticked.

1. Apply the fix files of batch 96 (`staging/fixes/*.c`, if any; `docs/notes/batch96.md`;
   re-run each fix file's check command first); put its rule into guide §6.
2. The asm functions of C units that keep a constant-init loop guard (enum counter, rule
   (A); list in `docs/notes/batch90.md` "Other functions with the same loop shape";
   sizes from `config/functions.csv`): sc_ctrl 0x187F60; Field 0x18CF00, 0x18DE30;
   tu_00196E60 0x197070; tu_00236970 0x2374F0, 0x238780; tu_00304880 0x304AB0 — smallest
   first, as templates, as budget allows.

Do NOT touch `staging/tu_00257480.c` (batch 98 is writing it).
Commit: `tools/commit_batch.sh build 97 "<what>" staging/fixes` (leave `staging/fixes`
out if no fix file was applied).

---

## Harness-only lane

### [x] 94 | harness-only | font from scratch (staging), then the two units after MiniMap

Small units in one batch (one staging file per unit; verify each with
`tools/verify.sh staging/<Unit>.c`):

1. `staging/font.c` for the unit font.c: text 0x146310–0x147B20, 11 functions
   (`grep -n "font\.c" config/file_map.csv`: `.data` 0x361E40–0x362D30, rodata
   0x376CE0–0x376D50, `.bss` 0x47C0BC–0x47C0D0; the file map's confidence is low and
   Sony library code is near — check the boundary first, and check that the functions
   are MWCC code (`docs/decomp_guide.md` says how to tell GCC library code).
   `func_001475B0` of this range is declared in several C units, once with different
   types (MovieTelop — `docs/notes/batch55.md`): use the callee's entry code to decide.
2. `staging/tu_0021DBE0.c` (0x21DBE0–0x21DFD0, 1 function: the direction tables
   D_003772E0 / D_00377300, called by Field.c; it keeps a constant-init loop guard —
   enum counter, guide §6 "Loop pragmas as plain C") and `staging/tu_0021DFD0.c`
   (0x21DFD0–0x21E350, 6 functions) — the two units between MiniMap and StgAmbient.
   Check first whether they are really two units or one (shared data, who calls whom);
   if one, write one file and say so in the notes.

Notes → `docs/notes/batch94.md` with one promotion list per unit.
Commit: `tools/commit_batch.sh staging 94 "<what>" staging/font.c staging/tu_0021DBE0.c staging/tu_0021DFD0.c`.

### [ ] 96 | harness-only | study: which value gets which s-register

A study (about 30 harness runs plus small `tools/od.sh` compiles; scratch in
`scratch_web/`; copy the member files and `include/*.h` there first — batch 95 edits
`src/StateShop.c`, `src/MiniMap.c`, `src/SceneCharaSel.c`, `src/ScenePreBattle.c` while
you work). The largest class of parked functions is "the right code with two registers
swapped, no call involved". Batch 91 found one cause on StateShop 0x2E0BD0: **a variable
reused by several loops gets a later register web (coloured first, lower register) than a
variable used in one place only** — a dedicated local fixed a rotated k / pointer / sum
there (guide §6 "Loop unrolling and register webs (batch 91)"; batch 84's colouring rule
is in guide §6 too, `docs/notes/batch84.md`).

Members:
- StateShop 0x2E0BD0 (0xC60, parked 97.2%, `nonmatching/StateShop/func_002E0BD0.c`): the
  main loop's enum counter i (s4 in the original) and the shift counter m (s5) are
  swapped; `docs/notes/batch91.md` "Part 2" lists what was tried.
- Stage 0x194420 (92.0%) and StatePreBattle 0x231C50 (0x410, 92.7%): a loop counter
  against a compiler-made pointer IV, registers swapped (`docs/notes/batch84.md`; batch
  90 showed they are not the loop-guard class).
- StateShop 0x2E3720 (88.4%, a cyclic shift of five t-registers in a loop preheader).
- cmnparts 0x1AF990 (67.6%; it blocks 0x1AFF60 and 0x1B0150) — only if step 1 gives a
  rule that fits its diff.

The question: **what decides the order in which MWCC gives registers to the values of a
function**, and which source spelling moves one value earlier or later? Step 1, in
miniature with `tools/od.sh`: candidates — how often and in how many loops a variable is
reused, one variable split into two (and two merged into one), declaration order, order
of first use, loop depth, length of the live range, parameter vs local, enum vs int vs
u8, a value that is also used after the loop, a pointer the compiler makes itself
against one written in the source. Step 2: one `--variants` run per member with what
step 1 found, at most 5 runs per member.

Result: fix files `staging/fixes/<Unit>__func_XXXXXXXX.c` for what matches (a parked
attempt that only improves goes there too, marked NOT A MATCH). Notes →
`docs/notes/batch96.md`: the rule (or the list of what does not matter), members solved,
residuals, and which other parked functions (`tools/check_parked.sh`,
`tools/scan_parked.py`) show the same swap.
Commit: `tools/commit_batch.sh study 96 "<what>" staging/fixes` (leave `staging/fixes`
out if there is no fix file).

**CHECKPOINT after 95 and 96 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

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
boundary"). func_00257650 has the matrix copy from a `.data` template (the shape that is
not solved, `docs/notes/batch68.md` / `batch69.md`): if that copy is the only miss after
4 runs, park it with that note. Run `tools/loop_guards.py --unit tu_00257480` first.
All small functions "draft all, compile once", then 0x257A50 as a template.

Notes → `docs/notes/batch98.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 98 "<what>" staging/tu_00257480.c`.

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

- Promote tu_00257480 (after 98) in batch 99. At most two promotions per real-build batch.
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
  without a code change). Named units are running out (after ItemModel and font none is
  left unopened): the next ones are unnamed `tu_*` units — prefer units next to a
  finished one (same family, shared types), e.g. tu_00217F50 / tu_00217CC0 / tu_002179F0
  before MiniMap, tu_0021DFD0 before StgAmbient, tu_0016B970 / tu_0016E9E0 around Weapon,
  tu_00257480 after ItemModel.
- Study candidate (batch 87's result): **header prototypes decide the order in which a
  caller loads its arguments** — an `(int)` cast of a pointer argument is evaluated
  before the plain arguments; a `u8` parameter moves a pass-through byte. Scan the C call
  sites that pass `(int)`-cast pointers and the parked callers with scrambled argument
  loads (SceneCharaSel 0x2AF680 is one: "a call's argument order"); fix the prototypes
  in the owners' headers. A scan + about 20 runs.
- MiniMap's remainder after items 89 / 91 / 93: 0x21A820 (parked 97.5%) and its sibling
  0x21ABF0 (0x410) share one FPU-colouring block — solve it once for both.
- StgAmbient's remainder after item 93: 0x21EB30 (0xA20, the matrix-template trap);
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
  branch); ScenePreBattle 0x2D9EA0 / 0x2DAAA0 / 0x2CF4C0 / 0x2D1A40 (register pressure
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
