/* tu_0017CEA0: written from scratch as a staging file (batch 260). 0x17CEA0-0x17D360, five
   functions: the last function of the file map's row tu_0017C2F0 (func_0017CEA0) and the rows
   tu_0017CF00 and tu_0017D0C0. Boundary: docs/notes/batch260.md, "Unit boundary:
   tu_0017CEA0".

   The characters' search grid of MotionManager.c (two of them, D_004C2120 and D_004C02F0): a
   tree of up to 0xA0 nodes, each a character's position with a size, four children by the
   quadrant of x / z; a "big" item goes into an extra list of eight instead. func_0017CEA0
   clears it, func_0017CFA0 adds an item, func_0017D2C0 lists the items near a box (min x, max
   x, min z, max z) into a list of 160 with the count after it (MotionManager.c's ChList).
   No data. */

#include "common.h"
#include "types.h"          /* QVec */
#include "tu_0017CEA0.h"
#include "vu0.h"            /* vu0CopyVector */

/* ---- types ---- */

/* T17Node, T17Grid, T17List and the global prototypes: include/tu_0017CEA0.h (batch 253) */

/* the unit's enum, a boolean */
typedef enum { T17_FALSE, T17_TRUE } T17Bool;

/* ---- this unit ---- */

static T17Node *func_0017CF00(int *q, T17Node *n, QVec *p);
static void func_0017D0C0(T17Grid *g, T17List *l, T17Node *n, f32 *box);

/* clear the grid. The children in a loop of their own (written out, the node loop is
   unrolled) and the counter declared after the node pointer (before it: the two swap a1 /
   a2) */
//@ func_0017CEA0 0x17CEA0
void func_0017CEA0(T17Grid *g)
{
    T17Node *n;
    int i;
    int j;

    g->root = NULL;
    g->n = 0;
    for (i = 0, n = g->node; i < 0xA0; i++, n++) {
        n->up = NULL;
        for (j = 0; j < 4; j++) {
            n->c[j] = NULL;
        }
    }
    for (i = 0; i < 8; i++) {
        g->big[i] = NULL;
    }
}

/* the node below which p goes, and in *q the quadrant there */
//@ func_0017CF00 0x17CF00
static T17Node *func_0017CF00(int *q, T17Node *n, QVec *p)
{
    int k;

    if (n->pos.z < p->z) {
        if (n->pos.x < p->x) {
            k = 0;
        } else {
            k = 1;
        }
    } else {
        if (n->pos.x < p->x) {
            k = 2;
        } else {
            k = 3;
        }
    }
    *q = k;
    if (n->c[k] != NULL) {
        return func_0017CF00(q, n->c[k], p);
    }
    return n;
}

/* Adds an item at p with the half size s to the grid (big = 1: to the extra list of eight); 1 =
   added, 0 = full */
//@ func_0017CFA0 0x17cfa0
int func_0017CFA0(T17Grid *g, QVec *p, void *item, f32 s, int big)
{
    int i;
    int q;
    T17Node *n;
    T17Node *up;

    if (g->n >= 0xA0) {
        return 0;
    }
    if (big) {
        for (i = 0; i < 8; i++) {
            if (g->big[i] == NULL) {
                g->big[i] = item;
                return 1;
            }
        }
        return 0;
    }
    n = &g->node[g->n];
    g->n++;
    if (g->root != NULL) {
        up = func_0017CF00(&q, g->root, p);
        n->up = up;
        up->c[q] = n;
        n->item = item;
        n->size = s;
        vu0CopyVector(&n->pos, p);
        return 1;
    }
    g->root = n;
    n->up = NULL;
    n->item = item;
    n->size = s;
    vu0CopyVector(&n->pos, p);
    return 1;
}

/* add an item to the list unless it is full (the item is read before the test) */
static inline void t17_add(T17List *l, void *it)
{
    if (l->n < 0x9F) {
        l->e[l->n] = it;
        l->n++;
    }
}

/* list the items of n's subtree near the box. The item through t17_add (written out, its
   load comes after the count test: 98.4%); each box test sets the enum ok in an if / else
   (the original's materialised 0 / 1) */
//@ func_0017D0C0 0x17D0C0
static void func_0017D0C0(T17Grid *g, T17List *l, T17Node *n, f32 *box)
{
    T17Bool ok;

    t17_add(l, n->item);
    if (n->c[0] != NULL) {
        if (box[1] > n->pos.x - n->size && box[3] > n->pos.z - n->size) {
            ok = T17_TRUE;
        } else {
            ok = T17_FALSE;
        }
        if (ok) {
            func_0017D0C0(g, l, n->c[0], box);
        }
    }
    if (n->c[1] != NULL) {
        if (box[0] < n->pos.x + n->size && box[3] > n->pos.z - n->size) {
            ok = T17_TRUE;
        } else {
            ok = T17_FALSE;
        }
        if (ok) {
            func_0017D0C0(g, l, n->c[1], box);
        }
    }
    if (n->c[2] != NULL) {
        if (box[1] > n->pos.x - n->size && box[2] < n->pos.z + n->size) {
            ok = T17_TRUE;
        } else {
            ok = T17_FALSE;
        }
        if (ok) {
            func_0017D0C0(g, l, n->c[2], box);
        }
    }
    if (n->c[3] != NULL) {
        if (box[0] < n->pos.x + n->size && box[2] < n->pos.z + n->size) {
            ok = T17_TRUE;
        } else {
            ok = T17_FALSE;
        }
        if (ok) {
            func_0017D0C0(g, l, n->c[3], box);
        }
    }
}

/* list the items near the box (min x, max x, min z, max z); returns the count */
//@ func_0017D2C0 0x17D2C0
u32 func_0017D2C0(T17Grid *g, T17List *l, f32 *box)
{
    int i;

    if (g->root == NULL) {
        return 0;
    }
    func_0017D0C0(g, l, g->root, box);
    for (i = 0; i < 8; i++) {
        if (g->big[i] != NULL) {
            t17_add(l, g->big[i]);
        }
    }
    return l->n;
}
