/* SeManager.h - SeManager.c functions other C units call (im_main.c, StateInitialize.c). */
#ifndef SEMANAGER_H
#define SEMANAGER_H

#include "common.h"

int func_00244210(int id);                                  /* 0 if id > 0x5AA */
void func_00244890(int id, int a1, int a2, int a3, int a4); /* play (3D) by id >> 8 bank */

void func_002447C0(void);                                  /* (SceneChapterTitle.c) */

#endif /* SEMANAGER_H */
