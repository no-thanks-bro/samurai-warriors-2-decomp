/* tu_0033F050 (0x33F050-0x341060, 14 functions): written from scratch in batch 183 (staging
   file tu_0033F1B0.c), promoted in batch 184. The file map's old rows tu_0033F050
   (0x33F050-0x33F1B0, 1 function) and tu_0033F1B0 (0x33F1B0-0x341060, 13 functions) are
   one file (joined in batch 184); boundary: docs/notes/batch183.md, "Unit boundary -
   tu_0033F1B0".

   The side tests of a moving point against a stage-object box, the routines of the tables
   D_00399520 / D_00399540 that tu_00212E40.c (func_002133F0 ...), tu_00341980 and
   func_0033F050 run. The hit record h (tu_00212E40.c T212Hit, here with its normal at
   0x30) holds the segment h->f0 .. h->f4; the caller leaves the test's arguments in the
   scratchpad: the segment's direction (0x6E0 x, 0x6E8 z), its length (0x700), the box's
   side lengths + 0.2 (0x710 x, 0x714 z), the box (0x718) and the box grown by the radius
   (0x71C). Each test returns 1 when the segment crosses its side first: the hit point
   h->f20 (the segment point a little before the side, clamped to the segment's own range),
   the fraction h->f14 and the side's normal h->f30 (a .rodata vector); flag 0x4000 asks the
   caller for a retry. func_0033F050 tests one side of a box alone; func_0033F1B0 pushes the
   segment's end out of the box's nearest side or corner.

   Data: the eight normals D_003994A0 .. D_00399510 (.rodata, used only here) and the
   tables D_00399520 / D_00399540 (.rodata, also used by tu_00212E40.c and tu_00341980)
   stay externs. */

#include "common.h"
#include "types.h"          /* QVec */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0CopyVector, vu0InterVectorXYZ */
#include "tu_00212E40.h"    /* T212Box */
#include "SecretsScene.h"   /* func_001FA700 */

/* ---- types ---- */

/* the hit record as these tests read it (tu_00212E40.c T212Hit + the normal) */
typedef struct {
    QVec *f0;           /* 0x00 segment start */
    QVec *f4;           /* 0x04 segment end */
    void *f8;           /* 0x08 */
    f32 fC;             /* 0x0C radius */
    f32 f10;            /* 0x10 height */
    f32 f14;            /* 0x14 fraction of the segment at the hit */
    union {
        u32 w;
        u8 b;
    } f18;              /* 0x18 flags (1 side hit, 2 / 4, 0x20 pushed out, 0x4000 retry) */
    f32 f1C;            /* 0x1C */
    QVec f20;           /* 0x20 hit point */
    QVec f30;           /* 0x30 normal of the side */
} T33FHit;

/* ---- variables ---- */

extern const QVec D_003994A0;       /* .rodata normals of the sides */
extern const QVec D_003994B0;
extern const QVec D_003994C0;
extern const QVec D_003994D0;
extern const QVec D_003994E0;
extern const QVec D_003994F0;
extern const QVec D_00399500;
extern const QVec D_00399510;
extern int (*const D_00399520[])(T33FHit *h);  /* .rodata: the eight side tests (axis / diagonal pairs) */
extern int (*const D_00399540[])(T33FHit *h);  /* .rodata: the four diagonal tests without margins */

/* ---- helpers ---- */

/* one-instruction EE FPU min / max (as sc_ctrl.c sc_fmin / sc_fmax) */
static inline f32 t33f_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 t33f_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* the scratchpad arguments */
#define T33F_DX SPR(f32, 0x6E0)
#define T33F_DZ SPR(f32, 0x6E8)
#define T33F_LEN SPR(f32, 0x700)
#define T33F_SX SPR(f32, 0x710)
#define T33F_SZ SPR(f32, 0x714)
#define T33F_BOX SPR(T212Box *, 0x718)
#define T33F_GROWN SPR(T212Box *, 0x71C)

/* v clamped to the range of a and b (both bounds first, as the original orders them) */
#define T33F_CLAMP(v, a, b)                         \
    {                                               \
        f32 lo_ = t33f_min(a, b);                   \
        f32 hi_ = t33f_max(a, b);                   \
        v = t33f_min(t33f_max(v, lo_), hi_);        \
    }

