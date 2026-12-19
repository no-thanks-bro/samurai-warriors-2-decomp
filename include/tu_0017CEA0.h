/* tu_0017CEA0.h - the characters' search grid of tu_0017CEA0.c (batch 253; written from
   scratch in batch 260) that MotionManager.c fills and reads (its two grids D_004C2120 /
   D_004C02F0): a tree of up to 0xA0 nodes by the quadrant of x / z, plus a list of eight
   "big" items outside the tree. */
#ifndef TU_0017CEA0_H
#define TU_0017CEA0_H

#include "types.h"          /* QVec */

/* a node of the tree (0x30) */
typedef struct T17Node {
    QVec pos;               /* 0x00 the item's position */
    f32 size;               /* 0x10 its half size */
    void *item;             /* 0x14 the item (a Chara) */
    struct T17Node *up;     /* 0x18 the parent node */
    u8 pad1C[4];
    struct T17Node *c[4];   /* 0x20 by quadrant: 0 = +z +x, 1 = +z -x, 2 = -z +x, 3 = -z -x */
} T17Node; /* 0x30 */

/* the grid (0x1E30) */
typedef struct {
    u32 n;                  /* 0x0000 nodes used */
    T17Node *root;          /* 0x0004 */
    u8 pad08[8];
    T17Node node[0xA0];     /* 0x0010 */
    void *big[8];           /* 0x1E10 the big items, outside the tree */
} T17Grid;

/* the result list of func_0017D2C0 (MotionManager.c's ChList: Chara *e[160]) */
typedef struct {
    void *e[160];           /* 0x000 */
    u32 n;                  /* 0x280 */
} T17List;

void func_0017CEA0(T17Grid *g);                                          /* clear */
/* add an item (asm, parked): the float before the int, as MotionManager.c's parked
   func_00177CB0 needs it (same code for the definition, batch 253) */
int func_0017CFA0(T17Grid *g, QVec *p, void *item, f32 s, int big);
u32 func_0017D2C0(T17Grid *g, T17List *l, f32 *box);                     /* items near a box */

#endif
