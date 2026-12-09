/* func_00250690 - PARKED (batch 146): 94 bad of 109 (46.8%), GPR colouring only.
 * The per-frame update of all tasks: dt = SPR f32 0x878; each task of list a, then of list
 * b, whose class's update(t, dt) returns nonzero is freed (class free + unlink, as in
 * func_0024EC30); then func_0024FAC0(). The compiled code has the original's exact
 * instruction sequence and length (109); only the temporaries differ: the original never
 * uses $v0 outside the update call (the SPR base, the D_0039C6B4 loads, the class pointers
 * and the list fields all go to $v1, `next` to $a1, the second test to $a0), this C uses
 * $v0 / $a0 / $v1 for them. func_0024EC30 / func_0024EDC0 (same unlink code, MATCH) pick
 * $v1 too; the difference is the update call's $v0 result.
 * Tried (all 94 bad or worse): `if (update(...))`, `r = update(...); if (r)`, `!= 0`, u8 r,
 * a class local, the kill as an inline returning next, update / free as inlines, one inline
 * per list (worse), for-loops with `t = next` (worse), the dt read first / last / through a
 * plain pointer / volatile, the pragma sweep (nothing better; common_subs, schedule,
 * rotateloops, repositioncode worse).
 * Batch 147 (1 run, 8 forms, none better): the unlink written with `next` (t->list->head = next),
 * an `int r` result tested twice, `(r = update(...)) != 0`. Observation: the matched sibling
 * func_00250850 (no call result) uses only $v1 too - MWCC prefers $v1 there; here our
 * temporaries move to $v0 / $a0 / $v1 where the original has $v1 / $a1 / $a0 (one register
 * shift, as if $v0 were taken in the free / unlink block and at entry).
 * Re-run (a variants file; it replaces the INCLUDE_ASM line of src/tu_0024EDC0.c; promoted in batch 147):
 *   tools/dk.sh python3 tools/mwcc_try.py src/tu_0024EDC0.c --variants nonmatching/tu_0024EDC0/func_00250690.c
 */
//@ func_00250690 0x250690
//== best
void func_00250690(void) {
    f32 dt = SPR(f32, 0x878);
    T24Task *t;
    T24Task *next;
    t = D_0039C6B4->a.head;
    while (t != NULL) {
        if (t->cls->update(t, dt)) {
            if (t->cls->free != NULL) {
                t->cls->free(t);
            }
            next = t->next;
            t24_unlink(t);
            t = next;
        } else {
            t = t->next;
        }
    }
    t = D_0039C6B4->b.head;
    while (t != NULL) {
        if (t->cls->update(t, dt)) {
            if (t->cls->free != NULL) {
                t->cls->free(t);
            }
            next = t->next;
            t24_unlink(t);
            t = next;
        } else {
            t = t->next;
        }
    }
    func_0024FAC0();
}
