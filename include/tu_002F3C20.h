/* tu_002F3C20.h - the stage-part effects (src/tu_002F3C20.c, batch 160 / 163): the functions
   other C units call (effect.c, tu_0024EDC0.c, tu_00300360.c, tu_00332E20.c). */
#ifndef TU_002F3C20_H
#define TU_002F3C20_H

#include "common.h"
#include "types.h"          /* QVec */

int func_002F4F20(int k, QVec *pos, QVec *dir, f32 y); /* start a record of kind k -> id (0xFF = none) */
void func_002F5020(u32 k, int mode);        /* switch on (u8)mode */
void func_002F50B0(u32 id, int mode, f32 t); /* per frame: shown / strength per camera (u32: sltiu) */
void func_002F5290(u32 id);                 /* release the sound (effect.c: FxN1.f100) */
int func_002F5310(int k);                   /* effect id of kind k (0xE9 for k >= 0x28) */
void func_002F5340(u32 k);                  /* stop record k */
void func_002F53D0(void);                   /* effect.c, per frame: age the slots and records */
void func_002F5560(int c, void *b);         /* effect.c: draw the shared-effect slots (b = the fog block) */
void func_002F4DD0(void);                   /* effect.c's init (asm) */
void func_002F5690(int a, void *b, void *c, void *d); /* effect.c: draw the strips / quads (VU0; a = camera) */

#endif /* TU_002F3C20_H */
