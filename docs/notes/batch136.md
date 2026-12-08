# Batch 136 - tu_00147B30 group A in staging (harness only)

Queue item 136: write `staging/tu_00147B30.c` with the 53 untried functions under 0x200 of
tu_00147B30 (0x147B30-0x14FF00, 65 functions; func_00148DC0 and func_0014FC20 are C in src).
Types are this file's own (read from a copy of `src/tu_00147B30.c`, prefix T147). Group B (10
functions, 0x200 and up) stays `/* func_X: asm */` placeholders.

## Summary

- **51 of 53 MATCH** (0x1A84 bytes), plus src's func_00148DC0 / func_0014FC20 rewritten on
  this file's types (both MATCH): **53 / 53** (0x1B98 bytes) checked against the live
  `include/` without `-I`, `--data` OK (jtbl_00376D70); `tools/verify.sh
  staging/tu_00147B30.c` PASS.
- 40 of 55 matched at the first compile of the whole file, 13 more with fixes (most of them
  declaration order or `--variants` runs made with `tools/gen_variants.py`).
- **2 parked** (variant files in `staging/nonmatching/tu_00147B30/`): func_00147B90 45.1%
  (registers only), func_0014DBB0 78.6% (one sign extension + registers). Both are the same
  key-frame loop; 0x147B90 is that loop inlined with lo = hi = 0 and t = 0.0f (proof below).
- No boundary change. No header was edited. loop_guards: 0 guards in the unit.

Check: `tools/dk.sh python3 tools/mwcc_try.py staging/tu_00147B30.c --short --data`

## Functions

Runs count compiles of the whole file plus `--variants` runs for that function (counts after
the first compile are approximate for the functions fixed early in the batch).

| address | size | runs | result / what made it |
|---|---|---|---|
| 0x147B30 | 0x20 | 1 | MATCH - clear a bone record (fill 0x70 with 0) |
| 0x147B50 | 0x20 | 1 | MATCH |
| 0x147B70 | 0x20 | 1 | MATCH |
| 0x147B90 | 0x1A0 | 8 | PARKED 45.1% |
| 0x147D30 | 0x40 | 1 | MATCH - free the key stream, then clear |
| 0x147D70 | 0x10 | 1 | MATCH - `a->f0 = h;` |
| 0x147D80 | 0x1E0 | 6 | MATCH - camera keys: `type` extracted before `n`, `q = (f32 *)(p + 1)` with `p = (u32 *)q + n * cnt` at the end, cubic term order (see idioms); switch on jtbl_00376D70 |
| 0x147F60 | 0x20 | 1 | MATCH |
| 0x147F80 | 0x20 | 1 | MATCH |
| 0x147FA0 | 0x10 | 1 | MATCH |
| 0x147FB0 | 0x50 | 1 | MATCH |
| 0x148000 | 0x80 | 1 | MATCH |
| 0x148080 | 0x50 | 1 | MATCH |
| 0x1480D0 | 0x10 | 1 | MATCH |
| 0x1482F0 | 0x30 | 1 | MATCH |
| 0x148320 | 0x20 | 1 | MATCH |
| 0x148340 | 0x100 | 3 | MATCH - DMA tag through the inline `t147_dma` (both words loaded before the stores) |
| 0x148440 | 0xC0 | 3 | MATCH - `t147_dma`, as 0x148340 |
| 0x148500 | 0x20 | 1 | MATCH |
| 0x148520 | 0x1A0 | 7 | MATCH - relocation, then the primitive loop: function-scope declarations h, r, q, s, i, v, n; inner `if (r->f4) { q = r->f8; v = 0; do {...} while ((u32)((v + 3) / 4) < r->f4); }`; tag template D_00362D30 / D_00362D50 by `((r->f8[14] >> 15) & 7) == 4` |
| 0x1486C0 | 0x80 | 3 | MATCH - `m->f26 = *b; m->f1C = ++b; b += m->f26; b += m->f26;` (two adds, not `b += 2 * n`) |
| 0x148740 | 0x40 | 1 | MATCH |
| 0x148780 | 0x40 | 1 | MATCH |
| 0x1487C0 | 0x30 | 1 | MATCH |
| 0x1487F0 | 0x40 | 1 | MATCH |
| 0x148830 | 0x80 | 3 | MATCH - `u32 i;` declared before `T147Prim *r = m->fC;`, `t147_dma` |
| 0x1488B0 | 0xC0 | 3 | MATCH - as 0x148830 |
| 0x148970 | 0x20 | 1 | MATCH |
| 0x148990 | 0xA0 | 1 | MATCH |
| 0x148A30 | 0x40 | 1 | MATCH |
| 0x148A70 | 0x60 | 1 | MATCH |
| 0x148AD0 | 0x90 | 1 | MATCH |
| 0x148DC0 | 0xC0 | 1 | MATCH - from src (was C there), on the T147 types |
| 0x148E80 | 0xB0 | 2 | MATCH - `u32 i;` declared before `T147Bone *e = p->f1F0;` |
| 0x149580 | 0xF0 | 3 | MATCH - declarations m, a, b, i in that order |
| 0x149670 | 0x110 | 1 | MATCH |
| 0x149780 | 0x140 | 1 | MATCH |
| 0x1498C0 | 0xA0 | 1 | MATCH |
| 0x149960 | 0x90 | 1 | MATCH |
| 0x1499F0 | 0x100 | 1 | MATCH |
| 0x149AF0 | 0x10 | 1 | MATCH |
| 0x14D760 | 0x20 | 1 | MATCH |
| 0x14D780 | 0x1B0 | 5 | MATCH - `k`, `k1 = k ^ 1`, `m = T147_MDL(p)`; bone pointer as `e = p->f208; e += m->f28;`; the copy through `Mat *d`, `Mat *s` locals into vu0CopyMatrix |
| 0x14D930 | 0x160 | 3 | MATCH - `int b1 = p->b1; int b2 = p->b2;` saved as ints, then `if (p->f1F4 == NULL)` |
| 0x14DA90 | 0x120 | 4 | MATCH - `if (p->b1 && p->f1F4 != NULL) e = p->f1F4; else e = p->f1F0;`, two loops with `e = p->f208; e += m->f2C;` |
| 0x14DBB0 | 0x1C0 | 8 | PARKED 78.6% |
| 0x14DD70 | 0x40 | 1 | MATCH - `func_0014DBB0(p, a, 0, T147_MDL(p)->f24, t)` |
| 0x14F490 | 0x20 | 1 | MATCH |
| 0x14F720 | 0x160 | 1 | MATCH |
| 0x14FBE0 | 0x40 | 2 | MATCH - `T147Bone *e = &p->f208[k]; return e->f64->m[SPR(int, 0x150)];` (k is u8) |
| 0x14FC20 | 0x60 | 1 | MATCH - from src (was C there), on the T147 types |
| 0x14FC80 | 0xA0 | 1 | MATCH |
| 0x14FD20 | 0x20 | 1 | MATCH |
| 0x14FD40 | 0xE0 | 1 | MATCH - keeps the PKTDMA macro (the inline gives the wrong order here) |
| 0x14FE20 | 0xE0 | 1 | MATCH - as 0x14FD40 |

