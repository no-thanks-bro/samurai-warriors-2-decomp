/* tu_00346AD0.h - the second effect system of the stage's weather layer (snow; src/tu_00346AD0.c,
   batch 178 / 179): the functions other C units call. C callers: tu_00342260.c (start / stop /
   step / draw: func_00346ED0 / 7570 / 7600 / 8050), StgAmbient.c (func_00346AD0 / 6AE0 / 7440). */
#ifndef TU_00346AD0_H
#define TU_00346AD0_H

#include "common.h"

int func_00346AD0(void);                    /* the "on" flag D_0039C2FC */
void func_00346AE0(int on);                 /* set it */
void func_00346ED0(int k);                  /* start with kind k (342260's func_00343410 passes the
                                               stage table's byte 1) */
void func_00347440(void);                   /* every particle back to its fade-in step */
void func_00347570(void);                   /* stop: free the blocks */
void func_00347600(f32 t);                  /* step by t */
void func_00348050(int a);                  /* draw side a */

#endif /* TU_00346AD0_H */
