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

Last checkpoint: after batch 68 (2026-11-29; batches 65–68 are in `git log`).
Next free batch number: **75**.

---

## Real-build lane

### [x] 69 | real build | promote SceneStageSel, apply the template-copy fixes, two follow-ups

1. `staging/SceneStageSel.c` → `src/SceneStageSel.c` with `tools/promote.py`, following
   the promotion list of `docs/notes/batch66.md` (29 of 38 functions; units.csv row with
   no data ranges; 3 `static`; a new `SceneStageSel.h`; a few header moves). Copy its
   idioms into guide §6. The parked 0x2B5960 moves to `nonmatching/SceneStageSel/` (do
   not retry). Model: `docs/notes/batch65.md` part 1. `tools/verify.sh` before going on.
2. Apply the five fix files of batch 68 (`staging/fixes/*.c`), exactly as
   `docs/notes/batch68.md` "How to apply" says: effect 0x1D3110 / 0x1D3230, cmnparts
   0x1B0250 / 0x1B0B10 (retype the two `QVec` externs to the union first), tu_00151020
   0x1589F0. Verify, then delete each fix file and the parked attempt it replaces
   (`nonmatching/cmnparts/func_001B0B10.c` is the one file `tools/check_parked.sh` still
   reports broken — it goes away here). Put the union idiom into guide §6 and replace
   guide §7's "Unsolved (park on sight, batch 15)" entry: park on sight now only for the
   three-copy **matrix** shape (ScenePreBattle 0x2D48F0).
