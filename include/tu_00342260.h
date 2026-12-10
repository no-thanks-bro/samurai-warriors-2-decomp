/* tu_00342260.h - the stage's weather / sky layer (src/tu_00342260.c, batch 174 / 173): the
   functions other C units call. C callers: StateBattle.c (func_00343410 / 34B0 / 3530 /
   35A0), tu_001DDC50.c (func_00343530 / 3660), tu_001DEA00.c (func_003435A0 / 3660),
   StgAmbient.c (func_00343660). func_00343530 / 3660 were in types.h (batch 123). */
#ifndef TU_00342260_H
#define TU_00342260_H

#include "common.h"

void func_00343410(int k);                  /* stage start: stage k's effect systems on */
void func_003434B0(void);                   /* stage end */
void func_00343530(f32 t);                  /* per frame: step by t */
void func_003435A0(int a, int b);           /* draw (b != 0: not the screen layer) */
void func_00343660(void);                   /* run the effects 128 steps ahead */

#endif /* TU_00342260_H */
