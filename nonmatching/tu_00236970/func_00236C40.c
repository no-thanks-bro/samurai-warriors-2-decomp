/* func_00236C40 (tu_00236970, 0xD0) - PARKED, batch 103: 4 bad, 92.3% (4 runs, ~30 forms).
 * A --variants file for the real unit:
 *   tools/dk.sh python3 tools/mwcc_try.py src/tu_00236970.c --variants nonmatching/tu_00236970/func_00236C40.c --short
 * Builds the node list of a TuSet with each node's distance to `to` (func_00236AE0).
 * Exact: tail / i / n (declared i, n, tail: i s4, tail s3). Left: the two strength-reduction
 * IVs - the entry offset i * 16 and the node pointer s + i * 16 - are in s0 / s1, the original
 * s1 / s0. No effect: the order of the entry and node expressions (named e first or after p),
 * TU_ENTS; worse: a real offset variable `o += 16` (10-22 bad), &s->n[i] unnamed (25-30 bad).
 * Batch 121 (batch 120's deferral lever, one run): the 24 declaration orders of i / n / tail / p
 * (p at block scope): best 4 bad (as before), others 9-12 - both IVs are compiler values, so
 * declaration order does not reach them. */
//@ func_00236C40 0x236C40
//== best
void func_00236C40(TuSet *s, XY8 *to) {
    if (s->ok == 0 && s->c != NULL) {
                u32 i;
                u32 n;
                TuNode **tail;
        tail = &s->head;
        n = s->c->f0->f1D;
        for (i = 0; i < n; i++) {
                        TuNode *p = &s->n[i];
                        func_00236AE0(p, s->c->f4 + i * 16, to);
                        *tail = p;
                        tail = &p->next;
        }
        *tail = NULL;
        s->ok = 1;
    }
}
