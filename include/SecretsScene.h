/* SecretsScene.h - SecretsScene.c functions other C units call (StgTexture.c, tu_00151020.c, MotionManager.c). */
#ifndef SECRETSSCENE_H
#define SECRETSSCENE_H

#include "types.h"

Chara *func_001FA680(void);     /* character of the current scene (or NULL) */
void func_001FA210(Chara *a, Chara *b, int mode);   /* (tu_00151020.c) */
float func_001FA700(void *p);                       /* (tu_00151020.c) */
int func_001FA4E0(void);        /* (MotionManager.c) */
void func_001FAA80(SecHit *o);  /* hit test (tu_00151020.c's parked 0x159190 passes a 0x40-byte block) */

#endif /* SECRETSSCENE_H */
