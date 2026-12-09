# Batch 151 — tu_001F2180 from scratch (harness only)

## Summary

- New staging file `staging/tu_001F2180.c`, written from scratch for the file map's row
  0x1F2180–0x1F5F00 (49 functions, 0x3D80 bytes): **47 of 49 functions MATCH** in the
  harness (0x3860 bytes of code), **2 parked** (func_001F4A20 67.1%, func_001F51C0 97.1%;
  0x520 bytes) in `staging/nonmatching/tu_001F2180/`. The large one (func_001F2780, 0x520)
  matched too.
- What the unit is: the **battle-map units** (types.h `Unit88`, `D_004E5BE0.unit[0x184]`;
  here the view `T1F2U`): the per-frame think (func_001F4140 walks the units within a time
  budget; func_001F3F80 / func_001F3FE0 run the move kind u->f7B through func_001F3EF0 and
  the state u->f7A through func_001F3B30 / func_001F3BC0), the path steps (func_001F3410
  with func_001F3320 / 3270 / 3210 / 2FE0 / 2CA0), the fights between units (func_001F2780
  with the damage func_001F2370 / func_001F2180), the target searches (func_001F51C0,
  func_001F5480 / func_001F5620 over the groups, func_001F5880) and the script setters that
  sc_ctrl.c, tu_001DB650.c and others call (func_001F42B0, 5A90, 5C10, 5D00, 5DC0, 57C0).
- Data: no .data / .bss of its own. `.rodata` = four jump tables 0x37B350–0x37B400
  (`tools/rodata_range.py --staging staging/tu_001F2180.c`: all four "ok"; 0x37B350 and
  0x37B370 used by func_001F2780, 0x37B390 by func_001F3EF0, 0x37B3B0 by func_001F42B0).
  mwcc_try `--data` checks all four OK.
