#ifndef TU_0018C480_H
#define TU_0018C480_H
/* tu_0018C480 (the battle map cell helpers) functions other C units call (batch 113;
   tu_0018C480.c includes it). Cells are (x, z) byte pairs. */

#include "common.h"

int func_0018C7C0(u8 *a, u8 *b);   /* asm: a direction code from cell a to cell b */
int func_0018C8C0(u8 *a, u8 *b);   /* asm: a cell distance (tu_001DB650 tests < 2, tu_00236970 == 1) */

#endif /* TU_0018C480_H */
