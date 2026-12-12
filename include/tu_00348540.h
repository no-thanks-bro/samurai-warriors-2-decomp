/* tu_00348540.h - the third effect system of the stage's weather layer (rain; src/tu_00348540.c,
   batch 178 / 179): the functions other C units call. C caller: tu_00342260.c. */
#ifndef TU_00348540_H
#define TU_00348540_H

#include "common.h"

void func_003488E0(int k);                  /* start (k unused; 342260's func_00343410 passes the
                                               stage table's byte 2 in $a0) */
void func_003489A0(void);                   /* stop: free the blocks */
void func_00348A30(f32 t);                  /* step by t */
void func_00349590(int s);                  /* draw side s */

#endif /* TU_00348540_H */
