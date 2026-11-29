/* SceneLoading.h - SceneLoading.c functions other C units call (SceneChapterTitle.c). */
#ifndef SCENELOADING_H
#define SCENELOADING_H

#include "common.h"

void func_00355010(int a, int b);   /* start (batch 75: StateDemo.c, StatePreBattle.c) */
void func_003550D0(void);   /* end: frees the two files and the layer block */
void func_00355130(void);   /* per-frame layer step */
void func_00355150(void);   /* draw */

#endif /* SCENELOADING_H */