/* the hit point: the segment point at fraction u (when u > 0), kept inside the segment's
   x / z range; else the segment start */
#define T33F_POINT(u)                                               \
    if (0.0f < u) {                                                 \
        u = t33f_min(u, 1.0f);                                      \
        h->f14 = u;                                                 \
        vu0InterVectorXYZ(&h->f20, h->f4, h->f0, u);                \
        T33F_CLAMP(h->f20.x, h->f4->x, h->f0->x);                   \
        T33F_CLAMP(h->f20.z, h->f4->z, h->f0->z);                   \
    } else {                                                        \
        h->f14 = 0.0f;                                              \
        vu0CopyVector(&h->f20, h->f0);                              \
    }

/* ---- functions ---- */

/* side k (0 +x, 1 +z, 2 -x, 3 -z) of box b alone: a flat box on that side, grown by the
   radius + 0.1, tested with the axis test of the table */
//@ func_0033F050 0x33f050
void func_0033F050(T33FHit *h, T212Box *b, int k)
{
    T212Box g;
    f32 r = 0.1f + h->fC;

    T33F_BOX = &g;
    T33F_GROWN = &g;
    g.a.y = g.b.y = 0.0f;
    g.a.w = g.b.w = 1.0f;
    if (k & 1) {
        g.a.x = b->a.x - r;
        g.b.x = b->b.x + r;
        T33F_SX = (b->b.x - b->a.x) + 2.0f * r;
        T33F_SZ = 0.0f;
    } else {
        g.a.z = b->a.z - r;
        g.b.z = b->b.z + r;
        T33F_SX = 0.0f;
        T33F_SZ = (b->b.z - b->a.z) + 2.0f * r;
    }
    if (k == 0) {
        g.a.x = g.b.x = b->b.x + r;
    } else if (k == 1) {
        g.a.z = g.b.z = b->b.z + r;
    } else if (k == 2) {
        g.a.x = g.b.x = b->a.x - r;
    } else {
        g.a.z = g.b.z = b->a.z - r;
    }
    D_00399520[k * 2](h);
}

/* the segment's end q inside box T33F_BOX: push it out of the nearest side or corner by m
   (the radius, scaled down while q is less than 50 above the grown box's bottom relative to
   its height) and set that side's normal */
