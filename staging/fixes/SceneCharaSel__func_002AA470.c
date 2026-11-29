/* func_002AA470 (0x2AA470, 0x730) -- FIX, batch 80 (VU0 pilot): MATCH (first attempt, 2 runs).
   Never attempted before. The blinking "select" sprite: interpolator W.lerp[18] (W + 0x170) gives the
   rectangle (w / h forced to -1), then by W.f1DA a grey level from the frame counter W.f1DB -
   0: 64 + 64 sin(f1DB * pi/60) (vu0Micro00 = the VU0 micro program's entry 0x00, sine), 1: a ramp
   128 + 255 f1DB / 60 up to frame 30 (image 0x4F), then 255 - 255 (f1DB - 30) / 60 (image 0x50),
   2: 128 - 64 sin(...) (image 0x50), 3: nothing - written into the four colour bytes (each a
   separate float -> u8 conversion, as MWCC expands it per store) and drawn by SceneTitle.c's
   func_002A76E0(image, rect, colour, 0, 2, 1.0f, 1.0f).
   VU0: both vu0Micro00 blocks byte-exact at the first compile (product in f0, mfc1 t1).
   What the C needed: only the parameter ORDER of func_002A76E0. The original fills the jal delay
   slot with the last int (`addiu t0, 2`), the natural order (..., int c, int b, f32 sx, f32 sy)
   puts `mov.s f13, f12` there (24 bad, 97.4%). With the floats before the two trailing ints,
   `func_002A76E0(int i, s16 *pt, u8 *col, f32 sx, f32 sy, int c, int b)`, it matches (registers
   are the same either way: a0..a3 / t0 for the ints, f12 / f13 for the floats). The batch 73 rule.
   TO APPLY (real build):
   - src/SceneTitle.c: change the definition of func_002A76E0 to that order, i.e.
       void func_002A76E0(int i, s16 *pt, u8 *col, f32 sx, f32 sy, int c, int b)
     (body unchanged). Checked: `mwcc_try.py scratch_vu0/b80/SceneTitle.c -f func_002A76E0` (a copy
     of src/SceneTitle.c @ 5e3fc8f with only that line changed) -> MATCH 0 bad, comp 24; its other
     callers (SceneTitle 0x29ECB0 / 0x2A1970, SceneStageSel 0x2B1D00 / 0x2B2F90, SceneCharaSel
     0x2AC6E0) are all asm. No C file declares it today; put the prototype into SceneTitle.h.
   - src/SceneCharaSel.c: `#include "vu0.h"` (it is not included yet) and paste the function over its
     INCLUDE_ASM line (CS_C4 / CS_DRAW below are this function's only helpers; CS_DRAW can be
     written out).
   Checked against src/SceneCharaSel.c @ 5e3fc8f (copy scratch_vu0/b80/SceneCharaSel.c, headers
   snapshot scratch_vu0/b80/inc) and against the committed file itself:
     tools/dk.sh python3 tools/mwcc_try.py src/SceneCharaSel.c --variants staging/fixes/SceneCharaSel__func_002AA470.c
     ->  fix   MATCH    0 bad  comp 459  100.0%
   Found with: scratch_vu0/b80/taa470.c (gen_variants: C4, P parts). */
//@ func_002AA470 0x2aa470
#include "vu0.h"          /* vu0Micro00 (SceneCharaSel.c does not include it yet) */
void func_002A76E0(int i, s16 *pt, u8 *col, f32 sx, f32 sy, int c, int b);  /* SceneTitle.c: reorder its definition */
/* the four colour bytes from one grey level (one float -> u8 conversion per byte) */
#define CS_C4(c, v) c[0] = v; c[1] = v; c[2] = v; c[3] = v;
#define CS_DRAW(i) func_002A76E0(i, r, c, 1.0f, 1.0f, 0, 2)
//== fix
void func_002AA470(void)
{
    CsWork *const w = &W;
    s16 r[4];
    u8 c[4];
    u8 a;
    f32 v;
    f32 s;
    func_001B4EF0(&w->lerp[18], r, &a, 0, 1.0f);
    r[2] = -1;
    r[3] = -1;
    switch (w->f1DA) {
    case 0:
        s = vu0Micro00(0.05235988f * (f32)w->f1DB);
        v = 64.0f * s + 64.0f;
        CS_C4(c, v);
        CS_DRAW(0x4F);
        break;
    case 1:
        if (w->f1DB < 0x1E) {
            v = 128.0f + 255.0f * (f32)w->f1DB / 60.0f;
            CS_C4(c, v);
            CS_DRAW(0x4F);
        } else {
            v = 255.0f - 255.0f * ((f32)w->f1DB - 30.0f) / 60.0f;
            CS_C4(c, v);
            CS_DRAW(0x50);
        }
        break;
    case 2:
        s = vu0Micro00(0.05235988f * (f32)w->f1DB);
        v = 128.0f - 64.0f * s;
        CS_C4(c, v);
        CS_DRAW(0x50);
        break;
    case 3:
        break;
    }
}
