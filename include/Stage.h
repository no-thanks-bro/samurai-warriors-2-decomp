/* Stage.c (0x191570-0x1961E0): functions other C units call.
   (func_00194990, the grid object list getter, is declared in types.h.) */
#ifndef STAGE_H
#define STAGE_H

#include "common.h"

void func_00193B30(int mode, void *cam);                    /* RelayCamera.c */
void func_00196100(void);                                   /* RelayCamera.c */
int func_00194690(int x, int z);                            /* StgTexture.c */
u8 func_00194BE0(int x, int z, void *p, u8 fl, int set);   /* StgTexture.c */
u8 func_00194C60(int i, int x, int z, void *p, u8 fl);     /* StgTexture.c */
u8 func_00194D70(int x, int z);                            /* StgTexture.c */
u8 func_00194DB0(int x, int z);                            /* StgTexture.c */

#endif /* STAGE_H */
