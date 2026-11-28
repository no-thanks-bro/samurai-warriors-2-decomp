/* ModelManager.h - ModelManager.c variables and functions other C units use (HorseModel.c, Bullet.c). */
#ifndef MODELMANAGER_H
#define MODELMANAGER_H

#include "common.h"

/* .sbss texture handles set by ModelManager 0x1C4330 (still asm); u64, gp-relative */
extern u64 D_0039C500;
extern u64 D_0039C508;      /* texture handle used for model resource 0x3C */

float func_001C5C10(float a, float b);   /* (Bullet.c) */
u8 func_001C5D80(int i);                 /* (tu_00151020.c) */
void func_001C4970(void);                /* (MotionManager.c; batch 29) */
/* batch 56 (SceneTitle.c; moved from ModelManager.c's local list) */
void func_001C40D0(void);
int func_001C4BD0(int i, int alt, int wait);
int func_001C4CF0(int i);
void func_001C5490(void);
/* (batch 67, moved from StateBattle.c's local list) */
void func_001C55F0(void);

#endif /* MODELMANAGER_H */
