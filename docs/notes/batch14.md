# Batch 14 - im_manager.c, the 12 smallest remaining functions (harness only)

File: `staging/im_manager.c`. Check: `tools/dk.sh python3 tools/mwcc_try.py staging/im_manager.c
--short --data`. Runs = compile-compare runs for that function (a `--variants` run counts as
one). [V] = verified with the harness, [I] = inference.

## 1. Result [V]

- Harness: `71/71 match`, exit 0, `data OK @... .rodata size 0xd @ 0x37be90` ("im_manager.c").
- **71 of 81 functions, 18,192 of 30,416 bytes (59.8 %)**; batch 12 ended at 59 / 12,768 (42.0 %).
  Gain: **+12 functions, +5,424 bytes**. Scope cap (12 functions, ascending size) reached; stopped.
- 12 attempted, 12 MATCH, 0 parked. 10 matched on the first compile.
- Runs: 14 function runs (+5 whole-file checks) -> **387 bytes per function run** (285 counting
  the checks). No pragma used.

| addr | size | VU0 | status | runs | notes |
| --- | --- | --- | --- | --- | --- |
| 0x229D30 | 0x130 | no | MATCH | 1 | records from a script table (count + offsets), ids base + i |
| 0x2298E0 | 0x160 | no | MATCH | 1 | loop `f08[6] / 3` over (id, offset, u16) triples |
| 0x2293A0 | 0x170 | no | MATCH | 1 | new record from two script offsets |
| 0x223540 | 0x180 | no | MATCH | 1 | texture sizes into Rec f90..f9C; **needs func_00223470 static** |
| 0x2246A0 | 0x1A0 | no | MATCH | 2 | alpha 0..128 in a faded rectangle (idiom 2) |
| 0x229AD0 | 0x1B0 | no | MATCH | 1 | as 0x2293A0, no null check, flags 1 / 0x100 |
| 0x227CC0 | 0x1C0 | no | MATCH | 1 | record 1000 drives Im.f30; `rec_out` / `rec_ended` reused |
| 0x226480 | 0x1E0 | no | MATCH | 1 | draw one record: 5 modes by fA0 bits 0x800/0x1000/0x2000/0x4000/else |
| 0x226660 | 0x1F0 | no | MATCH | 1 | key/sort/draw loop; new inline `rec_draw` |
| 0x228310 | 0x220 | no | MATCH | 1 | GS sprite, `SCE_GS_SET_RGBAQ` / `SCE_GS_SET_XYZ` (idiom 3) |
| 0x22A530 | 0x230 | no | MATCH | 1 | script sets rectangle block k (Im.fA4 / fC4 / fE4) |
| 0x224840 | 0x280 | no | MATCH | 2 | clip + split at fade edges (idiom 1; 1 variants run, 3 of 8 matched) |

Callers' static-callee needs found: func_00223540 keeps `a2` (the TexInfo pointer) across both
calls of func_00223470 -> func_00223470 is now `static` (refs.py: its only caller). Re-checked
the whole file after each shared change (Rec/Im fields, the static, the 0x228310 prototype).

## 2. New idioms (not in decomp_guide.md / batch11.md / batch12.md)

1. **`&a[i] - 1` vs `&a[i - 1]`**: the original derived the "previous element" pointer from the
   strength-reduced store pointer (`addiu a2, a3, -4`); `&xs[i - 1]` builds `(i-1)*4 + xs` in
   extra registers (83.4 %). Explicit pointer IVs (`qx++`) were worse; `px = &xs[i] - 1;` with
   `xs[i] = cx;` stores matched (0x224840; `xs + i - 1` matches too).
2. **Sums computed in the delay slots of earlier branches = locals assigned before the tests**:
   `e0 = b[0] + b[6]; e1 = b[1] + b[4]; if (x < e0) {...} if (y < e1) {...}` - with the sums
   written inside the conditions MWCC computes each one just before its test (0x2246A0, 82.7 %
   -> MATCH).
