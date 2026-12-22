/* Adds an item at p with the half size s to the grid (big = 1: to the extra list of eight); 1 =
   added, 0 = full.
   func_0017CFA0 (tu_0017CEA0, 0x17CFA0, 0x120) -- MATCH, batch 322 Part E (was parked at 66.7%,
   batch 260).
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0017CEA0__func_0017CFA0.c
   Edits outside the function: the #include below; nothing in config/units.csv, no new type or
   prototype. The position is copied with vu0CopyVector (`n->pos = *p` gives 66.7%), and g->n is
   raised in a statement of its own (`g->node[g->n++]` gives 92.8%). */
#include "vu0.h"            /* vu0CopyVector */
//@ func_0017CFA0 0x17CFA0
//== fix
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
