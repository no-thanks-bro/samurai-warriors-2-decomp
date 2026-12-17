/* tu_003498E0: written from scratch in staging (batch 186, harness only; promoted in batch 187). The file map's row
   tu_003498E0 (0x3498E0-0x34A6A0, 3 functions); boundary: docs/notes/batch186.md,
   "Unit boundary - tu_003498E0".

   A rope / streamer of tu_001E2F60.c's link objects (its E2Obj, 0x30: a gravity vector,
   two point arrays and a constraint length) - only tu_001E2F60's func_001E3900 /
   func_001E3970 / func_001E5D60 call these:
   - func_003498E0: one Verlet step (move every point by its last motion plus gravity, then
     f24 passes of the distance constraint between neighbours, the object's own hook first)
     and which side of the camera the rope hangs (f2C).
   - func_00349C10: draws the rope as a GS strip (C since batch 223).
   - func_0034A040: lays two ropes' points out along a Hermite curve between two matrices
     (C since batch 223).

   Data: .rodata D_003996B0 / D_003996D0 (the strip's two corner offsets, func_00349C10) and
   D_003996F0 / D_00399700 (the two ropes' ends in m1, func_0034A040) are read through externs
   (asm data, no range). */

#include "common.h"
#include "types.h"          /* QVec, D_0039C4C0, func_00118950 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0SubVector, vu0AddVector, vu0CopyVector, vu0Distance, vu0Normalize, vu0ScaleVector, vu0Micro30 */

/* ---- types ---- */

/* tu_001E2F60.c's E2Obj (0x30) as this file reads it */
typedef struct T349Obj {
    QVec f00;           /* 0x00 gravity (E2Obj f00..f0C) */
    QVec *f10;          /* 0x10 the points (f1C) */
    QVec *f14;          /* 0x14 their last positions */
    void (*f18)(struct T349Obj *o); /* 0x18 hook before each constraint pass */
    int f1C;            /* 0x1C number of points */
    f32 f20;            /* 0x20 distance between neighbours */
    int f24;            /* 0x24 constraint passes */
    void *f28;          /* 0x28 the link (E2Link *) */
    u8 f2C;             /* 0x2C 1 = the rope's end lies left of the camera's view */
    u8 pad2D[3];
} T349Obj;

/* a 4x4 matrix */
typedef struct {
    QVec r[4];
} T349Mat;

/* ---- data (.rodata 0x3996B0-0x399710, from C since batch 225) ---- */

/* the strip's corner offsets (f2C set; func_00349C10) */
const QVec D_003996B0[2] = { { 0.0f, 0.0f, 0.0f, 1.0f }, { 1.5f, 1.5f, 0.0f, 1.0f } };
/* the same (f2C clear) */
const QVec D_003996D0[2] = { { 1.5f, 0.0f, 0.0f, 1.0f }, { 0.0f, 1.5f, 0.0f, 1.0f } };
/* the second rope's end in m1 (func_0034A040) */
const QVec D_003996F0 = { 45.0f, -15.0f, 5.0f, 1.0f };
/* the first rope's end in m1 (func_0034A040) */
const QVec D_00399700 = { 45.0f, -15.0f, -5.0f, 1.0f };

/* ---- this file ---- */

void func_003498E0(T349Obj *o);

/* ======== tu_003498E0 (0x3498E0-0x34A6A0) ======== */

/* one simulation step */
//@ func_003498E0 0x3498e0
void func_003498E0(T349Obj *o) {
    u8 *cam = D_0039C4C0;
    int i;
    int k;
    f32 r;
    QVec v;
    QVec d;
    QVec a;
    QVec b;

    for (i = 0; i < o->f1C; i++) {
        vu0SubVector(&d, &o->f10[i], &o->f14[i]);
        vu0CopyVector(&o->f14[i], &o->f10[i]);
        vu0AddVector(&d, &d, &o->f00);
        vu0AddVector(&o->f10[i], &o->f10[i], &d);
    }
    for (k = 0; k < o->f24; k++) {
        if (o->f18) {
            o->f18(o);
        }
        for (i = 0; i < o->f1C - 1; i++) {
            r = 0.5f * (vu0Distance(&o->f10[i], &o->f10[i + 1]) - o->f20);
            vu0SubVector(&v, &o->f10[i + 1], &o->f10[i]);
            vu0Normalize(&v, &v);
            vu0ScaleVector(&v, &v, r);
            vu0AddVector(&o->f10[i], &o->f10[i], &v);
            vu0SubVector(&o->f10[i + 1], &o->f10[i + 1], &v);
        }
    }
    vu0SubVector(&a, &o->f10[o->f1C - 1], &o->f10[0]);
    vu0SubVector(&b, cam + 0x1C0, &o->f10[0]);
    r = vu0Micro30(b.x, b.z) - vu0Micro30(a.x, a.z);
    if (r > 3.14159274f) {
        r -= 6.28318548f;
    } else if (r < -3.14159274f) {
        r += 6.28318548f;
    }
    o->f2C = (0.0f < r && r <= 3.14159274f);
}

