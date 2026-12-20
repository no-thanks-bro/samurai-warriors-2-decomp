/* func_00236970 (tu_00236970, 0x110) - PARKED, batch 103: 4 bad, 96.9% (3 runs, 8 forms).
 * A --variants file for the real unit:
 *   tools/dk.sh python3 tools/mwcc_try.py src/tu_00236970.c --variants nonmatching/tu_00236970/func_00236970.c --short
 * Recursive quicksort of a TuNode list (cmp(p, pivot) < 0 -> front list lo, else hi; lo / hi
 * are stack slots 0x5C / 0x58, so lo is declared first). Left: the original copies cmp to s3
 * first and tests the parameter register (`bnez a0` with `daddu s0, a0` in the delay slot);
 * ours copies head to s0 first and tests s0 (cmp's copy in the delay slot). Tried: return head,
 * the body inside `if (head != NULL)`, K&R brace, declaration orders (q first: 12 bad), a
 * separate pivot local pv = list, a for loop for the partition, a local copy of cmp.
 * no declaration-order sweep (regwhatif: graph differs, batch 292) - a fixed register: ours a1 at
 * +0x20 where the original has a0. */
//@ func_00236970 0x236970
//== best
TuNode *func_00236970(TuNode *head, int (*cmp)(TuNode *, TuNode *)) {
    TuNode *lo;
    TuNode *hi;
    TuNode *p;
    TuNode *next;
    TuNode **q;
    if (head == NULL) {
        return NULL;
    }
    lo = NULL;
    hi = NULL;
    p = head->next;
    while (p != NULL) {
        next = p->next;
        if (cmp(p, head) < 0) {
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
        lo = head;
    } else {
        for (p = lo; p->next != NULL; p = p->next) {
        }
        p->next = head;
    }
    head->next = hi;
    return lo;
}
