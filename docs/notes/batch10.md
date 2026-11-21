# Batch 10 - VU0 study promoted, VU0 backlog

One agent in the real build. Gate after every step: `mwcc_try.py --data` clean on the unit,
`tools/dk.sh ninja` OK line (sha1 fbf675a6...), all `src/*.c` re-checked after header changes.

Progress: 3.144% (403 functions) -> after Job A 3.329% (73,744 B; 430 / 4974) -> final
**3.661% (81,088 B; 446 / 4974)**, 49 C units.

## Job A - study matches promoted (27 functions)

Mechanics: the study's `scratch_vu0/unit_<U>.c` copies (= src + splice, checked in place by the
study) were copied over the six existing units; the 18 asm-unit functions were spliced into
fresh splat skeletons by `scratch_batch10/newunits.py` (rows added to `config/units.csv`, no
rodata ranges needed - none of these functions emits data).

| unit | functions | notes |
| --- | --- | --- |
| Bullet | 0x1B4BD0, 0x1B4D70 | `D_0039C4C0` / `func_001C5C10` now from headers (below) |
| RelayCamera | 0x343A10, 0x343BA0 | its `Camera *D_0039C4C0` replaced by the types.h `void *` |
| SecretsScene | 0x1FA780 | as is |
| ObjAction | 0x2BA170 | `func_00118950` now from types.h; OaCtx fields renamed in Job B |
| MotionManager | 0x17A890 | as is |
| tu_00332E20 | 0x3334C0, 0x3358B0 | as is (typedefs moved to the top in Job B) |
| new: tu_00147B30 | 0x148DC0, 0x14FC20 | includes types.h for `func_00118950` |
| new: tu_00161620 | 0x161790 | |
| new: tu_0016E9E0 | 0x16F6D0 | |
| new: Stage | 0x194760 | |
| new: effect | 0x1CE720 | |
| new: tu_001E2F60 | 0x1E8B70 | |
| new: tu_0020ABD0 | 0x20D890, 0x20D930 | |
| new: tu_002179F0 | 0x217B20 | |
| new: im_manager | 0x228290, 0x2236C0 | |
| new: tu_00236970 | 0x239460 | |
| new: tu_00300360 | 0x3004E0, 0x300B40 | |
| new: tu_00300B80 | 0x301A30, 0x301AA0, 0x301B30 | `PQ301` / `Seg301` are the same shape, kept both |

