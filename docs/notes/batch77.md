# Batch 77: StatePostBattle promoted, the four scheduling fixes applied, StatePreBattle pages (real build)

**Summary.** +20 functions in the build (16,124 bytes), 62 C units, sha1 OK at every step.
- **StatePostBattle** promoted (`staging/StatePostBattle.c` -> `src/StatePostBattle.c`, batch 74's
  promotion list): 14 of 19 functions in C (9,344 bytes): batch 74's 11 plus the three that the old
  harness showed as `MATCH*` (func_0022C6A0 0x5E0, func_0022CC80 0x320, func_0022F5D0 0x4D0) - all
  three are byte-exact in the build. The unit's `.bss` stays one struct extern (`SpoWork W`).
  Parked (moved to `nonmatching/StatePostBattle/`, not retried): func_0022BD20 64.8%, func_0022BE00
  85.0%.
- **The four fix files of batch 76** applied (4,156 bytes): SceneCharaSel func_002AB6A0, StatePreBattle
  func_00232CF0, ModelSugo6 func_002E7080, SceneStageSel func_002B4460. Each fix file and the parked
  attempt it replaced are deleted (`staging/fixes/` is gone).
- **func_0031DC50 prototype**: `u8 alpha` in types.h. `tools/harness_all.py` stayed clean (62 units)
  and `tools/check_parked.sh` kept every score (ScenePreBattle 0x2D6CB0 98.7%, 0x2DAAA0 89.4% - the
  callers that pass 0x80), so no alias and no local declaration are needed.
- **StatePreBattle pages** (part 3, templates): func_00230F30 (0x520) and func_00232060 (0x520) MATCH at
  the first compile; func_00233120 (0x580) parked at 94.6% (two colour swaps, 8 runs).
- Also: `nonmatching/tu_00151020/func_00156AF0.c` 96.7% -> 99.6% (batch 76's change written in),
  guide §6 blocks "StatePostBattle (batch 74 ...)" and "Scheduling order of independent chains
  (batch 76 ...)", three batch-77 lines in the StatePreBattle block, `tools/od.sh` (from
  `scratch_sched/od.sh`; keeps its objects in `scratch_od/`), the headers table.

| function | size | runs | result / what made it match |
| --- | --- | --- | --- |
| StatePostBattle 11 functions of batch 74 | 5,808 B | 0 | as staged (promote.py) |
| StatePostBattle func_0022C6A0 / 0x22CC80 / 0x22F5D0 | 0x5E0 / 0x320 / 0x4D0 | 0 | the parked `//== best` bodies via `tools/apply_variant.py`; harness MATCH, sha1 OK |
| SceneCharaSel func_002AB6A0 | 0x660 | 1 | batch 76 fix (volatile head read of the 3rd sprintf argument); `u8 alpha` in types.h instead of the alias |
| StatePreBattle func_00232CF0 | 0x430 | 1 | batch 76 fix |
| ModelSugo6 func_002E7080 | 0x4C | 1 | batch 76 fix (`extern SgXZ D_0036D7F8[7];` above it) |
| SceneStageSel func_002B4460 | 0x560 | 1 | batch 76 fix (two-definition `d`; the `ss_inf` inline above it) |
| StatePreBattle func_00230F30 | 0x520 | 1 | template; `switch (D_00598C72[0] + 0xC)` / `+ 8` (cases in ascending order: the chain tests the highest first), `if (D_00598C58[0] > 0)` for `blez` (`!= 0` / `(s8)` 2 bad) |
| StatePreBattle func_00232060 | 0x520 | 1 | template; `GsPlayer *g = &SPGS->pl[p]; int c = g->chara;` at the top, `pad_trig()` / `pad_rep()` and `pad1_*` per player, `if (D_00598C74[0] != *s)` (the other operand order 15 bad), `D_00598B1C[D_00598B0C[0]].n` for the count |
| StatePreBattle func_00233120 | 0x580 | 8 | PARKED 94.6% (below) |

Runs: 3 fix checks + 10 template runs (~120 versions), plus the harness_all / check_parked / ninja
checks after each header step.

## Parked

- **StatePreBattle func_00233120** (0x580) 94.6%, 19 bad, same length: pure register colouring in two
  arms of the 0x40 branch (loads and their order are right). "Take from the other player" arm:
  original bit address a1 / player word a2, ours a2 / a1; "take" arm: cursor byte a0 / player word
  a1, ours a1 / a0. Found on the way: `o` must come from `SPBV->f68C` (with `D_00598B0C[0]` the pad
  block colours differently, 71.5%); the pick must be read as `D_00598C6C[p]` each time (a `u8 *m`
  pointer is reloaded after the owner-bit stores: 83.8%). Tried without effect: inline parameter
  orders, u32 / u8 parameters, a byte pointer in the inlines, two-definition and volatile reads of
  the player word / cursor, function-scope `me` / `cur` per arm, the player word through the view.
  File: `nonmatching/StatePreBattle/func_00233120.c` (re-run line in its header).
