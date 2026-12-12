/* tu_002ECBE0 (C since batch 181): the pool of 48 trails (D_005CFB10) - the functions effect.c and
   tu_00257480.c call, with the definitions' types (the index is compared unsigned; `v` is the
   caller's view record, effect.c's FxView / Fx50). */
#ifndef TU_002ECBE0_H
#define TU_002ECBE0_H

#include "common.h"

void func_002ECBE0(void);                                   /* clears the pool */
int func_002ECC40(u8 k, void *m);                           /* takes a trail of k points: its index, 0x30 = none */
void func_002ECD50(u32 idx);                                /* gives it back */
void func_002ECDB0(u32 idx, void *m);                       /* adds m's position when it moved 1.0 */
u32 *func_002ECEE0(u32 *p, void *v, u32 idx, f32 f);        /* the trail's packets (K = 3) */
u32 *func_002ED0E0(u32 *p, void *v, u32 idx, f32 f);        /* the same (K = 16) */

#endif
