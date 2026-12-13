/* tu_001652F0 (character set-up and motion): functions other C units call.
   (batch 197; tu_001652F0.c and tu_001BF8E0.c include it, includes types.h) */
#ifndef TU_001652F0_H
#define TU_001652F0_H

#include "types.h"

/* a new character of kind 0x3C (v = the byte at 0x180). `int v`: tu_001BF8E0's
   func_001BFC90 passes its kind byte without `andi 0xFF` (the definition only stores it with
   `sb`, so u8 and int compile the same there) */
void func_001659B0(Chara *o, u32 f, int v);

#endif
