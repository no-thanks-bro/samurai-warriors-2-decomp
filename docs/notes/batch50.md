# Batch 50 - cmnparts.c, first functions (real build)

Unit `cmnparts` 0x1AE940-0x1B2E80, 40 functions, 17,728 bytes; the common UI-parts API (sprites
of pack images, glyphs with outlines, window parts, texture handles). `__FILE__` "cmnparts.c" =
`D_00377D30` (.rodata 0x377D30-0x377D40, also used by asm functions -> extern; no rodata range).

Result: **30 attempted, 26 MATCH (4,160 B), 4 parked**, build OK, `ninja progress` 11.345% ->
11.533% (255,472 B; 1,056 / 4,974 functions). About 25 harness runs (incl. ~7 verification-only
runs) = ~166 matched bytes per run.

## Unit summary

Size histogram (bytes): < 0x40: 5; 0x40-0x7F: 9; 0x80-0xFF: 5; 0x100-0x1FF: 14; 0x200-0x3FF: 1;
>= 0x400: 6 (0x1AEAF0 0x700, 0x1AF330 0x5F0, 0x1AF990 0x5D0 VU0, 0x1B04F0 0x620 VU0, 0x1B0E20
0x4E0, 0x1B1B30 0xAD0). VU0: 2 (0x1AF990, 0x1B04F0), FPU: 17. No jump tables, no literals in the
C functions (all data stays extern).

## Sibling families found

- **Wrapper chain** (alpha sprite): 1890 -> 13D0 -> 1360 -> 1300 -> 0E20; 18F0 -> 1360. All
  pure argument shuffles; matched at once.
- **Scaled pack sprite** (0x150-0x180): 1460 (-> 1360), 15B0 (-> 0E20, colour pointer), 1710
  (-> 0E20, tim + clut images), 1970 (-> 1300, tim + clut). Same body: image = CP_IMG, TexInfo
  size * sx / sy, `(int)pos[0..2]`. 1460 / 15B0 matched at once with `CP_IMG(p, i)`; the two-image
  forms need `CpEnt *e = p->e;` (MWCC shares `p + 0x10` for both indices).
- **Glyph with 8-way outline**: 0C70 (-> 0B10) and 03C0 (-> 0250), same loop over a .data
  offset table (D_00363670 / D_00363620, 8 x {x, y}), `alpha / 2`, then the glyph at `k + 1`.
  Both matched at once once their callees had prototypes. 0D90 = 0C70 shifted by a scaled
  glyph width (font table D_00361E88, font.c .data).
- **Glyph draw**: 0150 / 0B10 (same texture pick `t == -1 || w * h != 0`, packet, VU0 callee)
  and 0250 (two glyphs through 0150). 0B10 / 0250 copy a template vector twice (park on sight).
- **Size getters**: 1410 / 1AF0 (NULL-checked) and 2600 (-1, no checks).

## Per-function table

| addr | size | VU0/FPU | result | runs | data used (all extern, none emitted) |
|---|---|---|---|---|---|
| 0x1AE940 | 0xE0 | - | MATCH (`opt_strength_reduction off`) | 3 | D_00377D30 "cmnparts.c"; work block |
| 0x1AEA20 | 0x20 | - | MATCH | 1 | work block (buf 0x4E308C) |
| 0x1AEA40 | 0xB0 | - | MATCH | 1 | - |
| 0x1AF1F0 | 0x140 | - | parked 81.2% (22 bad): base-register placement + arg scheduling | 4 | work block |
| 0x1AF920 | 0x10 | - | MATCH | 1 | - |
| 0x1AF930 | 0x60 | - | MATCH | 1 | - |
| 0x1B0150 | 0x100 | FPU | parked 90.8% (8 bad): blocked by func_001AF990 (p kept in a0 across it = static callee) | 2 | D_00361E70/78/98/9A (font.c .data) |
| 0x1B0250 | 0x170 | FPU | parked on sight 73.0%: template vector copied twice | 1 | D_00363610 (.data 0x10) |
| 0x1B03C0 | 0x130 | FPU | MATCH | 1 (+2 regression) | D_00363620 (.data, 8 x 8 bytes) |
| 0x1B0B10 | 0x160 | FPU | parked on sight 59.3%: template vector copied twice | 1 | D_00363660 (.data 0x10), font.c .data |
| 0x1B0C70 | 0x120 | FPU | MATCH | 1 (+2 regression) | D_00363670 (.data, 8 x 8 bytes) |
| 0x1B0D90 | 0x90 | FPU | MATCH | 1 | D_00361E88 (font.c .data pointer) |
| 0x1B1300 | 0x60 | - | MATCH (alpha `int`) | 2 | - |
| 0x1B1360 | 0x70 | - | MATCH (alpha `int`) | 2 | - |
| 0x1B13D0 | 0x40 | - | MATCH | 3 | - |
| 0x1B1410 | 0x50 | - | MATCH | 1 | - |
| 0x1B1460 | 0x150 | FPU | MATCH | 1 | - |
| 0x1B15B0 | 0x160 | FPU | MATCH | 1 | - |
| 0x1B1710 | 0x180 | FPU | MATCH (`CpEnt *e = p->e;`) | 2 | - |
| 0x1B1890 | 0x60 | - | MATCH | 3 | - |
| 0x1B18F0 | 0x80 | - | MATCH (alpha `int`) | 2 | - |
| 0x1B1970 | 0x180 | FPU | MATCH (`CpEnt *e = p->e;`) | 2 | - |
| 0x1B1AF0 | 0x40 | - | MATCH | 1 | - |
| 0x1B2600 | 0x60 | - | MATCH | 1 | - |
| 0x1B2820 | 0x20 | - | MATCH | 1 | work block (0x4E306C / 306D) |
| 0x1B29D0 | 0xD0 | - | MATCH (locals read before the stores) | 3 | work block (via `CpWork *`) |
| 0x1B2CC0 | 0x20 | - | MATCH | 1 | - |
| 0x1B2CE0 | 0x60 | - | MATCH | 1 | D_00377D30 |
| 0x1B2D40 | 0x120 | - | MATCH | 1 | D_00377D30; work block (handles) |
| 0x1B2E60 | 0x20 | - | MATCH | 1 | - |

