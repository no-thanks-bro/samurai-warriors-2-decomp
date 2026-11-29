/* Weapon.h - Weapon.c functions other C units call (batch 83, new; Weapon.c includes it). */
#ifndef WEAPON_H
#define WEAPON_H

#include "common.h"

/* MotionManager.c */
void func_0016BEF0(void);                   /* free the two LINKDATA tables */
void func_0016BF20(void);                   /* clear the model "loaded" flags */
/* SceneTitle.c (ignores the results; 1 = every model of the kind loaded) */
int func_0016BFF0(int k, int wait);         /* load the models of weapon kind k */
int func_0016C0A0(int k, int fmt, int area);

#endif /* WEAPON_H */
