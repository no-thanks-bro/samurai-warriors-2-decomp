# Batch 20 - capped large-function pass on tu_00151020 (in the real build)

[V] = verified (harness / full build), [I] = inference. Runs = harness invocations for that
function, counting every `--variants` / `-f` run, diff-view re-runs, compile-error runs and
diagnostic runs.

## Result [V]

Stopped after 4 of the 8 allowed (working context getting long; the next functions in the
order are 0x6A0-0xD40 and need new struct views - see "What remains").

| addr | size | VU0 | result | runs | helpers / notes |
| --- | --- | --- | --- | --- | --- |
| 0x151C00 | 0x480 | no | MATCH | 2 | `set_b19C_6`, new `set_b19D_4` / `set_b19D_5`, `min16`, `E80` view |
| 0x155830 | 0x530 | yes | MATCH | ~20 (1 diagnostic) | `vu0AddVector`, `vu0CopyVector`, `vu0ApplyMatrix`, new `VU0_DISTANCE2XZ` macro, `jump_v` (static inline, twice), `vp`, `fx`, `mv_b1`, new `mv_b7` |
| 0x159340 | 0x600 | yes | MATCH | 6 | `vu0Distance`, `vu0ScaleVector`, `vu0AddVector`, `vu0CopyVector`; new `pos_sync`, `fade_tick`; `mv_b1`, `set_b9C_0` |
| 0x152DA0 | 0x680 | yes (leaf) | parked 99.8 % (1 bad) - branch layout: `b` to the next instruction after the last arm of an inline angle wrap, ours has the mtc1 hazard `nop` | 15 | `vu0SubVector`, `vu0Distance2XZ`, `vu0Micro30`, `fabsf_ee`, `wrap_pi`; `nonmatching/tu_00151020/func_00152DA0.c` |

- Matched 4,016 bytes (0x480 + 0x530 + 0x600) in ~43 runs = **~93 bytes per run** overall,
  ~143 bytes per run counting only the matched functions' runs. 0x155830 cost most: finding
  that a float-returning VU0 helper is never inlined inside an inline wrapper (6 runs) and
  then keeping the wrapper's pointers unfolded.
- Full build OK after 0x155830 and after 0x159340 (and again after the parked attempt's struct
  fields): `OK   build/SLUS_214.62: sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches`.
- `ninja progress`: **6.891 % (152,640 / 2,215,120 bytes; 654 / 4974 functions)**,
  tu_00151020 58/72, 22,496 / 60,240 B. No rodata emitted by any of the three (all float
  constants are `lui`/`ori`).
- Header changes were checked with `mwcc_try.py --data` on all 50 `src/*.c` and, read-only, on
  `staging/StateConfig.c` (30/30 match): all clean; the staging file needed nothing.

## New idioms (also in decomp_guide.md section 6 / 7)

1. **Float-returning VU0 helpers are never inlined inside another inline** (static or not,
   used once, straight-line, or rewritten to return through a pointer: `jal vu0Distance2XZ`,
   `jal vu0Sqrt`; vu0AddVector - no asm output - is inlined in the same place). Write the asm as
   a statement macro inside the wrapper:
   ```c
   static inline f32 jump_v(Gnd *g, Obj4F5940 *r) {
       E80 *s = (E80 *)(r->data + 0x80);  Gnd *a = vp(g);
       if (g->b18_1 == 1) { f32 d; VU0_DISTANCE2XZ(d, &a->f20, SPR_VEC); ... }
   ```
2. **Identity inline keeps a pointer unfolded**: `Gnd *a = vp(g);` (`static inline void *vp(void
   *a) { return a; }`) gave the original's `addiu a0, s0, 0xD0` ... `addiu v1, a0, 0x20` while the
   bit test still reads `0xE8(s0)`; `s` declared before `a` put g in a0, s in a1 (0x155830).
3. **Table base + constant index as two `addiu`s**: `inline Rec48 *fx(Rec48 *t, int i) { return
   &t[i]; }`, `fx(FXT, 21)` with `#define FXT ((Rec48 *)((u8 *)D_0039C4F0 + 0x10))` (plain C
   folds 0x10 + 0x5E8).
4. **Load in the first float test's delay slot, stored later**: block-local read before the
   `if`: `{ f32 h = GND(o)->f10; if (mv->f44 < -0.0001f && o->f40.y > 0.0001f + h) { o->f40.y =
   h; ...` (0x155830).
5. **Per-case `Mov *mv = &o->m;`** when the original computes `o + 0x1E0` inside each case
   (function scope with initialiser: computed at entry, 98.4 %) (0x159340).