## Parked

Both files are `--variants` files; the header of each says what was tried and the re-run line
(`tools/dk.sh python3 tools/mwcc_try.py staging/tu_00147B30.c --variants
staging/nonmatching/tu_00147B30/func_X.c --short`).

- **func_00147B90** (0x198), 45.1%, registers only. Reads a key stream into one local bone
  record (frame 0x70) for bone 0, then `a->f10` = its v00 with w = 1.0f (vu0CopyVector) and
  `a->f0 = h`. With func_0014DBB0's loop as a static inline called with lo = hi = 0 and
  t = 0.0f every instruction is in place; the colouring is rotated (ours puts q in v1 and
  shifts the rest up one register). Declaration order has no effect inside the inline.
- **func_0014DBB0** (0x1C0), 78.6%. Applies the key streams of `a->f0` at time t to the bones
  of p (lo..hi only). Residual: (1) the original sign-extends `b1` once more after the 1-bit
  extract (`dsll32 24; dsra32 24`) - not from `(s8)p->b1`, a plain `p->b1`, an s8 local, an
  inline returning s8 or an inline with an s8 parameter; (2) w / cnt / type / j registers;
  (3) the upper bound test `sltu t3, hi, idx` (ours `sltu at`) - no spelling or control-flow
  form changed it.

Solve 0x14DBB0 first; 0x147B90 should then follow from the same loop as an inline.

## New idioms

- **A DMA tag as an inline, not a macro, when both words are loaded before the stores**
  (0x148340, 0x148440, 0x148830, 0x1488B0):
  `static inline void t147_dma(u32 a, u32 b) { u32 *p = PKT_SP; p[0] = a; p[1] = b; PKT_SP = p + 2; }`
  - the arguments are evaluated before the body. With the macro form the second word is
  loaded after the first store. 0x14FD40 / 0x14FE20 match with the macro form `PKTDMA` (kept).
