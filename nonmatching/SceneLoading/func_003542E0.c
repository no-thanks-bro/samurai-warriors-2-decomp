/* func_003542E0 (0x3542E0, 0x840, SceneLoading) - PARKED, batch 10.
 * Harness: best 91.8% (batch 290 Part B's GS-word form below; batch 10: 76 bad, 89.2%)
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/SceneLoading/func_003542E0.c --diff)
 * VU0: vu0Sqrt (twice, inside a MIN-style ternary), vu0FTOI4Vector x4 - all exact.
 * Residual: register colouring of the four SCE_GS_SET_XYZ packings (x/y temporaries a0/a1 vs
 * a1/a2) and the 0x8000 / 0xFFFE<<32 constants hoisted to the first vertex (park pattern:
 * GS-macro x | y<<16 operand order). Everything else (FP lerps, clamps, ST/RGBAQ stores) matches.
 * Needed and kept in src/SceneLoading.c: func_00354200 and func_00354240 static (the original
 * keeps a2/a3/f5-f8 live across their calls), the u64 * packet pointer, TexInfo.h, Layer.f4.
 * Tried: x/y in int locals (yloc = this, xyloc, xloc), macro operand orders zyx/yxz.
 * Batch 290 Part B (the GS-word form, 1 run of 8; put in by batch 269 Part C): best 91.8% [order] -
 * SL_VTX's last line as `y0 = (u64)yy << 16; p[k] = (u64)(iv.x + 0x7000) | y0 | ((u64)0xFFFE <<
 * 32)` with `s64 y0;` (u64 91.6%; the y expression straight into y0 91.8%; x in an int local 91.6%,
 * assigned before y0 89.0%; `y0 | x` 91.3%): the middle two vertices are exact now. Left: the first
 * vertex (the 0x8000 constant hoisted to it; regwhatif: the graph differs - yy's + 0x7FFF / + 1
 * steps are two values in the original, one in ours) and the last vertex's XYZ / ST interleave (the
 * lwu of 0x88 / 0x8C). */
#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "macros.h"
#include "vu0.h"

/* 0x34 bytes, six in the block Load.layer */
typedef struct {
    u32 flags;          /* 0x00 1: loop (time back to 0 past end), 4: second pass, 0x40: blend */
    float f4;           /* 0x04 alpha from */
    float f8;           /* 0x08 */
    float fC;           /* 0x0C */
    float f10;          /* 0x10 */
    float f14;          /* 0x14 */
    float f18;          /* 0x18 */
    float f1C;          /* 0x1C */
    float f20;          /* 0x20 */
    float time;         /* 0x24 */
    float f28;          /* 0x28 */
    float end;          /* 0x2C */
    void *tim;          /* 0x30 TIM2 image */
} Layer;

/* static: its caller 0x3542E0 keeps a2 across the call */
//@ func_00354200 0x354200
static u32 func_00354200(u16 n)
{
    u32 v = 1;

    do {
        v <<= 1;
    } while (v < n && v < 0x1FFFE);
    return v;
}

/* rotate (*x, *y) by a around (cx, cy); same code as im_manager func_002236C0 */
//@ func_00354240 0x354240
static void func_00354240(f32 *x, f32 *y, f32 cx, f32 cy, f32 a) {
    f32 dx = *x - cx;
    f32 dy = *y - cy;
    *x = dx * vu0Micro10(a) + dy * vu0Micro00(a);
    *y = dy * vu0Micro10(a) - dx * vu0Micro00(a);
    *x += cx;
    *y += cy;
}

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) SlVec;
typedef struct { int x, y, z, w; } __attribute__((aligned(16))) SlIVec;
#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
#define SL_MIN(a, b) ((a) > (b) ? (b) : (a))
#define LERP(a, b, t) ((a) + (t) * ((b) - (a)))
#define SL_ST(s, t) ((u64)*(u32 *)&(s) | ((u64)*(u32 *)&(t) << 32))
#define SL_VTX(k, px, py) \
    x = (px); \
    y = (py); \
    func_00354240(&x, &y, cx, cy, rot); \
    v.z = 0.0f; \
    v.w = 0.0f; \
    v.x = x; \
    v.y = y; \
    vu0FTOI4Vector(&iv, &v); \
    yy = (iv.y * 640 / 480 * 448 / 512 - 0xE00) / SPR(int, 0x154) + 0x8000; \
    y0 = (u64)yy << 16; \
    p[k] = (u64)(iv.x + 0x7000) | y0 | ((u64)0xFFFE << 32)
//@ func_003542E0 0x3542E0
int func_003542E0(u64 *p, Layer *l, int pass) {
    f32 s;
    f32 tt;
    f32 u;
    f32 vv;
    f32 x;
    f32 y;
    SlIVec iv;
    SlVec v;
    TexInfo *tex;
    f32 rot = 0.0f;
    f32 t;
    int a;
    u32 flags;
    f32 sc, px, py, w, hh, cx, cy, fw, fh;
    int xx, yy;
    s64 y0;
    int xa;

    tex = func_001072C0(l->tim);
    s = 1.0f / (u32)tex->w;
    tt = 1.0f / (u32)tex->h;
    u = (f32)(tex->w - 1) / func_00354200(tex->w);
    vv = (f32)(tex->h - 1) / func_00354200(tex->h);
    t = SL_MIN(1.0f, (l->time - l->f28) / (l->end - l->f28));
    if (t < 0.0f) {
        return 0;
    }
    flags = l->flags;
    if (flags & 0x80) {
        t = SL_MIN(1.0f, vu0Sqrt((l->time - l->f28) / (l->end - l->f28)));
    }
    sc = LERP(l->f1C, l->f20, t);
    a = LERP(l->f4, l->f8, t);
    if (a > 0x80) {
        a = 0x80;
    }
    if ((flags & 0x20) && 0.5f < t) {
        a = LERP(l->f4, l->f8, 1.0f - t);
    }
    fw = (int)tex->w;
    fh = (int)tex->h;
    px = LERP(l->fC, l->f10, t);
    w = fw * sc;
    hh = fh * sc;
    py = LERP(l->f14, l->f18, t);
    if (flags & 8) {
        w = 512.0f;
    } else if (flags & 4) {
        w = 256.0f;
    } else {
        px -= 0.5f * (w - fw);
        py -= 0.5f * (hh - fh);
    }
    if (pass) {
        px += w;
    }
    cx = px + 0.5f * w;
    cy = py + 0.5f * hh;
    if (flags & 2) {
        rot = -0.06f * l->time;
        if (rot < -3.1415927f) {
            rot += 6.2831855f;
        }
    }
    SL_VTX(6, px, py);
    SL_VTX(9, px + w, py);
    SL_VTX(12, px, py + hh);
    SL_VTX(15, px + w, py + hh);
    {
        u64 st0 = SL_ST(s, tt);
        u64 st1 = SL_ST(u, tt);
        u64 st2 = SL_ST(s, vv);
        u64 st3 = SL_ST(u, vv);
        p[5] = st0;
        p[8] = st1;
        p[11] = st2;
        p[14] = st3;
        if (pass) {
            p[8] = st0;
            p[5] = st1;
            p[14] = st2;
            p[11] = st3;
        }
    }
    {
        u64 c = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        p[4] = c;
        p[7] = c;
        p[10] = c;
        p[13] = c;
    }
    return 1;
}
