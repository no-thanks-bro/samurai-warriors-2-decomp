#ifndef TU_0015FB70_H
#define TU_0015FB70_H
/* tu_0015FB70.h - functions of tu_0015FB70.c (0x15FB70-0x15FE20) used by other units. tu_001F2180.c
   (T1F2Chr view) and MotionManager.c (void * views of the motion set, func_0015FD30 /
   func_0015FD50) have their own prototypes. */

#include "common.h"
#include "types.h"

void func_0015FB70(Chara *o, u16 id);   /* the action setter's outside entry (u16: the callee's) */
void func_0015FB90(Chara *o, Chara *p); /* the lock-on target choice */

#endif /* TU_0015FB70_H */
