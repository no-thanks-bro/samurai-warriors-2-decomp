/* tu_00161620.h - tu_00161620.c functions other C units use (batch 29). */
#ifndef TU_00161620_H
#define TU_00161620_H

#include "common.h"
#include "types.h"

/* the 0xF0 camera record D_004C3F50[side] (types.h Rec0F0) and its camera D_004C4130[side]
   (types.h Rec240) as tu_00161620.c sees them; the structs are defined there (batch 127),
   other units pass their own views with a cast, as with MmCam */
typedef struct T161Rec T161Rec;
typedef struct T161Cam T161Cam;

void func_001616B0(QVec *v, Chara *c);  /* the facing of c (tu_00151020.c; Chara * since batch 127) */
void func_00161FA0(T161Rec *r, Chara *c, T161Cam *cam);  /* record init (StateBattle.c; typed since batch 127) */
void func_001645D0(T161Rec *r, f32 a, f32 b);            /* per-frame step (StateBattle.c; batch 127) */

#endif /* TU_00161620_H */