Not attempted: 0x1B2840 (0x190), 0x1B2660 (0x1C0), 0x1AFF60 (0x1F0, FPU), 0x1B2AA0 (0x220, FPU)
and the six functions >= 0x400. Parked attempts: `nonmatching/cmnparts/<func>.c` (variants files
for the real unit; re-run command and residual in each header).

## Work block (D_004E2FE0 .bss 0x4E2FE0-0x4E3090, 0xB0; `CpWork` in src/cmnparts.c)

The next object at 0x4E3090 is types.h's `Big4E3090`, so the map's .bss range (to 0x4E3390) is
wrong at the end. Declared as ONE struct `extern CpWork D_004E2FE0;`:

| off | addr | member | users |
|---|---|---|---|
| 0x00 | 0x4E2FE0 | `f00[0x28]` | 0x1B2840, 0x1B2AA0 (base register; +0x50 passed to func_001B4EF0) |
| 0x28 | 0x4E3008-3057 | `f28[0x50]` (bytes / halfwords) | 0x1B2660 |
| 0x80 | 0x4E3060 | `s16 f80, f82, f84, f86`; `u8 f88..f8B` | 0x1B29D0 (12, 12, w, h; 0x80, 0xF) |
| 0x8C | 0x4E306C | `u8 f8C` (state 0..4), `u8 f8D` (counter, 0xF) | 0x1B2820, 0x1B29D0 |
| 0x90 | 0x4E3070 | `CpTex tex`: `u64 h[3]` (texture handles), `int f18` (0xA8), `u8 *buf` (0xAC, 0xBBBC0 bytes: 0x87 glyph images of 0x1600) | 0x1AE940, 0x1AEA20, 0x1AF1F0, 0x1B2D40 |

