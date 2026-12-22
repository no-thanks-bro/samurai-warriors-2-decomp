/* tu_003524F0.h - the save block D_005F4200 of tu_003524F0.c (0x3524F0-0x352680). The block's
   layout (T3524Save) stays in the unit; other units keep their own byte / int views of
   D_005F4200. */
#ifndef TU_003524F0_H
#define TU_003524F0_H

#include "common.h"

/* empty the block's state word (saveload.c) */
void func_00352580(void);
/* the start of sub-block k: the units read their saved part back through it */
u8 *func_003525B0(int k);
/* lay the block out with all nine writers (state 1) / with the reduced table (state 2) */
void func_003525E0(void);
void func_00352620(void);
/* drop the block: state word and flag byte cleared */
void func_00352660(void);

#endif /* TU_003524F0_H */
