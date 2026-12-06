#ifndef TU_00257480_H
#define TU_00257480_H

/* tu_00257480 (batch 99): the hit / weapon effect slots, functions effect.c calls.
   func_00258710's k is u32: the definition tests it with sltiu (effect.c had `int k`). */
void func_00257940(void);           /* init */
void func_00258710(u32 k);          /* free a pool vector, 0x40 = none */
void func_00258760(void);           /* step */
void func_002588C0(void);           /* draw the slots without a handle */
u32 *func_00258940(u32 *p);         /* draw the slots with a handle */

#endif
