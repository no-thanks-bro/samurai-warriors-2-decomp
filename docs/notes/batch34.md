# Batch 34 - effect.c, interrupted session (staging/effect.c, harness only)

The session was stopped by the user before it wrote notes; this file is reconstructed in batch 35
from `git diff c6b7134 dd1cbe6 -- staging/effect.c` (facts from the diff only). Its result was
verified by the main session at dd1cbe6: `mwcc_try.py staging/effect.c --data` exit 0, 107/107,
no data items. Batch 35 moved the file into `src/effect.c` (see batch35.md).

## Functions added (17; 90 -> 107 in C, +7,824 bytes -> 21,856 of 52,528)

| addr | size | static | group |
| --- | --- | --- | --- |
| 0x1C72C0 | 0x140 | no | 0x140 group (`int func_001C72C0(FxHdr *h)`) |
| 0x1C8660 | 0x140 | no | 0x140 group (`void func_001C8660(FxSub *, FxFrc *, u32 f)`) |
| 0x1C87A0 | 0x2D0 | yes | chain 3 (`int (FxSub *, FxAnim *, u32 f, Vec *d)`) |
| 0x1C8A70 | 0x200 | yes | chain 3 (`void (FxSub *, FxAnim *, f32 *tp, f32 *up, int fl, f32 k)`) |
| 0x1C9260 | 0x520 | yes | chain 3 (frame-step scaled version of 0x1C87A0) |
| 0x1C9DC0 | 0x110 | no | chain 3 caller (keeps n / v / sub / anim in t5-t8) |
| 0x1CB930 | 0x260 | yes | chain 2 (`void (FxSub *, FxVtx *, u32 f)`) |
| 0x1CBB90 | 0x3C0 | yes | chain 2 (`void (FxSub *, int g, Mat *m)`, look-at rows) |
| 0x1CBF50 | 0x270 | yes | chain 2 (`void (FxView *, FxSub *, int f, int g, Mat *m)`) |
| 0x1CC1C0 | 0xD0 | yes | chain 2 (`void (FxVtx *, FxSub *, int f, f32 k)`) |
| 0x1CC290 | 0xE0 | yes | chain 2 (`void (FxVtx *, int f, f32 k)`) |
| 0x1CC370 | 0x130 | yes | chain 2 (`void (FxView *, FxSub *)`, keeps t3-t8 / f4) |
| 0x1CC4A0 | 0xB0 | no | chain 2 caller (`void func_001CC4A0(FxHdr *h)`, keeps t9) |
| 0x1CF1F0 | 0x130 | no | 0x130 (fade step, `D_0039C524`) |
| 0x1CFB80 | 0x140 | no | 0x140 group (groups 6 / 14 words `D_0057EA28` / `D_0057EA48`) |
| 0x1D22F0 | 0x140 | no | 0x140 group (VRAM pages `D_00378290`) |
| 0x1D2CD0 | 0x140 | no | 0x140 group (returns `u32 *`, vu1 block `D_00359930`) |

Also made `static` (already C): func_001C8C70 (now takes `FxSub *`; the `FxBig` type was
removed) and func_001C8CF0. Chains 2 and 3 are complete in C; all statics have callers only in
effect.c (refs.py, re-checked in batch 35).

## New types, inlines, externs

- Types: `FxFrc` (a1 of 0x1C8660 / 0x1C9020: f0 strength, v20 step, v40 attractor), `FxVtx`
  (0x30-byte per-view vertex records at FxView + 0x60: Vec, s, t, `int c[4]`), `FxTbl.f10`,
  `struct FxDef` tag.
- Inlines / macros: `fx_min` / `fx_max` (`min.s` / `max.s` inline asm), `fx_max_r` (`max.s` with
  the operands listed b first), `FX_MIN` / `FX_MAX` (double-evaluating `>` clamps), `fx_page`
  (VRAM page of a texture id, int parameter), `fx_tex_clr` (bounds-checked clear of a
  `D_0057E1B0` slot); `pk_w2` moved up (now defined before 0x1D2CD0).
- Prototypes: `func_001CC4A0(FxHdr *)` (was `void *`), `u32 *func_001D2CD0(u32 *, ...)` (was
  `void *`), `u32 *func_001D3110(u32 *)`, `func_001C9020`, `func_002ECDB0(int, Fx50 *)`,
  `func_00102330(int ticks, void *cb, int *flag)` / `func_00102310(int)` (src/Field.c),
  `func_001CF850`, `func_001D04A0`, `func_001D0540`.
- Externs: `D_0039C524` (.sbss f32), `D_0039C56C`, `D_0057EA28[]` / `D_0057EA48[]`, `D_0057E1B0[]`
  (.bss), `D_00359930` (vu1 block); .rodata: `D_00378290[]` (0x11 page words; D_003782B4.. are
  [9]..[12]), `D_00377F10[4]` (Vec), `D_00377EF0` / `D_00377F00` (uv index bytes, 0x10 each),
  `D_00378140` / `D_003781B0` (0x70 each, also used by tu_00221B50).

## Parked

Nothing new: the five `#if 0` blocks are the batch 30 / 32 ones (0x1C7E30, 0x1C9D30, 0x1CCD70,
0x1CF3D0, 0x1D3110). The session reached every function of the batch-32 "next" list (0x130 /
0x140 group and both static chains); no run log or per-function run counts survive.