0x1B2D40 stores `h[2]` twice (the fourth handle overwrites the third: the original's code).

## The API as pinned (include/cmnparts.h)

Evidence key: [E] own entry code / uses, [C] pass-through chain without masks, [S] stack slot
loaded with `lw` (a `u8` stack parameter is loaded with `lbu`), [K] callers' set-up only.

| function | prototype | evidence | calling functions per unit (refs.py) |
|---|---|---|---|
| 0x1AEA40 | `CpObj *f(int a, b, c, d, e, f, g, h)` | [E] alloc 0x170, passes all 8 on unmasked to 0x1AEAF0 (whose entry is unmasked, t2 used as `dsll32/dsra32` int) | ScenePreBattle 2, SceneTitle, tu_002F9D10, tu_002BBF00 |
| 0x1AEAF0 (asm) | `void f(CpObj *, int x8)` | [E] entry copies, 9th from stack | tu_001B5390, tu_00268030, cmnparts |
| 0x1AF920 | `void f(CpObj *o)` (clears f150, f160) | [E] | tu_00268030 2, tu_001B5390 |
| 0x1AF930 | `void f(CpObj *o, int a)` | [E] a passed on to func_00104720 / func_00105A20 | ScenePreBattle 2, tu_001B5390 2, SceneTitle, tu_001FEBA0, tu_002F9D10, tu_002BBF00 |
| 0x1B0150 (asm) | `f32 f(int id, void *pos /* QVec */, int k, int col, int alpha, int f, f32 sx, f32 sy)` | [E] | cmnparts (0x1B0250) |
| 0x1B0250 (asm) | `void f(int a, int b, int x, int y, int z, int k, int col, int alpha, f32 sx, f32 sy)` | [E] | ScenePreBattle 6, tu_002ED2E0 3, tu_00315390 2, SceneTitle, tu_002F9D10, tu_002BBF00, cmnparts |
| 0x1B03C0 | `void f(int a, int b, int x, int y, int z, int k, int col, int ocol, int alpha, f32 sx, f32 sy)` | [E] (MATCH) | tu_002C2160 2, tu_00315390 2, ScenePreBattle, tu_002ED2E0, tu_002BBF00 |
| 0x1B0B10 (asm) | `void f(int a, int x, int y, int z, int k, int col, int alpha, f32 sx, f32 sy)` | [E] | ScenePreBattle, SceneStageSel, cmnparts |
| 0x1B0C70 | `void f(int a, int x, int y, int z, int k, int col, int ocol, int alpha, f32 sx, f32 sy)` | [E] (MATCH) | ScenePreBattle, cmnparts |
| 0x1B0D90 | same as 0x1B0C70 | [E] (MATCH; sy passed through) | ScenePreBattle |
| 0x1B0E20 (asm) | `void f(void *tim, void *clut, int x, int y, int z, int w, int h, int u, int v, int uw, int vh, u8 *col, int b, int c)` | [K] 0x1B1300 passes `&col[4]` (RGBA bytes) as the 12th | cmnparts 3, PartsSugo6 |
| 0x1B1300 | `void f(void *tim, void *clut, x, y, z, w, h, u, v, uw, vh, int a, int b, int c)` | [S] alpha `lw 0x68(sp)` | cmnparts 2 |
| 0x1B1360 | `void f(void *img, x, y, z, w, h, u, v, uw, vh, int a, int b, int c)` | [S] | cmnparts 3 |
| 0x1B13D0 | `void f(void *img, x, y, z, w, h, int a, int b, int c)` (u, v = 0, uw, vh = -1) | [C] a `u8` here adds an `andi` before 0x1B1360 | StateDemo (C, local int prototype - agrees), cmnparts |
| 0x1B1410 | `void f(void *img, int *w, int *h)` (NULL-checked) | [E] | cmnparts |
| 0x1B1460 | `void f(CpBuf *p, int i, f32 *pos, int a, int b, int c, f32 sx, f32 sy)` | [E] float copies `mov.s f21, f12` / `f20, f13` | PartsSugo6 2, SceneMugenSel, SceneStageSel, SceneTitle, tu_0028CC60 |
| 0x1B15B0 | `void f(CpBuf *p, int i, f32 *pos, u8 *col, int b, int c, f32 sx, f32 sy)` | [E]+[K] 4th goes to 0x1B0E20's colour pointer | tu_002ED2E0 4, PartsSugo6, SceneStageSel, SceneTitle, tu_002C2160, tu_00315070, tu_00315390 |
| 0x1B1710 | `void f(CpBuf *p, int i, int j, f32 *pos, u8 *col, int b, int c, f32 sx, f32 sy)` | [E]+[K] | SceneStageSel |
| 0x1B1890 | `void f(CpBuf *p, int i, x, y, z, w, h, int a, int b, int c)` | [C] | 62 calling functions in 14 units (tu_002ED2E0 12, tu_002C2160 10, tu_002F9D10 10, tu_0034D1E0 8, tu_00315390 7, ...) |
| 0x1B18F0 | `void f(CpBuf *p, int i, x, y, z, w, h, u, v, uw, vh, int a, int b, int c)` | [S]+[C] | tu_002F9D10 4, PartsSugo6 3, tu_00315070 2, tu_0034D1E0 2, SceneMugenSel, SceneStageSel, SceneTitle |
| 0x1B1970 | `void f(CpBuf *p, int i, int j, f32 *pos, int a, int b, int c, f32 sx, f32 sy)` | [E] | PartsSugo6, SceneStageSel, SceneTitle |
| 0x1B1AF0 | `void f(CpBuf *p, int i, int *w, int *h)` | [E] | SceneStageSel 4, SceneTitle 3, PartsSugo6 2, SceneCharaSel |
| 0x1B2600 | `void f(CpBuf *p, int i, int *w, int *h)` (w - 1, h - 1) | [E] | cmnparts 2 |
| 0x1B2820 | `void f(void)` | [E] | cmnparts |
| 0x1B2AA0 (asm) | `int f(int a, b, c, d, e, f, g, h)` | [E] all 8 copied unmasked; returns 0 on one path; f12 written before use | ScenePreBattle, cmnparts |
| 0x1B2CC0 | `int f(int a, b, c, d, e, f, g)` = 0x1B2AA0(..., 1) | [E]; `int` return is an inference (same code as void) | tu_002ED2E0 |
| 0x1B2CE0 | `void f(int k)` (loads 1/(k + 0xB), uploads, frees) | [E] | tu_001FEBA0 |
| 0x1B2D40 | `void f(void)` (load pack 1/9, 4 texture handles, then 0x1AE940) | [E] | tu_00100240 |
| 0x1B2E60 | `void f(void)` (= 0x1AEA20) | [E] | tu_00100240 |

Unit-internal (not in the header): 0x1AE940, 0x1AEA20 (only 0x1B2D40 / 0x1B2E60 call them),
0x1B29D0 (`void f(CpWork *, CpBuf *, int)`, called from the asm 0x1B2840 / 0x1B2AA0 with the
work block). None was made `static` (no caller keeps registers across them; the asm callers would
not care).

**Alpha width (settled from the callees, corrects batch 45/47):** the alpha argument is `int`
along the whole chain: 1300's and 1360's / 18F0's stack slots are read with `lw` (u8 gives
`lbu`, 1 bad each), and a `u8` 13D0 / 1890 parameter adds an `andi` before the `int` callee.
BriefingCmnParts.c's local `func_001B1890(..., u8, ...)` was therefore wrong in the parameter it
put the `u8` on: its own `func_0031DD70` now takes `u8 h` and calls through cmnparts.h (`int`) -
the same `andi`, still 3/3 MATCH.

