/* tu_003498E0: written from scratch in staging (batch 186, harness only; promoted in batch 187). The file map's row
   tu_003498E0 (0x3498E0-0x34A6A0, 3 functions); boundary: docs/notes/batch186.md,
   "Unit boundary - tu_003498E0".

   A rope / streamer of tu_001E2F60.c's link objects (its E2Obj, 0x30: a gravity vector,
   two point arrays and a constraint length) - only tu_001E2F60's func_001E3900 /
   func_001E3970 / func_001E5D60 call these:
   - func_003498E0: one Verlet step (move every point by its last motion plus gravity, then
     f24 passes of the distance constraint between neighbours, the object's own hook first)
     and which side of the camera the rope hangs (f2C).
   - func_00349C10: draws the rope as a GS strip (parked, 97.4%).
   - func_0034A040: lays two ropes' points out along a Hermite curve between two matrices
     (C since batch 223).

   Data: .rodata D_003996B0 / D_003996D0 (the strip's two corner offsets) are used by the
   parked func_00349C10 only (its file declares them); D_003996F0 / D_00399700 (the two ropes'
   ends in m1) are read by func_0034A040 through externs (asm data, no range). */

#include "common.h"
#include "types.h"          /* QVec, D_0039C4C0 */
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

/* ---- data (extern) ---- */

extern const QVec D_003996F0;       /* .rodata: the second rope's end in m1 (func_0034A040) */
extern const QVec D_00399700;       /* .rodata: the first rope's end in m1 (func_0034A040) */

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

/* the rope as a GS strip */
/* func_00349C10: NON-MATCHING (97.4% (register numbering)), best attempt in nonmatching/tu_003498E0/func_00349C10.c */
INCLUDE_ASM("asm/nonmatchings/tu_003498E0", func_00349C10);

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