//@ func_0033F1B0 0x33f1b0
void func_0033F1B0(T33FHit *h)
{
    QVec *q;
    f32 y;
    f32 m;
    f32 c;

    q = h->f4;
    y = func_001FA700(q);
    y = t33f_max(t33f_min(y, T33F_GROWN->b.y) - T33F_GROWN->a.y, 0.1f);
    m = (q->y - T33F_GROWN->a.y - -50.0f) / y;
        m = m * 1.2f;
        m = t33f_min(m * h->fC, h->fC);
    vu0CopyVector(&h->f20, q);
    if (q->x < 0.1f + T33F_BOX->a.x) {
        if (q->z < 0.1f + T33F_BOX->a.z) {
            c = (T33F_BOX->a.z + (T33F_BOX->a.x - q->x)) - q->z;
            if (c >= h->fC) {
                return;
            }
            m *= 0.70710677f;
            h->f20.x = t33f_min(q->x, T33F_BOX->a.x - m);
            h->f20.z = t33f_min(q->z, T33F_BOX->a.z - m);
            vu0CopyVector(&h->f30, (void *)&D_00399500);
        } else if (q->z > T33F_BOX->b.z - 0.1f) {
            c = (q->z + (T33F_BOX->a.x - q->x)) - T33F_BOX->b.z;
            if (c >= h->fC) {
                return;
            }
            m *= 0.70710677f;
            h->f20.x = t33f_min(q->x, T33F_BOX->a.x - m);
            h->f20.z = t33f_max(q->z, T33F_BOX->b.z + m);
            vu0CopyVector(&h->f30, (void *)&D_003994F0);
        } else {
            h->f20.x = t33f_min(q->x, T33F_BOX->a.x - m);
            vu0CopyVector(&h->f30, (void *)&D_003994A0);
        }
    } else if (q->x > T33F_BOX->b.x - 0.1f) {
        if (q->z < 0.1f + T33F_BOX->a.z) {
            c = (T33F_BOX->a.z + (q->x - T33F_BOX->b.x)) - q->z;
            if (c >= h->fC) {
                return;
            }
            m *= 0.70710677f;
            h->f20.x = t33f_max(q->x, T33F_BOX->b.x + m);
            h->f20.z = t33f_min(q->z, T33F_BOX->a.z - m);
            vu0CopyVector(&h->f30, (void *)&D_00399510);
        } else if (q->z > T33F_BOX->b.z - 0.1f) {
            c = (q->z + (q->x - T33F_BOX->b.x)) - T33F_BOX->b.z;
            if (c >= h->fC) {
                return;
            }
            m *= 0.70710677f;
            h->f20.x = t33f_max(q->x, T33F_BOX->b.x + m);
            h->f20.z = t33f_max(q->z, T33F_BOX->b.z + m);
            vu0CopyVector(&h->f30, (void *)&D_003994E0);
        } else {
            h->f20.x = t33f_max(q->x, T33F_BOX->b.x + m);
            vu0CopyVector(&h->f30, (void *)&D_003994C0);
        }
    } else if (q->z < 0.1f + T33F_BOX->a.z) {
        h->f20.z = t33f_min(q->z, T33F_BOX->a.z - m);
        vu0CopyVector(&h->f30, (void *)&D_003994B0);
    } else if (q->z > T33F_BOX->b.z - 0.1f) {
        h->f20.z = t33f_max(q->z, T33F_BOX->b.z + m);
        vu0CopyVector(&h->f30, (void *)&D_003994D0);
    } else if (T33F_SX > T33F_SZ) {
        if (q->z > 0.5f * (T33F_BOX->a.z + T33F_BOX->b.z)) {
            h->f20.z = t33f_max(q->z, T33F_BOX->b.z + m);
            vu0CopyVector(&h->f30, (void *)&D_003994D0);
        } else {
            h->f20.z = t33f_min(q->z, T33F_BOX->a.z - m);
            vu0CopyVector(&h->f30, (void *)&D_003994B0);
        }
    } else {
        if (q->x > 0.5f * (T33F_BOX->a.x + T33F_BOX->b.x)) {
            h->f20.x = t33f_max(q->x, T33F_BOX->b.x + m);
            vu0CopyVector(&h->f30, (void *)&D_003994C0);
        } else {
            h->f20.x = t33f_min(q->x, T33F_BOX->a.x - m);
            vu0CopyVector(&h->f30, (void *)&D_003994A0);
        }
    }
    h->f18.w |= 0x20;
}

//@ func_0033F680 0x33f680
int func_0033F680(T33FHit *h)
{
    f32 d = T33F_DX;
    QVec *p;
    f32 e;
    f32 z;
    f32 t;
    f32 s;
    f32 u;

    if (0.0f <= d) {
        return 0;
    }
    p = h->f0;
    e = T33F_GROWN->b.x - p->x;
    z = (T33F_BOX->a.z - 0.1f) - p->z;
    if (d - 0.1f > e) {
        return 0;
    }
    t = e / d;
    s = (T33F_DZ * t - z) / T33F_SZ;
    if (0.0f > s || 1.0f < s) {
        return 0;
    }
    if (0.1f < e) {
        h->f18.w |= 0x4000;
        return 0;
    }
    if (1.0f > h->f14 && t > h->f14) {
        return 0;
    }
    h->f18.w &= ~6;
    h->f18.w |= 1;
    vu0CopyVector(&h->f30, (void *)&D_003994A0);
    u = t - 0.2f / T33F_LEN;
    T33F_POINT(u);
    h->f20.x = t33f_max(h->f20.x, 0.05f + T33F_GROWN->b.x);
    return 1;
}

