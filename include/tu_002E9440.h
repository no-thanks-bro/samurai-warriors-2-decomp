/* tu_002E9440: the 3D sound-effect layer above SeManager.c (batch 154 / 155).
   The functions other C units call, with the definitions' types. A sound object is a u32
   index (0..0x106). func_002EACD0 (sound at a position) stays in types.h. Not here:
   func_002EA130 (SeManager.c's parked func_00245190 passes a `long` and its own SeEnt16 *). */
#ifndef TU_002E9440_H
#define TU_002E9440_H

#include "common.h"

void func_002E9E20(u32 obj, f32 a, f32 b, f32 c, f32 d, f32 e);   /* object distances / volume */
void func_002E9ED0(u32 obj);                    /* free a dynamic object */
void func_002EAB30(u32 obj, int se);            /* stop a sound */
void func_002EADC0(u32 obj, int k);             /* the battle-entry sounds */
void func_002EB0E0(u32 obj, int se);            /* play a sound on an object */
void func_002EB920(void);                       /* ambient per frame (SeManager.c) */
void func_002EBB80(void);
void func_002EBBD0(void);
void func_002EBC00(void);
void func_002EBC40(void);
void func_002EBD00(void);

#endif
