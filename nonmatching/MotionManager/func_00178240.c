/* func_00178240 (0x178240, 0x200, MotionManager) - PARKED, batch 22 (moved out of the unit's
 * #if 0 block in batch 26).
 * Harness: 7 bad, orig 125 / comp 125, 94.4%
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/MotionManager/func_00178240.c --diff)
 * Residual (register colouring): only a1/a2 swapped - the original keeps the Act pointer
 * (o->m.f30) in a1 and the inline's `Mov *mv = &o->m` in a2 (four `sh 0x98(a2)`); ours the
 * reverse. Not fixed by declaration order in the inline, parameter order, passing mv or f as
 * parameters (8 runs). Found on the way: no early returns (if/else gives the `b end; swc1`),
 * the Act pointer read before the 0xFFFF store (V2), the re-read of the ground height in the
 * inline through another expression than the caller's (else MWCC keeps `addiu v1,s0,0xE0`). */
#include "common.h"
#include "types.h"
#include "vu0.h"

typedef QVec Vec;  /* include/types.h */

/* 0xF0 records (tu_00151020.c Rec0F0), one per player */
typedef struct {
    int f0;             /* 0x00 */
    int f4;             /* 0x04 */
    u8 pad08[0x34];
    s8 b3C_0 : 1;       /* 0x3C */
    s8 b3C_1 : 1;
    u8 pad3D[0xF0 - 0x3D];
} MmRec0F0;
extern MmRec0F0 D_004C3F50[];

/* Chara + 0xD0 (types.h pad0D0): ground block (as tu_00151020.c Gnd, plus f00) */
typedef struct {
    void *f00;          /* 0xD0 position vector for func_001FA780 */
    u8 pad04[0xC];
    f32 f10;            /* 0xE0 ground height */
    u8 pad14[0x2C];
} MmGnd;
typedef struct {
    u8 pad000[0xD0];
    MmGnd g;            /* 0xD0 */
} MmCharaD0;
#define GND(o) (&((MmCharaD0 *)(o))->g)  /* a member path: folded into the loads */
/* u16 at Mov + 0x98 (types.h: pad97) */
#define MV98(mv) (*(u16 *)((u8 *)(mv) + 0x98))
void func_001FA780(void *p);

static inline int mm_land(Chara *o, Act *a) {
    Mov *mv = &o->m;
    u32 f = a->f18;
    if (f & 0x40000020) {
        return 0;
    }
    if (o->m.fA8) {
        return 1;
    }
    if (((MmGnd *)o->pad0D0)->f10 - o->f40.y < 50.0f) {
        return 0;
    }
    if (f & 0x440) {
        if (f & 0x1000000) {
            MV98(mv) = 0x33;
        } else {
            MV98(mv) = 0x32;
        }
        return 1;
    }
    if (o->f11C && *(u32 *)(o->f11C + 0x204) < 2) {
        return 0;
    }
    if (o->f118 == 0x3C) {
        MV98(mv) = 0x11;
    } else {
        MV98(mv) = 0xD;
    }
    return 1;
}

//@ func_00178240 0x178240
void func_00178240(Chara *o) {
    Vec v;
    f32 y0 = GND(o)->f10;
    f32 y;
    vu0CopyVector(&v, &o->f90);
    v.y = o->f40.y - o->f114->f80.x;
    GND(o)->f00 = &v;
    func_001FA780(GND(o));
    y = GND(o)->f10;
    if (o->f14E < 2 && 400.0f < y - y0) {
        D_004C3F50[o->f14E].b3C_1 = 1;
    }
    if (!o->b19E_6) {
        if (o->m.b9C_1) {
            if (y < o->f40.y) {
                o->f40.y = y;
            }
        } else {
            Act *a = o->m.f30;
            MV98(&o->m) = 0xFFFF;
            if (!mm_land(o, a)) {
                o->f40.y = y;
            }
        }
    }
}
