#ifndef SC_CTRL_H
#define SC_CTRL_H
/* sc_ctrl.c (0x181EC0-0x18BC80) functions other C units call (batch 67, moved from
   StateBattle.c's local list). */

#include "common.h"

void func_00181F90(void);
void func_001832F0(void);
void func_00184EA0(void);
void func_00184F10(void);
void func_00185000(void);
void func_00185A80(void);
void func_00185AC0(void);
/* (batch 71; StateShop.c) index of id among category c's entries of the 0x1400 table (asm) */
int func_00183090(int c, int id);
void func_00182770(int a);  /* (tu_0031DDD0.c; batch 245) */
int func_00185E20(int x);   /* (tu_00197AB0.c; batch 169: sc_ctrl.c called it above its definition without a prototype) */

#endif /* SC_CTRL_H */