- **An inline with a constant float argument keeps `sub.s` against a zero register**
  (0x147B90): `t - prev` with t = 0.0f passed to an inline gives `mtc1 zero, f7; ... sub.s
  f1, f7, f2`; the literal `0.0f - prev` folds to `neg.s`. Likewise a range test
  `lo <= idx && idx <= hi` with lo = hi = 0 folds to `bnez idx`. A `sub.s` against a register
  that holds 0 means "inline with a constant argument".
- **Cubic term order** (0x147D80): `v = s[4] + (s[1] * (u * u2) + s[2] * u2 + u * s[3]);`
  gives `mula f1(s[2]), f5(u2); madda f3(s[1]), f2(u*u2); madd f1, f6(u), f4(s[3]); add.s`:
  in `(P1 + P2) + P3` the `mula` takes the right product of the inner pair.
- **Key-stream loop form** (0x147D80, also best for 0x14DBB0): `w = *p; ...; q = (f32 *)(p +
  1); ...; p = (u32 *)q + n * cnt;` rather than `w = *p++; ... p += n * cnt;` - decides
  whether q gets p's register. `type = (w >> 8) & 0x1F;` before `n` when the switch is not
  inside a test.
- **Two-step pointer to an array element** (0x14D780, 0x14DA90): `e = p->f208; e += m->f28;`
  for the original order of the base load and the index scaling (the `&p->f208[m->f28]` form
  orders them differently).
- **Bitfields saved as int locals** (0x14D930): `int b1 = p->b1; int b2 = p->b2;` ... restore
  with `p->b1 = b1;` gives the original's `dsll32 24 / dsra32 24` at the stores.
- **Two separate adds of a count** (0x1486C0): `b += m->f26; b += m->f26;` for two `addu`
  (not `b += 2 * m->f26`).
- **Declaration order of a loop counter before a member pointer** (0x148830, 0x1488B0,
  0x148E80): `u32 i;` declared before `T147Prim *r = m->fC;` swaps the two registers.
