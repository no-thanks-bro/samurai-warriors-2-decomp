/* SceneLoading.c -- 0x354200-0x355230 (13 functions, 0x1030 bytes).
   Batch 7 decomp, written in the real build; functions tagged "//@ name 0xADDR" for
   tools/mwcc_try.py. 2 of 13 functions use VU0 (func_00354240, func_003542E0), written with
   include/vu0.h (batch 10).
   Status: 13/13 MATCH (--data clean).
   func_00354B20 matches since batch 257 (study 296: #pragma opt_serializeassignments on for it
   alone; static, its only caller is func_00355010).
   Loading screen: six animated sprite layers (Layer, 0x34 bytes) in a block allocated by
   func_00354F90, two LINKDATA files (BNS 0xA2 + a, 0x89 + b), drawn by the VU0 function
   func_003542E0 through func_00354DE0.

   Data of this unit:
     .rodata 0x39B5E0 jump table of func_00354B20 (6 entries, from C since batch 257),
             0x39B5F8 "SceneLoading.c" (func_00355010; units.csv range 0x39B5E0-0x39B610)
     .bss    0x614730 Load (0x10) -- extern */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "macros.h"
#include "vu0.h"
#include "SceneLoading.h"  /* this unit's functions other units call (checked against it, batch 75) */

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

/* 0x614730 */
typedef struct {
    float speed;        /* 0x0 time step (1.0) */
    Layer *layer;       /* 0x4 = D_00614734, 6 layers */
    void *file8;        /* 0x8 = D_00614738, LINKDATA BNS 0xA2 + a */
    int *fileC;         /* 0xC = D_0061473C, BNS 0x89 + b: count, then offsets of 5 images */
} Load;

extern Load D_00614730;

static int func_003542E0(u64 *p, Layer *l, int pass);
static void func_00354B20(Load *L);
static void func_00354D80(Load *L);
static void func_00354DE0(Layer *l);
static void func_00354F20(Load *L);
static void func_00354F90(Load *L);
static void func_00354FD0(Load *L);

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
#define SL_MIN(a, b) ((a) > (b) ? (b) : (a))
#define SL_LERP(a, b, t) ((a) + (t) * ((b) - (a)))
/* GS ST word from two floats' bits (as im_manager.c) */
#define SL_ST(s, t) ((u64)*(u32 *)&(s) | ((u64)*(u32 *)&(t) << 32))
/* GS XYZ of the screen point (*x, *y), as im_xyz2 of im_manager.c; v / iv are the caller's */
static inline u64 sl_xyz(SlVec *v, SlIVec *iv, f32 *x, f32 *y)
{
    v->x = *x;
    v->y = *y;
    v->z = 0.0f;
    v->w = 0.0f;
    vu0FTOI4Vector(iv, v);
    return SCE_GS_SET_XYZ(iv->x + 0x7000, (iv->y * 640 / 480 * 448 / 512 - 0xE00) / SPR(int, 0x154) + 0x8000, 0xFFFE);
}

/* draws one layer as a rotated textured quad (XYZ, ST and RGBAQ words of its packet; pass 1 =
   the second copy, one width to the right and mirrored); 0 while the layer has not started */
