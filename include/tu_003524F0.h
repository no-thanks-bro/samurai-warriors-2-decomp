/* tu_003524F0 (0x3524F0-0x352680, batch 229): the save block D_005F4200 - what other C units
   call, with the definitions' types. The block's layout (T3524Save) stays in the unit; other
   units keep their own byte / int views of D_005F4200. */
#ifndef TU_003524F0_H
#define TU_003524F0_H

#include "common.h"

/* empty the block's state word (saveload.c) */
void func_00352580(void);
/* the start of sub-block k (Field.c, ItemModel.c, ObjAction.c, SceneTitle.c, Stage.c, sc_ctrl.c,
   tu_001BF8E0.c, tu_0024EDC0.c read their saved part back through it) */
u8 *func_003525B0(int k);
/* lay the block out with all nine writers (state 1) / with the reduced table (state 2)
   (saveload.c) */
void func_003525E0(void);
void func_00352620(void);
/* drop the block: state word and flag byte cleared (StateConfig.c, StatePostBattle.c; was in
   types.h as an asm function until batch 229) */
void func_00352660(void);

#endif /* TU_003524F0_H */
