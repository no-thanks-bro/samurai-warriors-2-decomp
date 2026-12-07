/* tu_001D5740 (0x1D5740-0x1D8470): the battle helpers of the characters that other C units
   call (batch 117; tu_001D5740.c includes it). Moved from tu_00151020.c's local copies and
   types.h (func_001D83F0). */
#ifndef TU_001D5740_H
#define TU_001D5740_H

#include "types.h"          /* Chara, struct Atk, QVec */

void func_001D5740(Chara *o, Chara *p);             /* asm (parked); pairs two characters */
void func_001D59D0(Chara *o, Chara *p, int f);      /* releases the pair */
void func_001D7060(Chara *o);                       /* hit effect */
void func_001D71F0(Chara *o);                       /* death effect */
void func_001D7530(Chara *o);                       /* pad rumble of a player */
void func_001D75E0(Chara *o);
int func_001D76B0(Chara *o, Chara *p, struct Atk *q, QVec *v);  /* guard chance */
void func_001D7FF0(Chara *o);
void func_001D83F0(void);                           /* battle tear-down (StateBattle.c, StatePreBattle.c) */

#endif
