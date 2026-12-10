/* SecretsScene.h - SecretsScene.c functions other C units call (StgTexture.c, tu_00151020.c, MotionManager.c). */
#ifndef SECRETSSCENE_H
#define SECRETSSCENE_H

#include "types.h"

Chara *func_001FA680(void);     /* character of the current scene (or NULL) */
void func_001FA210(Chara *a, Chara *b, int mode);   /* (tu_00151020.c) */
float func_001FA700(void *p);                       /* (tu_00151020.c) */
int func_001FA4E0(void);        /* (MotionManager.c) */
void func_001FAA80(SecHit *o);  /* hit test (tu_00151020.c's parked 0x159190 passes a 0x40-byte block) */
/* (batch 60) StateBattle.c */
void func_001FA2B0(void);
int func_001FA370(float dt);
int func_001FA550(void);
int func_001FA580(void);    /* (tu_00151020.c; batch 169: was called without a prototype) */
void func_001FA5D0(void);
int func_001FA5E0(int id);
int func_001FA660(void);

#endif /* SECRETSSCENE_H */
