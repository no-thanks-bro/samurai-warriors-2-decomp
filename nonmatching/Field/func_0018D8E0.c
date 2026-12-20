/* func_0018D8E0 (0x18D8E0, 0x4B0, Field) - PARKED, batch 10.
 * best 99.3% (4 bad) since batch 139: batch 138's pragma sweep - `#pragma opt_treetransformation off` around the
 * function (staging/fixes/Field__func_0018D8E0.c, applied here); without the two pragma lines it is the
 * older score below. If it matches one day, keep a comment saying the pragma matched it.
 * Harness: diff 12 bad, orig 297 / comp 297, 96.6%
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/Field/func_0018D8E0.c --diff)
 * Line-of-sight test between two field points through the 32x32 cell grid.
 * VU0: vu0CopyVector, vu0Distance2XZ, vu0Sqrt, vu0SubVector, vu0ScaleVector, vu0AddVector -
 * all exact. What fixed what: stack order of the locals (c0, c1, hit, a, b, c, h, e, g), the
 * cell inline with || tests (`c[0] > 0x1F` / `c[1] >= 0x20` pick at / v0), `0.1f * 0.1f`
 * for the threshold 0x3C23D70B.
 * Residual (pure colouring): `addu a1, s5, a1` (f + i*16) compiles as `addu a1, a1, s5` and
 * the f0/f1 roles of the two sub.s swap, in both relative-vector blocks; the last call's
 * dsra32 lands before the jal instead of in its delay slot. Tried: u8/int/u32 indices, a cast
 * base, i[f->e], an inline taking &f->e[i] or (f, i), (long)hit.
 * Note: StgTexture's func_001FC110 is written `void` but returns func_001FBB50's value.
 * batch 292 (3 forms, all 4 bad): hit's sign extension for the long parameter is set up before a1
 * (a converted argument is evaluated before the plain ones; the original evaluates it last) - in
 * the unit with the static func_0018D6C0 taking `long r` (it still matches with long), (int) /
 * (u32) pointer parameters, a two-definition long local, inline wrappers (int / long / pointer,
 * reversed parameters), casts on all arguments. */
#include "common.h"
#include "types.h"

#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) FVec;
typedef struct { u8 pad[9]; u8 f9; } FCellInfo;
typedef struct { FCellInfo *f0; } FCell;
typedef struct { f32 x, z, p8, pC; } FEnt;   /* 16 bytes from 0x78 */
typedef struct { u8 pad0[4]; FCell **f4; u8 pad8[0x70]; FEnt e[1]; } FField;
typedef struct { f32 *f0; f32 *f4; int f8; f32 fC; } FSeg;
extern int func_0018D560(FField *f, FSeg *s, int *hit);
extern f32 func_00193780(int i);
extern f32 func_001FA700(void *p);
extern int func_001FC110(void *a, void *b);
extern int func_001FB880(void *a, void *b);
extern void func_0018D6C0(FField *f, FSeg *s, long hit);
static inline FCell *fd_cell(FField *f, u8 *c) {
    FCell *r;
    if (c == NULL || c[0] < 0 || c[0] > 0x1F || c[1] < 0 || c[1] >= 0x20) {
        r = NULL;
    } else {
        r = f->f4[c[0] + c[1] * 32];
    }
    return r;
}
static inline FCell *fd_cell2(FField *f, u8 *c) {
    if (c == NULL || c[0] < 0 || c[0] > 0x1F || c[1] < 0 || c[1] >= 0x20) {
        return NULL;
    }
    return f->f4[c[0] + c[1] * 32];
}
#pragma push
#pragma opt_treetransformation off
//@ func_0018D8E0 0x18D8E0
int func_0018D8E0(FField *f, FSeg *s) {
    u8 c0[2];
    u8 c1[2];
    int hit;
    FVec a;
    FVec b;
    FVec c;
    FVec h;
    FVec e;
    FVec g;
    int flag2 = (s->f8 & 2) != 0;
    f32 *p0;
    f32 *p1;
    FCell *k0;
    FCell *k1;
    int i0;
    u8 i1;
    FVec *pa;
    FVec *pb;
    FVec *src;
    FVec *hi;
    f32 d2, d;

    if (flag2 && func_0018D560(f, s, &hit)) {
        return hit;
    }
    p0 = s->f0;
    p1 = s->f4;
    c0[0] = (int)p0[0] / 5000;
    c0[1] = (int)p0[1] / 5000;
    c1[0] = (int)p1[0] / 5000;
    c1[1] = (int)p1[1] / 5000;
    k0 = fd_cell(f, c0);
    if (k0 == NULL) {
        return 0;
    }
    k1 = fd_cell(f, c1);
    if (k1 == NULL) {
        return 0;
    }
    i0 = k0->f0->f9;
    i1 = k1->f0->f9;
    a.x = p0[0] - f->e[i0].x;
    a.y = 0.0f;
    a.z = p0[1] - f->e[i0].z;
    a.w = 1.0f;
    a.y = func_00193780(i0);
    a.w = 1.0f;
    b.x = p1[0] - f->e[i1].x;
    b.y = 0.0f;
    b.z = p1[1] - f->e[i1].z;
    b.w = 1.0f;
    b.y = func_00193780(i1);
    b.w = 1.0f;
    if (i0 == i1) {
        pa = &a;
        pb = &b;
    } else {
        if (i1 < i0) {
            src = &b;
            hi = &a;
            pa = hi;
            pb = &c;
        } else if (i0 < i1) {
            src = &a;
            hi = &b;
            pa = &c;
            pb = hi;
        }
        vu0CopyVector(&c, src);
        c.y = hi->y;
        if (func_001FA700(&c) <= hi->y) {
            return 0;
        }
    }
    d2 = vu0Distance2XZ(pa, pb);
    if (d2 < 0.1f * 0.1f) {
        return 1;
    }
    if (!(s->f8 & 1)) {
        hit = func_001FC110(pa, pb);
    } else {
        d = vu0Sqrt(d2);
        if (d - s->fC < 0.1f) {
            hit = func_001FB880(pa, pb);
        } else {
            vu0SubVector(&e, pb, pa);
            vu0ScaleVector(&g, &e, (d - s->fC) / d);
            vu0AddVector(&h, pa, &g);
            hit = func_001FC110(pa, &h) && func_001FB880(&h, pb);
        }
    }
    if (flag2) {
        func_0018D6C0(f, s, hit);
    }
    return hit;
}
#pragma pop
