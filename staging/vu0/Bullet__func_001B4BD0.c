/* func_001B4BD0 (0x1b4bd0, Bullet) - MATCH with staging/vu0/vu0.h
 * Harness: func_001B4BD0 MATCH 0 bad orig 103 comp 103 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/Bullet__func_001B4BD0.c --data)
 * VU0 helpers: vu0CopyVector x6, vu0SubVector, vu0ScaleVector, vu0AddVector, vu0Normalize.
 * What must change in the unit's source: src/Bullet.c: add #include "vu0.h" after the includes (include/vu0.h = staging/vu0/vu0.h),
 * replace INCLUDE_ASM(..., func_001B4BD0) by the function below using the unit's Bullet /
 * BulletVec types and the Seg/Hit/Five typedefs + func_0016C7B0 extern; delete
 * nonmatching/Bullet/func_001B4BD0.c. No #pragma (peephole off / volatileasm are NOT needed).
 * Checked in place: unit copy with this and func_001B4D70 = 7/7 MATCH, data OK.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) BulletVec;

typedef struct {
    u8 pad00[0x30];
    BulletVec f30;      /* 0x30 */
    u8 pad40[0x38];
    f32 f78;            /* 0x78 */
    u8 pad7C[4];
    f32 f80;            /* 0x80 */
} Bullet;
typedef struct {
    u8 pad00[0x20];
    BulletVec f20;
    BulletVec f30;
    BulletVec f40;
    BulletVec f50;
} Seg;
typedef struct { u8 pad[0x50]; Seg *f50; } Hit;
typedef struct { BulletVec a, b, c, d, e; } Five;
extern int func_0016C7B0(Five *, BulletVec *, int, f32, f32);

//@ func_001B4BD0 0x1b4bd0
void func_001B4BD0(Bullet *p, Hit *h, BulletVec *out, int arg3) {
    BulletVec pos;
    Five s;
    BulletVec m1;
    BulletVec m2;
    Seg *g = h->f50;
    vu0CopyVector(&s.a, &g->f40);
    vu0CopyVector(&s.e, &g->f40);
    vu0CopyVector(&s.b, &g->f50);
    vu0CopyVector(&s.c, &g->f30);
    vu0CopyVector(&s.d, &g->f20);
    vu0CopyVector(&pos, &p->f30);
    pos.y += 2.0f * p->f80;
    if (func_0016C7B0(&s, &pos, arg3, 2.0f * (2.0f * p->f80), 2.0f * p->f78)) {
        vu0SubVector(&m1, &g->f20, &g->f30);
        vu0ScaleVector(&m1, &m1, 0.5f);
        vu0AddVector(&m1, &m1, &g->f30);
        vu0SubVector(&m2, &g->f40, &g->f50);
        vu0ScaleVector(&m2, &m2, 0.5f);
        vu0AddVector(&m2, &m2, &g->f50);
        vu0SubVector(out, &m1, &m2);
        vu0Normalize(out, out);
    }
}