- Checks: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_001F2180.c --data` (live
  `include/`) → 47/47 match, 4 data OK; `tools/verify.sh staging/tu_001F2180.c` →
  VERIFY PASS. Both parked files rechecked against the live `include/`
  (`--variants staging/nonmatching/tu_001F2180/<f>.c`: 67.1% and 97.1%).

## Per-function table

Run counts were not kept for every function (the batch ran across a context reset); where
known they are given.

| function | size | what | runs / what made it match |
|---|---|---|---|
| func_001F2180 | 0x1F0 | after the damage: t's fall test, kill count through `*n` | `!(d > m * (n - 1))` bound-first; `int w = u->f52;` before the if, `d = w - v` inside; declare k, n, r, v in that order |
| func_001F2370 | 0x380 | damage to a unit (life of the battle entry or the unit's own f52 / f4E) | `x = MAX(x, lo)` self-assign; `dmg = l->f2 - dmg` reuses dmg's register |
| func_001F26F0 | 0x90 | attack tick | — |
| func_001F2780 | 0x520 | one unit's attack on another: interval, damage formula (group strength, modes, morale), func_001F2370 / func_001F2180 / func_0017D360 / func_001F4880 | 5 runs; see "New idioms" (max.s inline, `dmg *= r` on its own line, `int side`, `side >= n ? 0 : tbl[side]`, `z = !(res != 0)`, the call's product in a block) |
| func_001F2CA0 | 0x340 | move u->f30 towards t by the speed step; far flag u->f84 0x80; heading through vu0Micro30 | 3 runs; vu0.h `fabs_bits` / `vu0Micro30` / `wrap_h`; `int now = D_004E2FAC[0]; int dt = now - u->f6C; f32 step = dt * u->f24;` |
| func_001F2FE0 | 0x230 | path step | `*(u64 *)&q = *(u64 *)src`; `T1F2Bool on = *(volatile u8 *)&...` then plain reads |
| func_001F3210 | 0x60 | path helper | — |
| func_001F3270 | 0xB0 | path helper | — |
| func_001F3320 | 0xF0 | path helper | — |
| func_001F3410 | 0xE0 | path step driver | — |
| func_001F34F0 | 0xE0 | chase: target search + func_001F4880 | — |
| func_001F35D0 | 0x50 | state helper | — |
| func_001F3620 | 0xA0 | state helper (func_001F4880) | — |
| func_001F36C0 | 0x1D0 | fighting state (func_001F2780) | `switch (k) { case 2: case 3: ...; default: }` for `beq 3; beq 2` |
| func_001F3890 | 0xE0 | state move | — |
| func_001F3970 | 0x1C0 | state move | — |
| func_001F3B30 | 0x90 | state dispatch (f7A) | — |
| func_001F3BC0 | 0x90 | state dispatch (f7A) | — |
| func_001F3C50 | 0xE0 | move kind | — |
| func_001F3D30 | 0x40 | move kind | — |
| func_001F3D70 | 0x90 | move kind (func_001F5480) | — |
| func_001F3E00 | 0x90 | move kind (func_001F5620) | — |
| func_001F3E90 | 0x60 | move kind (func_001F5880) | — |
| func_001F3EF0 | 0x90 | move-kind switch (jump table 0x37B390) | `case 4: break;` added for the 6-entry table |
| func_001F3F80 | 0x60 | think (state) | — |
| func_001F3FE0 | 0x30 | think (move) | — |
| func_001F4010 | 0x130 | one unit's think (called by tu_001BF8E0 too) | — |
| func_001F4140 | 0x170 | all units' think within the time budget | — |
| func_001F42B0 | 0x220 | setter (sc_ctrl.c / tu_001DB650.c; jump table 0x37B3B0) | body written on `Unit88 *u` directly (types.h prototype) |
| func_001F44D0 | 0x100 | value by kind (tu_0017D360 calls it) | one result variable, if / else-if chain |
| func_001F45D0 | 0xE0 | float value of a unit | — |
| func_001F46B0 | 0x80 | test (func_001F45D0) | — |
| func_001F4730 | 0xF0 | group helper | `*(u64 *)&q = *(u64 *)src` |
| func_001F4820 | 0x60 | group helper | — |
| func_001F4880 | 0xE0 | fight / engage flag setter (many callers) | — |
| func_001F4960 | 0xC0 | test u against v (tu_00197AB0 calls it) | — |
| func_001F4A20 | 0x260 | **PARKED 67.1%** | see "Parked" |
| func_001F4C80 | 0x2F0 | free-cell search around u | block-local temp declared first (stack c, b, o, a, p); `has = l->f1C != NULL; if (has)` |
| func_001F4F70 | 0x1D0 | target by level (tu_001D5280 calls it) | loop init `v = &T1F2_UNIT[4], i = 4`; invariant fields into locals before the loop; `lv <= n - v->f74`; `UnitCell c` for the 0x60 frame |
| func_001F5140 | 0x80 | helper of func_001F5DC0 | — |
| func_001F51C0 | 0x2C0 | **PARKED 97.1%** | see "Parked" |
| func_001F5480 | 0x1A0 | search over the groups | — |
| func_001F5620 | 0x1A0 | search over the groups | — |
| func_001F57C0 | 0xC0 | the unit standing in for u (sc_ctrl.c) | — |
| func_001F5880 | 0x210 | nearest enemy unit / list entry | `v = &T1F2_UNIT[1]; if (side != v->f79) return v;`; unit[0].f79 through `D_004E5C59`; side declared before n |
| func_001F5A90 | 0x180 | setter: join a group (sc_ctrl.c, tu_00343F40) | — |
| func_001F5C10 | 0xF0 | setter (many callers) | `Unit88 *` parameter, cast inside |
| func_001F5D00 | 0xC0 | setter by side (sc_ctrl.c) | — |
| func_001F5DC0 | 0x140 | setter (many callers) | `Unit88 *` parameter, cast inside |

## Parked

- **func_001F4A20** (0x260) — 67.1% (53 bad, 149 / 147 insns), class: hoisting / colouring.
  The pragma sweep (`tools/pragma_variants.py`) changes nothing (67.1%). The original
  hoists `u->flags & 0x20000` (v1) and u's entry above the first loop; our C keeps them in
  the loop and the colouring follows. Versions `best` and `hoist` (65.8%) in the file.
- **func_001F51C0** (0x2C0) — 97.1% (6 bad, 175 / 175), class: s-register colouring only
  (the result r and the counter i swap). Pragma sweep: best is the plain form
  (rebuildconditionals off 94.9%).

## New idioms (for the guide at the promotion)

- **Load order of `global - field`** (func_001F2CA0): `(f32)(D_004E2FAC[0] - u->f6C) *
  u->f24` loads the field first into a1 and swaps the `subu` and the `mul.s` operands;
  `int now = D_004E2FAC[0]; int dt = now - u->f6C; f32 step = dt * u->f24;` gives the
  original `lw a0, f6C; lw a1, global; subu a0, a1, a0` and `mul.s f21, f1, f0` (98.1% →
  MATCH; `int dt = global - field` alone fixes only the mul.s).
- **A product that ends in a factor from much earlier** (func_001F2780): `dmg = k * f54 /
  f56 * r` gives `mul.s f20, f3, f0`; `dmg = k * f54 / f56; dmg *= r;` gives the original
  `mul.s f20, f0, f3`. The max.s comes from a one-instruction inline (`t1f2_fmax`, the
  same as SceneTitle.c's `st_fmax`) with the `8.0f *` in its own `f32 k` statement.
- **`int side` for a `lbu` byte** kept across code (func_001F2780): `u8 side` adds an
  `andi v1, 0xFF` before the table bound test.
- **`v = side >= n ? 0 : tbl[side];`** gives `sltu v0; bnez; b; daddu s3, zero` (the
  `side < n ? tbl[side] : 0` form gives `sltu at; beqz`).
- **`z = !(res != 0);`** gives `sltu v0, zero, s3; xori s0, v0, 1` (`res == 0` gives
  `xor; sltiu`).
- **A call argument `a * b * c` converted to int**: `{ f32 k = dmg * u->f58;
  func(t, k * t->f5C, 1); }` keeps the operand order of the second `mul.s`.
- `*(u64 *)&q = *(u64 *)src;` copies an 8-byte struct so a0 is set before a1 for the call
  (func_001F4730, func_001F2FE0) — tu_00236970's rule again.
- A field reloaded right after a materialised bool test: `T1F2Bool on = *(volatile u8 *)
  &u->f48.x != 0;` with plain reads after it (func_001F2FE0).
- A function declared in types.h with `Unit88 *`: writing the body on `Unit88 *u`
  directly gives the original colouring (types.h already has f10, f14, f18, f7A, f80, f84);
  a `T1F2U *u = (T1F2U *)arg;` local swaps the s registers, a `#define` view adds 3 insns
  (func_001F42B0).