- **`lo <= idx` (not `idx >= lo`) for `sltu at, idx, lo`** in a range test (0x14DBB0; matches
  the guide's bound-first rule).

## Promotion list

**Merge.** `src/tu_00147B30.c` becomes `staging/tu_00147B30.c`. `tools/promote.py` refuses
a src with C bodies (0x148DC0 / 0x14FC20 are C there), so either turn src back into the
skeleton first (65 INCLUDE_ASM lines; the staging file has both bodies) and run
`tools/dk.sh python3 tools/promote.py tu_00147B30`, or replace the 12 placeholders by hand:
10 group B `/* func_X: asm */` -> `INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_X);` and
the 2 PARKED ones -> a NON-MATCHING comment pointing at `nonmatching/tu_00147B30/func_X.c` +
INCLUDE_ASM, then `mv staging/nonmatching/tu_00147B30/*.c nonmatching/tu_00147B30/` (the
re-run lines in the headers say `staging/...`; adjust them to `src/...`).

**Rows.** 51 functions become C (group A minus the 2 parked); with 0x148DC0 / 0x14FC20, 53
of 65.

**.rodata.** units.csv `tu_00147B30,c,0x147B30-0x14FF00,,,` ->
`tu_00147B30,c,0x147B30-0x14FF00,0x376D70-0x376D90,,` (`tools/dk.sh python3
tools/rodata_range.py --staging staging/tu_00147B30.c`): jtbl_00376D70 (0x147D80) only. The
other tables of the file-map range 0x376D50-0x376DE8 belong to asm functions:
jtbl_00376D50 (0x147B90, parked), jtbl_00376D90 (0x14DBB0, parked), jtbl_00376DB0 /
jtbl_00376DD0 (0x14DDB0, group B). Widen the range when they become C (0x376D50-0x376DF0
with all of them; D_00376DE8 belongs to tu_00151020's row).

**.data.** 0x362D30-0x362D80: D_00362D30 / D_00362D50 (GIF tag templates, `extern u64 [4]`
here, used only by 0x148520) and D_00362D70..7C (used only by group B's 0x14EAC0). Not
needed now (externs); a .data row only when 0x14EAC0 is C.

**Linkage.** All global (most are called by ModelManager.c, MotionManager.c, HorseModel.c,
FlagModel.c, ItemModel.c, ModelSugo6.c, Weapon.c, effect.c, tu_00161620.c, tu_001E2F60.c).
Group B functions are declared at the top for the C callers.

**Headers.** Nothing moves. Includes: common.h, types.h, macros.h, linkdata.h, vu0.h (not
model.h). The unit's own views stay in the file: T147Bone (src Ent70, 0x70), T147Inst2 (src
Own148, model.h ModelInst2, 0x220), T147Mdl (src Def148, model.h Model, 0x30), T147Inst (src
Obj14F, model.h ModelInst, 0x170), T147Res (0xA0 resource object), T147O10 (MdlObj10),
T147Anm (MdlObj20), T147KeyHdr, T147Cam, T147Prim, T147File, T147Par, T147Buf, T147Pk1,
T147Pk2, T147MatP, T147Src, T147Qw, Vec / Mat.

**Type conflicts (other files, separate TUs, nothing breaks; the unit does not include
model.h):**
- model.h: `func_001499F0(ModelInst2 *, Model *, int a)` - here the third parameter is a
  second `T147Mdl *`; `func_0014FC80(ModelInst *, int)` - here `T147Mdl *`; `func_00147B90(void
  *file, MdlObj20 *)` - here `(T147KeyHdr *, T147Anm *)`; `func_001480D0(void *)` - here
  `T147Res *`; model.h's `ModelInst2.f202` is s8, here u8.
- ModelManager.c: `func_00149670(ModelInst2 *, int, int, int)` - here `(T147Inst2 *, T147Mdl
  *, u8 n, int k)`; `func_00149780(ModelInst2 *, int x5)` - here `(T147Inst2 *, T147Mdl *,
  T147Mdl *, u8, int, int)`; `func_00148E80(ModelInst2 *, int)` - here `u32 n`.
- tu_00161620.c: `func_0014D930(int m, int k, int n)` - here `(T147Inst2 *, T147Anm *, int)`;
  `func_00147D80(T161Ev *, T161Key *, f32)` - here `(T147Anm *, T147Cam *, f32)`.
- tu_001E2F60.c: `func_00148340(void *o, void *a)` - here `(T147Res *, int k)` (second
  parameter pointer vs int; same register); its E2Mi / E2O10 views of 0x14F490 / 0x149AF0 /
  0x147F60 / 0x147F80.
- effect.c `void *func_0014FBE0(int a, int k)` and Weapon.c `QVec *func_0014FBE0(void *, u8 k)`
  - here `Mat *func_0014FBE0(T147Inst2 *, u8 k)` (model.h deliberately does not share it).
- MotionManager.c `func_00147D30(void *)`, `func_00147D70(void *, MdlObj20 *)`; HorseModel.c
  `func_001482F0(HorseShared *)`; ModelManager.c `func_00147F60` / `func_00147F80` on
  MdlObj10, `func_001487F0(Model *, MdlParam *)`.

## What remains

Group B, 10 functions, all asm placeholders. Sizes from functions.csv:
0x1480E0 0x210, 0x148B60 0x260, 0x14F4B0 0x270, 0x14F880 0x360, 0x14E750 0x370,
0x14E390 0x3C0, 0x14DDB0 0x5E0 (owns jtbl_00376DB0 / jtbl_00376DD0), 0x148F30 0x650,
0x14EAC0 0x9D0 (uses .data D_00362D70..7C), 0x149B00 0x3C60 (very large).
And the 2 parked functions (0x147B90, 0x14DBB0).

Suggested next group: the six under 0x400 in one item; 0x14DDB0 / 0x148F30 / 0x14EAC0 as
large functions afterwards; 0x149B00 (15 KB) on its own, last.

## For the next review

- The unit can be promoted now (53 of 65 C); the merge needs the skeleton step above since
  promote.py refuses a src with C bodies.
- 0x147B90 is an inline instance of 0x14DBB0's loop: worth one more idea on 0x14DBB0 (the
  second sign extension of `b1` is the clue: some s8 value between the bitfield and the
  test), then reuse the result for 0x147B90.
- The `t147_dma` inline (tag words loaded before the stores) and the "sub.s against a zero
  register = inline with a constant argument" observation are new; worth a line in the guide.
- 13 of 15 first-compile misses were fixed in at most 7 runs; permutation runs of 500-2000
  variants take under a minute and are the cheapest first try for register-only diffs.

## Unit boundary

Checked both ends (file map confidence is low):
- tu_00147B20 before it (0x147B20) is an empty `jr ra` stub called only by tu_00100240; it
  does not call into this unit and nothing here calls it.
- tu_0014FF00 after it: no calls between the two units in either direction. D_00362D80
  (.data) belongs to tu_0014FF00 (used by 0x150080).
- .data 0x362D30-0x362D80 is used only by this unit (0x148520 and 0x14EAC0); the rodata
  jump tables 0x376D50-0x376DE0 are used only by this unit (0x147B90, 0x147D80, 0x14DBB0,
  0x14DDB0); D_00376DE8 (floats) belongs to tu_00151020.
- No evidence that either neighbour is the same source file. The rows stay as they are.