/* the rope as a GS strip: transpose the camera matrix, a VIF / GIF header, then per point a clip
   test (a point outside |x|, |y|, |z| <= w fills the rest of the packet with func_00118950 and
   ends) and two vertices (the corner offsets D_003996B0 / D_003996D0 by f2C) through cam + 0x100,
   divided by w, FTOI4. Parked at 97.4% in batches 186 / 187 (the GIF tag's two registers);
   matched in batch 223 (the tag below). */
/* DMA packet write pointer at SPR 0x158 (as tu_00348540.c) */
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)

/* sceVu0TransposeMatrix: lq t0..t3,(s); pextlw t4,t1,t0; pextuw t5,t1,t0; pextlw t6,t3,t2;
   pextuw t7,t3,t2; pcpyld t0,t6,t4; pcpyud t1,t4,t6; pcpyld t2,t7,t5; pcpyud t3,t5,t7;
   sq t0..t3,(d) (func_00349C10) */
static inline void t349TransposeMatrix(void *d, void *s)
{
    __asm__ __volatile__(VU0_NR
        "lq $8, 0x0(%1)\n"
        "lq $9, 0x10(%1)\n"
        "lq $10, 0x20(%1)\n"
        "lq $11, 0x30(%1)\n"
        "pextlw $12, $9, $8\n"
        "pextuw $13, $9, $8\n"
        "pextlw $14, $11, $10\n"
        "pextuw $15, $11, $10\n"
        "pcpyld $8, $14, $12\n"
        "pcpyud $9, $12, $14\n"
        "pcpyld $10, $15, $13\n"
        "pcpyud $11, $13, $15\n"
        "sq $8, 0x0(%0)\n"
        "sq $9, 0x10(%0)\n"
        "sq $10, 0x20(%0)\n"
        "sq $11, 0x30(%0)\n"
        VU0_RE : : "r"(d), "r"(s)
        : "memory", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15");
}

/* 1 = v lies outside the clip box |x|, |y|, |z| <= w */
static inline int t349Outside(QVec *v)
{
    if (v->x < -v->w || v->x > v->w) {
        return 1;
    }
    if (v->y < -v->w || v->y > v->w) {
        return 1;
    }
    if (v->z < -v->w || v->z > v->w) {
        return 1;
    }
    return 0;
}

static inline void t349Dma(u32 w0, u32 w1)
{
    u32 *p = PKT_SP;
    p[0] = w0;
    p[1] = w1;
    PKT_SP = p + 2;
}

//@ func_00349C10 0x349c10
void func_00349C10(T349Obj *o) {
    u8 *cam = D_0039C4C0;
    const QVec *t;
    int i;
    int j;
    QVec c;
    T349Mat mm;
    T349Mat m;
    T349Mat tm;
    int r[4];

    if (o->f2C) {
        t = D_003996B0;
    } else {
        t = D_003996D0;
    }
    t349TransposeMatrix(&tm, cam);
    tm.r[0].w = 0.0f;
    tm.r[1].w = 0.0f;
    tm.r[2].w = 0.0f;
    t349Dma((o->f1C * 4 + 1) | 0x10000000, 0);
    PKT32(0x13000000);
    PKT32((o->f1C * 4 + 1) | 0x51000000);
    {
        /* the GIF tag (NLOOP 2n, EOP, PRE, PRIM 0x4C, NREG 2: RGBAQ, XYZ2) as a u64 local with two
           definitions (batch 223: o->f1C then takes t0 and the packet pointer a2, as the
           original; an inline 97.4%, the tag in one expression 92.5%) */
        u64 *q;
        u64 v = o->f1C * 2;
        v |= 0x2026400000008000;
        q = SPR(u64 *, 0x158);
        q[0] = v;
        q[1] = 0x41;
        SPR(u64 *, 0x158) = q + 2;
    }
    for (i = 0; i < o->f1C; i++) {
        vu0TransMatrix(&m, &tm, &o->f10[i]);
        vu0ApplyMatrix(&c, cam + 0xC0, &m.r[3]);
        if (t349Outside(&c)) {
            func_00118950(PKT_SP, (o->f1C - i) << 6, 0x80);
            SPR(u8 *, 0x158) += (o->f1C - i) << 6;
            return;
        }
        vu0MulMatrix(&mm, cam + 0x100, &m);
        for (j = 0; j < 2; j++) {
            vu0ApplyMatrix(&c, &mm, (void *)&t[j]);
            vu0ScaleVector(&c, &c, 1.0f / c.w);
            PKT32(0x14);
            PKT32(0xA);
            PKT32(5);
            PKT32(0x80);
            vu0FTOI4Vector(r, &c);
            PKT32(r[0]);
            PKT32(r[1]);
            PKT32(r[2]);
            PKT32(0);
        }
    }
}

/* two ropes along a Hermite curve from m0's translation to a point of m1 */
/* Parked at 98.3% in batches 186 / 187 (s / ds of the second loop in swapped FPRs); matched by
   study 224 (docs/notes/batch224.md, member 9): in the FIRST loop `s = 0.0f;` before `ds = ...;`
   and the loop's init only `i = 0` - both are later webs in the second loop, numbered in the
   order of their first webs. Applied in batch 223. */
#define T34A_MAX0(x) (0.0f > (x) ? 0.0f : (x))

//@ func_0034A040 0x34a040
void func_0034A040(T349Obj *a, T349Obj *b, T349Mat *m0, T349Mat *m1) {
    QVec p;
    QVec h;
    QVec v;
    QVec p1;
    QVec t1;
    QVec t0;
    QVec p0;
    f32 k;
    f32 mul;
    f32 lim;
    f32 t;
    f32 s;
    f32 ds;
    f32 s2;
    f32 s3;
    int i;

    vu0ApplyMatrix(&p, m1, (void *)&D_003996F0);
    k = -120.0f;
    mul = 1.8f;
    lim = 200.0f;
    vu0CopyVector(&p0, &p);
    vu0CopyVector(&p1, &m0->r[3]);
    t = T34A_MAX0(mul * (lim - vu0Distance(&p, &m0->r[3])));
    t0.x = 0.0f;
    t0.y = t;
    t0.z = 0.0f;
    t0.w = 0.0f;
    vu0SubVector(&t1, &p, &m0->r[3]);
    vu0OuterProduct(&t1, &t1, &D_00377170);
    vu0Normalize(&t1, &t1);
    vu0ScaleVector(&t1, &t1, k);
    t1.y = 0.5f * -t;
    s = 0.0f;
    ds = 1.0f / (b->f1C - 1);
    for (i = 0; i < b->f1C; i++, s += ds) {
        s2 = s * s;
        s3 = s * s2;
        h.x = 2.0f * s3 - 3.0f * s2 + 1.0f;
        h.y = s3 - 2.0f * s2 + s;
        h.z = s3 - s2;
        h.w = -2.0f * s3 + 3.0f * s2;
        vu0ScaleVector(&b->f10[i], &p0, h.x);
        vu0ScaleVector(&v, &t0, h.y);
        vu0AddVector(&b->f10[i], &b->f10[i], &v);
        vu0ScaleVector(&v, &t1, h.z);
        vu0AddVector(&b->f10[i], &b->f10[i], &v);
        vu0ScaleVector(&v, &p1, h.w);
        vu0AddVector(&b->f10[i], &b->f10[i], &v);
    }
    vu0ApplyMatrix(&p, m1, (void *)&D_00399700);
    k = 150.0f;
    vu0CopyVector(&p0, &p);
    vu0CopyVector(&p1, &m0->r[3]);
    t = T34A_MAX0(mul * (lim - vu0Distance(&p, &m0->r[3])));
    t0.x = 0.0f;
    t0.y = t;
    t0.z = 0.0f;
    t0.w = 0.0f;
    vu0SubVector(&t1, &p, &m0->r[3]);
    vu0OuterProduct(&t1, &t1, &D_00377170);
    vu0Normalize(&t1, &t1);
    vu0ScaleVector(&t1, &t1, k);
    t1.y = 0.5f * -t;
    ds = 1.0f / (a->f1C - 1);
    for (i = 0, s = 0.0f; i < a->f1C; i++, s += ds) {
        s2 = s * s;
        s3 = s * s2;
        h.x = 2.0f * s3 - 3.0f * s2 + 1.0f;
        h.y = s3 - 2.0f * s2 + s;
        h.z = s3 - s2;
        h.w = -2.0f * s3 + 3.0f * s2;
        vu0ScaleVector(&a->f10[i], &p0, h.x);
        vu0ScaleVector(&v, &t0, h.y);
        vu0AddVector(&a->f10[i], &a->f10[i], &v);
        vu0ScaleVector(&v, &t1, h.z);
        vu0AddVector(&a->f10[i], &a->f10[i], &v);
        vu0ScaleVector(&v, &p1, h.w);
        vu0AddVector(&a->f10[i], &a->f10[i], &v);
    }
}