- Stack order: locals declared earlier get higher addresses; a block-local temp must be
  declared first to get the top slot (func_001F4C80: c, b, o, a, p).
- `T1F2Bool has; ... has = l->f1C != NULL; if (has)` gives `lw v1; sltu v0`
  (func_001F4C80).
- `v = &T1F2_UNIT[1]; if (side != v->f79) return v;` keeps the address in v0 with
  `lbu 0x79(v0)`; unit[0]'s f79 is read through its own symbol `D_004E5C59`
  (func_001F5880).
- Loop init order: `for (v = &T1F2_UNIT[4], i = 4; ...)` puts the `addiu t1, 4` after the
  other set-up (func_001F4F70, func_001F5880).
- Loop-invariant fields read into locals before the loop, in the original's register order
  (func_001F4F70: `g = u->f0C->f09` before `lv = u->f74`).
- Bound-first compares: `lv <= n - v->f74` gives `slt at` (func_001F4F70); `!(d > m *
  (n - 1))` the same (func_001F2180).
- The `slti at; bnez skip; li 9` clamp is `v > 9 ? 9 : v` (`t1f2_set74`, func_001F4F70).
- `x = MAX(x, lo)` (self-assign) gives the b-over form with both arms; `dmg = l->f2 - dmg`
  reuses dmg's register (func_001F2370).
- `switch (k) { case 2: case 3: ...; break; default: ...; }` for `k == 3 || k == 2` gives
  `beq 3; beq 2` (func_001F36C0).
- `case 4: break;` added so MWCC emits the 6-entry jump table (func_001F3EF0).
- An early-loaded field with the subtraction later: `int w = u->f52;` before the if,
  `int d = w - v;` inside it (func_001F2180).
- Declaration order drives the s-register colouring: k, n, r, v (func_001F2180); side
  before n (func_001F5880).
- One result variable with an if / else-if chain gives the original's shared epilogue
  (func_001F44D0).

## Unit boundary (NEEDS FABLE: yes — boundary)

Result: keep the file map's row **0x1F2180–0x1F5F00** as one unit; no neighbouring row
joins it. Evidence:

- **Start (MovieTelop.c before)**: this unit uses none of MovieTelop.c's data (.bss
  0x582B70–0x582DE0, .sbss 0x39C5E0–0x39C5F0, .rodata 0x37B340–0x37B350); MovieTelop.c has
  its own `__FILE__`. Its rodata ends at 0x37B350, where this unit's first jump table
  starts. The start stays.
