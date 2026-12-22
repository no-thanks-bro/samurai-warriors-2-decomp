/* What it is: line-of-sight test between the two field points of s, with the 0x40 results kept in the node list.
 * func_0018D8E0 (Field, 0x4B0): MATCH (batch 330 Part E; was 99.3%).
 * What made it match: func_0018D6C0 static with its `int r` as the unit has it (the sign extension of hit is the
 * read-back of the stored local, not a `long` parameter), and the offsets read as FldHdrE's e[].f8 / fC (their
 * array starts at +0x70; no pragma needed then).
 * Edit outside the function: `#include "vu0.h"`, `#include "Stage.h"` and `#include "SecretsScene.h"` at the head. */
#include "vu0.h"
#include "Stage.h"          /* func_00193780 */
#include "SecretsScene.h"   /* func_001FA700 */
//@ func_0018D8E0 0x18d8e0
//== fix
int func_001FC110(void *a, void *b);        /* StgTexture.c (void there; it returns func_001FBB50's result) */
int func_001FB880(void *a, void *b);        /* StgTexture.c */

/* the ray (tu_00236970's TuRay): two x / z points, mode bit 0: stop r short of the end, bit 1: use the node list */
typedef struct {
    f32 *a;                 /* 0x0 */
    f32 *b;                 /* 0x4 */
    int mode;               /* 0x8 */
    f32 r;                  /* 0xC */
} FldRay;

/* the cell at c, NULL outside the grid (fld_cell with the index sum the other way round) */
static inline FldCell *fld_cell_xz(StageHdr *h, u8 *c)
{
    FldCell *r;
    if (c == NULL || c[0] < 0 || c[0] > 0x1F || c[1] < 0 || c[1] >= 0x20) {
        r = NULL;
    } else {
        r = ((FldCell **)h->f4)[c[0] + c[1] * 32];
    }
    return r;
}

int func_0018D8E0(StageHdr *h, FldRay *s)
{
    u8 c0[2];
    u8 c1[2];
    int hit;
    QVec a;
    QVec b;
    QVec c;
    QVec m;
    QVec e;
    QVec g;
    int keep = (s->mode & 2) != 0;
    f32 *p0;
    f32 *p1;
    FldCell *k0;
    FldCell *k1;
    int i0;
    u8 i1;
    QVec *pa;
    QVec *pb;
    QVec *src;
    QVec *hi;
    f32 d2, d;

    if (keep && func_0018D560(h, (Key18D480 *)s, &hit)) {
        return hit;
    }
    p0 = s->a;
    p1 = s->b;
    c0[0] = (int)p0[0] / 5000;
    c0[1] = (int)p0[1] / 5000;
    c1[0] = (int)p1[0] / 5000;
    c1[1] = (int)p1[1] / 5000;
    k0 = fld_cell_xz(h, c0);
    if (k0 == NULL) {
        return 0;
    }
    k1 = fld_cell_xz(h, c1);
    if (k1 == NULL) {
        return 0;
    }
    i0 = k0->f0->f9;
    i1 = k1->f0->f9;
    a.x = p0[0] - ((FldHdrE *)h)->e[i0].f8;
    a.y = 0.0f;
    a.z = p0[1] - ((FldHdrE *)h)->e[i0].fC;
    a.w = 1.0f;
    a.y = func_00193780(i0);
    a.w = 1.0f;
    b.x = p1[0] - ((FldHdrE *)h)->e[i1].f8;
    b.y = 0.0f;
    b.z = p1[1] - ((FldHdrE *)h)->e[i1].fC;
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
    if (!(s->mode & 1)) {
        hit = func_001FC110(pa, pb);
    } else {
        d = vu0Sqrt(d2);
        if (d - s->r < 0.1f) {
            hit = func_001FB880(pa, pb);
        } else {
            vu0SubVector(&e, pb, pa);
            vu0ScaleVector(&g, &e, (d - s->r) / d);
            vu0AddVector(&m, pa, &g);
            hit = func_001FC110(pa, &m) && func_001FB880(&m, pb);
        }
    }
    if (keep) {
        func_0018D6C0(h, (Key18D480 *)s, hit);
    }
    return hit;
}