//@ func_003542E0 0x3542e0
static int func_003542E0(u64 *p, Layer *l, int pass)
{
    f32 s0;
    f32 t0;
    f32 s1;
    f32 t1;
    f32 x;
    f32 y;
    SlIVec iv;
    SlVec v;
    TexInfo *tex;
    f32 rot = 0.0f;
    f32 t;
    int a;
    u32 flags;
    f32 sc, px, py, w, h, cx, cy, fw, fh;
    u64 c;

    tex = func_001072C0(l->tim);
    s0 = 1.0f / (u32)tex->w;
    t0 = 1.0f / (u32)tex->h;
    s1 = (f32)(tex->w - 1) / func_00354200(tex->w);
    t1 = (f32)(tex->h - 1) / func_00354200(tex->h);
    t = SL_MIN(1.0f, (l->time - l->f28) / (l->end - l->f28));
    if (t < 0.0f) {
        return 0;
    }
    flags = l->flags;
    if (flags & 0x80) {
        t = SL_MIN(1.0f, vu0Sqrt((l->time - l->f28) / (l->end - l->f28)));
    }
    sc = SL_LERP(l->f1C, l->f20, t);
    a = SL_LERP(l->f4, l->f8, t);
    if (a > 0x80) {
        a = 0x80;
    }
    if ((flags & 0x20) && 0.5f < t) {
        a = SL_LERP(l->f4, l->f8, 1.0f - t);
    }
    fw = (int)tex->w;
    fh = (int)tex->h;
    px = SL_LERP(l->fC, l->f10, t);
    w = fw * sc;
    h = fh * sc;
    py = SL_LERP(l->f14, l->f18, t);
    if (flags & 8) {
        w = 512.0f;
    } else if (flags & 4) {
        w = 256.0f;
    } else {
        px -= 0.5f * (w - fw);
        py -= 0.5f * (h - fh);
    }
    if (pass) {
        px += w;
    }
    cx = px + 0.5f * w;
    cy = py + 0.5f * h;
    if (flags & 2) {
        rot = -0.06f * l->time;
        if (rot < -3.1415927f) {
            rot += 6.2831855f;
        }
    }
    x = px;
    y = py;
    func_00354240(&x, &y, cx, cy, rot);
    p[6] = sl_xyz(&v, &iv, &x, &y);
    x = px + w;
    y = py;
    func_00354240(&x, &y, cx, cy, rot);
    p[9] = sl_xyz(&v, &iv, &x, &y);
    x = px;
    y = py + h;
    func_00354240(&x, &y, cx, cy, rot);
    p[12] = sl_xyz(&v, &iv, &x, &y);
    x = px + w;
    y = py + h;
    func_00354240(&x, &y, cx, cy, rot);
    p[15] = sl_xyz(&v, &iv, &x, &y);
    p[5] = SL_ST(s0, t0);
    p[8] = SL_ST(s1, t0);
    p[11] = SL_ST(s0, t1);
    p[14] = SL_ST(s1, t1);
    if (pass) {
        p[8] = SL_ST(s0, t0);
        p[5] = SL_ST(s1, t0);
        p[14] = SL_ST(s0, t1);
        p[11] = SL_ST(s1, t1);
    }
    c = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[4] = c;
    p[7] = c;
    p[10] = c;
    p[13] = c;
    return 1;
}

static inline void *img_u(Load *L, u32 k) { return (u8 *)L->fileC + L->fileC[k + 1]; }

#pragma push
#pragma opt_serializeassignments on
//@ func_00354B20 0x354b20
static void func_00354B20(Load *L)
{
    int i;
    Layer *last;
    Layer *l;
    TexInfo *t;

    for (i = 0; i < 6; i++) {
        l = &L->layer[i];
        l->f8 = 128.0f;
        l->f1C = 1.0f;
        l->f20 = 1.0f;
        l->end = 60.0f;
        if (i < 5) {
            l->tim = img_u(L, i);
            func_001072C0(l->tim);
        }
        switch (i) {
        case 0:
            l->flags = 8;
            l->fC = 0.0f;
            l->f14 = 316.0f;
            l->f10 = l->fC;
            l->f18 = l->f14;
            l->end = 120.0f;
            l->f28 = 60.0f;
            break;
        case 1:
            l->flags = 0x64;
            l->fC = 0.0f;
            l->f14 = 328.0f;
            l->f10 = l->fC;
            l->f18 = l->f14;
            l->f8 = 255.0f;
            l->end = 120.0f;
            l->f28 = 60.0f;
            break;
        case 2:
            l->flags = 0x63;
            l->f18 = l->f14 = 284.0f;
            l->f8 = 255.0f;
            l->end = 105.0f;
            l->f28 = 60.0f;
            break;
        case 3:
            l->fC = 128.0f;
            l->f14 = 102.0f;
            l->f10 = l->fC;
            l->f18 = l->f14;
            l->f1C = 2.3f;
            l->f20 = 2.0f;
            l->end = 50.0f;
            break;
        case 4:
            l->fC = 296.0f;
            l->f14 = 280.0f;
            l->f10 = l->fC;
            l->f18 = l->f14;
            l->f1C = 1.2f;
            l->end = 90.0f;
            l->f28 = 60.0f;
            last = l;
            break;
        case 5:
            l->tim = L->file8;
            func_001072C0(l->tim);
            l->flags = 0x80;
            l->fC = -50.0f;
            l->end = 15.0f;
            break;
        }
    }
    t = func_001072C0(last->tim);
    l = &L->layer[2];
    l->fC = last->f10 - 64.0f;
    l->f10 = last->f10 + (t->w - 0x20);
}
#pragma pop

