# Batch 44 - effect.c in the real build (capped: 12 never-attempted functions)

[V] = verified by a compile / the build, [I] = inference.

| point | effect C | progress headline |
| --- | --- | --- |
| start (3c239e2) | 136 / 163 | 10.590% (234,576 B; 968 / 4,974 functions) |
| end | 147 / 163 | 10.887% (241,152 B; 979 / 4,974 functions) |

End state [V]: `tools/dk.sh python3 tools/mwcc_try.py src/effect.c --short --data` -> `147/147 match`,
exit 0, no data items; `tools/dk.sh ninja` -> `OK   build/SLUS_214.62: sha1
fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches disc/SLUS_214.62 (2739504 bytes)`.
No change under `include/` (so `staging/ModelSugo6.c` and the other units are untouched).

## Per function

| addr | size | VU0 | result | runs | helpers / notes | data owned |
| --- | --- | --- | --- | --- | --- | --- |
| 0x1C8E10 | 0x210 | yes | MATCH | 2 | AddVector, ApplyMatrix, SubVector, Distance, ScaleVector; `Vec g, e, d` order (stack 0x60/0x50/0x40) | - |
| 0x1CE920 | 0x210 | no | MATCH | 1 | 14-case switch (compare chain), uninitialised argument locals (idiom 1) | - |
| 0x1CC550 | 0x220 | yes | MATCH | 2 | CopyVector, TransMatrix, Micro50, Normalize, OuterProduct (1CE7B0 basis); `Vec *p` declared before `Mat *m` | - |
| 0x1C6870 | 0x240 | no | parked 42.3% | 6 (+1 re-score) | unrolled-init-loop index form (below) | - |
| 0x1C9020 | 0x240 | yes | MATCH | 2 | ApplyMatrix, SubVector, OuterProduct x3, Distance, ScaleVector, AddVector; made `static`; idiom 2 | - |
| 0x1C9780 | 0x240 | yes | MATCH | 1 | 1C8E10 scaled by SPR 0xD6C; needs static 1C9020 | - |
| 0x1CA8D0 | 0x240 | yes | MATCH | 1 | SubVector, Normalize, ScaleVector, AddVector, Distance2XZ (`&s->v2B0` for its own addiu, as 1CAB10) | - |
| 0x1CB250 | 0x250 | no | MATCH | 2 | idiom 3 (factor in a local) | - |
| 0x1D2700 | 0x270 | no | MATCH | 1 | new `pk_w4` + `pk_ad`; 1D1FD0 made `static` | - |
| 0x1CD5A0 | 0x290 | lq/sq | MATCH | 2 | FX_VIEW_COPY (moved up), new FX_LINK3, idiom 4 | - |
| 0x1CC770 | 0x2B0 | yes | MATCH | 1 | Micro80 / Micro70, CopyVector, MulMatrix, CopyMatrix | - |
| 0x1CFDB0 | 0x2B0 | yes | MATCH | 1 | 1CFCC0's camera block + SubVector, OuterProduct, Normalize, ScaleVector, AddVector | - |

Matched 11 functions, 6,576 bytes. Compile-compare runs: 14 tuning runs (5 whole-file, 9
`--variants`; one of the 1C6870 variants files was broken by a heredoc and only compile-errored,
counted anyway) = 470 bytes per run; plus 3 check runs (2 whole-file `--data`, 1 re-score of the
parked file). Bytes per run: R1 528 (1CE920), R2 544 (1CC550), R3 1,104 (1C8E10, 1C9780),
R4 576 (1C9020), R11 576 (1CA8D0), R12 592 (1CB250), R13 624 (1D2700), R14 656 (1CD5A0),
R16 1,376 (1CC770, 1CFDB0); R5-R9 (1C6870) matched nothing. No function owns a literal or a
jump table (float constants are lui/ori immediates); units.csv unchanged [V].

## The register rule and the reload model

- Register rule (static callee keeps registers), applied twice [V: the callers matched at once]:
  - `static void func_001C9020` (callers 1C8660 / 1C8E10 above it, 1C9780 below): 1C9780 keeps
    a0 (no set-up for the second call), t2 (flags) and t3 (a) across both calls.
  - `static int func_001D1FD0` (only caller 1D2700): 1D2700 keeps the func_00106D50 result in a3
    across it. Whether the plain forms would fail was not tested [I]; the asm leaves no other way.
  - No v0 / v1 question came up; whole-file runs after each change: every other function still
    matched [V].
- Reload model [V]: 1CE920 reloads the .sbss scalar D_0039C51C after the stores through the record
  (plain `extern u32`); 1CFDB0 reloads D_0039C4C0 after the camera-copy stores and the VU0 blocks,
  and one load serves both operands of its SubVector; 1CB250's record fields reload after stores
  through the record. All came out of plain C.

## New idioms (also in guide section 6, "effect (batch 44)")

