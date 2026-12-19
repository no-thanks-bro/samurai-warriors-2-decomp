/* tu_00211C00 / tu_00212E40: the stage-object box tests (floor heights, hit tests; batches
   156 / 159, shared since batch 161). The types both units read and the asm helpers they
   call with them. StgTexture.c keeps its own view of func_00208310 / func_00208340
   (`u8 (u16 *e, u8 v)`); tu_00212E40.c's 0x215780 / 0x214840 compare the result unmasked. */
#ifndef TU_00212E40_H
#define TU_00212E40_H

#include "common.h"
#include "types.h"          /* QVec */
#include "tu_002105B0.h"    /* func_00210670 / 0690: number and kinds of the shape boxes */

/* a box: min a, max b (0x20; the object boxes at SPR 0x1D4, the record's shape boxes) */
typedef struct {
    QVec a;             /* 0x00 min */
    QVec b;             /* 0x10 max */
} T212Box;

/* an entry of the object record (types.h Rec2081F0 e[], func_002082B0 = next): id first,
   the turn (0..3) of its shape boxes at 8 */
typedef struct {
    u16 id;             /* 0x00 */
    u8 pad2[6];
    u8 f8;              /* 0x08 */
} T212Ent;

int func_00208310(T212Ent *e, u8 v);                    /* tu_002081B0 (C, returns u8 there; int kept: with u8 here func_00211EC0 98.4%, func_00215780 95.5%; batch 261) */
int func_00208340(T212Ent *e, u8 v);                    /* tu_002081B0 (C, returns u8 there; int kept: with u8 here func_00212950 97.6%, func_00214840 88.0%; batch 261) */

#endif
