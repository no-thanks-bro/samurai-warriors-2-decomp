#ifndef TU_001F2180_H
#define TU_001F2180_H

/* tu_001F2180.h - the battle-map units (tu_001F2180.c): the functions other units call, typed
   with types.h's Unit88. The unit defines them on its own view T1F2U of the same 0x88-byte slot,
   so it does not include this header; callers with their own view cast at the call.
   func_001F42B0 / 5C10 / 5DC0 are declared in types.h. */

#include "types.h"

void func_001F4880(Unit88 *u, Unit88 *t, int on);  /* u engages / leaves t */
int func_001F4960(Unit88 *u, Unit88 *v);           /* does u fight v */
int func_001F4A20(Unit88 *u, u32 k);               /* does u fight group k (k is u32 for
                                                      tu_00197AB0's func_00197E20) */
Unit88 *func_001F57C0(Unit88 *u);                  /* the unit standing in for u, else u */
void func_001F5A90(Unit88 *u);                     /* join a group */
void func_001F5D00(int side);

#endif
