# Batch 16 - im_manager.c, the last 10 functions (harness only)

File: `staging/im_manager.c`. Check: `tools/dk.sh python3 tools/mwcc_try.py staging/im_manager.c
--short --data`. Runs = compile-compare runs for that function (a `--variants` run counts as
one; a re-run only to view a diff counts too). [V] = verified with the harness, [I] = inference.

## 1. Result [V]

- Harness: `79/79 match`, exit 0, `data OK .rodata size 0x60 @ 0x37be30` (jump table) and
  `data OK .rodata size 0xd @ 0x37be90`.
- **79 of 81 functions, 27,168 of 30,416 bytes (89.3 %)**; batch 14 ended at 71 / 18,192
  (59.8 %). Gain: **+8 functions, +8,976 bytes**.
- 10 in scope: 8 MATCH, 1 parked (0x223EB0, 90.4 %), 1 not attempted (0x224AC0, the largest:
  stopped for context length; structure notes in section 6).
- Runs: about 54 in total (incl. ~6 whole-file checks) -> **~166 bytes per run**. 0x223EB0
  (~15 runs, over budget) and 0x228730 (~12 runs, matched) took half of them.

| addr | size | VU0 | status | runs | helpers / notes |
| --- | --- | --- | --- | --- | --- |
| 0x227E80 | 0x2C0 | no | MATCH | 1 | `rec_wait` / `rec_ended` / `rec_out`; Rec 1000 hold |
| 0x223EB0 | 0x2F0 | no | parked 90.4 % | ~15 | residual: EE `max.s`/`min.s` clamp FPU colouring (sec. 2.9) |
| 0x228A50 | 0x2F0 | no | MATCH | 2 | GS sprite; `w + x` / `ht + y` operand order |
| 0x228730 | 0x320 | no | MATCH | ~12 | jump table 0x37BE30 OK; func_00223B00 + func_002234B0 static |
| 0x228D40 | 0x330 | no | MATCH | 1 | `rec_draw` / `rec_out` |
| 0x223760 | 0x350 | yes | MATCH | 3 | `vu0FTOI4Vector` in new inline `im_xyz` |
| 0x2241A0 | 0x500 | yes | MATCH | ~10 | `im_xyzp` (pointer form), `GS_ST` |
| 0x2254F0 | 0x700 | yes | MATCH | 3 | `im_xyz` + `im_xyz2`; func_002236C0 static; `__fixunssfdi` |
| 0x225BF0 | 0x7C0 | yes | MATCH | 3 | `im_xyzp`; func_002246A0 static |
| 0x224AC0 | 0x9C0 | yes | not attempted | 0 | see section 6 |

No pragma used. No new VU0 helper: every block was `vu0FTOI4Vector` (in `include/vu0.h`).

## 2. New idioms

1. **A bare `u16` field in float arithmetic gives the unsigned conversion**: `t->w * sx`
   compiled to `bltz; srl; andi; or; cvt.s.w; add.s`; `(int)t->w * sx` gives the plain
   `cvt.s.w` of the original (0x223EB0). Batch 14 idiom 4 is the other half: `(u32)` cast
   when the original has the `bltz`.
2. **Inline-helper locals get one stack slot set per inlined call**: with `QVec v; ImIVec iv;`
   inside the helper, four calls gave a 0x80 frame instead of 0x20. Pass the caller's locals:
   `ImIVec iv; QVec v; p[6] = im_xyz(&v, &iv, x0, y0, z);` (0x223760). First-declared local
   gets the highest address (iv 0x10, v 0x00 here; `f32 s, t; QVec v; ImIVec iv` in 0x2241A0).
3. **Value arguments of an inline are evaluated before its body, not left to right** (`im_xyz(...,
   r->f70, r->f74, r->fA4)` loaded f74, fA4, f70). When the original reads x / y before a VU0
   block and z after it, pass pointers and dereference in the body; 0x2241A0 also needed the
   result through a local (85.5 % -> MATCH):
   ```c
   v->x = *x; v->y = *y; ...; vu0FTOI4Vector(iv, v);
   zz = *z; d = SCE_GS_SET_XYZ(..., 0xFFFE - zz); return d;   /* not: return SCE_GS_SET_XYZ(...) */
   ```
