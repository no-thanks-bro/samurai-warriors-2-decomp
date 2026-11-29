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

Last checkpoint: after batch 76 (2026-11-29; batches 73–76 are in `git log`). **Stopped
there on the user's request — nothing is running.** First when the user says "continue":
launch 77 and 78 together.
Next free batch number: **83**.

---

## Real-build lane

### [ ] 77 | real build | promote StatePostBattle, apply the four scheduling fixes, StatePreBattle pages

1. `staging/StatePostBattle.c` → `src/StatePostBattle.c` with `tools/promote.py`,
   following the promotion list of `docs/notes/batch74.md` (11 of 19 functions match in
   the staging file; the unit's `.bss` 0x597C20–0x598480 is one struct extern). Three
   more functions are true matches that the old harness showed as MATCH* (func_0022C6A0,
   func_0022CC80, func_0022F5D0, 3,536 bytes; parked files in
   `staging/nonmatching/StatePostBattle/`): batch 75 fixed the harness pairing and they
   say MATCH now — put the three into the C file too; the sha1 gate of the real build is
   the judge (if one of them breaks the sha1, it goes back to `INCLUDE_ASM` and the
   notes say why). Really parked, do not retry: 0x22BD20, 0x22BE00 (they move to
   `nonmatching/StatePostBattle/`). Copy its idioms into guide §6.
   Decision (main session): `func_00311E40` — its owner tu_00310490 is asm, so there is
   no defining C type. It **stays a local declaration in each C unit** with that unit's
   own record type (StatePostBattle keeps its own too); do not put it into a header
   until the owner is C.
2. Apply the four fix files of batch 76 (`staging/fixes/*.c`; `docs/notes/batch76.md`
   "Fix files" says what each needs): SceneCharaSel 0x2AB6A0, StatePreBattle 0x232CF0,
   ModelSugo6 0x2E7080, SceneStageSel 0x2B4460. Verify, delete each fix file and the
   parked attempt it replaces. Decision for `func_0031DC50` (0x2AB6A0 needs `u8 alpha`,
   types.h has `int alpha`): first try `u8 alpha` in types.h and run
   `tools/harness_all.py`; if every unit stays clean, that is the prototype. If a unit
   breaks, types.h keeps `int` and SceneCharaSel.c gets its own local `u8` declaration
   instead of including the shared one for that function (no alias symbol if a local
   declaration is enough; an alias through `config/symbol_addrs.txt` only as the last
   resort). Also: write the batch 76 code change into
   `nonmatching/tu_00151020/func_00156AF0.c` (96.7% → 99.6%, described in the notes),
   put the rule into guide §6 as a new block "Scheduling order of independent chains
   (batch 76)", and copy `scratch_sched/od.sh` to `tools/` with a usage line if it still
   exists (else write it from the notes' description).
3. As templates, as budget allows: StatePreBattle's menu pages 0x230F30 (0x520), 0x233120
   (0x580), 0x232060 (0x520) (`docs/notes/batch72.md` "Suggested next group").

Do NOT touch `staging/StateTreasures.c` (batch 78 is writing it).
Commit: `tools/commit_batch.sh build 77 "<what>" staging/StatePostBattle.c staging/nonmatching/StatePostBattle staging/fixes`.
Expected: +14 functions from part 1, +4 from part 2, 62 C units.

### [ ] 79 | real build | game-state members in types.h, then the StateShop retries and rule candidates

Needs: 77 ticked.

Batch 75 parked three StateShop functions (0x2E2310 98.3%, 0x2E04D0 86.8%, 0x2DF5C0)
with one common suspect: the State units reach the game state through **cast views**
(`SGS` / `SPGS` / `SPOGS` = `((T *)&D_004DEAB0)`), while the original seems to use direct
members of `D_004DEAB0`. Read `docs/notes/batch75.md` Part 2 and "For the next review".

1. Test the idea in the harness first (a stand-in extern as the notes suggest, one
   template run for 0x2E04D0). Only if it helps: extend types.h `GameChara` (the 8 item
   records of 0x13 bytes at 0x2C, `fC4`, the counts at 0xC5, the status block at +4) and
   `GameState` (the lists at 0x2E0A / 0x2E12, `f2548`, `f43D0[2]`, the 0x43E0 / 0x4480
   records) with anonymous unions so every existing user keeps compiling;
   `tools/harness_all.py` after each step, `tools/check_parked.sh` at the end.
2. Retry with direct members — these retries are allowed because the idea is new, 6 runs
   each: StateShop 0x2E2310, 0x2E04D0, 0x2E18F0, 0x2DF5C0 (`func_002DEA30` must be
   `static` for it — make it static only together with a matching 0x2DF5C0), then
   0x2DEA60 (0x920, the other caller of func_002DEA30; first attempt, normal cap).
   If the header step did not help, say so in the notes and go on with part 3.
3. Rule candidates of batch 76 (`docs/notes/batch76.md` "Candidates for the rule"), at
   most 4 runs each, one `--variants` file with the head of each chain pinned:
   RelayCamera 0x343710 / 0x343800, ModelSugo6 0x2E64B0, cmnparts 0x1AFF60 (first the
   batch 73 float-first prototype rule), Field 0x18D840. And the batch 73 scan: parked
   functions whose only miss is `mov.s f13` vs the last int in a `jal` delay slot when
   calling a C wrapper with floats last (`tools/check_parked.sh`, then look at the
   SceneTitle / SceneMugenSel / cmnparts wrappers) — reorder the wrapper's parameters
   only if the wrapper and all its callers still match.

Commit: `tools/commit_batch.sh build 79 "<what>"`.

**CHECKPOINT after 79 and 80 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 81 | real build | promote StateTreasures, apply the VU0 pilot's fixes, large functions

Needs: 78, 79 and 80 ticked.

1. `staging/StateTreasures.c` → `src/StateTreasures.c` with `tools/promote.py`, following
   the promotion list of `docs/notes/batch78.md`. Copy its idioms into guide §6.
2. Apply the fix files of batch 80 (`staging/fixes/*.c`, if any; `docs/notes/batch80.md`);
   put the VU0 idioms into the guide.
3. As templates, as budget allows: SceneCharaSel 0x2AABA0 (0xB00, sibling of 0x2AB6A0
   which batch 77 put in), 0x2ADEE0 (0x1440, the phase switch: `tools/store_decode.py`
   arguments in `docs/notes/batch70.md`, `tools/case_stores.py`, the "order of each
   case's last nonzero store" rule of batch 73); StatePostBattle 0x22AF30 (0x560, FPU),
   0x22BEA0 (0x540) (`docs/notes/batch74.md` "Suggested next group").

Commit extra paths: `staging/StateTreasures.c staging/nonmatching/StateTreasures staging/fixes`.

---

## Harness-only lane

### [ ] 78 | harness-only | StateTreasures from scratch (staging)

New file `staging/StateTreasures.c` for the unit StateTreasures.c: text
0x1EE660–0x1F0AA0, 17 functions (`grep -n StateTreasures config/file_map.csv`: rodata
0x37B110–0x37B340, `.bss` 0x582A40–0x582B70). All small functions, then the smallest
large ones up to the cap (templates). Models: the State units in `src/` (StateShop,
StateBattle, StatePreBattle), `staging/StatePostBattle.c` / `docs/notes/batch74.md`
(batch 77 is promoting that file to `src/StatePostBattle.c` while you work — read
whichever exists, do not edit it), `docs/notes/batch72.md`. The `.bss` of a State unit
is **one struct** (confirmed for StatePostBattle, batch 74): declare this unit's
0x582A40–0x582B70 as one struct extern from the start and make every access a member.
The game state `D_004DEAB0`: use the direct members types.h already has where they
exist; where you need a cast view, say which members are missing in the notes (batch 79
is extending types.h for this).

Notes → `docs/notes/batch78.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 78 "<what>" staging/StateTreasures.c`.

### [ ] 80 | harness-only | study: VU0 pilot in the new units

A study (about 30 harness runs; scratch in `scratch_vu0/`). None of the units opened
since batch 55 has a VU0 function in C; about 15 are waiting. Find out whether the VU0
idioms that worked in MotionManager carry over, on the smallest ones.

Read first: guide §7 (VU0), `include/vu0.h`, how `src/MotionManager.c` writes its matched
VU0 functions (and its notes: `grep -l -i vu0 docs/notes/*.md`), and the parked VU0
attempts in `nonmatching/` (`tools/check_parked.sh` lists them with scores).

Members, smallest first: StateBattle 0x1D8B50 (0x3D0, looks like `vu0Distance2XZ`; unit
`src/StateBattle.c`), ScenePreBattle 0x2D7320 (0x5A0) and its sibling 0x2D78C0 (0x5C0;
`src/ScenePreBattle.c`, `docs/notes/batch62.md`), then SceneCharaSel 0x2AA470 (0x730).
Work on scratch copies of the unit files (batch 79 edits `include/types.h` and
`src/StateShop.c` while you work; the units above are not in its list). Write each
function as a `tools/gen_variants.py` template; split the question: (a) the VU0 blocks
themselves (inline asm / the vu0.h macros — do they assemble to the original's
instructions and registers?), (b) the C around them.

Result: fix files `staging/fixes/<Unit>__func_XXXXXXXX.c` for what matches (header: unit
file checked against, exact command, MATCH line). Notes → `docs/notes/batch80.md`: which
vu0.h forms work, what a new unit must declare / include, the idioms for guide §7, what
did not match and the residual class, and a recommendation: are the other ~12 VU0
functions (list in the backlog below) ordinary large-function work now, or do they need
something first.
Commit: `tools/commit_batch.sh study 80 "<what>" staging/fixes` (leave `staging/fixes`
out if there is no fix file).

**CHECKPOINT after 79 and 80 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 82 | harness-only | Weapon from scratch (staging)

New file `staging/Weapon.c` for the unit Weapon.c: text 0x16BDA0–0x16E910, 23 functions
(`grep -n "Weapon\.c" config/file_map.csv`: rodata 0x376F08–0x376F40, `.sbss`
0x39C494–0x39C4A0, `.bss` 0x47D000–0x483EC0). A new family (not a State / Scene unit):
decide the work-block types from all functions before drafting. All small functions,
"draft all, compile once", then the smallest large ones up to the cap (templates).
Models: `src/ModelManager.c`, `src/effect.c` and the other gameplay units in `src/` for
the object / model helpers it calls.

Notes → `docs/notes/batch82.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 82 "<what>" staging/Weapon.c`.

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

- Promote Weapon (after 82). At most two promotions per real-build batch.
- Large functions of open units, as templates (good real-build filler): StatePreBattle
  0x230900, 0x232580, 0x2345D0; StatePostBattle 0x22DAF0 (0x1AD0, the update, three
  jump tables — last); SceneCharaSel 0x2A9410 (FPU); ScenePreBattle 0x2D0070, 0x2D0970,
  then the very large ones (`docs/notes/batch67.md`); StateShop 0x2DD770, 0x2E0BD0,
  0x2E2980; tu_00147B30 0x14EAC0 (0x9D0, VU0 / FPU, has the vector template copy).
- VU0 functions beyond the pilot (item 80): SceneStageSel 0x2B1360 / 0x2B1D00 /
  0x2B2F90, SceneCharaSel 0x2A9CB0 / 0x2AC6E0, StatePreBattle 0x22FB10, ScenePreBattle
  0x2D5580 / 0x2D3850, SceneTitle's group starting with 0x2A7270 (0x29DE40, 0x29E680,
  0x29ECB0, 0x29F470, 0x2A11B0, 0x2A1970), MotionManager's 11 large ones.
- Parked functions of the newest units that are neither the template nor the scheduling
  class (register colouring; do not retry without a new idea): SceneStageSel 0x2B5960,
  StatePreBattle 0x231C50, ScenePreBattle 0x2D9EA0 / 0x2DAAA0 / 0x2CF4C0 / 0x2D6CB0 /
  0x2D1A40 (register pressure across the block), SceneCharaSel 0x2AF680 (its header says
  97.0%, it measures 95.0% since a header change — batch 73) / 0x2AD970 (load after a
  branch), StatePostBattle 0x22BD20 (CSE of a duplicated division) / 0x22BE00, tu_001E2F60
  0x1E3580. A register-colouring study is the candidate with the most functions behind it.
- Template double copy, more members (`docs/notes/batch68.md`, `batch69.md`): the matrix
  shape — ScenePreBattle 0x2D48F0 (72.7%, third copy open), 0x2D3850, tu_002BBF00
  0x2C04C0 — a small second study; six hits in asm-only units (StgAmbient 0x21EB30,
  tu_00208EC0 0x2096E0, tu_00221B50 0x221C40, tu_00257480 0x257650, tu_0034B300
  0x34B680, tu_00352ED0 0x353990).
- SceneMugenSel is complete; optional: "%4d" / "%2d" (0x398E18 / 0x398E20) from C with
  the range 0x398E18–0x398E70 (`docs/notes/batch71.md`).
- Older units: PartsSugo6's remaining 22 (`docs/notes/batch55.md`), cmnparts' remainder,
  ModelSugo6's last 4, effect's remainder, sc_ctrl's last 32 (incl. 0x1851C0),
  tu_002BBF00's 0x2BCC40 / 0x2BD0F0 / 0x2C1570, ObjAction 0x2BB4A0, Field, StgTexture 8,
  tu_00332E20, SceneTitle's LZ family / 0x2A9360.
- Named units not opened yet: font (11 functions, 0x146310–0x147B20), MiniMap (21,
  0x218C10–0x21DAA0), StgAmbient (23, 0x21E350–0x221AA0), ItemModel (19,
  0x254C10–0x257480); then the unnamed `tu_*` units.
- Study candidates for a harness-only slot: register colouring (above); the matrix
  triple copy; "argument left in a register" prototypes in older units (batch 71 found
  sc_ctrl's `func_00183090` declared with one parameter instead of two — scan for
  callers that set a1 / a2 before calling a function declared with fewer parameters);
  the reread of `D_004E2F70` (a `GameState` member at 0x44C0 — sc_ctrl 0x18AAF0 is
  parked on it; item 79's header step may cover it).
- Small chores: the file map's `.bss` boundary SceneTitle / SceneCharaSel is wrong by
  0xF8 (the work block starts at 0x5C1B00, batch 70) — correct `config/file_map.csv`
  when one of the two units next defines data; rewrite each parked file's score line
  from `tools/check_parked.sh`; `tools/local_protos.py` for the next header clean-up
  (e.g. `func_001B4EF0` declared in five C files with five types); `ShopBits` in types.h
  carries StateShop's name (cosmetic).
