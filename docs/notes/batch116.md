# Batch 116 (harness only): tu_001D5740, battle helpers of the characters (0x1D5740-0x1D8470)

Queue item 116. Staging file `staging/tu_001D5740.c`, parked files in
`staging/nonmatching/tu_001D5740/`.

## Summary

- **17 / 20 functions MATCH** in the harness (0x1550 of the 0x2D30 bytes of text), checked with
  the live `include/` and `tools/verify.sh staging/tu_001D5740.c` (VERIFY PASS, 17/17).
  **2 parked**: func_001D5740 (0x290, 95.7%, order of two stores) and func_001D5B10 (0x50, 77.8%,
  order / registers of a table address). **func_001D5B60** (0x1500, 32 calls, FPU) stays asm;
  there was no budget left for a template.
- The unit works on the battle entry of a character, `D_004E5BE0.e[o->f178]` (types.h
  Obj4F5940, 0xC0; here the view `T57E`): pairing / release of two entries (0x1D5740 /
  0x1D59D0), the hit and death effects (0x1D7060 / 0x1D71F0 / 0x1D72F0), the pad rumble of the
  players (0x1D7530), guard / counter chances (0x1D76B0 / 0x1D7820 / 0x1D7A10), the flag object of
  a side (0x1D7BE0, slots D_004FC4AC), the unit list slots (0x1D80B0, D_004FC4D8 / E0), a camera /
  lock release (0x1D8280) and the battle tear-down (0x1D83F0, 13 calls).
