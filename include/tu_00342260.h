/* tu_00342260.h - the stage's weather / sky layer (src/tu_00342260.c, batch 174 / 173): the
   functions other C units call. C callers: StateBattle.c (func_00343410 / 34B0 / 3530 /
   35A0), tu_001DDC50.c (func_00343530 / 3660), tu_001DEA00.c (func_003435A0 / 3660),
   StgAmbient.c (func_00343660). func_00343530 / 3660 were in types.h (batch 123). */
#ifndef TU_00342260_H
#define TU_00342260_H

#include "common.h"
#include "types.h"          /* QVec */

void func_00342260(int side, QVec *out);    /* the point 30000 units from the camera (batch 313: tu_00217F50.c) */
void func_00343410(int k);                  /* stage start: stage k's effect systems on */
void func_003434B0(void);                   /* stage end */
void func_00343530(f32 t);                  /* per frame: step by t */
void func_003435A0(int a, int b);           /* draw (b != 0: not the screen layer) */
void func_00343660(void);                   /* run the effects 128 steps ahead */

/* the work frame and the ground height for the effect systems (batch 179: tu_00346AD0.c) */
u32 *func_00343150(u32 *p);                 /* FRAME_1 / XYOFFSET_1 for the work frame */
u32 *func_003431D0(u32 *p);                 /* FRAME_1 / XYOFFSET_1 back to the screen */
void func_00343290(u64 prim, u8 a, u32 x0, int y0, u32 x1, int y1, u32 u0, int v0, u32 u1,
                   int v1);                 /* a textured rectangle as eight sprite strips */
f32 func_003433F0(void *p);                 /* returns func_001FA700(p), the ground height */

#endif /* TU_00342260_H */