/* the -x side (min x), the segment moving towards +x */
//@ func_0033F8D0 0x33f8d0
int func_0033F8D0(T33FHit *h)
{
    f32 d = T33F_DX;
    QVec *p;
    f32 e;
    f32 z;
    f32 t;
    f32 s;
    f32 u;

    if (0.0f >= d) {
        return 0;
    }
    p = h->f0;
    e = T33F_GROWN->a.x - p->x;
    z = (T33F_BOX->a.z - 0.1f) - p->z;
    if (0.1f + d < e) {
        return 0;
    }
    t = e / d;
    s = (T33F_DZ * t - z) / T33F_SZ;
    if (0.0f > s || 1.0f < s) {
        return 0;
    }
    if (-0.1f > e) {
        h->f18.w |= 0x4000;
        return 0;
    }
    if (1.0f > h->f14 && t > h->f14) {
        return 0;
    }
    h->f18.w &= ~6;
    h->f18.w |= 1;
    vu0CopyVector(&h->f30, (void *)&D_003994C0);
    u = t - 0.2f / T33F_LEN;
    T33F_POINT(u);
    h->f20.x = t33f_min(h->f20.x, T33F_GROWN->a.x - 0.05f);
    return 1;
}

/* the -z side (min z), the segment moving towards +z */
//@ func_0033FB30 0x33fb30
int func_0033FB30(T33FHit *h)
{
    f32 d = T33F_DZ;
    QVec *p;
    f32 x;
    f32 e;
    f32 t;
    f32 s;
    f32 u;

    if (0.0f >= d) {
        return 0;
    }
    p = h->f0;
    x = (T33F_BOX->a.x - 0.1f) - p->x;
    e = T33F_GROWN->a.z - p->z;
    if (0.1f + d < e) {
        return 0;
    }
    t = e / d;
    s = (T33F_DX * t - x) / T33F_SX;
    if (0.0f > s || 1.0f < s) {
        return 0;
    }
    if (-0.1f > e) {
        h->f18.w |= 0x4000;
        return 0;
    }
    if (1.0f > h->f14 && t > h->f14) {
        return 0;
    }
    h->f18.w &= ~6;
    h->f18.w |= 1;
    vu0CopyVector(&h->f30, (void *)&D_003994D0);
    u = t - 0.2f / T33F_LEN;
    T33F_POINT(u);
    h->f20.z = t33f_min(h->f20.z, T33F_GROWN->a.z - 0.05f);
    return 1;
}

/* the +z side (max z), the segment moving towards -z */
//@ func_0033FD90 0x33fd90
int func_0033FD90(T33FHit *h)
{
    f32 d = T33F_DZ;
    QVec *p;
    f32 x;
    f32 e;
    f32 t;
    f32 s;
    f32 u;

    if (0.0f <= d) {
        return 0;
    }
    p = h->f0;
    x = (T33F_BOX->a.x - 0.1f) - p->x;
    e = T33F_GROWN->b.z - p->z;
    if (d - 0.1f > e) {
        return 0;
    }
    t = e / d;
    s = (T33F_DX * t - x) / T33F_SX;
    if (0.0f > s || 1.0f < s) {
        return 0;
    }
    if (0.1f < e) {
        h->f18.w |= 0x4000;
        return 0;
    }
    if (1.0f > h->f14 && t > h->f14) {
        return 0;
    }
    h->f18.w &= ~6;
    h->f18.w |= 1;
    vu0CopyVector(&h->f30, (void *)&D_003994B0);
    u = t - 0.2f / T33F_LEN;
    T33F_POINT(u);
    h->f20.z = t33f_max(h->f20.z, 0.05f + T33F_GROWN->b.z);
    return 1;
}
/* the diagonal sides (normals at 45 degrees; k = the speed towards the side) */
//@ func_0033FFE0 0x33ffe0
int func_0033FFE0(T33FHit *h)
{
    f32 dz = T33F_DZ;
    f32 dx = T33F_DX;
    f32 k;
    QVec *p;
    f32 ex;
    f32 ez;
    f32 e;
    f32 t;
    f32 s;
    f32 u;

    k = -dx - dz;
    if (0.0f >= k) {
        return 0;
    }
    p = h->f0;
    ex = (p->x - T33F_GROWN->b.x) - 0.1f;
    ez = 0.1f + (p->z - T33F_BOX->a.z);
    e = ex + ez;
    t = e / k;
    if (1.0f < t) {
        return 0;
    }
    s = dz * ex - dx * ez;
    if (0.0f > s || k * (T33F_SX + h->fC) < s) {
        return 0;
    }
    if (-0.2f > e) {
        h->f18.w |= 0x4000;
        return 0;
    }
    if (t > h->f14) {
        return 0;
    }
    h->f18.w &= ~6;
    h->f18.w |= 1;
    vu0CopyVector(&h->f30, (void *)&D_003994E0);
    u = t - 0.2f / T33F_LEN;
    T33F_POINT(u);
    return 1;
}

