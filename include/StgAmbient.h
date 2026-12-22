#ifndef STGAMBIENT_H
#define STGAMBIENT_H
/* StgAmbient.c (0x21E350-0x221AA0) functions and variables other C units use (batch 89;
   each moved from the other units' local copies). */

#include "common.h"
#include "types.h"      /* QVec */

extern int D_0039C644;          /* .sbss stage variant (DistantView.c; tu_00217F50) */
extern f32 D_0039C0E8;          /* .sdata the 4th value of func_00221330 (ModelManager.c) */

void func_0021F700(void);       /* load the stage's ambience files (StateBattle.c) */
void func_0021F920(void);       /* free them (StateBattle.c) */
void func_0021F9B0(void);       /* asm (parked); StateBattle.c */
void func_0021FE00(void);       /* the per-frame update (StateBattle.c); C since batch 93 */
u8 *func_002211D0(int a, int b);    /* the colour bytes of a slot (RelayCamera.c) */
/* (batch 115, from tu_00300360.c) the ambience slots 0..9: on / restart / off, and their "on"
   bytes (tu_00151020.c func_0015AEF0 tests the same byte) */
extern u8 D_0058E1A0[];         /* .bss */
void func_00220B60(int i);
void func_00220C90(int i);
void func_00220D10(int i);
/* (batch 123, tu_001DDC50.c) the ambience effects of side c */
void func_002213B0(int c, int sel);
void func_00221860(int c, int sel);
/* the published ambience vector a (0..5) of slot b (0..9); C since batch 309. Units that do not
   include this header keep their own view (Stage.c, tu_00196E60.c: void *; tu_001E2F60.c: u8 slot) */
QVec *func_002210F0(int a, int b);

#endif /* STGAMBIENT_H */
