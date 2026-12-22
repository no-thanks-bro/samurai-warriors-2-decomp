/* func_00236970 (0x236970, 0x110) - batch 328 Part A: MATCH (was 96.9%).
 * What it is: sorts a node list (a recursive quicksort on the links; cmp < 0 goes in front of the pivot).
 *
 * Matched with a `const` parameter (`TuNode *const head`) copied into a local (`pivot = head;` before the
 * test). MWCC does not propagate copies of a const value, so the test reads the parameter register a0
 * and the copy to s0 goes into its delay slot. Without the const: 96.9%, the same with every other
 * spelling of the copy; `#pragma opt_propagation off` with the copy matches too.
 * The head's prototype (without const) stays as it is. No other edit outside the function.
 * Stays global. By hand: delete the parked comment above the INCLUDE_ASM line if it is left. */
//@ func_00236970 0x236970
//== fix
TuNode *func_00236970(TuNode *const head, int (*cmp)(TuNode *, TuNode *)) {
    TuNode *lo;
    TuNode *hi;
    TuNode *p;
    TuNode *next;
    TuNode **q;
    TuNode *pivot;
    pivot = head;
    if (head == NULL) {
        return NULL;
    }
    lo = NULL;
    hi = NULL;
    p = pivot->next;
    while (p != NULL) {
        next = p->next;
        if (cmp(p, pivot) < 0) {
            q = &lo;
        } else {
            q = &hi;
        }
        p->next = *q;
        *q = p;
        p = next;
    }
    lo = func_00236970(lo, cmp);
    hi = func_00236970(hi, cmp);
    if (lo == NULL) {
        lo = pivot;
    } else {
        for (p = lo; p->next != NULL; p = p->next) {
        }
        p->next = pivot;
    }
    pivot->next = hi;
    return lo;
}
