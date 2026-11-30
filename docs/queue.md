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

Last checkpoint: after batch 84 (2026-11-30; batches 81–84 are in `git log`).
Next: 85 and 86 together, then 87 / 88, then the checkpoint.
Next free batch number: **91**.

---

## Real-build lane

### [x] 85 | real build | apply the colouring study's fixes, SceneCharaSel's phase switch, two VU0 functions

1. Apply the four fix files of batch 84 (`staging/fixes/*.c`; `docs/notes/batch84.md`
   "Fix files"): StatePostBattle 0x22BE00, ObjAction 0x2BB4A0, MotionManager 0x178240,
   ScenePreBattle 0x2D6CB0. Batch 83 edited StatePostBattle.c and ScenePreBattle.c after
   the fixes were written: re-run each fix file's check command before applying it.
   Delete each fix file and the parked attempt it replaces. Guide §6: a new block
   "Register colour of two live values (batch 84)" from the notes' rule section, a
   cross-reference from "Scheduling order of independent chains", and a qualifier on the
   line "declared first = higher s-register" in "Register assignment and order" (it held
   in no test of batch 84; what counts is the definition order — batch 83's "local
   declared last" result on 0x2AABA0 is the same thing). Write the two-line change of
   batch 84 into `nonmatching/tu_00151020/func_00152B30.c` (94.8% → 96.7%). Copy
   `scratch_colour/win.py` to `tools/` with a usage line if it still exists (else write
   it from the notes' description).
2. SceneCharaSel 0x2ADEE0 (0x1440, the phase switch, 21 cases). Batch 83 prepared it:
   the `tools/case_stores.py` command and the control flow are in `docs/notes/batch83.md`
   "What remains". Template; the "order of each case's last nonzero store" rule
   (batch 73). This is the main item of the batch — give it its full cap.
3. VU0 functions, as templates, as budget allows (the rules are in the brief §5):
   SceneCharaSel 0x2A9CB0 (0x7C0), SceneStageSel 0x2B1360 (0x9A0).

Do NOT touch `staging/MiniMap.c` (batch 86 is writing it).
Commit: `tools/commit_batch.sh build 85 "<what>" staging/fixes`.
Expected: +4 functions from part 1.

### [ ] 87 | real build | promote MiniMap, ScenePreBattle's unblocked pair, VU0 functions

Needs: 85 and 86 ticked.

1. `staging/MiniMap.c` → `src/MiniMap.c` with `tools/promote.py`, following the promotion
   list of `docs/notes/batch86.md` (18 of 25 functions match; func_0021A820 parked, do
   not retry it). Copy its idioms into guide §6.
   Decision (main session), unit boundary: **confirmed — the unit row is
   `MiniMap,c,0x218550-0x21DBE0,0x37BD78-0x37BD90,,`** as the promotion list says (the
   functions at both ends use the map objects; the file map was too narrow). It replaces
   the asm units tu_00218550 and tu_0021DAA0 and takes func_0021DBB0 from tu_0021DBB0;
   func_0021DBE0 stays a unit of its own. Correct `config/file_map.csv` as the notes'
   point 6 says. The sha1 gate is the judge: if the build does not match with this row
   and the cause is the boundary, fall back to the notes' narrower alternative and say so.
   Decision (main session), `D_004C7844` / `D_004E2FA8` (types.h declares them unsized,
   MiniMap needs them sized): first make both sized in types.h — take each size from the
   distance to the next symbol in the data layout, or the notes' `[4]` if that is not
   clear — and run `tools/harness_all.py` + `tools/check_parked.sh`. If every unit and
   every parked score stays the same, that is the declaration and MiniMap.c's rename
   around `#include "types.h"` goes away. If any unit changes, types.h stays as it is
   and MiniMap.c keeps the rename (with a comment saying why).
   `func_0021DA50`: give it the `f32 dt` prototype in a new `include/MiniMap.h` only if
   StateBattle's caller func_001D9300 still matches with it; else StateBattle keeps its
   local `void` declaration.
2. As templates, in this order, as budget allows:
   - ScenePreBattle 0x2D7E80 (calls `func_002D2CF0`, which is static C since batch 81 —
     the prerequisite is gone; its siblings 0x2D7320 / 0x2D78C0 are in the unit as models).
   - StatePreBattle 0x2345D0 (0x7E0; with it in C the unit's rodata range can grow to
     0x37C060–0x37C150 — check with `tools/rodata_range.py`).
   - VU0: StatePreBattle 0x22FB10 (0xCF0), SceneCharaSel 0x2AC6E0 (0xE40; calls
     func_002A76E0 with the prototype batch 81 reordered).
   - ScenePreBattle 0x2D3850 (calls `func_002D2CF0` too; it also has the matrix copy from
     a `.data` template, the shape that is not solved — if that copy is the only miss
     after 4 runs, park it with that note).

Do NOT touch `staging/StgAmbient.c` (batch 88 is writing it).
Commit: `tools/commit_batch.sh build 87 "<what>" staging/MiniMap.c staging/nonmatching/MiniMap`.

**CHECKPOINT after 87 and 88 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 89 | real build | promote StgAmbient, StateShop's three untried large functions

Needs: 87 and 88 ticked.

1. `staging/StgAmbient.c` → `src/StgAmbient.c` with `tools/promote.py`, following the
   promotion list of `docs/notes/batch88.md`. Copy its idioms into guide §6.
2. As templates, as budget allows: StateShop 0x2E0BD0 (0xC60), 0x2E2980 (0xC70),
   0x2DD770 (0xD40) — never attempted; the unit's idioms are in guide §6 "StateShop
   (batch 79)" (direct member vs cast view per access, the two-definition `or`).

Commit: `tools/commit_batch.sh build 89 "<what>" staging/StgAmbient.c staging/nonmatching/StgAmbient`.

---

## Harness-only lane

### [x] 86 | harness-only | MiniMap from scratch (staging)

New file `staging/MiniMap.c` for the unit MiniMap.c: text 0x218C10–0x21DAA0, 21 functions
(`grep -n MiniMap config/file_map.csv`: `.data` 0x3697E0–0x369920, rodata
0x37BD6C–0x37BD90, `.bss` 0x58DDE8–0x58E0C0; the file map's confidence for the start is
low — check the first functions' callers and data before trusting the boundary). A new
family: decide the work-block types from all functions before drafting. All small
functions, "draft all, compile once", then the smallest large ones up to the cap
(templates). The unit has `.data`: keep it `extern` (data from C is only solved for
`.rodata`). Models: `src/Field.c`, `src/StateBattle.c` and the battle units in `src/` for
the map / unit records it reads.

Notes → `docs/notes/batch86.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 86 "<what>" staging/MiniMap.c`.

### [ ] 88 | harness-only | StgAmbient from scratch (staging)

New file `staging/StgAmbient.c` for the unit StgAmbient.c: text 0x21E350–0x221AA0, 23
functions (`grep -n StgAmbient config/file_map.csv`: `.data` 0x369920–0x369BA0, rodata
0x37BD90–0x37BE18, `.sdata` 0x39C0DC–0x39C0EC, `.sbss` 0x39C628–0x39C670, `.bss`
0x58E0C0–0x5906B0; the file map's confidence for both ends is low — check the first and
last functions' callers and data before trusting the boundary). A stage unit: models are
`src/StgTexture.c`, `src/Stage.c`, `src/Field.c`. Decide the work-block types from all
functions before drafting. All small functions, "draft all, compile once", then the
smallest large ones up to the cap (templates). `.data` / `.sdata` / `.sbss` / `.bss` stay
`extern`. Known trap: 0x21EB30 copies a matrix from a `.data` template (the three-copy
4 × 4 shape is not solved) — leave it for last and park it on sight if that copy is the
miss.

Notes → `docs/notes/batch88.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 88 "<what>" staging/StgAmbient.c`.

**CHECKPOINT after 87 and 88 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 90 | harness-only | study: loops MWCC does not reduce or fold the usual way

A study (about 30 harness runs plus small `tools/od.sh` compiles; scratch in
`scratch_loop/`). Four parked functions miss on the *shape of a loop*, not on spelling:

- StateShop 0x2DEA60 (0x920, 60.3%): two of its loops keep an unfolded constant-init
  guard (`daddu t6, zero, zero; slti at, t6, 0x28; beqz`) and are not strength-reduced,
  while the other loops of the same function are. `#pragma opt_strength_reduction off`
  reproduces the main loop exactly, but then nothing else is reduced
  (`docs/notes/batch79.md` "Open" lists what was tried in miniature).
- StatePreBattle 0x231C50 (0x410, 92.7%) and Stage 0x194420 (92.0%): a loop counter
  against a compiler-made pointer IV — registers swapped; init / increment orders and
  explicit pointers change nothing (`docs/notes/batch84.md`).
- StatePostBattle 0x22BEA0 (0x540, 43.4%): an 8×-unrolled shift loop that writes through
  one pointer IV and reads through another base (`docs/notes/batch83.md` "Parked").

Step 1, in miniature with `tools/od.sh`: what makes MWCC keep the guard and skip
strength reduction for one loop of a function — candidates: the counter's address taken
or the counter stored to memory somewhere, a `goto` / `continue` into the loop, the loop
written as `while (1)` with the test inside, a counter that is also used after the loop,
a second induction (two counters stepped together), a volatile read in the body, the
loop inside an inlined function, `#pragma` pairs placed around one function-level
inline. Step 2: one `--variants` run per member with what step 1 found, at most 5 runs
per member; work on scratch copies of the unit files.

Result: fix files `staging/fixes/<Unit>__func_XXXXXXXX.c` for what matches. Notes →
`docs/notes/batch90.md`: the rule (or the list of what does not matter), members solved,
residuals, and which other parked functions (`tools/check_parked.sh`,
`tools/scan_parked.py`) show the same loop shapes.
Commit: `tools/commit_batch.sh study 90 "<what>" staging/fixes` (leave `staging/fixes`
out if there is no fix file).

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

- MiniMap's remainder after the promotion (7 functions, 0x3540 bytes;
  `docs/notes/batch86.md` "What remains"): 0x219F60 (0x500) then 0x2191D0 (0x8D0) (both
  reuse `mn_xyz` / `MN_ST`), 0x21B470 (0xAF0, sibling of 0x21B220), 0x218550 (0x6C0,
  VU0), 0x21CC70 (0xDE0, the update); 0x21A820 (parked 97.5%) and its sibling 0x21ABF0
  (0x410) share one FPU-colouring block — solve it once for both.

- Named units not opened yet: ItemModel (19 functions, 0x254C10–0x257480; `.data`
  0x36C570–0x36C6C0, rodata 0x389D10–0x389D80, `.sbss` 0x39C6C0–0x39C6D4, `.bss`
  0x5A2210–0x5A42E0), font (11, 0x146310–0x147B20; `.data` 0x361E40–0x362D30, rodata
  0x376CE0–0x376D50, `.bss` 0x47C0BC–0x47C0D0); then the unnamed `tu_*` units. A
  from-scratch unit has been the best-paying harness item (batches 78, 82: 16 of 17 and
  22 of 23 functions, promoted without a change).
- Large functions of open units, as templates (good real-build filler): StatePostBattle
  0x22DAF0 (0x1AD0, the update, three jump tables — last); SceneCharaSel 0x2A9410
  (0x8A0, FPU); ScenePreBattle 0x2CDBF0, 0x2D0070, 0x2D0970, then the very large ones
  (`docs/notes/batch67.md`); tu_00147B30 0x14EAC0 (0x9D0, VU0 / FPU, has the vector
  template copy).
- VU0 functions beyond items 85 / 87 (ordinary large-function work since batch 80):
  SceneStageSel 0x2B1D00 (0x1290) / 0x2B2F90 (0x14D0) (both call func_002A76E0),
  ScenePreBattle 0x2D5580, SceneTitle's group starting with 0x2A7270 (0x29DE40,
  0x29E680, 0x29ECB0, 0x29F470, 0x2A11B0, 0x2A1970), MotionManager's 11 large ones.
- The colouring rule of batch 84, parked functions its notes name as the same class and
  nobody tried: Bullet 0x1B4B70, Stage 0x1941E0, StateConfig 0x1EB700 (stores with
  swapped base registers), StgTexture 0x1FE330 (FPU `min.s`), tu_00332E20 0x335830 (FPU
  `msub`). A retry needs a test first that shows the rule on that function.
- Parked, open subclasses (do not retry without a new idea): the value to rank first
  feeds the block's own branch (StatePreBattle 0x233120); a constant assignment in the
  switch block (StateTreasures 0x1EED10, 99.5%); a preset flag (StgTexture 0x1FCB90);
  StateShop 0x2E3720 (88.4%, a cyclic shift of five t-registers in a loop preheader) /
  0x2DF380 (69.9%) / 0x2DF5C0 (76.4% with func_002DEA30 static) / 0x2E18F0 (91.4%);
  SceneCharaSel 0x2AABA0 (97.7%: the original keeps the u16 index in an s-register and
  recomputes the table slot after a call) / 0x2AD970 (load after a branch) / 0x2AF680
  (a call's argument order, not colouring); ScenePreBattle 0x2D9EA0 / 0x2DAAA0 /
  0x2CF4C0 / 0x2D1A40 (register pressure across the block); StatePostBattle 0x22BD20
  (CSE of a duplicated division); tu_001E2F60 0x1E3580; RelayCamera 0x343710 / 0x343800,
  ModelSugo6 0x2E64B0, Field 0x18D840; Stage 0x191570; SceneStageSel 0x2B5960 (63.8%,
  structure).
- cmnparts: 0x1AFF60 reaches 97.5% when func_001AF990's float parameters sit between its
  ints (batch 79; not applied because func_001AF990 is asm, parked 67.6%). When
  func_001AF990 is matched, use that parameter order there and in both callers.
- `= {0}` clear loop (batch 80; PartsSugo6 0x29B0B0 matched with it in batch 83): the
  same loop is in PartsSugo6 0x29967C and tu_00332E20 0x33603C.
- Template double copy, more members (`docs/notes/batch68.md`, `batch69.md`): the matrix
  shape — ScenePreBattle 0x2D48F0 (72.7%, third copy open), 0x2D3850, tu_002BBF00
  0x2C04C0 — a small second study; six hits in asm-only units (StgAmbient 0x21EB30,
  tu_00208EC0 0x2096E0, tu_00221B50 0x221C40, tu_00257480 0x257650, tu_0034B300
  0x34B680, tu_00352ED0 0x353990).
- SceneMugenSel is complete; optional: "%4d" / "%2d" (0x398E18 / 0x398E20) from C with
  the range 0x398E18–0x398E70 (`docs/notes/batch71.md`).
- Older units: PartsSugo6's remaining 21 (`docs/notes/batch55.md`), cmnparts' remainder,
  ModelSugo6's last 4, effect's remainder, sc_ctrl's last 32 (incl. 0x1851C0),
  tu_002BBF00's 0x2BCC40 / 0x2BD0F0 / 0x2C1570, Field, StgTexture 8, tu_00332E20,
  SceneTitle's LZ family / 0x2A9360.
- Study candidates for a harness-only slot: the matrix triple copy; "argument left in a
  register" prototypes in older units (batch 71 found sc_ctrl's `func_00183090` declared
  with one parameter instead of two — scan for callers that set a1 / a2 before calling a
  function declared with fewer parameters); the reread of `D_004E2F70` (a `GameState`
  member at 0x44C0 — sc_ctrl 0x18AAF0 is parked on it; batch 79 added the members up to
  0x44C0 but not this word); functions that should be `static` (batches 81 and 83: three
  callers matched only once their same-unit callee was static C — scan the C units for
  global functions with no caller outside the unit and no address in a table, and check
  their parked callers).
- Small chores: the file map's `.bss` boundary SceneTitle / SceneCharaSel is wrong by
  0xF8 (the work block starts at 0x5C1B00, batch 70) — correct `config/file_map.csv`
  when one of the two units next defines data; rewrite each parked file's score line
  from `tools/check_parked.sh` (several headers differ from the measured score, batches
  79 and 84); `tools/local_protos.py` for the next header clean-up (e.g. `func_001B4EF0`
  declared in five C files with five types; the inlines `mode_req` / `mode_step` /
  `spo_dd` exist in StateBattle, StatePreBattle, StatePostBattle, StateTreasures and
  Field — one copy in types.h); `rodata_range.py` still lists folded labels inside a
  unit's own extern tables (batch 81); StateConfig's `D_00582990` is probably
  StateTreasures' `TrList` shape; `ShopBits` in types.h carries StateShop's name
  (cosmetic).
