/* tu_00258A10.h - a character's timed "aura" effects (tu_00258A10.c): the entry points other
   units call. */
#ifndef TU_00258A10_H
#define TU_00258A10_H

#include "types.h"          /* Chara */

void func_0025BF70(void);                   /* init all records (tu_002488C0.c) */
void func_0025C020(int k, Chara *c);        /* start type k on c */
void func_0025C1A0(void);                   /* the per-frame loop (effect.c) */
void func_0025C3B0(int k, Chara *c);        /* stop type k on c */
void func_0025C4B0(Chara *c);               /* stop all on c (tu_002488C0.c) */
void func_0025C520(Chara *c);               /* stop all on c */
void func_0025C5E0(u8 ch, u8 v);            /* set the strength */
void func_0025C710(Chara *c);               /* (ItemModel.c) */
void func_0025C780(Chara *c);               /* (ItemModel.c) */
void func_0025C870(Chara *c, u8 k);
void func_0025C990(Chara *c);
void func_0025C9D0(Chara *c, u8 k);
void func_0025CA40(Chara *c);
void *func_0025CB60(void *x, u8 v, u8 k);   /* returns the effect record (tu_001DEA00.c keeps it) */
void func_0025CBC0(u8 ch, u8 k);            /* (tu_002488C0.c) */
void func_0025CC50(Chara *c);
void func_0025CCE0(void);
void func_0025CD50(void);                   /* (SecretsScene.c, tu_00161620.c) */

#endif
