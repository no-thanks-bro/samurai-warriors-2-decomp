/* tu_002DBD20.h - the battle camera helpers of tu_002DBD20.c (batch 251) that other C units
   call (tu_00161620.c, StateBattle.c). The camera is an incomplete type here: its layout
   (`struct T2DBCam`) stays in the unit; StateBattle.c passes its record's word at the call. */
#ifndef TU_002DBD20_H
#define TU_002DBD20_H

#include "types.h"          /* QVec */

typedef struct T2DBCam T2DBCam;

void func_002DBD20(QVec *v, f32 x, f32 y, f32 z);      /* move each component towards 0 */
f32 func_002DBDE0(QVec *p, int k);                     /* ground height (k: which probe) */
void func_002DBE10(QVec *m, QVec *v, f32 a);           /* rotation matrix about an axis */
void func_002DBF60(T2DBCam *cam, QVec *v);             /* turn the eye about the at point */

#endif