4. **`(u64)` of a float is a libc call**: `SCE_GS_SET_RGBAQ(r, g, b, (f32)(int)(128.0f * a), q)`
   gives `trunc.w.s; cvt.s.w f12; jal __fixunssfdi` (= func_00124A58 in libc_001247B0, seen
   with `--syms`) and an unextended `dsll v0, 24` of the result (0x2254F0).
5. **A call's pointer argument loaded first = computed in a statement before the call**:
   `p = t[5 + n++]; func_002254F0(p, r->fA4, ...);` - with `t[5 + n++]` inside the argument
   list MWCC loaded it last (0x225BF0, 88.3 % -> MATCH).
6. **Stop an `i * 4` induction variable with a `u32` index**: `m->f80[i + 2]` in the loop got
   its own `i*4` IV (one more s-register, frame +0x10); `m->f80[(u32)i + 2]` keeps
   `sll v0, s3, 2` + `lw 8(...)` in place (0x228730). (A `u32` helper parameter without the
   `+ 2` inside the index loses the offset fold.)
7. **Compare operand order through an explicit pointer IV**: the original's `beq a1(ids[i]),
   v1(D)` came only from `for (i = 0, p = ids; i < 24; i++, p++) ... if (r && *p != D)`; with
   `ids[i]` MWCC put D first whatever the source order (0x228730).
8. **`a0` not reloaded before a second call / used after it = static callee**: func_00223B00
   (two `jal` with no `a0` reload) and func_002234B0 (`daddu s2, a0` after the call) are now
   `static`; all other callers of func_00223B00 still MATCH.
9. **Unsolved: EE clamp `max.s fd, x, lo; min.s fd, fd, hi`**. MWCC's inline asm refuses an
   asm that names its output twice or reads it ("illegal operand" with `=f`, `+f`, volatile,
   `.set noreorder`); `"0"` matching is "out of range"; `=&f` is illegal. Two asms / nested
   helpers / a statement-expression macro all give `max.s f2, x, lo; min.s f8, f2, hi` with
   the hi constant loaded after the max. Park pattern for the next one seen.
10. Jump-table switch with a preset: `k = 0; switch (i) { case 0: k = 0; break; ... case 23:
   k = 25; break; }` (24 cases, 0..23 -> 0..5, 7..11, 13..25) gives the table bytes exactly.

## 3. New struct fields / prototypes [V offsets, I meanings]

- Rec: `f78`/`f7C` corner 2 (x1, y0), `f80`/`f84` corner 3 (x0, y1) (f70/f74 and f88/f8C are
  corners 1 / 4, all rotated by f50); `fB4` int alpha 0..0x80 (from `128 * f40`, `* Im.f2C`
  with fA0 & 4). fA0 bits seen now: 4, 8 / 0x10 (centre x / y on screen), 0x20 (keep after
  end), 0x100 (relative to record fB0), 0x200 (hold "out" until record fB0 is out).
- New types: `ImIVec` (int x, y, z, w; aligned 16, the vftoi4 result); `ImAnim` / `ImAnimHdr`
  (Im.f94 / f9C objects of the 0x143F80 unit: hdr u16 w @8, u16 h @0xA, u32 frames @0xC;
  texture data @0x10).
- Prototypes: `void func_00223EB0(Im *, Rec *)`; `void func_00223760(u64 *p, int z, f32 x0,
  f32 y0, f32 x1, f32 y1)`; `void func_002254F0(u64 *p, int z, int r, int g, int b, f32 cx, f32
  cy, f32 x, f32 y, f32 a, f32 alpha)`; `void func_00225BF0(Im *, Rec *, void **t, f32 w)`
  (confirmed); `void func_002241A0(Im *, Rec *, u64 *)` (confirmed); `void func_00228A50(ImAnim
  *, Rec *)`; `void func_00228730(Im *)`; `void func_00228D40(Scr *)`; `void func_00227E80(Mgr *,
  Rec *)`. External: `void func_00143F80(ImAnim *, u32 frame)`, `u64 func_00107080(void *tex,
  int, int, int, int w, int h)`; func_00105980 is already in types.h.
- Uses `D_004DEAB0.flags[]` (GameState bit array, types.h) and `D_004E2DC4[0]`.

## 4. File-local helpers added

- `im_xyz(QVec *, ImIVec *, f32 x, f32 y, int z)`, `im_xyz2(..., f32 *x, f32 *y, int z)`,
  `im_xyzp(..., f32 *x, f32 *y, int *z)`: one `vu0FTOI4Vector` + the GS XYZ formula (x + 0x7000,
  `(y * 640 / 480 * 448 / 512 - 0xE00) / SPR 0x154 + 0x8000`, `0xFFFE - z`). Three forms
  because of idiom 3; unit-local.
- `GS_ST(s, t)`: ST word from two float locals' bits (`*(u32 *)&s`, read back with `lwu`).
- Parked, under `#if 0`: `fclamp_ee` (not proven).

