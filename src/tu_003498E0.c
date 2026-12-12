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
     (parked, 98.3%).

   Data: .rodata D_003996B0 / D_003996D0 (the strip's two corner offsets) and D_003996F0 /
   D_00399700 (the two ropes' ends in m1) are used by the two parked functions only; their
   parked files declare them (and the matrix type T349Mat). */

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
/* func_0034A040: NON-MATCHING (98.3% (FPU register numbering)), best attempt in nonmatching/tu_003498E0/func_0034A040.c */
INCLUDE_ASM("asm/nonmatchings/tu_003498E0", func_0034A040);
