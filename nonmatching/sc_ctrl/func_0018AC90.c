/* 2026-11-28 batch 39: pragma recipe (opt_loop_invariants off, with opt_propagation / opt_strength_reduction off; 1 run) - all worse (68-84 bad vs 59): the original keeps its other invariants hoisted, so the D_004E2F70 reload is an aliasing re-read (as in func_0018AAF0), not a pragma effect. */
/* func_0018AC90 - NON-MATCHING (batch 37). Leaf, called by the parked asm 0x18ADD0.
 * 59 bad of 80 (36.2%, 2 runs). Residual: loop structure / t-register colouring - the original
 * reloads D_004E2F70 at the top of every outer iteration (ours hoists it out of the loop),
 * keeps &D_0058DE30, &D_0058DBA0, &D_0058DD00 (= map 0 .ent), 8 and 1 in a3 / a2 / t5 / v1 / t6
 * and walks d->f1704[i] by incrementing a0; e->m is tested twice before the loop (beqz t0 twice).
 * Not tuned: an inline helper for the two searches (31.2%) and the explicit form below.
 * Note (reg_study): it never writes v0, so once in C it should be `static` and defined above
 * 0x18ADD0 (0x18B130 needs 0x18ADD0 / 0x18AAF0 / 0x18AC90 as static C).
 * Uses the types / prototypes of src/sc_ctrl.c: paste it over the INCLUDE_ASM line and run
 * tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c -f func_0018AC90 --short
 */
//@ func_0018AC90 0x18ac90
void func_0018AC90(ScEnts *d, ScEnt *e) {
    u32 i;
    ScMap *const m1 = &D_0058DE30;
    for (i = 0; i < e->m; i++) {
        ScMapEnt *q = m1->ent;
        int m = 0;
        int k;
        int j;
        if (!(D_004E2F70[0] & 2)) {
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
        q = SC_MAP0->ent;
        m = 0;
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
        SC_MAP0->ent[k].f0 = 1;
        d->f1704[i] = k;
    }
}