//@ func_00354D80 0x354D80
static void func_00354D80(Load *L)
{
    int i;
    Layer *l;

    for (i = 0; i < 6; i++) {
        l = &L->layer[i];
        l->time += L->speed;
        if ((l->flags & 1) && l->end < l->time) {
            l->time = 0.0f;
        }
    }
}

//@ func_00354DE0 0x354DE0
static void func_00354DE0(Layer *l)
{
    u64 *p;
    u64 *h;

    if (l->flags & 0x40) {
        p = func_001051D0();
        p[2] = 0x48;    /* ALPHA (0, 2, 0, 1, 0) */
        p[3] = 0x43;    /* ALPHA_2 */
        func_00105310(p, 1);
    }
    h = func_00105C70(func_00104F90(l->tim, 0x1320, 0x3FFC, 1), 1);
    if (func_003542E0(h, l, 0)) {
        func_00105D10(h, 1);
    }
    if (l->flags & 4) {
        h = func_00105C70(func_00104F90(l->tim, 0x1320, 0x3FFC, 1), 1);
        if (func_003542E0(h, l, 1)) {
            func_00105D10(h, 1);
        }
    }
    if (l->flags & 0x40) {
        p = func_001051D0();
        p[2] = 0x44 | ((u64)0x80 << 32);    /* ALPHA (0, 1, 0, 1, 0x80) */
        p[3] = 0x43;
        func_00105310(p, 1);
    }
}

//@ func_00354F20 0x354F20
static void func_00354F20(Load *L)
{
    func_00354DE0(&L->layer[3]);
    func_00354DE0(&L->layer[5]);
    func_00354DE0(&L->layer[0]);
    func_00354DE0(&L->layer[4]);
    func_00354DE0(&L->layer[1]);
    func_00354DE0(&L->layer[2]);
}

//@ func_00354F90 0x354F90
static void func_00354F90(Load *L)
{
    L->layer = func_00102D00(sizeof(Layer) * 6);
    func_00118BC0(L->layer, sizeof(Layer) * 6);
    L->speed = 1.0f;
}

//@ func_00354FD0 0x354FD0
static void func_00354FD0(Load *L)
{
    func_00102E90(L->layer);
    func_00118BC0(L, sizeof(Load));
}

//@ func_00355010 0x355010
void func_00355010(int a, int b)
{
    func_00102FD0(0);
    func_00354F90(&D_00614730);
    D_00614730.file8 = func_001026A0(1, a + 0xA2, NULL, 1, 0, 0, "SceneLoading.c", 345);
    D_00614730.fileC = func_001026A0(1, b + 0x89, NULL, 1, 0, 0, "SceneLoading.c", 346);
    func_00354B20(&D_00614730);
    func_00102FD0(1);
}

//@ func_003550D0 0x3550D0
void func_003550D0(void)
{
    Load *const L = &D_00614730;

    if (D_00614730.layer) {
        func_00102FD0(0);
        func_00102E90(L->file8);
        func_00102E90(L->fileC);
        func_00354FD0(L);
        func_00102FD0(1);
    }
}

//@ func_00355130 0x355130
void func_00355130(void)
{
    func_00354D80(&D_00614730);
}

//@ func_00355150 0x355150
void func_00355150(void)
{
    u64 *p = func_00105510();

    p[4] = SCE_GS_SET_XYZ(0x7000, -0xE00 / *(int *)0x70000154 + 0x8000, 0xFFFE);
    p[5] = SCE_GS_SET_XYZ(0x9000, 0xE00 / *(int *)0x70000154 + 0x8000, 0xFFFE);
    p[3] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x80, 0x3F800000);
    func_001055B0(p, 1);
    func_00354F20(&D_00614730);
}
