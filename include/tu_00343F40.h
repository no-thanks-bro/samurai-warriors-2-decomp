/* tu_00343F40.h - the battle mission rules of the special game modes (src/tu_00343F40.c,
   batch 174 / 173): the functions other C units call. C callers: ItemModel.c
   (func_00346390), sc_ctrl.c (func_00346750); func_003464E0 / func_00346500 are called
   only by asm (tu_001D34B0, tu_00352ED0). */
#ifndef TU_00343F40_H
#define TU_00343F40_H

#include "common.h"

void func_00346390(int i, int n);           /* player i's kill count + n, up to the mode's limit */
void func_00346750(int first);              /* the per-frame driver of the mode rules */

#endif /* TU_00343F40_H */
