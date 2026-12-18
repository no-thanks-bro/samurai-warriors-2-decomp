/* tu_002DB8E0.h - the camera springs of tu_002DB8E0.c (batch 251) that tu_00161620.c calls:
   a point / a float / an angle pulled towards a target (stiffness, time step). */
#ifndef TU_002DB8E0_H
#define TU_002DB8E0_H

#include "types.h"          /* QVec */

void func_002DBC30(QVec *out, QVec *a, QVec *b, QVec *c, f32 x, f32 y);
f32 func_002DBC80(f32 a, f32 b, f32 c, f32 x, f32 y);
f32 func_002DBCD0(f32 a, f32 b, f32 c, f32 x, f32 y);

#endif
