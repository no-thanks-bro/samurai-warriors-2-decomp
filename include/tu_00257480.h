#ifndef TU_00257480_H
#define TU_00257480_H

/* tu_00257480.h - the hit / weapon effect slots of tu_00257480.c. func_00258710's k is u32: the
   definition tests it with sltiu. */
void func_00257940(void);           /* init */
void func_00258710(u32 k);          /* free a pool vector, 0x40 = none */
void func_00258760(void);           /* step */
void func_002588C0(void);           /* draw the slots without a handle */
u32 *func_00258940(u32 *p);         /* draw the slots with a handle */

#endif