## 5. For promotion (whole unit)

- `static` functions (all defined before their C callers; the file is in address order):
  func_00223470 (caller 0x223540), func_002234B0 (new; caller 0x228730), func_002236C0
  (new; callers 0x2254F0 in C, 0x223EB0 still asm), func_00223AB0, func_00223B00 (new;
  callers 0x228730, 0x2293A0, 0x229AD0, 0x229D30), func_002246A0 (new; callers 0x225BF0 in
  C, 0x224AC0 still asm), func_00226850 / 226C10 / 227010 / 2273C0 / 2277A0 / 227BD0.
  A static callee with asm callers in the same unit works in the build (decomp_guide sec. 6,
  batch 3) - but check that 0x223EB0 / 0x224AC0's INCLUDE_ASM `jal`s still link.
- Promote together: each static with its C callers above (func_002236C0 with 0x2254F0,
  func_002246A0 with 0x225BF0, func_00223B00 + func_002234B0 with 0x228730). Simplest: promote
  the whole file at once with 0x223EB0 and 0x224AC0 as INCLUDE_ASM lines in address order.
- func_00224840 and func_00223760 stay global for now (no C caller keeps registers across
  them; 0x224AC0, their remaining caller, may need them static - re-check then).
- When 0x223EB0 matches: nothing more (func_002236C0 is already static). When 0x224AC0
  matches: check func_00223760 / func_00224840 linkage.
- Shared-header candidates: `fabs_bits` (as batch 14). `vu0FTOI4Vector` is already in vu0.h.
  The `im_xyz*` helpers, `GS_ST`, `ImIVec`, `ImAnim*`, `rec_*`, `scr_*` stay unit-local.
  func_00124A58 could be named `__fixunssfdi` in a header (MWCC emits that name).
- Rodata of the unit [V]: jump table **0x37BE30, 0x60 bytes** (24 entries, func_00228730),
  **0x37BE90, 0xD bytes** (literal, see batch 14). Both `data OK` with the whole file.
  Float constants of this batch (2000.0, 1200.0, 512.0, 448.0, 99999.0, pi/2, 5.0, ...) are
  `lui`/`ori` immediates, not rodata.

## 6. Not attempted: 0x224AC0 (0x9C0, VU0) - notes for the next batch [I]

`func_00224AC0(Im *m, Rec *r, u64 **t, f32 *b)`: frame 0x170, saves s0-s7, fp, f20-f25;
`a2`/`a3` homed at sp+0x11C / 0x118. Calls func_00223EB0, func_00224840(b, xs @0x160, ys
@0x150, f70, f74, f88, f8C), func_001072C0(r->fB8) (TexInfo kept on the stack with `sq`),
then a 3 x 3 loop (s7 outer, s3 inner) like 0x225BF0: four func_002246A0 alphas, then
`abs(a - b) < abs(c - d)` via func_0011BAB0 twice (spilled ints use `sq`/`lq`, `paddub` as a
128-bit move) choosing between two vertex orders: one path computes 4 XYZ inline (vftoi4
blocks, `im_xyz`-like) + 4 UV words from vftoi4 (`lw 0x124; lw 0x120; dsll 16; or` =
`SCE_GS_SET_UV(iv.x, iv.y)`), the other calls func_00223760(p, r->fA4, x0, y0, x1, y1) + 4 UV
blocks. RGBAQ words per vertex as in 0x225BF0 (`s2` = 1.0f << 32 hoisted).