- Not retried (as the queue said): StatePostBattle func_0022BD20, func_0022BE00 (moved from staging).

## Header moves (one verified step each: harness_all, check_parked, ninja)

- types.h (StatePostBattle's local copies that other units also had; each other copy replaced by a
  pointer comment): `extern u8 D_004E186E[]`, `int D_004E2F98[]`, `int D_004E2FC8[]` (sc_ctrl.c),
  `s16 D_004E0FF0[]` (SceneMugenSel.c), `void func_00352660(void)` (StateConfig.c), `void
  func_001A6FD0(void)` (StateDemo.c), **`int func_001A4460(void)`** (StateBattle.c had `void`; it
  ignores the result and still matches), `void func_00105670(u64 *)` (RelayCamera.c). The local
  copies of `D_004E2E80` / `D_004E2E88` in the staging file were dropped (types.h has them since
  batch 75).
- types.h (for 0x2AB6A0): `extern u8 D_0038C9F0[]` (ModelSugo6.c, PartsSugo6.c dropped theirs),
  `func_001ADFA0(..., f32 v, f32 f1, f32 f2)` (ScenePreBattle.c dropped its copy), `func_0031DC50`
  with `u8 alpha`.
- New `include/StateShop.h`: `void func_002E60D0(int p)` (StateShop.c includes it; StatePostBattle.c).
- Unit-local (kept): StatePostBattle's `D_004CA8AC` (`u8 *[]` as sc_ctrl.c; SeManager.c's
  `Obj4CA8AC *` is the old conflict), `func_00311E40` with each unit's own record type (main-session
  decision), SceneCharaSel's `CsChara` / `CsSq` / `CsSqTbl` / `cs_nma` / `cs_nmb` and the string
  externs `D_00382A60` / `D_00398260` / `D_0038D8E0` / `D_0038D8E8`; StatePreBattle's
  `D_00598C6B`, `D_0038915C` / `D_00389178` (rodata pointer words outside the unit's range).
- Not moved: `mode_req` / `mode_step` / `spo_dd` (= StateBattle / StatePreBattle / Field copies;
  candidates for the next header clean-up, batch 74 notes).

## New idioms (copied into guide §6)

- StatePostBattle's ten idioms of batch 74 -> block "StatePostBattle (batch 74; ...; promoted in
  batch 77)".
- Batch 76's rule -> block "Scheduling order of independent chains (batch 76; ...; applied in batch
  77)".
- StatePreBattle block, three batch-77 lines: the menu-page shapes (both matched at the first
  compile), a byte read through its named array instead of a pointer so stores into another array
  do not force a reload, and the far-reaching colour effect of `SPBV->f68C` vs `D_00598B0C[0]`.

## What remains

- StatePostBattle: func_0022AF30 (0x560, FPU), func_0022BEA0 (0x540), func_0022DAF0 (0x1AD0, the
  update, three jump tables); parked 0x22BD20 / 0x22BE00.
- StatePreBattle: func_0022FB10 (0xCF0 VU0), func_00230900 (0x630), func_00232580 (0x770),
  func_002345D0 (0x7E0; with it in C the rodata range can grow to 0x37C060-0x37C150); parked
  0x231C50 / 0x233120.
- **Suggested next group**: StatePreBattle func_00230900 and func_00232580 (same page shapes; the
  two templates of this batch matched at the first compile), then StatePostBattle func_0022AF30 /
  func_0022BEA0 as queue item 81 plans.

## For the next review

- Part 3 went faster than budgeted (two 0x520 templates at the first compile): the StatePreBattle
  page family is cheap real-build filler; 0x230900 / 0x232580 could join item 79 or 81.
- func_00233120 and the backlog's register-colouring parks (0x22BE00, 0x231C50, ...) are the same
  class: loads and order right, two values swapped. A colouring study would be the next harness
  candidate with the most functions behind it (as the backlog already says).
- Button names: batch 76's notes call bit 0x80 "triangle"; in the PS2 pad word 0x80 is square,
  0x10 triangle, 0x20 circle, 0x40 cross. The C comments of this batch use the bit values.
- `staging/StatePostBattle.c` is deleted (the promotion is verified); batch 78 was told to read
  "whichever exists" - `src/StatePostBattle.c` has the same types.
