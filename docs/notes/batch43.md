# Batch 43: ModelSugo6.c, second group (harness only)

Scope: 20 never-attempted functions of `staging/ModelSugo6.c` (the batch's cap), harness
only: no `configure.py`, no `ninja`, no writes outside `staging/ModelSugo6.c`, this file and
`scratch_batch43/` (git-ignored).

**Result: 19 of the 20 attempted functions MATCH, 1 parked; 1 more is blocked.** The unit now
has 47 of 57 functions matched, 8,320 of 12,976 bytes (64.1%; batch 41: 28 functions, 2,864
bytes). Gain this batch: 19 functions, 5,456 bytes. Final harness run on the whole file:
`mwcps2-3.0.1b210-060308 -O4,p ... 47/47 match`, exit 0, `--data` clean
(`data OK .rodata size 0x30 @ 0x38f080`, `data OK .rodata size 0xd @ 0x38f0b0`). The 28
functions of batch 41 still match.

## Per-function table

"runs" = compile-compare runs that served the function, up to the one where it matched
(a whole-file run counts once for every function in it). The final confirmation run is not
counted.

| addr | size | VU0/FPU | result | runs | helpers / data owned / notes |
|---|---|---|---|---|---|
| 0x2E6190 | 0x1A0 | VU0+FPU | MATCH | 1 | vu0CopyVector, vu0ApplyMatrix (camera D_0039C4C0 + 0xC0 / + 0x100), vu0ScaleVector(1/w), `fabsf_ee`; inline `sg_clip_out` |
| 0x2E6540 | 0x150 | FPU | MATCH | 1 | `fabsf_m` (matching constraint) + `fabsf_ee`; constant-temp `lui v0; ori v1, v0` came out by itself here |
| 0x2E6690 | 0x150 | FPU | **blocked by 0x2E64B0** | 0 | keeps f3 (its argument) live across `jal func_002E64B0`: needs 0x2E64B0 as static C |
| 0x2E6F10 | 0x170 | FPU | MATCH | 1 | inline `sg_quad` = `((int)((pi + a) / (pi/4)) + 1) / 2 % 4`; D_0036D7C0[q][q][q] |
| 0x2E70D0 | 0x1B0 | VU0 | MATCH | 1 | Sub, Distance2, Add, Scale, Normalize, Distance, Scale, Add, Scale(-1), Add; SPR 0x700000C0 |
| 0x2E76F0 | 0x1F0 | VU0+FPU | MATCH | 1 | vu0Micro50, vu0MulMatrix (SPR 0x70000000), CopyVector; **owns jtbl_0038F080 (0x30)**, data OK |
| 0x2E78E0 | 0xC0 | - | MATCH | 4 | opt_rebuildconditionals off + bound written first (`... > i`), see idioms |
| 0x2E79A0 | 0xC0 | - | MATCH | 3 | the same as 0x2E78E0 with `m[1]` (fix carried over) |
| 0x2E7BC0 | 0x120 | - | MATCH | 1 | alloc SgObjB; search loop over `SG_GAME->pl[j].f22`; func_00149960 |
| 0x2E8170 | 0x110 | VU0+FPU | MATCH | 1 | CopyVector, Micro50, MulMatrix; `m[0].x = m[1].y = m[2].z = 0.8f` |
| 0x2E8280 | 0x120 | - | MATCH | 2 | bitfield tests b4/b5/b6; `int j, b, f;` (j declared first) |
| 0x2E8420 | 0xE0 | - | MATCH | 1 | alloc SgObjE (0x5E0) |
| 0x2E8570 | 0x160 | VU0 | MATCH | 1 | AddVector, Micro50, MulMatrix; reads D_0038F020 (extern) |
| 0x2E86D0 | 0xA0 | - | MATCH | 1 | `e = D.e` once, `D.e->f5D0[j]` reloaded after the call |
| 0x2E87D0 | 0xA0 | - | MATCH | 1 | alloc D.f (SgObjD, 0x190) |
| 0x2E8A90 | 0x90 | - | MATCH | 1 | **owns "ModelSugo6.c" @ 0x38F0B0 (0xD)**, data OK; func_001026A0 |
| 0x2E8CA0 | 0x90 | - | MATCH | 1 | `SgBlk *const b`; frees mdl[21] and tex |
| 0x2E8D30 | 0x140 | FPU (f20) | MATCH | 2 | opt_rebuildconditionals off; passes its float to func_002E7ED0 |
| 0x2E8EB0 | 0x1B0 | VU0 | MATCH | 2 | GS packet (Bullet.c's PKT_SP / PKT32 form), vu0FTOI4Vector |
| 0x2E9140 | 0x210 | - | **parked 96.2%** (5 bad) | 7 (+1 compile error) | pragma conflict, see "Parked" |
| 0x2E9350 | 0xF0 | - | MATCH | 2 | opt_rebuildconditionals off |

Not attempted (cap reached): 0x2E67E0 (0x1B0), 0x2E72F0 (0x290, skipped as too long for the
end of the session), 0x2E7D30 (0x1A0), 0x2E88B0 (0x180), 0x2E8B20 (0x180), 0x2E6990
(0x510, left for a later session as asked).

Changed in batch 41's functions (same code, re-verified): `func_002E7ED0(int i, f32 t)` now
passes `t` to `func_002E7D30(SgObjB *, f32)` (its caller 0x2E8D30 sets f12, and 0x2E7D30 reads
f12); `SgBlk.f` is an `SgObjD *`, so 0x2E8870 / 0x2E8A30 / 0x2E8A80 use `&p->m`.

## Runs and bytes per run

15 compile-compare runs: 7 whole-file runs (one of them a compile error: a missing
prototype) and 8 `--variants` runs (2 for 0x2E78E0, 6 for 0x2E9140).

| run | kind | new MATCH bytes |
|---|---|---|
| 1 | whole file, group 1 (7 functions) | 832 (7BC0, 8420, 86D0, 87D0) |
| 2 | whole file | 288 (8280) |
| 3, 4 | variants 0x2E78E0 | 192 (run 4) |
| 5 | whole file, group 2 (5 FPU/VU0 functions) | 2,240 (79A0 + all five on the first compile) |
| 6, 7 | whole file, group 3 (4 dispatchers) | 992 (8EB0, 9350, 8D30; run 6 = compile error) |
| 8-13 | variants 0x2E9140 | 0 |
| 14 | whole file, 3 functions | 560 (8A90, 8CA0, 8170) |
| 15 | whole file, 1 function | 352 (8570) |

5,456 bytes in 15 runs: 364 bytes per run (batch 41: 179). "Draft several, compile once"
matched 16 of 20 on their first compile; the VU0/FPU group went 5 for 5.

## New idioms (verified in this batch)

- **`slt at` for a loop test against a computed bound: write the bound first.** The original
  `slt at, s2, v1; bnez at` (bound in v1) came from `for (i = 0; (D_005C127F[0] == 1 ? 0x50 :
  0x39) > i; i++)`; `i < (...)` gives `slt v1, s2, v1; bnez v1` (0x2E78E0; `!((..) <= i)`
  also matches, `!(i >= ..)` does not). Same rule as batch 40's `m > q->f3`, now in a loop.
- **Constant-arm ternary in a loop bound = `opt_rebuildconditionals off`**, and the pragma
  is what adds the padding nops: `bne a0, v1, L; nop; b J; li v1, 0x50; nop; L: li v1, 0x39;
  nop; J:`. Without it the arms swap (`beq`); `!= 1 ? 0x39 : 0x50` restores the order but not
  the two nops. Under the pragma every select in the function gets those nops.
- **Pragma scope = the state at the end of the function.** An inline defined under the
  pragma and used in a function without it gets no effect; `#pragma opt_rebuildconditionals
  off` before a loop with `on` inside the same function body acts as `on` for the whole
  function (0x2E9140 variants).
- **Base-register sharing between a pointer IV and a lookup into the same symbol.** With
  `((SgGame *)D_005BE140)->pl[k].f23` inside a loop whose IV also walks D_005BE140, MWCC keeps
  `&D_005BE140` in one s-register and copies it into the IV (`daddu s1, s2`); the original
  rematerialises `lui/addiu` in the lookup. The u8-index form does that:
  ```c
  c = D_005BE140[0x2E73 + k * 0x30];   /* not SG_GAME->pl[k].f23 (0x2E9140: 30 -> 15 bad) */
  ```
  `#pragma opt_common_subs off` has the same effect; `opt_loop_invariants off` does not.
- **Constant arm first for `slti v0; bnez v0, Lload; nop; b J; li a3, 4`**: `if (k >= 4) c = 4;
  else c = tbl[k];` (or `k >= 4 ? 4 : tbl[k]`); `k < 4 ? tbl[k] : 4` gives `slti at; beqz at`.
- **Pass-through float parameter.** A caller's `mov.s f12, f20` before `jal` of a function
  that never writes f12 and calls on = that function takes a float and passes it on:
  `void func_002E7ED0(int i, f32 t) { ...; func_002E7D30(p, t); ... }` (same code as without).
- **1-bit unsigned bitfield tested with `!= 0`** = `lbu; dsll32 v1, v1, 27; dsrl32 v1, v1, 31;
  sltu v1, zero, v1` for bit 4 (MWCC keeps the redundant `sltu`): `f = pl->f24.b4 != 0;` with
  `struct { u8 b0 : 1, ..., b7 : 1; } f24;` (bits from the low end).
- Confirmed (already known): GS packet code in Bullet.c's form (`q = PKT_SP; *q++ = ..;
  PKT_SP = q; PKT32(..); vu0FTOI4Vector(PKT_SP, &D_00484300); PKT_SP += 4;`), chained
  assignment storing right to left (`m[0].x = m[1].y = m[2].z`), `extern u8 X[]` + `X[0]` for
  a lui-addressed byte (a plain `extern u8 X;` is gp-relative in the harness).

## Parked

- **0x2E9140 (96.2%, 5 bad, 7 compare runs + 1 compile error): pragma conflict.** The
  square-count ternary needs `opt_rebuildconditionals off` for its two padding nops; under
  that pragma the player-colour select also gets a nop after each arm, which the original
  lacks. Best form (no pragma) in the `#if 0` block: only the two count nops are missing.
  Untested ideas: a `u8 c`; the colour select in a form that is not a select (a `switch`);
  some other construct that gives the padded count without the pragma. Its callee 0x2E72F0
  is still asm (extern, called by other units too).
- Batch 41's 0x2E64B0 and 0x2E7080 were not touched.

## Types and prototypes (what is now certain)

| type | size | certain now |
|---|---|---|
| `SgObjE` (D.e) | 0x5E0 | `ModelInst m[4]`, `QVec f5C0` (0,0,0,1, added to the position), `int f5D0[4]` (8 = slot unused / not drawn); allocation in 0x2E8420 |
| `SgBlk.f` (D_005C5DBC) | ptr | an `SgObjD *` (0x190 allocation in 0x2E87D0) |
| `SgObjC` | 0x300 | `m[1]`'s type byte selects the height offset of 0x2E76F0 (types 9..20) |
| `SgPl` (stride 0x30 at 0x2E50) | | `fD` (0x2E5D, passed to func_002A8900 / 8980 / 8A20), `f22` object index, `f23` (0x2E73) piece colour, `f24` (0x2E74) bits b4..b6 = row 0..2 hidden |
| squares (D_005BE140 + 0x2F0A + 6 i) | 6-byte records | byte = owner of square i (0..3, 4+ = none); the record start is a choice |
| `ModelInst` + 0x120 | 0x40 | its 4x4 matrix (MulMatrix destination): cast macro `MI_M120` |

Prototypes: `int func_002E6190(QVec *pos)` (1 = on screen: an inference from the clip test
and the 2048 +- 356 / 212 window), `int func_002E6540(f32
a, f32 *p)`, `int func_002E6F10(int i)`, `void func_002E7ED0(int i, f32 t)`, `void
func_002E7D30(SgObjB *p, f32 t)` (asm), `void func_002E72F0(int i, int *t0, int *t1)` (asm),
`void func_002E8D30(f32 t)`, `void func_002E9140(int load)`, `void func_002E8170(int a, int b)`,
`void func_002EC2D0(SgObjB *, int, int, int)` (next unit, asm).

## What remains, suggested next group

- Never attempted: 0x2E88B0 (0x180), 0x2E8B20 (0x180, reads D_0038EFF0), 0x2E7D30 (0x1A0,
  takes `f32 t` in f12), 0x2E67E0 (0x1B0), 0x2E72F0 (0x290: three-level `sltiu at` chains, a
  pragma-style `bne; nop; b; lbu; nop` select over D_0038C9F0 (another unit's .rodata, strides
  3 and 14), u8 temps (`andi t2, t1, 0xFF`); results through two pointers), 0x2E6990 (0x510).
- Blocked: 0x2E6690 by 0x2E64B0. Parked: 0x2E64B0, 0x2E7080, 0x2E9140.
- Suggested next: 0x2E88B0, 0x2E8B20, 0x2E7D30, 0x2E67E0 (one draft-all group), then 0x2E72F0.

## For promotion (complete list for the unit)

- **Linkage / order:** no `static` needed; every matched function is a plain global in
  address order. 0x2E64B0 must become a **static** C function above 0x2E6690 before 0x2E6690
  can match. Pragmas (function-level push/pop): `opt_rebuildconditionals off` on 0x2E78E0,
  0x2E79A0, 0x2E8D30, 0x2E9350.
- **Callers in other units (all asm):** 0x2E7280, 0x2E7A60, 0x2E7AF0, 0x2E7B50, 0x2E8010,
  0x2E83A0, 0x2E8770, 0x2E87B0, 0x2E8A80, 0x2E8E70, 0x2E8D30, 0x2E8EB0 (PartsSugo6.c);
  0x2E8A90, 0x2E8CA0, 0x2E9140 (StateBattle.c); 0x2E6F10 (tu_00329680, tu_0033BE60); 0x2E72F0
  (tu_00288D20, tu_002890D0, tu_00329680; still asm); the parked 0x2E7080 (tu_0027C110). A
  header `include/ModelSugo6.h` is needed once one of them is C.
- **Functions this unit calls -> shared headers:**
  - `int func_001CE720(int, QVec *, QVec *, int)` -> effect.h.
  - model.h: `void func_0014FD40(ModelInst *)` (Bullet.c has a local `BulletInst *` one),
    `void func_00149960(ModelInst2 *, const float (*)[4], const float (*)[4], const float *)`
    (now only in ModelManager.c), `void func_00148780(Model *)` (ModelManager.c local),
    `void func_0014FF00(const float (*)[4], const float (*)[4], const float *)` (new).
  - types.h (GS packet group): `void func_00105490(u64 *)` (RelayCamera.c local).
  - `void func_00107790(void *tim2, int vram, int cbp, int *pvram, int *pcbp)` (StgTexture.c
    local); `void func_002A8900(int)`, `func_002A8980(int, int)`, `func_002A8A20(int)`
    (sc_ctrl.c locals); `void func_0017AD60(void)` (MotionManager.c local);
    `void func_001C4970(void)` (already in ModelManager.h; declared locally here);
    `void func_00104DB0(void *, int, int)`.
  - `extern QVec D_00484300;` (Bullet.c declares it as its own `BulletVec`).
  - The next unit's (asm) `func_002EC250`, `func_002EC2D0`, `func_002EC550`, `func_002EC600`,
    `func_002EC9A0`, `func_002E7D30` here (asm).
- **Cast macros -> ModelInst fields:** `MI_B166(p)` / `MI_B167(p)` = u8 at 0x166 / 0x167
  (model.h has `s8 f166` + pad; check ModelManager.c's `sb` first); `MI_M120(p)` = the 4x4
  matrix at 0x120 (QVec[4], 16-aligned).
- **Rodata the C emits:** jtbl_0038F080 (0x30, func_002E76F0) and "ModelSugo6.c" D_0038F0B0
  (0xD, func_002E8A90; no other user). Resulting range for `config/units.csv`:
  **0x38F080-0x38F0C0** (end at the 16-byte boundary after the 13-byte literal, as HorseModel).
  Must stay externs: `D_0038EFF0` (u8[21][2], 0x38EFF0) - also read by the asm 0x2E8B20 and the
  parked 0x2E9140; `D_0038C9F0` (another unit's table, used by the asm 0x2E72F0). `D_0038F020`
  (f32[8][3], 0x38F020-0x38F080) is read only by the C func_002E8570 now, so the range could
  later start at 0x38F020 with the table defined in C (not tried: kept extern). Not checked
  with `tools/rodata_range.py` (the unit is not in `src/`).
- **.data / .bss:** all externs (D_0036D730 / 760 / 790 / 7A0 / 7B0 light tables, D_0036D7C0,
  D_0036D7F8; D_005C5C30, D_005BE140, D_005C127A / 7E / 7F). The bss question is unchanged: the
  unit's block starts at 0x5C5C30 (the file map says 0x5C5C48); 0x5C127A-0x5C127F lie outside
  the unit's bss (another unit's bytes).
