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

Next free batch number: **67**.

---

## Real-build lane

### [x] 60 | real build | promote StateShop and StateBattle

Two promotions, one after the other; run `tools/verify.sh` after the first before starting
the second.

1. `staging/StateShop.c` → `src/StateShop.c`, following `docs/notes/batch57.md`
   (promotion list). `config/units.csv` row
   `StateShop,c,0x2DD390-0x2E6190,0x38ED10-0x38EDE0,,` between tu_002BBF00 and ModelSugo6.
   0x2E18D0 and 0x2E3700 are `static`. Move the seven declarations that now have a second
   C user into headers. Copy the 14 idioms of batch 57 into guide §6. The three parked
   attempts move from `staging/nonmatching/StateShop/` to `nonmatching/StateShop/`
   (0x2DF380, 0x2E18F0, 0x2E3720 — do not retry them). Known old conflict: `D_00378680`
   is `u8[]` here and `StageTbl` in StateDemo.c.
2. `staging/StateBattle.c` → `src/StateBattle.c`, following `docs/notes/batch59.md`. Row
   `StateBattle,c,0x1D8470-0x1DB650,0x37AF00-0x37AF20,,` between effect and tu_001DDC50.
   Only 0x1D8970 is `static`. Copy idioms 1–8 into guide §6. Parked 0x1D9530 moves to
   `nonmatching/StateBattle/` (do not retry). Decide the three type conflicts listed in
   the notes (`D_004E2FAC` u32 vs signed compare; `D_0039C640` `Obj1E8 *` vs `void *`;
   `D_004C4130` / `D_004C3F50` record types) — pick the type that keeps every existing
   user matching; the full check covers all units.

For the model of a promotion see `docs/notes/batch55.md`. Do NOT touch
`staging/ScenePreBattle.c` (batch 62 is working in it).
Commit: `tools/commit_batch.sh build 60 "<what>" staging/StateShop.c staging/StateBattle.c staging/nonmatching/StateShop staging/nonmatching/StateBattle`.
Expected: +54 functions, 56 C units.

### [ ] 63 | real build | promote ScenePreBattle, then SceneTitle 0x2A0180

Needs: 60 and 62 ticked.

1. `staging/ScenePreBattle.c` → `src/ScenePreBattle.c`, following
   `docs/notes/batch61.md` and `docs/notes/batch62.md` (use the newer promotion list
   where they differ). Row `ScenePreBattle,c,0x2CDB80-0x2DB8E0,<data ranges from the
   notes; none after batch 61>` after tu_002BBF00 and before StateShop. Every function
   global. Keep tu_002BBF00's local `void (void)` declaration of `func_002DA990` (a shared
   header would break that caller). Prototype conflicts to settle: `func_00105730` /
   `func_00105890`, `func_001914B0`, `D_004E2FAC`, `D_004E2FC3[16]`. Copy the staging
   idioms (batch 61 and 62) into guide §6. Parked attempts move to
   `nonmatching/ScenePreBattle/` (do not retry).
2. If budget remains: SceneTitle 0x2A0180 (0x630, uses the same tables as 0x2A07B0 — see
   `docs/notes/batch58.md`).

Commit extra paths: `staging/ScenePreBattle.c staging/nonmatching/ScenePreBattle`.

**CHECKPOINT after 63 and 64 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 65 | real build | StateShop and StateBattle next groups

Needs: 60 ticked.

1. StateShop (`src/StateShop.c`): 0x2E5200 (0x420; the only user of the "StateShop.c"
   string at 0x38EF28), 0x2E57C0 (0x400), 0x2E5BD0 (0x500). With all three in C the
   unit's rodata range can grow to 0x38ED10–0x38EFF0 — check every item in the range with
   the guide's rodata procedure before changing `config/units.csv`. Then 0x2E49C0 and
   0x2E4DE0 (0x420 each). Notes: `docs/notes/batch57.md`, `docs/notes/batch60.md`.
2. StateBattle (`src/StateBattle.c`): 0x1D9880 (0x560), then 0x1D8B50 (0x3D0, VU0, looks
   like `vu0Distance2XZ` — look at how MotionManager / other units wrote VU0 code in C
   before starting; park quickly if it does not fit). Notes: `docs/notes/batch59.md`.