Everything carried over unchanged (byte-exact, data OK). Only declarations moved:
`void *D_0039C4C0` (was `u8 *` in StgTexture, `Camera *` in RelayCamera, `void *` in Bullet) and
`func_00118950(void *, int, u32)` to types.h, `float func_001C5C10(float, float)` to
ModelManager.h. The four tu_00151020 fix files stay in `staging/vu0/` (another agent's unit);
`staging/vu0/vu0.h` and the 27 promoted files were deleted.

## Job B - VU0 backlog

Iterations = harness runs (a `--variants` run = 1). Class from `scratch_vu0/func_cov.csv` /
the study (A only proven helpers, B + block-exact helpers, D block with C inside).

| unit | addr | size | class | result | it | helpers |
| --- | --- | --- | --- | --- | --- | --- |
| SecretsScene | 0x1FA870 | 0x210 | A | MATCH | 3 | Sub, Distance, Normalize, DistanceXZ |
| SecretsScene | 0x1FAA80 | 0x260 | A | MATCH | 2 | same |
| ModelManager | 0x1C4330 | 0x5A0 | A | MATCH | 5 | UnitMatrix, Micro70, ApplyMatrix |
| ObjAction | 0x2BA210 | 0x1F0 | A | MATCH | 7 | ApplyMatrix x2, Sub, InnerProduct x3, Copy, Scale x2, Add x2 |
| SceneLoading | 0x354240 | 0xA0 | A | MATCH | 1 | Micro10, Micro00 (= im_manager 0x2236C0) |
| SceneLoading | 0x3542E0 | 0x840 | A | 89.2%: GS XYZ packing colouring + constant hoisting | 7 | Sqrt x2, FTOI4 x4 (exact) |
| DistantView | 0x23ABD0 | 0xC0 | A | MATCH | 2 | Sub, Sqrt, Micro30 |
| DistantView | 0x23B120 | 0x700 | A | 42.6%: one more s-reg + f21 (frame +0x10), packet pointer split | 4 | Copy, Sub, Normalize, Scale, Add, ApplyMatrix x2, DivVector, Micro80 |
| DistantView | 0x23ADC0 | 0x360 | - | 69.5%: header store scheduling | 7 | (no VU0) |
| DistantView | 0x23B820 | 0x230 | - | 17.1%: packet pointer-increment form unknown | 2 | (no VU0) |
| Field | 0x18D8E0 | 0x4B0 | A | 96.6%: `addu` operand order / FPR colouring | 5 | Copy, Distance2XZ, Sqrt, Sub, Scale, Add (exact) |
| StgTexture | 0x1FD330 | 0x160 | A | MATCH | 4 | Micro70, TransMatrix (+ abs.s asm) |
| StgTexture | 0x1FD490 | 0x160 | B | MATCH | 1 | ApplyMatrix x2, GrowBoxXZ |
| StgTexture | 0x1FAEF0 | 0x190 | A | MATCH | 1 | Sub, Normalize, Distance, DistanceXZ |
| StgTexture | 0x1FACE0 | 0x1D0 | A | MATCH | 2 | Sub, Distance, Normalize, DistanceXZ |
| StgTexture | 0x1FE330 | 0x1F0 | B | 95.2%: min.s FPR colouring in the first call | 3 | InterVector x2, Scale x2, GrowBoxXZ (exact) |
| StgTexture | 0x1FB080, 0x1FE170 | 0x210, 0x1C0 | D | parked on sight, not attempted | 0 | |
| StgTexture | 0x1FB290 0x1FB4C0 0x1FB880 0x1FBB50 0x1FBE10 0x1FC170 0x1FCFA0 0x1FE660 | | A/B | not attempted (budget) | | |
| sc_ubase | 0x19A780 | 354 insns | B | MATCH | 1 | Micro20 |
| MotionManager | 0x171860 | 0x70 | A | MATCH | 3 | Micro20, Sqrt |
| MotionManager | 0x179C60 | 0x80 | A | MATCH | 1 | UnitMatrix |
| MotionManager | 0x179CE0 | 0x70 | A | MATCH | 1 | UnitMatrix |
| tu_00332E20 | 0x332E70 | 0x120 | A | MATCH | 5 | UnitMatrix, Copy, Sub, MulVector, TransMatrix |
| tu_00332E20 | 0x335920 | 0x120 | A | MATCH | 3 | TransMatrix, MulMatrix (d == b), **new** CopyMatrix |
| tu_00332E20 | 0x335830 | 0x80 | A | 80%: FPR colouring (u in f0 vs f1) | 3 | Sqrt, Micro30 (exact) |

Matched in Job B: 16 functions, 7,344 bytes. Parked with files in `nonmatching/`: SceneLoading
0x3542E0, DistantView 0x23ADC0 / 0x23B120 / 0x23B820, Field 0x18D8E0, StgTexture 0x1FE330,
tu_00332E20 0x335830. Remaining VU0 INCLUDE_ASM: MotionManager 15 (none attempted), tu_00332E20 18 (17 not
attempted); budget. Smallest next: MotionManager 0x171540 (0x110), 0x179D50 (0x170);
tu_00332E20 0x335220 (0x150), 0x3337C0 (0x150).

Job C (StateConfig): not attempted (budget).

## VU0 recipe in practice

- Attempted 21 VU0 functions, matched 16. In every function the blocks were recognised from
  the study's table (`vu0_study.md` section 6) without trouble; in 4 of the 5 parked ones the
  blocks were verified exact (0x23B120 too far off to tell). The misses are C problems.
- **Helper fixed**: `vu0InnerProduct` now initialises `f32 r = 0.0f;` - proven on 0x2BA210 (the
  original's `mtc1 $zero` for a later `k > 0.0f` sits *before* the block; MWCC keeps the dead
  zero and CSEs it). 0x3004E0 still matches (the zero vanishes when unused). Volatile /
  memory-clobber variations had no effect. The same form on Sqrt / Micro30 did not help
  0x335830 (not adopted).
- **New helper** (end of `include/vu0.h`): `vu0CopyMatrix` (`lq $6..$9` / `sq`, Sony's
  sceVu0CopyMatrix, no COP2), proven on 0x335920.
- **Now proven** (verdict comments updated): GrowBoxXZ (0x1FD490), Micro20 (0x19A780,
  0x171860), MulVector (0x332E70); InterVector block-exact twice more (0x1FE330).
- Operand-register swaps were fixed three times by a local pointer for one operand
  (0x332E70, 0x335920; as 0x20D930 in the study).
- Not VU0 but the same asm-helper style: `min.s` / `max.s` / `abs.s`. `abs.s` needs a
  `__volatile__` asm (`fabsf_ee`, StgTexture.c); `__fabsf()` compiles through double.
- 0x23B120 has a fabs as `mfc1 $t2; lui/ori $t1, 0x7FFF_FFFF; and; mtc1` with fixed t1/t2 -
  probably another asm helper (guess in the parked file, unproven).
- DistantView's three packet builders share one undecoded macro family for advancing the DMA
  packet pointer (the 8 words + 2 dwords of the same packet advance as +4 x8, +8, +8 in
  0x23B120 but +0x10, +8, +8 in 0x23B820). Cracking it would unlock all three.

## New idioms (also in guide section 6, "Floating point" / "Control flow / registers")

```c
f = vu0Sqrt(d.x * d.x + d.z * d.z);    /* mula.s takes the RIGHT product (z*z) - 0x23ABD0 */
s *= 45.0f;                            /* mul.s f0, s, const; s * 45.0f puts the const first */
#define UB_MIN(v) ((v) > 0x63F ? 0x63F : (v))   /* slti at, 0x640; bnez - 0x19A780 */
f32 ta = A60[dir]; f32 tb = A90[dir];  /* load order picks the madd operands' FPRs */
```
- angle wrap = inline with returns (`wrap_pi`, ModelManager 0x1C4330);
- early return in one if/else arm duplicates the epilogue: write the if/else (0x1FAA80);
- `SecHit *o = a;` vs the parameter itself swaps s0/s1 (0x1FACE0);
- `0.1f * 0.1f` = 0x3C23D70B, `0.02f / 10.0f` = 0x3B03126E;
- scratchpad struct as a macro `((SecHit *)0x70000720)`, not a local pointer (0x1FA870);
- making two small callees `static` let the caller keep f5-f8 / a2 / a3 across them (0x3542E0).

## Types / prototypes other units need

- `include/types.h`: `SecHit` (+ `HitVec`) hit-test record 0x30 and `u8 func_00342130(SecHit *)`,
  `void func_00341980(SecHit *, int)`; `void *func_002081F0(u16 id)` (record views: count at 0x4
  and entries at 0x30 / vectors at 0x10, 0x20 / 0x30, 0x40); `void *D_0039C4C0` (current camera,
  view matrix at 0x1C0, matrix at 0x100, f220 / f224 floats); `func_00118950` (fill);
  `TexInfo.h` (u16 at 0x16); `Obj70`: matrix at 0x00 (row 3 = position), `f32 f50` angle,
  `u16 f56` box index, `u8 f6C..f6F` grid cells.
- `include/model.h`: `ModelInst.f166`, `ModelInst2.f202` (s8 pool index), `func_00148A70(ModelInst2 *)`.
- `include/HorseModel.h`: `func_002F3750(void)`. `include/ModelManager.h`: `func_001C5C10`.
- `.data 0x363120`: `{ u8 pad[0x50]; Vec v[10]; }` (ModelManager, also read by MotionManager
  0x178AA0). `.data 0x36E650`: `{ Vec scale; { Mat m; Vec pad; } e[]; }` (tu_00332E20).
- StgTexture's `func_001FC110` is written `void` but returns `func_001FBB50`'s value (Field
  0x18D8E0 uses it); left as is.

## Guide / tool defects

- Guide section 7 rewritten (recipe, recognition table, usage rules, park rule, status);
  "skip VU0" wording removed from sections 1 and 3; `include/vu0.h` added to the headers
  table; `docs/compiler.md` notes that VU0 needs no pragma or flag.
- Header moves broke three older parked files (`nonmatching/StgTexture/func_001FCB90.c`,
  `func_001FDAA0.c`) that carried their own `D_0039C4C0` / `func_002081F0` declarations:
  fixed (scores unchanged, 92.2% / 96.7%). Lesson: after moving a declaration to a header,
  also re-compile `nonmatching/*/*.c` (`scratch_batch10/allnm.sh` style loop).
- Python strings written through a Bash heredoc lost their `\n` escapes twice (multi-line
  string literals in asm text). MWCC accepted them, but they were fixed; write such files
  with the Write tool or `chr(92)`.
- `tools/mwcc_try.py --variants`: text between two `//==` versions belongs to the earlier
  version; extra helpers / macros for all versions must go before the first `//==`.