//@ func_00340200 0x340200
int func_00340200(T33FHit *h)
{
    f32 dz = T33F_DZ;
    f32 dx = T33F_DX;
    f32 k;
    QVec *p;
    f32 ex;
    f32 ez;
    f32 e;
    f32 t;
    f32 s;
    f32 u;

    k = dx - dz;
    if (0.0f >= k) {
        return 0;
    }
    p = h->f0;
    ex = (p->x - T33F_BOX->b.x) - 0.1f;
    ez = (p->z - T33F_GROWN->b.z) - 0.1f;
    e = ez - ex;
    t = e / k;
    if (1.0f < t) {
        return 0;
    }
    s = dz * ex - dx * ez;
    if (0.0f > s || k * (T33F_SX + h->fC) < s) {
        return 0;
    }
    if (-0.2f > e) {
        h->f18.w |= 0x4000;
        return 0;
    }
    if (t > h->f14) {
        return 0;
    }
    h->f18.w &= ~6;
    h->f18.w |= 1;
    vu0CopyVector(&h->f30, (void *)&D_003994F0);
    u = t - 0.2f / T33F_LEN;
    T33F_POINT(u);
    return 1;
}

//@ func_00340420 0x340420
int func_00340420(T33FHit *h)
{
    f32 dz = T33F_DZ;
    f32 dx = T33F_DX;
    f32 k;
    QVec *p;
    f32 ex;
    f32 ez;
    f32 e;
    f32 t;
    f32 s;
    f32 u;

    k = dx + dz;
    if (0.0f >= k) {
        return 0;
    }
    p = h->f0;
    ex = 0.1f + (p->x - T33F_GROWN->a.x);
    ez = (p->z - T33F_BOX->b.z) - 0.1f;
    e = -ex - ez;
    t = e / k;
    if (1.0f < t) {
        return 0;
    }
    s = dz * ex - dx * ez;
    if (0.0f > s || k * (T33F_SX + h->fC) < s) {
        return 0;
    }
    if (-0.2f > e) {
        h->f18.w |= 0x4000;
        return 0;
    }
    if (t > h->f14) {
        return 0;
    }
    h->f18.w &= ~6;
    h->f18.w |= 1;
    vu0CopyVector(&h->f30, (void *)&D_00399500);
    u = t - 0.2f / T33F_LEN;
    T33F_POINT(u);
    return 1;
}

//@ func_00340640 0x340640
int func_00340640(T33FHit *h)
{
    f32 dx = T33F_DX;
    f32 dz = T33F_DZ;
    f32 k;
    QVec *p;
    f32 ex;
    f32 ez;
    f32 e;
    f32 t;
    f32 s;
    f32 u;

    k = dz - dx;
    if (0.0f >= k) {
        return 0;
    }
    p = h->f0;
    ex = 0.1f + (p->x - T33F_BOX->a.x);
    ez = 0.1f + (p->z - T33F_GROWN->a.z);
    e = ex - ez;
    t = e / k;
    if (1.0f < t) {
        return 0;
    }
    s = dz * ex - dx * ez;
    if (0.0f > s || k * (T33F_SX + h->fC) < s) {
        return 0;
    }
    if (-0.2f > e) {
        h->f18.w |= 0x4000;
        return 0;
    }
    if (t > h->f14) {
        return 0;
    }
    h->f18.w &= ~6;
    h->f18.w |= 1;
    vu0CopyVector(&h->f30, (void *)&D_00399510);
    u = t - 0.2f / T33F_LEN;
    T33F_POINT(u);
    return 1;
}
/* the diagonal sides without the 0.1 margins (the table D_00399540) */
//@ func_00340860 0x340860
int func_00340860(T33FHit *h)
{
    f32 dz = T33F_DZ;
    f32 dx = T33F_DX;
    f32 k;
    QVec *p;
    f32 ex;
    f32 ez;
    f32 e;
    f32 t;
    f32 s;
    f32 u;

    k = -dx - dz;
    if (0.0f >= k) {
        return 0;
    }
    p = h->f0;
    ex = p->x - T33F_GROWN->b.x;
    ez = p->z - T33F_BOX->b.z;
    e = ex + ez;
    t = e / k;
    if (1.0f < t) {
        return 0;
    }
    s = dz * ex - dx * ez;
    if (0.0f > s || h->fC * k < s) {
        return 0;
    }
    if (-0.2f > e) {
        h->f18.w |= 0x4000;
        return 0;
    }
    if (t > h->f14) {
        return 0;
    }
    h->f18.w &= ~6;
    h->f18.w |= 1;
    vu0CopyVector(&h->f30, (void *)&D_003994E0);
    u = t - 0.2f / T33F_LEN;
    T33F_POINT(u);
    return 1;
}

