/* tu_00348540.h - the rain effect of the stage's weather layer: functions of tu_00348540.c used by
   tu_00342260.c. */
#ifndef TU_00348540_H
#define TU_00348540_H

#include "common.h"

void func_003488E0(int k);                  /* start (k unused; func_00343410 passes the stage
                                               table's byte 2) */
void func_003489A0(void);                   /* stop: free the blocks */
void func_00348A30(f32 t);                  /* step by t */
void func_00349590(int s);                  /* draw side s */

#endif /* TU_00348540_H */
