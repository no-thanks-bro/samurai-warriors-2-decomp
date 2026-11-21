/* func_002BA170 (0x2ba170, ObjAction) - MATCH with staging/vu0/vu0.h
 * Harness: func_002BA170 MATCH 0 bad orig 37 comp 37 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/ObjAction__func_002BA170.c --data)
 * VU0 helpers: vu0OuterProduct (with the scratchpad vector 0x70000010).
 * What must change in the unit's source: src/ObjAction.c: add #include "vu0.h", replace INCLUDE_ASM(..., func_002BA170) by the
 * function below (the unit already has Obj70 and the func_002B9B40 prototype; add the OaVec/OaCtx
 * typedefs and the func_002BA210 prototype). Checked in place: unit copy 41/41 MATCH, data OK.
 */
#include "common.h"
#include "vu0.h"

typedef struct Obj70 Obj70;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) OaVec;
typedef struct { OaVec v; int a3; f32 *t0; int f28; int f2C; } OaCtx;   /* sp+0x10..0x2F */
int func_002B9B40(int a0, u8 *p1, u8 *p2, int (*cb)(Obj70 *, u8 *), u8 *ctx);
int func_002BA210(Obj70 *, u8 *);

//@ func_002BA170 0x2ba170
void func_002BA170(int a0, u8 *p1, u8 *p2, int a3, f32 *t0)
{
    OaCtx ctx;

    t0[0] = p2[0] - p1[0];
    t0[1] = 0.0f;
    t0[2] = p2[1] - p1[1];
    t0[3] = 0.0f;
    vu0OuterProduct(&ctx.v, t0, (void *)0x70000010);
    ctx.a3 = a3;
    ctx.t0 = t0;
    ctx.f2C = 0;
    func_002B9B40(a0, p1, p2, func_002BA210, (u8 *)&ctx);
}
