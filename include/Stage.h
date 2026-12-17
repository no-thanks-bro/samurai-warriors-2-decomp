/* Stage.c (0x191570-0x1961E0): functions other C units call.
   (func_00194990, the grid object list getter, is declared in types.h.) */
#ifndef STAGE_H
#define STAGE_H

#include "common.h"

void func_00193B30(int mode, void *cam);                    /* RelayCamera.c */
void func_00196100(void);                                   /* RelayCamera.c */
int func_00194690(int x, int z);                            /* StgTexture.c */
void func_001946E0(u8 *out, int x, int z);                  /* StgTexture.c 0x1FE330 (batch 139) */
u8 func_00194BE0(int x, int z, void *p, u8 fl, int set);   /* StgTexture.c */
u8 func_00194C60(int i, int x, int z, void *p, u8 fl);     /* StgTexture.c */
u8 func_00194D70(int x, int z);                            /* StgTexture.c */
u8 func_00194DB0(int x, int z);                            /* StgTexture.c */
f32 func_00193780(int i);                                  /* tu_00300360.c (batch 115) */
int func_00194CC0(int i, int x, int z);                    /* tu_00300360.c: the cell's id in grid i */

/* (batch 67, moved from StateBattle.c's local list) */
void func_00193BC0(void);
void func_00193C00(f32 t);
void func_001942F0(void);
void func_001943A0(void);
void func_00194420(void);                                   /* asm, parked in nonmatching/Stage/ */
void func_00196080(void);
void func_00196040(void);                                   /* StatePreBattle.c (batch 87) */
u8 *func_00194670(void);                                    /* StatePreBattle.c (batch 89) */
/* a save-block writer (tu_003524F0.c's table D_0039A270; batch 229): passes p on to
   func_00197690 and returns its end (was `void (void)` in Stage.c) */
u8 *func_00193CD0(u8 *p);

#endif /* STAGE_H */