- Unit-private views: `T57E` (0xC0), `T57Life` (+0x80), `T57Mot`, `T57XZ`, `T57Unit` (Unit88
  members types.h lacks), `T57Tmpl` (func_001BFC90's template, 0x88), `T57Gnd` (Chara+0xD0),
  `T57Cam`, `T57Fx`, `T57Flags`; `struct Atk` is completed locally (f28 / f2C); the enum `T57Bool`.

## Per-function table

"early" = matched before the context compaction of this session (no exact run count); the
counts after it are approximate (~) where they span the compaction.

| address | size | runs | what made it match |
|---|---|---|---|
| 1D5740 | 0x290 | 8 | PARKED 95.7% |
| 1D59D0 | 0x140 | early | `vu0CopyVector(&o->f1D0, SPR_VEC)`; `b->f80.f2 = b->f80.f4 = b->f80.f0;` (store order) |
| 1D5B10 | 0x50 | ~7 | PARKED 77.8% |
| 1D5B60 | 0x1500 | 0 | asm, not attempted |
| 1D7060 | 0x190 | (with 1D71F0) | the `\|\|` chain of the early returns (below); the f04 switch in source order 0/7/8/10/14, 1, 4, 2, 6, 5/11 (jump table jtbl_00378640) |
| 1D71F0 | 0x100 | ~10 | `if (!o->f11C \|\| o->f181 \|\| (u32)(o->f118 - 0x3D) < 3) return;`; t57_dieid inline switch with `return` (dead default copy after `b end`) |
| 1D72F0 | 0x240 | ~4 | `n > 30` (branch form `slti at`) instead of `n >= 0x1F` (value form `slti v1`); `mv = &o->m` inside `if (f)`; func_0016BD30's 5th argument 14 reuses the divisor register |
| 1D7530 | 0xB0 | early | the cast view `((GameState *)&D_004DEAB0)->pl[side].f42` keeps 0x4382 in the load displacement (the direct member folds it into %lo) |
| 1D75E0 | 0xB0 | early | draft |
| 1D7690 | 0x20 | early | draft |
| 1D76B0 | 0x170 | ~5 | T57Bool select for `8 <= c < 12`; the 0 / 1 tail as an enum if / else (below) |
| 1D7820 | 0x1F0 | ~5 | same tail; `>> 1` on the q->f2C arm |
| 1D7A10 | 0x140 | ~5 | `lv = u->f7C;` written before the `e->fB8 & 0x180` return (its load fills that branch's delay slot); the float threshold in an `int th` local before the rand test |
| 1D7B50 | 0x90 | early | locals `a`, `b` before `t57_target(a, b)` (inline arguments are evaluated right to left) |
| 1D7BE0 | 0x350 | ~4 | `if (has) { e = *slot; } else { create }` (keeps `beqz; nop; b common`); u64 copies of the x / z pair; wrap_h |
| 1D7F30 | 0xC0 | early | `p` computed before the call, `e = func_001776A0();` as its own statement; `l->f6 > l->f8` |
| 1D7FF0 | 0xC0 | ~4 | `T57Life *l = &e->f80;` used twice (`l->f8 = l->f6;` ... call ... `e->f78 = l->f8;`) keeps l in s0 |
| 1D80B0 | 0x1D0 | early | T57Bool side select, materialised `has` tests, D_004FC4D8 / E0 as incomplete `int[]` externs |
| 1D8280 | 0x170 | early | T57Cam locals c0 / c1 at the top, t57_held (enum result), t57_unlock(o, 0) (chained bitfield, below), func_001D5310 |
| 1D83F0 | 0x80 | early | draft (13 calls) |

## Parked

- **func_001D5740** (95.7%, 11 bad, scheduling): all exact but the end of each arm: the original
  keeps `b->fB8 |= bit;` before `D_004FC4AC.flag[k] = b;` (slot store in the delay slot of `b`);
  ours hoists the slot store above the `or`. Tried: inlines, a slot pointer, u32 / array / cast
  spellings, swapped order, the slots as members of D_004E5BE0 (ScenePreBattle.c's note: D_004FC4AC
  = D_004E5BE0 + 0x168CC; the cast view builds the address in a register, 48.2%).
- **func_001D5B10** (77.8%, 7 bad): `D_00368D90[kind][k]`; the original computes kind*4 (a2), k*2
  (v0), then the table address (v1). `(&D_00368D90[0][k])[kind * 2]` gets 83.3% (order right, sum
  order wrong; kept as a second variant in the parked file).

## New idioms (for the guide)

- *`sltiu at; beqz at, next; nop; b epilogue; ld ra`* (one early return that is not a direct
  branch to the epilogue): the **last operand of an `||` chain** of early returns,
  `if (!o->f11C || o->f181 || (u32)(o->f118 - 0x3D) < 3) return;` - the earlier operands branch
  straight to the epilogue, the last one skips the then-arm. A 3-case switch gives a `beq` chain,
  a separate `if` gives `bnez at, epilogue` (0x1D71F0, 0x1D7060; ~10 runs before this was found).
- *A load in the delay slot of a return branch* (`bnez a2, epi; lbu a3, 0x7C(a0)`): write the load
  before the test, `lv = u->f7C; if (e->fB8 & 0x180) return; if (lv == 0) return;` (0x1D7A10).
- *`bnez v0, L; nop; b RET; daddu v0, zero; L: li v0, 1`* (a 0 / 1 return kept as branches):
  `T57Bool r; if (!(t57_rand() % 100 < k)) r = T57_FALSE; else r = T57_TRUE; return r;` -
  `if (hit) return 1; return 0;` gives `sltu v0, zero, v0`; `if (x < k) r = T; else r = F;` 96.7%.
- *Branch vs value compare*: `n > 30` gives `slti at` + branch, `n >= 0x1F` `slti v1` (same
  rule as batch 112's `n > 2` / `n >= 3`).
- *A member pointer kept in an s-register across a call*: use the pointer twice
  (`l->f8 = l->f6; call(e); e->f78 = l->f8;`); used once, it is folded into `e + offset`.
- *`beqz has, else; nop; b common; <first insn of common>`* (an empty then-arm): the then-arm
  reloads the pointer, `if (has) { e = *slot; } else { ... }`; an empty arm or `if (!has)` gives a
  direct `bnez` (a switch on `has` matches too).
- *A float threshold before the rand*: `th = (... / 3.0f); if (t57_rand() % 100 < th)`; written
  in place, the rand update is scheduled first.
- *Reload after pointer stores*: a struct-typed global (`extern T57Flags D_004FC4AC`) is reloaded
  after a store through a pointer, an incomplete `extern T X[]` is not (0x1D5740's drops).
- *A chained bitfield store* (`andi v0, zero, 1` shared by both stores): an inline with an `int v`
  parameter, `t57_unlock(o, 0) { o->b19C_3 = v; o->b19C_2 = v; }` (0x1D8280).
- *Inline arguments are evaluated right to left*: compute them into locals first to fix the order
  (0x1D7B50).

## Unit boundary

- **Start 0x1D5740: kept, no hard evidence.** The only link to tu_001D5280 is the call
  func_001D8280 -> func_001D5310 (no register kept across it, no shared static data).
- **End 0x1D8470: kept, no hard evidence.** func_001D83F0 is the battle tear-down called by
  StateBattle.c (0x1D8470), StatePreBattle and tu_0023C8C0 - close to StateBattle in meaning but
  nothing joins the files.
- No .bss / .sbss of its own (D_004FC4AC / D8 / E0 are used by tu_001BF8E0, tu_001C3350,
  tu_0017DAE0, ScenePreBattle.c, tu_001D5280 too).

## Data

- `tools/rodata_range.py --staging`: **0x378640-0x378680** (jtbl_00378640, func_001D7060).
  jtbl_00378600 belongs to func_001D5B60 (asm): when it becomes C the range starts at 0x378600.
- .data 0x368D90-0x368EA0 is this unit's: D_00368D90 (only func_001D5B10, parked) and
  D_00368DE0 (only func_001D5B60, asm) - both stay `extern` while their users are asm.

## Linkage

All functions match as global; each has callers outside the unit (character code
tu_00151020.c / tu_00167600 / MotionManager.c, StateBattle.c and the PreBattle state for
0x1D83F0).

## Promotion list

1. `config/units.csv`: `tu_001D5740,c,0x1D5740-0x1D8470,0x378640-0x378680,,` right before
   StateBattle (asm 0x1D5B60 keeps jtbl_00378600 in front of the C rodata - check with the
   real build).
2. Declarations that differ from other units (fine apart, to reconcile when moved to headers):
   - `func_001D83F0` is already in types.h (comment "asm (StateBattle.c)").
   - `D_004FC4AC`: ScenePreBattle.c `extern PbFlag *D_004FC4AC[];`, here `extern T57Flags
     D_004FC4AC` (struct, needed for the reloads).
   - `D_0057E0A0`: tu_00151020.c `extern Pair8 D_0057E0A0[];`, here `T57Fx *D_0057E0A0[][2]`.
   - `func_001D76B0`: tu_00151020.c `(Chara *, Chara *, Atk *, Vec *)`, here `struct Atk *` /
     `QVec *`. `struct Atk` is only forward-declared in types.h; tu_00151020.c defines it, this
     file completes it locally (f28 / f2C) - move the definition to types.h at promotion.
   - `func_001C0060(int side, T57E *e)` (the callee reads a1); `func_0016BD30` takes 5 arguments.
3. Parked files: `staging/nonmatching/tu_001D5740/func_001D5740.c`, `func_001D5B10.c`
   (variants files: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_001D5740.c --variants
   <file> --short`).

## What remains

- func_001D5B60 (0x1500): the next lead is a gen_variants template; it uses jtbl_00378600 and
  D_00368DE0.
- The two parked functions (above).

## For the next review

- The `||`-chain shape (`beqz at; nop; b epilogue; ld ra` in the middle of early returns) and the
  "load written before the test" delay slot may explain other parked functions with one odd
  return branch or one extra nop.
- Five of the eight fixes after the compaction came from one `--variants` run each with 3-7 forms
  (scratch helper: a template built from the staging function with one line replaced).
