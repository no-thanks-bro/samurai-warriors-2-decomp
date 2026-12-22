/* SecretsScene.h - functions of SecretsScene.c. */
#ifndef SECRETSSCENE_H
#define SECRETSSCENE_H

#include "types.h"

Chara *func_001FA680(void);     /* character of the current scene (or NULL) */
void func_001FA210(Chara *a, Chara *b, int mode);   /* (tu_00151020.c) */
float func_001FA700(void *p);                       /* (tu_00151020.c) */
int func_001FA4E0(void);        /* (MotionManager.c) */
void func_001FAA80(SecHit *o);  /* hit test */
/* StateBattle.c */
void func_001FA2B0(void);
int func_001FA370(float dt);
int func_001FA550(void);
int func_001FA580(void);
void func_001FA5D0(void);
int func_001FA5E0(int id);
int func_001FA660(void);

#endif /* SECRETSSCENE_H */