### staging/PartsSugo6.c's local cmnparts prototypes vs cmnparts.h (read only)

| function | staged | cmnparts.h | same code for its callers? |
|---|---|---|---|
| 0x1B0E20 | 12th `int a` | `u8 *col` | yes (passed through), but a C caller passing an int needs a cast or `u8 *` |
| 0x1B1460 | agrees | | |
| 0x1B15B0 | 4th `int a` | `u8 *col` | as above |
| 0x1B1890 | 8th `u8 a` | `int a` | its wrapper 0x28CD90 has no `andi` - with the header its parameter `u8 a` must become `int a` |
| 0x1B18F0 | agrees (`int a`) | | |
| 0x1B1970 | agrees | | |
| `CpEnt` / `CpBuf` / `CP_IMG` | identical text | | |

## New idioms (also in guide section 6, "cmnparts (batch 50)")

1. Stack parameters pin widths: `lw` of an incoming stack slot = `int`, `lbu` = `u8`; a `u8`
   register parameter passed on to an `int` one gets `andi` - a chain with no mask has one width.
2. `opt_strength_reduction off` alone for a loop that recomputes `i * 0x1600` and `&e[i]`:
   ```c
   #pragma push
   #pragma opt_strength_reduction off
   ... D_004E2FE0.tex.buf = func_00102D80(0x10, 0xBBBC0); ... for (i = 0; i < 0x87; i++)
       func_00118E30(w->buf + i * 0x1600, (u8 *)p + p->size * e[i].idx + 0x40, 0x1600);
   ```
3. Address-taken locals filled by a call, stored through a pointer: copy them into plain locals
   in the original's load order first (`b = hh; a = ww; w->f80 = 0xC; ... w->f86 = b;`).
4. `addiu -1; pcpyld v0, zero, v0; bne` is plain `u64 t; if (t == -1)`.

Guide defects fixed (section 3 step 4): a missing prototype for a float-taking callee links
against `fptodp` (and compares badly, silently); ninja does not rebuild objects when only a
header changes - touch the C files. Headers table: `include/cmnparts.h` row added.

## Header changes

- New `include/cmnparts.h` (self-contained: no types.h; the QVec position pointer of 0x1B0150 is
  `void *` so BriefingCmnParts.c, which does not include types.h, compiles).
- `src/BriefingCmnParts.c` includes it instead of its local prototype (3/3 MATCH, build OK).
- No other header touched, so the all-units `--data` re-run was not needed; `staging/PartsSugo6.c`
  does not include cmnparts.h (it includes common.h, linkdata.h, macros.h, types.h) and is
  unaffected. (It shows as modified in git: the other agent's work, not touched here.)

## What remains / next group

- In range, not attempted: 0x1B2840 (0x190, uses the work block + 0x1B2820 / 0x1B29D0),
  0x1B2660 (0x1C0, the 0x28-0x77 bytes), 0x1AFF60 (0x1F0, FPU), 0x1B2AA0 (0x220, FPU, calls
  0x1B29D0 and func_001B4EF0 x5). Suggested next group: these four (they pin the rest of the
  work block), then 0x1B0E20 (0x4E0, the sprite primitive everything calls; SceneChapterTitle.c
  draws similar GS-packet sprites) and 0x1AF990 (VU0, 0x5D0; as static C it unblocks 0x1B0150).
- Parked: 0x1B0150 (retry after 0x1AF990), 0x1B0B10 / 0x1B0250 (template double copy - the
  open section 7 problem), 0x1AF1F0 (scheduling; base register at entry).
