/* tu_00250FD0.h - the battle HUD markers (src/tu_00250FD0.c, batch 166 / 167): the functions
   other units call. C callers: PartsSugo6.c (func_00251250), ItemModel.c (func_002513E0),
   StateBattle.c (func_002526A0 / 252940 / 252D40); the rest are called by tu_001FEBA0
   (asm). */
#ifndef TU_00250FD0_H
#define TU_00250FD0_H

#include "common.h"
#include "types.h"          /* QVec */

int func_00251250(QVec *out, QVec *pos);    /* world -> screen (camera D_0039C4C0), 0 = off screen */
void func_002513E0(int ch, int kind, int lv); /* show the name of a picked-up item (side, item, level) */
void func_00252270(void);                   /* item list init */
void func_002525D0(void);                   /* draw the item names of the frame */
void func_002526A0(int i, int k);           /* player i: icon request 0 (target k) */
void func_00252940(int i, int k, int f);    /* player i: icon request 1 */
void func_00252D40(int i, int k);           /* player i: icon request 2 */
void func_00253490(int i, int k);           /* player i: banner request 3 */
void func_002535C0(int i, int k);           /* player i: banner request 4 */
void func_00253700(void);                   /* icon request init */
void func_00253AD0(void);                   /* draw the icon requests of the frame */
void func_00254940(void);                   /* gauge init */
void func_00254AB0(void);                   /* draw the gauges of the frame */

#endif /* TU_00250FD0_H */