6. **`(s8)(a && b)`** for `dsll32/dsra32 24` between a materialised `&&` and a bit store
   (0x151C00); **`v ? 1 : 0`** keeps the `andi 1` before a bit store's `sll` (`!= 0` drops it,
   0x159340).
7. **Identical asm text is not independent**: defining an unused volatile `abs.s` inline changed
   the unit's non-volatile `fabsf_ee` colouring in 0x152DA0 (98.8 % -> 99.8 %). Not used in the
   unit (it could move the matched users of `fabsf_ee`); only in the parked file.

Also confirmed (already in the guide): game MIN of two s16 as an inline with returns used twice
in `x > 0 ? x : 0` (min16, like neg0); inline VALUE arguments read before the body
(`act_in(Atk *t, f32 f)` gets `o->m.f3C` before its null test, 0x152DA0); the record pointer
as inline parameter keeps `0xFD60 + 0xB8` unfolded (`ue_fl`, 0x152DA0); `c = 0` before the
bit-setter inline fixed an `andi v0/v1` register (0x151C00); declaration-order permutations
(`mv, cm, ot`: 74 -> 92 %, 0x152DA0); `(int)t->f05` for `lbu; cvt.s.w` without the unsigned
fix-up.

## New struct fields / prototypes

- `include/types.h` Chara: `struct Chara *f16C` (0x16C; was inside pad168, now `pad168[4]` /
  `f16C` / `pad170[2]`) and `u8 f181` (was `pad181`). Offsets [V], meanings [I].
- `include/vu0.h` (end): `VU0_DISTANCE2XZ(r, a, b)` statement macro with the rule above.
- Unit-private (tu_00151020.c): `E80` moved up and extended (`f14` float at +0x94 of the
  record), `MdlRes.f130` (0x130, func_00151C00 stores it in `o->f1B4`), `Atk.f05` (first active
  frame, was pad), `UnitE.fB8` (0xB8 flags), `Gnd` (Chara + 0xD0 view: `f10` ground height,
  bitfield byte at +0x18, `Vec f20`) with `GND(o)`, `Rec48` / `FXT` / `fx()` (0x48-byte effect
  records at D_0039C4F0 + 0x10), `Pose40` (func_0016BB50 result), inlines `set_b19D_4`,
  `set_b19D_5`, `min16`, `mv_b7`, `vp`, `jump_v`, `pos_sync` (the tail of func_001659F0),
  `fade_tick`. Prototypes: `D_005BD9C0[]`, `func_00277F70`, `func_0025C3B0`, `func_00278100`,
  `func_001D7530`, `func_001D7FF0`, `f32 func_002780E0(int)`, `func_001D71F0`, `func_001D7060`,
  `void *func_00169350(Chara *, int)`, `Pose40 *func_0016BB50(int, int)`,
  `func_001616B0(Vec *, void *)` (same form as tu_00161620.c's local one).

## Guide defects fixed

- Section 7 said a twice-used inline wrapper's helpers are inlined once the wrapper is
  `static inline`; true only for helpers without asm outputs - corrected, with the macro form.
- Section 4 table rows for types.h / vu0.h extended.

## What remains in tu_00151020 (14 asm, 37,744 B)

- Parked (nonmatching/tu_00151020): 0x152B30 94.8 %, 0x152DA0 99.8 % (new), 0x156AF0 96.7 %,
  0x1589F0 86.3 %, 0x159190 89.6 %, 0x15EB70 97.8 %.
- Never attempted, ascending: 0x156450 0x6A0, 0x15DF70 0xA60, 0x15EE50 0xD20 VU0, 0x156EB0
  0xD40 VU0 (the action setter), 0x154380 0x1290 VU0, 0x15AEF0 0x1350, 0x159A80 0x1470 VU0,
  0x15C640 0x1930 VU0.
- Hints for 0x156450 (looked at, not started): 45 calls of func_00137098 = fmodf(x, 2pi) through
  a double-evaluating wrap macro (`pi < F ? F - 2pi : ...`, F re-evaluated per use) on three
  angles of 0x70-byte records into 0x20-byte records, in three loops over three model objects:
  `(Mdl *)o->f11C` (types.h has `int f11C`: use a cast view; fields 0x1E8/0x1EC, 0x208, 0x20C
  bits, 0x210 sub-block, 0x218) and `->f44` of Chara + 0x290 / + 0x300 (`addiu a0, s5, 0x290;
  lw 0x44(a0)` unfolded while the bit test reads 0x2DC(s5) - the `vp()` idiom again). The first
  loop compares unsigned (`sltu`, `beqz` guard), the other two signed (`slt`, `blez` guard).
