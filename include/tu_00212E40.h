/* tu_00212E40.h - the stage-object box tests of tu_00211C00.c and tu_00212E40.c (floor heights,
   hit tests): the types both units read and the helpers they call with them. StgTexture.c keeps
   its own view of func_00208310 / func_00208340 (`u8 (u16 *e, u8 v)`); func_00215780 /
   func_00214840 compare the result unmasked. */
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

int func_00208310(T212Ent *e, u8 v);                    /* tu_002081B0.c defines it as u8; int
                                                           here: func_00211EC0 and func_00215780
                                                           use the result unmasked */
int func_00208340(T212Ent *e, u8 v);                    /* tu_002081B0.c defines it as u8; int
                                                           here: func_00212950 and func_00214840
                                                           use the result unmasked */

#endif
