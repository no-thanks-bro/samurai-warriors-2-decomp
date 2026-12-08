/* tu_00258A10 (0x258A10-0x25CDA0): a character's timed "aura" effects - the entry points
   other units call (batch 131; tu_00258A10.c includes it). Moved from the local copies of
   effect.c, ItemModel.c, SecretsScene.c, tu_00151020.c, tu_00161620.c, tu_001D5740.c and
   tu_002488C0.c. The widths are the definition's (u8 = `andi 0xFF` at its entry). */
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
void func_0025C9D0(Chara *c, u8 k);         /* (tu_00151020.c had `int k`) */
void func_0025CA40(Chara *c);
void *func_0025CB60(void *x, u8 v, u8 k);   /* returns the effect record (tu_001DEA00.c keeps it; batch 143) */
void func_0025CBC0(u8 ch, u8 k);            /* (tu_002488C0.c) */
void func_0025CC50(Chara *c);
void func_0025CCE0(void);
void func_0025CD50(void);                   /* (SecretsScene.c, tu_00161620.c) */

#endif