- **End (tu_001F5F00 after, asm, 0x1F5F00–0x1F6F20, then tu_001F6F20)**: the two rows call
  each other (func_001F6240 / func_001F63F0 from here; func_001F4880 from 0x1F5FA0 /
  0x1F64D0), and types.h treats func_001F42B0 ... func_001F6A10 as one setter family
  (tu_001DB650.c's comment too). But every cross-called function is global, no caller keeps
  a temporary register across them (no static-callee evidence), neither row has private
  data in common, and tu_001F5F00 has no .rodata (this unit's tables end at 0x37B400;
  tu_001F6F20's start at 0x37B480). Soft evidence only: **keep the rows**. If a later batch
  writes tu_001F5F00 in C, the same `T1F2U` view fits it; joining the rows would then be a
  free choice, not a matching need.

## Promotion list

- `src/tu_001F2180.c` = the staging file. `config/units.csv` row, between
  `MovieTelop,...` and `tu_001F6F20,...`:
  `tu_001F2180,c,0x1F2180-0x1F5F00,0x37B350-0x37B400,,`
- Parked: `staging/nonmatching/tu_001F2180/func_001F4A20.c` and `func_001F51C0.c` →
  `nonmatching/tu_001F2180/`; their placeholders stay asm in the file.
- Includes: common.h, types.h, macros.h, sc_ubase.h, tu_001DB650.h, tu_0021DBE0.h,
  tu_0018C480.h, **vu0.h** (`fabs_bits`, `vu0Micro30`, `wrap_h` for func_001F2CA0). No
  header changes needed; the file compiles against the live `include/`.
- Externs declared in the file (asm symbols, not in a header): `D_004FC4A8` (=
  D_004E5BE0.n), `D_004E5C59` (= unit[0].f79), `D_004E2F84` (u32 here, as in
  tu_00197AB0.c / ScenePreBattle.c; sc_ctrl.c has int), `D_004E2F88`, plus the ones other
  units already use (D_004E2F70, D_004E2FAC, D_004FC484, D_004FC4CC, D_004E2F9C ...).
- Local prototypes of other units' functions: func_001F9120 (`u8` as in tu_001F6F20.c),
  func_00182B70 (sc_ctrl.c), func_0017D360 (asm), func_001F7160 ... func_001F9FC0
  (tu_001F6F20.c), func_001F63F0 (tu_001F5F00, asm; func_001F6240 comes from types.h), and the Field.c /
  tu_001BF8E0 / tu_0021DBE0 ones listed at the top of the file.
- **Linkage**: all global. Called from other units: 0x1F4010, 0x1F4140, 0x1F42B0,
  0x1F44D0, 0x1F45D0, 0x1F46B0, 0x1F4880, 0x1F4960, 0x1F4A20, 0x1F4F70, 0x1F57C0,
  0x1F5A90, 0x1F5C10, 0x1F5D00, 0x1F5DC0 (`tools/users.py --unit-funcs tu_001F2180`).
  Same-unit callers only (left global, all callers match; static candidates, no register
  evidence checked): the other 34.
- **Prototype conflicts** (each file declares its own, so no compile conflict):
  types.h declares func_001F42B0 / 5C10 / 5DC0 (and 5F00 / 5FA0) with `Unit88 *` — this
  file defines 42B0 / 5C10 / 5DC0 with `Unit88 *` and casts to its `T1F2U` view inside.
  sc_ctrl.c declares func_001F57C0 / 5A90 with `Unit88 *` (here `T1F2U *`);
  tu_00197AB0.c declares 4960 / 4A20 with `T197Unit *`; tu_001D5740.c (`void *`, `Unit88 *`)
  and tu_001DB650.c (`TdbUnit *`) declare func_001F4880. Fine as is; a shared header
  would need one type (Unit88).
- Unit88 fields this file names in its view that types.h does not have yet: f54 (attack),
  f56 (defence), f64 (attack timer), f6C (last move time) — worth adding to types.h's
  Unit88 at some point (it already has f24, f30, f58, f5C).

## What remains

- In this unit: func_001F4A20 (67.1%, hoisting) and func_001F51C0 (97.1%, two s registers).
- Suggested next group: tu_001F5F00 (asm, 0x1F5F00–0x1F6F20, 11 functions, no rodata), the
  rest of the setter family; it can reuse this file's `T1F2U` view and helpers.

## For the next review

- **Boundary**: confirm "keep the rows" (above) before the promotion.
- The `int now = global; int dt = now - field;` load-order idiom (func_001F2CA0) and the
  `dmg *= r` split (func_001F2780) are both "statement boundaries fix operand order" cases;
  worth one guide line together.
- `tools/apply_variant.py` copies the template's head (inline helpers) into the staging
  file and can put externs in the middle; each time they had to be moved by hand.