1. *Arguments unset by some switch arms* = uninitialised locals (1CE920):
   `int f; int id2; int s; switch (id) { case 4: case 0x55: case 0x56: f = 0; s = 1; break; ...
   case 3: id2 = 4; s = 1; break; } r = func_001CD830(id, f, id2, o);` - the default arm leaves
   all three unset; MWCC coalesces them into a1 / a2 (the parameters' entry registers).
2. *Constant vector stores first in the arm* (1C9020): `ax.x = 0; ax.y = 0; ax.z = 1.0f; ax.w = 0;
   k *= a->fC; c = &a->v70;` (after `k` / `c` the 1.0f store moves last: 12 bad).
3. *Factor in a local for the mul operand order* (1CB250): `f32 a = (f32)(c * 2) * (dt * dt);
   n->fC += a * n->f0 / dt;` (one expression puts the field load first: 2 bad).
4. *Preset-flag predicate on the record pointer* (1CD5A0): `int t = 1; if (!(e->f34 & 0x400) &&
   !(e->f34 & 0x800)) t = 0; return t;` keeps branches; on a u32 parameter it is `sltu` (21 bad).
5. *16-qword packet through inline returns* (1D2700): `pk_w4` / `pk_ad` per qword, plain 64-bit
   shift/or expressions for BITBLTBUF / TRXPOS / TRXREG / GIF tags.
- Guide fix: section 6 "Switch" said compare chains are for <= 5 cases; 1CE920 has 14 sparse cases.

## Parked

- **0x1C6870** (0x240, 6 tuning runs, best 42.3% rolled / 37.3% unrolled):
  `nonmatching/effect/func_001C6870.c` (a `--variants` file; re-run
  `tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants nonmatching/effect/func_001C6870.c --short`).
  Residual (unrolled-init-loop index form): the original unrolls the 15-group reset loop 5x with a
  `mult i+k, 0x350` and `sll i+k, 2` per copy (bases and 0x350 hoisted). Tried: FxGrp members /
  casts, int-index inlines, `u32` / `int` i, two loops, `opt_strength_reduction off`, with
  `opt_propagation off`, the loop trio: rolled with pointer IVs (71-78 insns); the struct view
  `FxGrpV {FxN1 n1; FxN2 n2; FxLists n3; t1; t2; t3}` unrolls 5x but strength-reduces (123).
  The INCLUDE_ASM line is back; its prototypes stay in src/effect.c.

## Types and declarations (certain from the matches)

- FxSub: `Mat m320` (local frame; flag bit f2AC_1). FxNodeA = 0x380 / FxNodeB = 0x390, the sizes
  of the Fx55F3A0 / Fx526730 pool records.
- FxFrc (a1 of 1C8660 / 1C8E10 / 1C9020 / 1C9780): `f4` (second strength), `fC / f10 / f14 / f18`
  (swirl strengths for 0x100 / 0x200 / 0x400 / 0x800), `v30` / `v50` (second step / attractor),
  `v70 / v80 / v90 / vA0` (swirl centres).
- FxLists: `union { int fF8; u8 bF8; }` (1CD5A0 writes / compares the word, 1CCC00 reads the byte
  and now uses `bF8`; still matches [V]).
- FxBfeObj: `f24` (f32 rate decay). FxCam: `v1C0` / `v1D0` (eye / target).
- New: `Fx59AB28 {pad0[0x50]; FxLists *l[8];}` + `extern Fx59AB28 D_0059AB28[]` (0x70 per side);
  `FX_LINK3`, `fx_l_fading`, `pk_w4`. Moved up: D_00364B20 / D_00364B70 externs (top),
  `func_001FA700` prototype (top), D_004849C0 / D_00484390 (above 1CA8D0), FX_VIEW_COPY (above
  1CD5A0).
- Local prototypes added: `func_001D2C50`, `func_001D1740`, `func_001FA1A0`, `func_00217F50`,
  `func_00102380` (1C6870, parked), `float func_001FA700(void *)` (as SecretsScene.h), `int
  func_0016B230(Chara *)` (as tu_00151020.c), `int func_001CF3D0(int, Vec *)`, `u32 *func_001D2700`
  callee `int func_00106D50(int, int)`, `func_00249D30` / `func_00249D60`, `func_001C9FE0(FxLists *,
  FxBfeObj *, int, u32, int *)`, `Fx5743A0 *func_001D1C10(void)`, `static func_001CDAA0` forward
  declaration; `extern u32 D_0039C51C`. No `include/effect.h` candidate is needed by another
  C unit.

## Linkage changes

- `static func_001C9020` (forward `static` prototype above 1C8660), `static func_001D1FD0`.
- 1CC550, 1CD5A0, 1C8E10, 1C9780, 1CA8D0, 1CB250, 1D2700, 1CC770, 1CFDB0, 1CE920 non-static (their
  C callers are all below them or in asm; 1CE920 is called from three asm units).

## What remains in effect (16 asm)

- Parked (8): 0x1C7E30, 0x1C9D30 (blocked by 1C7E30), 0x1CB770, 0x1CF3D0, 0x1D3110, 0x1C6870
  (new); 0x1D3230 / 0x1D3350 (1D3110 family, untried).
- Left for later (3): 0x1C9FE0 (0x5A0, needs 1C7E30), 0x1CDD10 (0x4F0), 0x1D0F10 (0x570).
- Eligible (5), ascending: 0x2C0 0x1D1480 (calls 1D2700, now C); 0x2D0 0x1D2430; 0x310 0x1CAC20
  (its callees 1C8E10 / 1C9780 / 1CA8D0 / 1CA580 / 1CA730 are now all C: check whether it keeps
  registers across them before tuning - they may need `static`); 0x330 0x1D1740; 0x370 0x1C99C0
  (VU0).

## Files

- Changed: `src/effect.c`, `docs/decomp_guide.md`. New: `nonmatching/effect/func_001C6870.c`,
  `docs/notes/batch44.md`. Scratch (ignored): `scratch_batch44/`.
