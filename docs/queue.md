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

Last checkpoint: after batch 80 (2026-11-30; batches 77–80 are in `git log`).
Next: 81 and 82 together, then 83 / 84, then the checkpoint.
Next free batch number: **87**.

---

## Real-build lane

### [x] 81 | real build | promote StateTreasures, apply the VU0 pilot's fixes, func_002D2CF0, StatePreBattle pages

1. `staging/StateTreasures.c` → `src/StateTreasures.c` with `tools/promote.py`, following
   the promotion list of `docs/notes/batch78.md` (16 of 17 functions match; the
   `config/units.csv` row with rodata 0x37B110–0x37B340 is given there; parked
   func_001EED10 moves to `nonmatching/StateTreasures/`, do not retry it — batch 84
   studies it). Copy its seven idioms into guide §6.
   Decision (main session): the unit's cast view `TRGS` / `TrGs` / `TrChara` / `TrItem`.
   types.h has the item records since batch 79 (`GcItem`, `GameChara.r[8]`). Try once to
   replace the view by the direct members (`D_004DEAB0.chara[c].r[k]`, `GcItem`); keep the
   replacement for every function that still matches and keep the view for a function
   that does not (a direct member and a cast view are different code — batch 79). Do not
   spend more than two runs on this.
2. Apply the two fix files of batch 80 (`docs/notes/batch80.md` "Fix files" has the steps
   and the check commands): `staging/fixes/StateBattle__func_001D8B50.c` (local
   declarations only) and `staging/fixes/SceneCharaSel__func_002AA470.c` (reorder
   func_002A76E0's parameters in `src/SceneTitle.c` — floats before the trailing ints —,
   prototype into `SceneTitle.h`, `#include "vu0.h"` in `SceneCharaSel.c`). Delete each
   fix file when it is in. Move `staging/nonmatching/ScenePreBattle/func_002D7320.c` and
   `func_002D78C0.c` to `nonmatching/ScenePreBattle/`. Guide: §7 gets the depth-1 rule (a
   vu0.h helper inside an inline of a large function is called, not inlined — write the
   vu0.h call in the function body or through a `#define`); §6 gets `QVec v = {0};` (the
   NULL-tested clear loop), the static-callee prerequisite and the other idioms of
   batch 80's section (b).
3. Tool: `tools/rodata_range.py --staging staging/<Unit>.c` — let it work for a unit that
   is not in `config/units.csv` yet by reading the staging file's `//@` tags (batch 78
   had to check its range by hand). Usage line in the script and guide §2.
4. ScenePreBattle `func_002D2CF0` (0xB60, not VU0, a leaf with five in-unit callers; no
   caller outside the unit is known — check with `refs.py` first) as a template, as a
   **static** C function at its place in the file. Its second parameter is a float pair
   (`f32 *`: it stores two floats / one `sd` through a1); the unit declares `int *t` now.
   When it matches: put in 0x2D7320 (0x5A0) and 0x2D78C0 (0x5C0) from their parked files'
   `static_callee` versions (both matched against a static stub in batch 80), then run
   `tools/check_parked.sh` — the parked 0x2D3850 / 0x2D48F0 / 0x2D7E80 call it too; note
   their new scores, do not retry them. If 0x2D2CF0 does not match within its cap, it
   stays asm and global, and the two callers stay parked.
5. As templates, as budget allows: StatePreBattle 0x230900 (0x630), 0x232580 (0x770) —
   the menu-page shapes that matched at the first compile in batch 77
   (`docs/notes/batch77.md`, guide §6 StatePreBattle block).

Do NOT touch `staging/Weapon.c` (batch 82 is writing it).
Commit: `tools/commit_batch.sh build 81 "<what>" staging/StateTreasures.c staging/nonmatching/StateTreasures staging/nonmatching/ScenePreBattle staging/fixes`.
Expected: +16 functions from part 1, +2 from part 2, 63 C units.

### [ ] 83 | real build | promote Weapon, large functions of the State / Scene units

Needs: 81 and 82 ticked.