Still PARKED, not in this batch: StateShop 0x2DF380, 0x2E18F0, 0x2E3720; StateBattle
0x1D9530.

---

## Harness-only lane

### [x] 62 | harness-only | ScenePreBattle next group (staging)

Extend `staging/ScenePreBattle.c` (26 of 51 functions match; text 0x2CDB80–0x2DB8E0).
Read `docs/notes/batch61.md` first (types, idioms, "what remains"). Next group, in this
order: the sibling pair 0x2D4CE0 / 0x2D5160 (one macro), then 0x2D9EA0, 0x2D13E0,
0x2CF960, 0x2D48F0, 0x2DAF80, then further functions from the "what remains" list,
smallest first, as far as the caps allow. The three parked functions (0x2D6CB0,
0x2DAAA0, 0x2CF4C0) stay parked.

Do not touch `staging/StateShop.c` / `staging/StateBattle.c` (batch 60 promotes them).
Notes → `docs/notes/batch62.md` with an **updated promotion list** for the whole unit
(batch 63 promotes from it).
Commit: `tools/commit_batch.sh staging 62 "<what>" staging/ScenePreBattle.c`.

### [ ] 64 | harness-only | SceneMugenSel from scratch (staging)

New file `staging/SceneMugenSel.c` for the unit SceneMugenSel.c: text 0x323930–0x327170,
31 functions (find its `.text` row and its data rows with
`grep -n SceneMugenSel config/file_map.csv`; disassembly under `asm/`). Its ~30 smallest
functions, smallest first, "draft all, compile once". Models and idioms: the notes of the
earlier from-scratch units (`docs/notes/batch57.md`, `batch59.md`, `batch61.md`) and of
SceneTitle (`docs/notes/batch56.md`, `batch58.md`); `src/SceneTitle.c` /
`include/SceneTitle.h` for shared Scene helpers.

Notes → `docs/notes/batch64.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 64 "<what>" staging/SceneMugenSel.c`.

**CHECKPOINT after 63 and 64 are both ticked (every 4 batches).** Items below are
written ahead and may be revised at the checkpoint.

### [ ] 66 | harness-only | SceneStageSel from scratch (staging)

New file `staging/SceneStageSel.c` for the unit SceneStageSel.c: text 0x2B03C0–0x2B6E30,
38 functions (`grep -n SceneStageSel config/file_map.csv`). Its ~30 smallest functions,
smallest first, "draft all, compile once". Same models as item 64, plus
`docs/notes/batch64.md` (a sibling select-screen unit — reuse its types and helpers where
the code is the same, and say so in the notes).

Notes → `docs/notes/batch66.md` with the promotion list.
Commit: `tools/commit_batch.sh staging 66 "<what>" staging/SceneStageSel.c`.

---

## Backlog (not yet queue items — the main session picks from here at a checkpoint)

- Promote SceneMugenSel and SceneStageSel (after 64 / 66). At most two promotions per
  real-build batch.
- SceneTitle's last functions: the VU0 group starting with 0x2A7270 (0x29DE40, 0x29E680,
  0x29ECB0, 0x29F470, 0x2A11B0, 0x2A1970). Parked: the LZ family, 0x2A9360.
- PartsSugo6's remaining 22 (list in `docs/notes/batch55.md`), cmnparts' remainder,
  ModelSugo6's last 5, effect's remainder, sc_ctrl's last 32 (incl. 0x1851C0),
  tu_002BBF00's 0x2BCC40 / 0x2BD0F0 / 0x2C1570, ObjAction 0x2BB4A0, Field, StgTexture 8,
  tu_00332E20, MotionManager's 11 large VU0 functions.
- Named units not opened yet: font (11 functions), Weapon (23), StateTreasures, MiniMap
  (21), StgAmbient (23), StatePostBattle (19), StatePreBattle, ItemModel (19),
  SceneCharaSel (25); then the unnamed `tu_*` units.
- Study candidates for a harness-only slot: the `.data` template double copy (0x1589F0,
  0x1B0B10, 0x1B0250, …); the SceneTitle LZ family; register-assignment misses in the
  staging units (most parked functions of batches 57 / 59 / 61 are this class).
- Header clean-up: local declarations duplicated across C files (lists in
  `docs/notes/batch55.md`, `batch58.md`, and the staging notes).
