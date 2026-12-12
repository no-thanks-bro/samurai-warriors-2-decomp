/* func_0034A040 (tu_003498E0, 0x34A040, 0x660) - NON-MATCHING: 7 bad of 408 (98.3%),
 * FPU register numbering in the second half (batch 186, harness only; 12 runs + one
 * pragma_variants run (core set), no pragma moves it).
 * Batch 187 (1 run): all 120 declaration orders of t / s / ds / s2 / s3: 98.3% (60) or 96.6%
 * (60, s2 before s) - the s / ds swap of the second loop does not follow declaration order.
 * Two ropes laid along a Hermite curve: per rope the end point p = m1 * D_003996F0 (rope b)
 * / D_00399700 (rope a), the start m0->r[3], the tangents (0, max(0, 1.8 * (200 - |p - m0.t|)),
 * 0, 0) and normalize((p - m0.t) x D_00377170) * k (k = -120 / 150, its y set to -t / 2),
 * then o->f1C points with the basis 2s^3-3s^2+1, s^3-2s^2+s, s^3-s^2, -2s^3+3s^2.
 * Only miss: in the second loop s (orig f7) and ds (orig f6) are swapped (mtc1 zero / div.s /
 * the loop's s uses); the first loop matches (s f15, ds f14).
 * What made it reach 98%: the constants as variables assigned right after each
 * vu0ApplyMatrix in the order k, mul, lim (the original loads them there, before the copies;
 * literals are loaded at their use; k = 150.0f only in the second half), m0 as a matrix
 * pointer (&m0->r[3]; `(u8 *)m0 + 0x30` swaps two address registers), the max as
 * `0.0f > (x) ? 0.0f : (x)` with the distance evaluated twice (as the original).
 * Tried: the half as a static inline with float parameters (vu0.h helpers get called; with
 * statement-macro helpers 60-65%), new variables u / du for the second loop (73%), the s / ds
 * declarations swapped, `k = 150.0f` before the second vu0ApplyMatrix, the other declaration
 * order of k / mul / lim (all worse).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/tu_003498E0/func_0034A040.c --diff
 */
#include "common.h"
#include "types.h"
#include "vu0.h"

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

extern const QVec D_003996F0;       /* .rodata: the second rope's end in m1 */
extern const QVec D_00399700;       /* .rodata: the first rope's end in m1 */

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
    ds = 1.0f / (b->f1C - 1);
    for (i = 0, s = 0.0f; i < b->f1C; i++, s += ds) {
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
