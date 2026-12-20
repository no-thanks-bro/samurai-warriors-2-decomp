/* func_0018B130 - NON-MATCHING (batch 33).
 * 2 bad of 31 (93.5%), register only: the original computes n + 1 into v1
 * (addiu v1, a1, 1; sw v1, 0x1700(a0)), ours into v0 (dead e after func_00120C98).
 * Everything else matches, incl. t0 / a1-a3 kept across the static func_0018AEA0.
 * Tried (4 runs): d->f1700++, 1 + n, separate m local, inline returning n, plain pointer,
 * d at function scope, int return of the func_0018ADD0 result (return 0 / return e), early return.
 * Uses the types / prototypes of src/sc_ctrl.c: paste it over the INCLUDE_ASM line there
 * and run tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c -f func_0018B130 --short
 * Batch 290 Part D: MATCH in the harness once func_0018ADD0 is a static function defined above (an
 * empty static stub gives 31/31) - it waits for func_0018ADD0, func_0018AAF0 and func_0018AC90 as
 * matching static C (none writes v0); regwhatif: graph differs, v0 live in the original.
 */
//@ func_0018B130 0x18b130
void func_0018B130(int id, int a1, int a2, u8 *a3) {   /* batch 67: u8 *a3 as src/sc_ctrl.c declares it (was int) */
    ScEnt *e = func_0018AEA0();
    if (e) {
        e->f0 = 1;
        e->id = id;
        e->f2 = a1;
        e->fE = a2;
        e->f3 = 0;
        e->f4 = D_004E2FAC[0];
        func_00120C98(e->f70, a3);
        {
            ScEnts *const d = &D_004C7970;
            u32 n = d->f1700;
            if (n < 16) {
                d->f1700 = n + 1;
            }
            func_0018ADD0(d, n);
        }
    }
}
