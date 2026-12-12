/* tu_002081B0 (C since batch 181): the stage objects' id tests and part records - the functions
   other C units call, with the definitions' types. func_002081B0 / 81D0 / 81F0 / 82B0 are in
   types.h (with the guard T_2081B0_U16 for a caller that passes a u16 id). include/tu_00212E40.h
   declares func_00208310 / func_00208340 as `int (T212Ent *e, u8 v)`: tu_00211C00.c and
   tu_00212E40.c compare the result unmasked (a u8 return breaks six of their functions,
   batch 181), so a file that includes tu_00212E40.h does not include this one. */
#ifndef TU_002081B0_H
#define TU_002081B0_H

#include "common.h"
#include "types.h"          /* Obj70 */

int func_00208210(int id);                  /* id byte 10 is 0x1C / 0x23 / 0x40 (tu_00196E60.c) */
int func_00208260(int id);                  /* the same or 0x36 (StgTexture.c) */
u8 func_002082E0(u16 *e, u8 v);             /* a part's box kind (StgTexture.c) */
u8 func_00208310(u16 *e, u8 v);
u8 func_00208340(u16 *e, u8 v);
void func_00208390(void *m, u16 *e);        /* a part's matrix from SPR 0x0 (StgTexture.c, tu_00204B00.c, tu_00300360.c) */
void func_002084D0(Obj70 *o, f32 f);        /* draws an object's parts and lights (tu_0024EDC0.c, tu_00300360.c, tu_00332E20.c) */

#endif