3. **GS macro arguments: `dsll32; dsrl32` = `u32` parameter, `dsll32; dsra32` = `int`**:
   0x228310's RGBA values are zero-extended (u32 params), its depth `0xFFFE - z` and the
   `-0xE00 / SPR(int, 0x154) + 0x8000` y are sign-extended (int). `+ 0x8000` compiles to
   `addiu 0x7FFF; addiu 1`. The plain Sony macro operand order matched (`x | y << 16 | z << 32`
   with constant x gives `dsll 16; ori x; or z`).
4. **`lhu; bltz` before `cvt.s.w`** = a u16 field converted through u32: `1.0f / (u32)t->w`
   (a plain `t->w` promotes to int and gives no `bltz`); `(f32)(t->w - 1)` stays signed (0x223540).

## 3. New struct fields / prototypes [V offsets, I meanings]

- Rec: `f90` 1/texture width, `f94` 1/height, `f98` (w-1)/pow2(w), `f9C` (h-1)/pow2(h), `fB8`
  `u8 *` texture data (func_00223540); fA0 bits used now: 1, 2, 0x40 (hidden), 0x80, 0x100,
  0x200, 0x400 (extra GS state), 0x800 / 0x1000 / 0x2000 / 0x4000 (draw mode); fA4 int is the
  draw priority (key `-1.0f * fA4`).
- Im: `fA4[8]`, `fC4[8]`, `fE4[8]` f32 rectangle blocks (x0, y0, x1, y1, fade top, bottom,
  left, right - the func_002246A0 layout); `f90` is now `ImKey *` (new type, 0x10: `f32 key`,
  `int idx`, pad), Im still 0x104.
- Prototypes: `f32 func_002246A0(f32 *b, f32 x, f32 y)`, `void func_00224840(f32 *b, f32 *xs, f32
  *ys, f32 x0, f32 y0, f32 x1, f32 y1)`, `void func_00223540(Rec *r, u8 *src)`, `void
  func_00226480(Im *m, Rec *r)`, `void func_00226660(Im *m)`, `void func_00227CC0(Im *m, f32 dt)`,
  `void func_00228310(int z, u32 r, u32 g, u32 b, u32 a, int k)` (was all int; callers
  0x228530 / 0x228630 still MATCH).
- Callees declared from their call sites [I]: `void func_00224AC0(Im *, Rec *, u64 **, f32 *)`,
  `void func_00225BF0(Im *, Rec *, void **, f32)`, `void func_002241A0(Im *, Rec *, u64 *)`,
  `void func_00118740(int n, ImKey *k)` (sort, tu_00118670); `func_00104F90` / `func_001051D0` /
  `func_00105310` copied from SceneLoading.c.

## 4. What remains in the unit (10 functions, 12,224 bytes)

0x223760 0x350 VU0, 0x223EB0 0x2F0, 0x2241A0 0x500 VU0, 0x224AC0 0x9C0 VU0, 0x2254F0 0x700 VU0,
0x225BF0 0x7C0 VU0, 0x227E80 0x2C0, 0x228730 0x320 (jump table 0x37BE30), 0x228A50 0x2F0,
0x228D40 0x330. Hints: 0x224AC0 and 0x225BF0 call the two leaves matched here (0x2246A0,
0x224840; only these two callers each) - if they keep a-/t-/f-registers across those calls,
make the leaves `static` (they are global now).

## 5. For promotion

- `static` in this file: func_00223470 (new; must be C before func_00223540, promote the two
  together), func_00223AB0, and the batch-12 chain func_00226850 / 226C10 / 227010 / 2273C0 /
  2277A0 / 227BD0 (promote with func_00229260).
- func_00227CC0 matched as a global (no static needed); func_00229260 still MATCH with it as C.
- Shared-header candidates: `fabs_bits` (same 5 instructions in 4 other functions, e.g.
  DistantView 0x23B120); `TexInfo` is already in types.h (used here). `macros.h` is now included
  for the GS macros. The `rec_*` predicates, `rec_draw`, `scr_arg`, `scr_wait`, `scr_go`, `ImKey`
  are unit-local - keep them in im_manager.c.
- Prototype for other units: only `func_00228310` changed (u32 colour parameters); the new
  callee prototypes above belong in whichever header gets im_manager's declarations.
