/* tu_001652F0.h - character set-up and motion: functions of tu_001652F0.c. */
#ifndef TU_001652F0_H
#define TU_001652F0_H

#include "types.h"

/* a new character of kind 0x3C (v = the byte at 0x180). `int v`: func_001BFC90 passes its kind
   byte without an `andi 0xFF` */
void func_001659B0(Chara *o, u32 f, int v);

/* the root motion of o at its current frame into f80, f90 = position + f80 */
void func_00166C40(Chara *o);

#endif