3. The same idiom on two never-solved functions of C units (the 3-member vector shape,
   found by batch 68's scan): tu_001E2F60 0x1E3580 and tu_00147B30 0x14EAC0. Write each
   as a `tools/gen_variants.py` template.
4. As budget allows: StateShop (`src/StateShop.c`) 0x2E49C0, 0x2E4DE0 (0x420 each).

PARKED, do not retry: StateShop 0x2DF380, 0x2E18F0, 0x2E3720; StateBattle 0x1D9530;
ScenePreBattle 0x2D48F0 and the other five parked there.
Do NOT touch `staging/SceneCharaSel.c` (batch 70 is writing it).
Commit: `tools/commit_batch.sh build 69 "<what>" staging/SceneStageSel.c staging/nonmatching/SceneStageSel staging/fixes`.
Expected: +29 functions from part 1, +5 from part 2, 59 C units.

### [x] 71 | real build | large functions with templates: SceneMugenSel's last 4, StateShop

Needs: 69 ticked.

A batch of large functions (cap 8), each written as a `tools/gen_variants.py` template
from the first draft on (batch 67: 1–4 runs per large function that way).

1. SceneMugenSel (`src/SceneMugenSel.c`; `docs/notes/batch64.md` "What remains",
   `batch65.md`): 0x324F80 (0x420; magic-number divisions at entry), 0x326250 (0xBD0, the
   phase switch — a store blast: `tools/store_decode.py` with the arguments given in the
   batch 64 notes, SceneTitle's command inlines), then the panels 0x3246D0 (0x750) and
   0x323DE0 (0x8F0). With all four in C the unit is complete — check whether its
   `.rodata` range can then cover jtbl_00398E30 (guide's rodata procedure; batch 65
   noted that with two switches in one function the later switch's table comes first).
2. StateShop (`src/StateShop.c`; list in `docs/notes/batch65.md` "What remains"):
   0x2DFF40 (0x490, FPU), 0x2E3A40 (0x490), 0x2E1BE0 (0x530), then 0x2E3ED0 (0x640) as
   budget allows.

PARKED, do not retry: StateShop 0x2DF380, 0x2E18F0, 0x2E3720.
Commit: `tools/commit_batch.sh build 71 "<what>"`.

**CHECKPOINT after 71 and 72 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 73 | real build | promote SceneCharaSel, then SceneStageSel's non-VU0 large functions

Needs: 70 and 71 ticked.

1. `staging/SceneCharaSel.c` → `src/SceneCharaSel.c` with `tools/promote.py`, following
   the promotion list of `docs/notes/batch70.md` (16 of 25 functions; three parked
   attempts move to `nonmatching/SceneCharaSel/`, do not retry). Copy its idioms into
   guide §6. Decisions for the two conflicts batch 70 reported (main session, 2026-11-29):
   - `D_005C1B04`: the work block at 0x5C1B00 belongs to SceneCharaSel. Move its
     declaration from `SceneTitle.h` (batch 69 put it there) to a new `SceneCharaSel.h`
     with the type SceneCharaSel.c uses, and include that header in the other users. If a
     user stops matching with the owner's type, that user keeps a local declaration /
     cast and the notes say so — never change matching code to fit a header.
   - `func_002ABF20`: the defining unit wins — prototype with `u8 a` in
     `SceneCharaSel.h`. If SceneStageSel.c's caller no longer matches with it, that file
     keeps its own local declaration (precedent: tu_002BBF00's local `func_002DA990`).
   Also teach `tools/check_parked.py` about staging parked files (batch 70: it reports
   them BROKEN while the function is still a placeholder comment in the staging file) —
   check them against a temporary copy with the placeholder replaced, or print `SKIP`.
2. SceneStageSel (`src/SceneStageSel.c`; `docs/notes/batch66.md` "What remains"), as
   templates: 0x2B0730 (0x420), 0x2B49C0 (0x470; once it is C its "%d" / "" strings at
   0x38DD60 can come from C — rodata procedure), 0x2B4460 (0x560), then 0x2B5D10 (0xDC0,
   store blast: `tools/store_decode.py --base W=0x5C1D30,0x1F0 --rec
   W.lerp=0x5C1D38,0x14,22,lerp`), 0x2B0B50 (0x600). The three VU0 functions stay for
   later.

Commit extra paths: `staging/SceneCharaSel.c staging/nonmatching/SceneCharaSel`.

---

## Harness-only lane

### [x] 70 | harness-only | SceneCharaSel from scratch (staging)

New file `staging/SceneCharaSel.c` for the unit SceneCharaSel.c: text 0x2A93A0–0x2AF810,
25 functions (`grep -n SceneCharaSel config/file_map.csv`: `.data` 0x36CB50–0x36CB60,
rodata 0x38D7C0–0x38DB90, `.sdata` 0x39C1A0–0x39C1A8, `.sbss` 0x39C710–0x39C718). All of
its small functions, smallest first, "draft all, compile once", then the smallest large
ones up to the cap (as `tools/gen_variants.py` templates). Models: `docs/notes/batch64.md`
and `batch66.md` (the sibling select-screen units — reuse types and helpers, say so in the
notes; SceneMugenSel is `src/SceneMugenSel.c` now, SceneStageSel is being promoted from
`staging/` to `src/` by batch 69 while you work — read whichever exists),
`src/SceneTitle.c`. The unit's `.data` / `.sdata` items stay `extern` (defining them from
C is not solved).

Notes → `docs/notes/batch70.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 70 "<what>" staging/SceneCharaSel.c`.

### [x] 72 | harness-only | StatePreBattle from scratch (staging)

New file `staging/StatePreBattle.c` for the unit StatePreBattle.c: text
0x22FAA0–0x234E40, 27 functions (`grep -n StatePreBattle config/file_map.csv`: rodata
0x37C060–0x389368 — a very large range, mostly tables: keep them `extern`, only string
literals / jump tables of functions you write may come from C; `.bss`
0x598480–0x598CA0, 37 items, all `extern`). All small functions, smallest first, "draft
all, compile once", then the smallest large ones up to the cap (as
`tools/gen_variants.py` templates). It is the state that drives ScenePreBattle: models
are `src/StateBattle.c` + `docs/notes/batch59.md` and `src/StateShop.c` +
`docs/notes/batch57.md` (sibling State units: the `mode_req()` / `mode_step()` inlines,
the pad helpers in the shared headers), and `src/ScenePreBattle.c` /
`include/ScenePreBattle.h` for the functions it calls.

Notes → `docs/notes/batch72.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 72 "<what>" staging/StatePreBattle.c`.

**CHECKPOINT after 71 and 72 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 74 | harness-only | StatePostBattle from scratch (staging)

New file `staging/StatePostBattle.c` for the unit StatePostBattle.c: text
0x22AF30–0x22FAA0, 19 functions (`grep -n StatePostBattle config/file_map.csv`: rodata
0x37BEA0–0x37C060, `.bss` 0x597C20–0x598480). All small functions, then the smallest
large ones up to the cap (templates). Models: `docs/notes/batch72.md` (StatePreBattle,
the unit right after it in the image — reuse its types and helpers and say so), the
State units in `src/`.

Notes → `docs/notes/batch74.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 74 "<what>" staging/StatePostBattle.c`.

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

- Promote StatePreBattle (after 72) and StatePostBattle (after 74). At most two
  promotions per real-build batch.
- Template double copy, more members (list in `docs/notes/batch68.md`): the matrix shape
  — ScenePreBattle 0x2D48F0 (72.7%, third copy open), 0x2D3850, tu_002BBF00 0x2C04C0
  (try `union { f32 m[4][4]; rows; elements; }`) — a small second study;
  tu_00147B30 0x14EAC0 (vector shape, but a 0x9D0 VU0 / FPU function — batch 69 did not
  attempt it: a large-function item of its own, not a cheap follow-up); tu_001E2F60
  0x1E3580 is parked at 84.4% (template copies exact, table-index colouring left); six hits in
  asm-only units (StgAmbient 0x21EB30, tu_00208EC0 0x2096E0, tu_00221B50 0x221C40,
  tu_00257480 0x257650, tu_0034B300 0x34B680, tu_00352ED0 0x353990) for when those
  units are opened.
- ScenePreBattle (36 of 51): the VU0 sibling pair 0x2D7320 / 0x2D78C0 (check against
  vu0.h first), 0x2D0070, 0x2D0970, then the very large ones (`docs/notes/batch67.md`).
- StateShop's remaining large functions (`docs/notes/batch65.md`); StateBattle 0x1D8B50
  (0x3D0, VU0, looks like `vu0Distance2XZ`).
- SceneStageSel's three VU0 functions (0x2B1360, 0x2B1D00, 0x2B2F90).
- SceneTitle's last functions: the VU0 group starting with 0x2A7270 (0x29DE40, 0x29E680,
  0x29ECB0, 0x29F470, 0x2A11B0, 0x2A1970). Parked: the LZ family, 0x2A9360.
- PartsSugo6's remaining 22 (list in `docs/notes/batch55.md`), cmnparts' remainder,
  ModelSugo6's last 5, effect's remainder, sc_ctrl's last 32 (incl. 0x1851C0),
  tu_002BBF00's 0x2BCC40 / 0x2BD0F0 / 0x2C1570, ObjAction 0x2BB4A0, Field, StgTexture 8,
  tu_00332E20, MotionManager's 11 large VU0 functions. Large functions are cheap now
  with templates — a "large functions of open units" real-build batch is a good filler.
- Named units not opened yet: font (11 functions, 0x146310–0x147B20), Weapon (23,
  0x16BDA0–0x16E910), StateTreasures (17, 0x1EE660–0x1F0AA0), MiniMap (21,
  0x218C10–0x21DAA0), StgAmbient (23, 0x21E350–0x221AA0), ItemModel (19,
  0x254C10–0x257480); then the unnamed `tu_*` units.
- Study candidates for a harness-only slot: the matrix triple copy (above); inline /
  macro sprite-block scheduling (ScenePreBattle 0x2D1A40); byte fields passed to `int`
  parameters loaded out of order → `u8` prototypes (batch 65 idiom 1) checked against
  the parked "argument-load scheduling" functions; the reread of `D_004E2F70` (a
  `GameState` member at 0x44C0 — sc_ctrl 0x18AAF0 is parked on it); the SceneTitle LZ
  family; register-assignment misses (most parked functions of the staging-born units).
- Small tool chores: rewrite each parked file's score line from `tools/check_parked.sh`;
  `tools/local_protos.py` shows the next header clean-up (e.g. `func_001B4EF0` declared
  in five C files with five types).
