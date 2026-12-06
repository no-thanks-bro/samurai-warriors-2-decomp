/* tu_00234E40 (0x234E40-0x236970): the full-screen flash / fade effect next to effect.c.
   Functions other C units call (batch 101; moved from effect.c / tu_00257480.c). */
#ifndef TU_00234E40_H
#define TU_00234E40_H

#include "common.h"

void func_002359A0(void);                       /* init (effect.c func_001C6AB0) */
int func_00235B70(int k);                       /* start effect k of D_00369FD0; 1 = started */
void func_00235C00(void);                       /* step all records (effect.c) */
void func_00235C60(void);                       /* draw (effect.c) */
int func_00235E10(int id);                      /* is effect id running */
u32 *func_00235E60(u32 *p, int a, int tex);     /* packet builders of effect.c func_001D02B0 */
u32 *func_00236320(u32 *p);
u32 *func_00236560(u32 *p, int id);
void func_00236940(int k);                      /* tint mode k */
void func_00236950(void);                       /* tint off */

#endif