//@ func_00340A60 0x340a60
int func_00340A60(T33FHit *h)
{
    f32 dz = T33F_DZ;
    f32 dx = T33F_DX;
    f32 k;
    QVec *p;
    f32 ex;
    f32 ez;
    f32 e;
    f32 t;
    f32 s;
    f32 u;

    k = dx - dz;
    if (0.0f >= k) {
        return 0;
    }
    p = h->f0;
    ex = p->x - T33F_BOX->a.x;
    ez = p->z - T33F_GROWN->b.z;
    e = ez - ex;
    t = e / k;
    if (1.0f < t) {
        return 0;
    }
    s = dz * ex - dx * ez;
    if (0.0f > s || h->fC * k < s) {
        return 0;
    }
    if (-0.2f > e) {
        h->f18.w |= 0x4000;
        return 0;
    }
    if (t > h->f14) {
        return 0;
    }
    h->f18.w &= ~6;
    h->f18.w |= 1;
    vu0CopyVector(&h->f30, (void *)&D_003994F0);
    u = t - 0.2f / T33F_LEN;
    T33F_POINT(u);
    return 1;
}

//@ func_00340C60 0x340c60
int func_00340C60(T33FHit *h)
{
    f32 dz = T33F_DZ;
    f32 dx = T33F_DX;
    f32 k;
    QVec *p;
    f32 ex;
    f32 ez;
    f32 e;
    f32 t;
    f32 s;
    f32 u;

    k = dx + dz;
    if (0.0f >= k) {
        return 0;
    }
    p = h->f0;
    ex = p->x - T33F_GROWN->a.x;
    ez = p->z - T33F_BOX->a.z;
    e = -ex - ez;
    t = e / k;
    if (1.0f < t) {
        return 0;
    }
    s = dz * ex - dx * ez;
    if (0.0f > s || h->fC * k < s) {
        return 0;
    }
    if (-0.2f > e) {
        h->f18.w |= 0x4000;
        return 0;
    }
    if (t > h->f14) {
        return 0;
    }
    h->f18.w &= ~6;
    h->f18.w |= 1;
    vu0CopyVector(&h->f30, (void *)&D_00399500);
    u = t - 0.2f / T33F_LEN;
    T33F_POINT(u);
    return 1;
}

//@ func_00340E60 0x340e60
int func_00340E60(T33FHit *h)
{
    f32 dx = T33F_DX;
    f32 dz = T33F_DZ;
    f32 k;
    QVec *p;
    f32 ex;
    f32 ez;
    f32 e;
    f32 t;
    f32 s;
    f32 u;

    k = dz - dx;
    if (0.0f >= k) {
        return 0;
    }
    p = h->f0;
    ex = p->x - T33F_BOX->b.x;
    ez = p->z - T33F_GROWN->a.z;
    e = ex - ez;
    t = e / k;
    if (1.0f < t) {
        return 0;
    }
    s = dz * ex - dx * ez;
    if (0.0f > s || h->fC * k < s) {
        return 0;
    }
    if (-0.2f > e) {
        h->f18.w |= 0x4000;
        return 0;
    }
    if (t > h->f14) {
        return 0;
    }
    h->f18.w &= ~6;
    h->f18.w |= 1;
    vu0CopyVector(&h->f30, (void *)&D_00399510);
    u = t - 0.2f / T33F_LEN;
    T33F_POINT(u);
    return 1;
}
