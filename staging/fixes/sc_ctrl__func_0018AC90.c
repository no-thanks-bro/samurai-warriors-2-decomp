/* func_0018AC90 (sc_ctrl, 0x140) - MATCH, batch 294 Part D (study). The second of four fix files
 * for src/sc_ctrl.c (order: func_0018AAF0, func_0018AC90, func_0018ADD0, func_0018B130).
 * Linkage: static (only caller func_0018ADD0): its prototype at the top of src/sc_ctrl.c
 * (`void func_0018AC90(ScEnts *d, ScEnt *e);`) becomes `static void ...`.
 * Needs the GameState member f44C0 of include/types.h (see sc_ctrl__func_0018AAF0.c): the flag is
 * read as D_004DEAB0.f44C0, so the store d->f1704[i] = k kills it and it is re-read every pass.
 * What made it match (6 runs, from batch 42's 61.2% draft): (1) `i = 0;` before the early return
 * and `for (; i < n; i++)` (the original's `daddu t1` in the first beqz's delay slot; it also
 * keeps the empty block after the `b` of the flag-clear path); (2) the map pointers m1 / m0 as
 * locals assigned after the return (set between the two beqz, as in the original); (3) map 0's
 * walk starting at `(ScMapEnt *)(D_0058DBA0 + 0x160)` - the constant the original has (asm label
 * D_0058DD00); `SC_MAP0->ent` numbers that constant first (every t register one off), `m0->ent`
 * makes it a0 + 0x160 without the lui; (4) map 0's search with its own q2 / j2, declared after
 * k, q, j, m in that order (m and k reused; reusing q / j swaps j and m - regwhatif "number j
 * after q, before m"; a fresh m too gives other rotations).
 * Check (with func_0018AAF0's fix and the header line in place):
 *   tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c --variants staging/fixes/sc_ctrl__func_0018AC90.c -f func_0018AC90
 * then delete nonmatching/sc_ctrl/func_0018AC90.c */
//@ func_0018AC90 0x18ac90
//== fix
static void func_0018AC90(ScEnts *d, ScEnt *e) {
    u32 i;
    u32 n = e->m;
    ScMap *m1;
    ScMap *m0;
    i = 0;
    if (n == 0) return;
    m1 = &D_0058DE30;
    m0 = SC_MAP0;
    for (; i < n; i++) {
        int k;
        ScMapEnt *q;
        int j;
        int m;
        ScMapEnt *q2;
        int j2;
        q = m1->ent;
        m = 0;
        if (!(D_004DEAB0.f44C0 & 2)) {
            k = 8;
        } else {
            k = 8;
            for (j = 0; j < 8; j++, q++) {
                int v = q->f0;
                if (v == 0) {
                    k = j;
                    break;
                }
                if (m < v) {
                    m = v;
                    k = j;
                }
            }
            m1->ent[k].f0 = 1;
        }
        d->f1704[i] = k;
        q2 = (ScMapEnt *)(D_0058DBA0 + 0x160);
        m = 0;
        k = 8;
        for (j2 = 0; j2 < 8; j2++, q2++) {
            int v = q2->f0;
            if (v == 0) {
                k = j2;
                break;
            }
            if (m < v) {
                m = v;
                k = j2;
            }
        }
        m0->ent[k].f0 = 1;
        d->f1704[i] = k;
    }
}