1. `staging/Weapon.c` → `src/Weapon.c` with `tools/promote.py`, following the promotion
   list of `docs/notes/batch82.md` (22 of 23 functions match). Copy its idioms into
   guide §6. Correct the two file-map errors its "For the next review" lists.
   Decision (main session): `func_0014FBE0` (effect.c declares its second parameter
   `int`, Weapon needs `u8`) — as for `func_0031DC50` in batch 77: first try `u8` in the
   shared declaration and run `tools/harness_all.py` + `tools/check_parked.sh`; if every
   unit and parked score stays the same, that is the prototype; if effect.c changes,
   each unit keeps its own local declaration.
   Then Weapon's last function 0x16C7B0 (0xB60, not attempted yet, both callees are C) as
   a template.
2. As templates, in this order, as budget allows:
   - StatePostBattle 0x22BEA0 (0x540), 0x22AF30 (0x560, FPU)
     (`docs/notes/batch74.md` "Suggested next group").
   - SceneCharaSel 0x2AABA0 (0xB00, sibling of 0x2AB6A0 which is C since batch 77 — the
     volatile head read of batch 76 is in that sibling).
   - StateShop 0x2E3720 — a retry allowed because the idea is new, 6 runs: the
     two-definition `or` and the direct-member forms of batch 79
     (`docs/notes/batch79.md`; its sibling 0x2E18F0 moved 7 points with them).
   - PartsSugo6 0x29B0B0 — a retry allowed because the idea is new, 4 runs: its clear loop
     written as `= {0}` on the local (batch 80, section (b) idiom 1). When it matches, the
     unit's `.sdata` range in `config/units.csv` (now ending 0x39C175) must grow to
     include its templates at 0x39C178 and 0x39C180.
   - SceneCharaSel 0x2ADEE0 (0x1440, the phase switch: `tools/store_decode.py` arguments
     in `docs/notes/batch70.md`, `tools/case_stores.py`, the "order of each case's last
     nonzero store" rule of batch 73) — last, only with budget left for all of it.

Do NOT change the parked files batch 84 studies (list in item 84) — read them, but leave
changing them to the batch that applies the study's fix files.
Commit: `tools/commit_batch.sh build 83 "<what>" staging/Weapon.c staging/nonmatching/Weapon`.

**CHECKPOINT after 83 and 84 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 85 | real build | apply the colouring study's fixes, VU0 functions as ordinary large work

Needs: 83 and 84 ticked.

1. Apply the fix files of batch 84 (`staging/fixes/*.c`, if any; `docs/notes/batch84.md`);
   put its rule into guide §6 as a new block.
2. VU0 functions, as templates, smallest first, as budget allows (the three rules of
   batch 80 — vu0.h calls at depth 1, `#include "vu0.h"` where missing, and check first
   for same-unit asm callees whose argument register the original reuses after the call):
   SceneCharaSel 0x2A9CB0 (0x7C0), SceneStageSel 0x2B1360 (0x9A0), StatePreBattle
   0x22FB10 (0xCF0), SceneCharaSel 0x2AC6E0 (0xE40; calls func_002A76E0 — use the
   prototype batch 81 reordered).

Commit extra paths: `staging/fixes` (if fix files were applied).

---

## Harness-only lane

### [x] 82 | harness-only | Weapon from scratch (staging)

New file `staging/Weapon.c` for the unit Weapon.c: text 0x16BDA0–0x16E910, 23 functions
(`grep -n "Weapon\.c" config/file_map.csv`: rodata 0x376F08–0x376F40, `.sbss`
0x39C494–0x39C4A0, `.bss` 0x47D000–0x483EC0). A new family (not a State / Scene unit):
decide the work-block types from all functions before drafting. All small functions,
"draft all, compile once", then the smallest large ones up to the cap (templates).
Models: `src/ModelManager.c`, `src/effect.c` and the other gameplay units in `src/` for
the object / model helpers it calls.
Batch 81 (real build) edits `include/SceneTitle.h`, `src/` and the guide while you work:
snapshot `include/` into your scratch directory as `docs/agent_brief.md` §5 says.

Notes → `docs/notes/batch82.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 82 "<what>" staging/Weapon.c`.

### [ ] 84 | harness-only | study: which of two live values gets which register

Needs: 81 ticked (it moves two of the member files).

A study (about 30 harness runs plus small `tools/od.sh` compiles; scratch in
`scratch_colour/`). The largest unexplained class (~25 parked functions): every load and
its order are right, but **two values that are live at the same time have their registers
swapped** (ours a2 / a1, the original a1 / a2). Batch 76 found what pins the *order* of
two chains; this study asks what decides the *register* of each.

Read first: guide §6 "Scheduling order of independent chains", `docs/notes/batch76.md`,
the "Parked" sections of `docs/notes/batch77.md` (0x233120: what was tried) and
`docs/notes/batch78.md` (0x1EED10: pinning the order turns the temporary into a variable
with its own register), `docs/notes/batch79.md` idiom 4 (an `or` whose result takes the
other operand's register = a two-definition local).

Step 1, small compiles with `tools/od.sh` (a harness agent may run it): build a
10–20-line function with two byte loads from two globals that are both live across a
store, and find which source property moves the lower register from one value to the
other — candidates: declaration order of the locals, order of first use vs order of
definition, which value dies first, operand order of the instruction that joins them,
type width (u8 / int / u32), a local vs an expression, an inline's parameter order,
a value that crosses a join. Write down every property that does and does not matter.

Step 2, members (copy each unit file and parked file to the scratch directory first;
`tools/check_parked.sh` gives today's scores), one `--variants` run each with what step 1
found, at most 5 runs per member:
StatePreBattle 0x233120 (0x580, 94.6%, two swaps), StateTreasures 0x1EED10 (0x6C0, 99.5%,
in `nonmatching/StateTreasures/` after batch 81), ObjAction 0x2BB4A0 (3 bad),
SceneCharaSel 0x2AF680 (7 bad), Stage 0x191570 (7 bad), StatePostBattle 0x22BE00 (6 bad on
`or` / `addu` lines), StatePreBattle 0x231C50, SceneStageSel 0x2B5960. For the four
"N bad" members try the two-definition operand form of batch 79 first
(`tools/scan_parked.py '\s(or|and|addu|xor)\s' --max-bad 8` lists them).
Batch 83 (real build) works in StatePostBattle, SceneCharaSel, StateShop and PartsSugo6
at the same time — it does not change your member functions, but work on your copies.

Result: fix files `staging/fixes/<Unit>__func_XXXXXXXX.c` for what matches (header: unit
file checked against, exact command, MATCH line). Notes → `docs/notes/batch84.md`: the
rule (or the list of properties that do not matter, if no rule is found), which members
it solved, the residual of the others, and which other parked functions
(`tools/check_parked.sh`) look like the same class.
Commit: `tools/commit_batch.sh study 84 "<what>" staging/fixes` (leave `staging/fixes`
out if there is no fix file).

**CHECKPOINT after 83 and 84 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 86 | harness-only | MiniMap from scratch (staging)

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

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

- Promote MiniMap (after 86). At most two promotions per real-build batch.
- Large functions of open units, as templates (good real-build filler): StatePreBattle
  0x2345D0 (0x7E0; with it in C the rodata range can grow to 0x37C060–0x37C150);
  StatePostBattle 0x22DAF0 (0x1AD0, the update, three jump tables — last); SceneCharaSel
  0x2A9410 (FPU); ScenePreBattle 0x2D0070, 0x2D0970, then the very large ones
  (`docs/notes/batch67.md`); StateShop 0x2DD770 (0xD40), 0x2E0BD0 (0xC60), 0x2E2980
  (0xC70); tu_00147B30 0x14EAC0 (0x9D0, VU0 / FPU, has the vector template copy).
- VU0 functions beyond item 85 (ordinary large-function work since batch 80):
  SceneStageSel 0x2B1D00 (0x1290) / 0x2B2F90 (0x14D0) (both call func_002A76E0),
  ScenePreBattle 0x2D5580 / 0x2D3850, SceneTitle's group starting with 0x2A7270
  (0x29DE40, 0x29E680, 0x29ECB0, 0x29F470, 0x2A11B0, 0x2A1970), MotionManager's 11 large
  ones.
- Parked functions that are not in study 84 (do not retry without a new idea):
  ScenePreBattle 0x2D9EA0 / 0x2DAAA0 / 0x2CF4C0 / 0x2D6CB0 / 0x2D1A40 (register pressure
  across the block), SceneCharaSel 0x2AD970 (load after a branch), StatePostBattle
  0x22BD20 (CSE of a duplicated division), tu_001E2F60 0x1E3580, StateShop 0x2DF380
  (69.9%, loop IV colouring) / 0x2DF5C0 (76.4% with func_002DEA30 static) / 0x2E18F0
  (91.4%), RelayCamera 0x343710 / 0x343800, ModelSugo6 0x2E64B0, Field 0x18D840 (batch 79
  tried the scheduling rule on these four: not that class).
- Small study candidate: StateShop 0x2DEA60 (0x920, 60.3%) — two of its loops keep an
  unfolded constant-init guard and are not strength-reduced while the others are;
  `#pragma opt_strength_reduction off` reproduces the main loop exactly but then nothing
  else is reduced (`docs/notes/batch79.md` "Open"). The common trait of the two loops is
  not found; it may also explain the guide's ObjAction pragma recipe (batch 39).
- cmnparts: 0x1AFF60 reaches 97.5% when func_001AF990's float parameters sit between its
  ints (batch 79; not applied because func_001AF990 is asm, parked 67.6%). When
  func_001AF990 is matched, use that parameter order there and in both callers.
- `= {0}` clear loop (batch 80): besides PartsSugo6 0x29B0B0 (item 83) the same loop is
  in PartsSugo6 0x29967C and tu_00332E20 0x33603C.
- Template double copy, more members (`docs/notes/batch68.md`, `batch69.md`): the matrix
  shape — ScenePreBattle 0x2D48F0 (72.7%, third copy open), 0x2D3850, tu_002BBF00
  0x2C04C0 — a small second study; six hits in asm-only units (StgAmbient 0x21EB30,
  tu_00208EC0 0x2096E0, tu_00221B50 0x221C40, tu_00257480 0x257650, tu_0034B300
  0x34B680, tu_00352ED0 0x353990).
- SceneMugenSel is complete; optional: "%4d" / "%2d" (0x398E18 / 0x398E20) from C with
  the range 0x398E18–0x398E70 (`docs/notes/batch71.md`).
- Older units: PartsSugo6's remaining 22 (`docs/notes/batch55.md`), cmnparts' remainder,
  ModelSugo6's last 4, effect's remainder, sc_ctrl's last 32 (incl. 0x1851C0),
  tu_002BBF00's 0x2BCC40 / 0x2BD0F0 / 0x2C1570, Field, StgTexture 8, tu_00332E20,
  SceneTitle's LZ family / 0x2A9360.
- Named units not opened yet: font (11 functions, 0x146310–0x147B20; `.data`
  0x361E40–0x362D30), StgAmbient (23, 0x21E350–0x221AA0), ItemModel (19,
  0x254C10–0x257480); then the unnamed `tu_*` units.
- Study candidates for a harness-only slot: the matrix triple copy; 0x2DEA60's loop guard
  (above); "argument left in a register" prototypes in older units (batch 71 found
  sc_ctrl's `func_00183090` declared with one parameter instead of two — scan for
  callers that set a1 / a2 before calling a function declared with fewer parameters);
  the reread of `D_004E2F70` (a `GameState` member at 0x44C0 — sc_ctrl 0x18AAF0 is
  parked on it; batch 79 added the members up to 0x44C0 but not this word).
- Small chores: the file map's `.bss` boundary SceneTitle / SceneCharaSel is wrong by
  0xF8 (the work block starts at 0x5C1B00, batch 70) — correct `config/file_map.csv`
  when one of the two units next defines data; rewrite each parked file's score line
  from `tools/check_parked.sh` (seven headers differ from the measured score, batch 79);
  `tools/local_protos.py` for the next header clean-up (e.g. `func_001B4EF0` declared in
  five C files with five types; the inlines `mode_req` / `mode_step` / `spo_dd` exist in
  StateBattle, StatePreBattle, StatePostBattle, StateTreasures and Field — one copy in
  types.h); StateConfig's `D_00582990` is probably StateTreasures' `TrList` shape (one
  shared type when StateConfig's `.bss` is next looked at); `ShopBits` in types.h carries
  StateShop's name (cosmetic).
