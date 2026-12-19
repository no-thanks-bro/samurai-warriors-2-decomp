/* func_0017CFA0 - NON-MATCHING (batch 260): best 66.7% (26 bad, orig 69 / compiled 69 insns)
 * against src/tu_0017CEA0.c as it is now (promoted in batch 253; a --variants file: the
 * version below replaces the function's INCLUDE_ASM line there). Batch 253: the parameters
 * are (.., f32 s, int big) now, the order MotionManager.c's parked func_00177CB0 needs
 * (include/tu_0017CEA0.h) - 66.7% with either order. Diff class: register allocation only - the original keeps
 * the new node in s2, p in s1 and the item in s0 (ours: p s2, item s1, node s0), and with
 * that the lq / sq of the position goes through a2 and the `li v0, 1` sits at the end of
 * each arm; the control flow, the `g->n++` (n * 3 computed before n + 1) and the store order
 * are the original's.
 * Tried (7 runs + the full pragma sweep on two forms, all 66.7% or less): the 24 orders of
 * the four locals x 5 forms of taking the node (g->n++ inside the index, a u32 copy k, ...),
 * the node path as an inline with (g, n, p, item, s) parameters (also with the big loop as a
 * second inline: 58.6%), `if (!big)` first (47.8%), p / item through two-definition locals,
 * one if / else with the common stores after it (59.4%), a result variable.
 * Lead: the node is numbered before the two parameters in the original - something makes p
 * and item later webs (the brief's numbering rule); untried: the function written with p /
 * item reassigned, or a different parameter order in an inline that MWCC does not coalesce.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0017CEA0.c --variants nonmatching/tu_0017CEA0/func_0017CFA0.c --short
 */
//@ func_0017CFA0 0x17CFA0
//== best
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
    n = &g->node[g->n++];
    if (g->root != NULL) {
        up = func_0017CF00(&q, g->root, p);
        n->up = up;
        up->c[q] = n;
        n->item = item;
        n->size = s;
        n->pos = *p;
        return 1;
    }
    g->root = n;
    n->up = NULL;
    n->item = item;
    n->size = s;
    n->pos = *p;
    return 1;
}
