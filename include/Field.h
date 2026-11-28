/* Field.h - Field.c functions other C units call (sc_ubase.c). */
#ifndef FIELD_H
#define FIELD_H

#include "common.h"

u16 func_0018FA80(s8 *from, s8 *to, int flag);   /* (sc_ubase.c) cells = (s8 x, s8 z) pairs */
void func_00190350(u8 kind);                      /* (ObjAction.c; batch 29) */
int func_0018FB90(u8 *a, int b, u8 kind);         /* (sc_ctrl.c 0x18A400; batch 33) */
int func_0018FF00(u8 *c, int j, u8 kind);         /* (sc_ctrl.c 0x18A400; batch 33) */

/* (batch 67, moved from StateBattle.c's local list) */
void func_0018C9A0(void);                         /* asm, parked in nonmatching/Field/ */
void func_0018CB40(void);
void func_0018CBC0(void);

/* .rodata direction tables (8 directions: x step, z step) - StgTexture.c, Field.c 0x190220 */
extern const int D_003772E0[8];
extern const int D_00377300[8];

#endif /* FIELD_H */
