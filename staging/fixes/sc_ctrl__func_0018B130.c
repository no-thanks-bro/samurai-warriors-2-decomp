/* func_0018B130 (sc_ctrl, 0x80) - MATCH, batch 294 Part D (study). The last of four fix files for
 * src/sc_ctrl.c (order: func_0018AAF0, func_0018AC90, func_0018ADD0, func_0018B130).
 * Linkage: global as now (prototype in src/sc_ctrl.c; callers func_00187C30 / func_00187E20).
 * Batch 33's text unchanged (93.5% while func_0018ADD0 is asm): it matches once func_0018ADD0 is
 * a static C function defined above it that never writes v0 (fix files 1-3) - then n + 1 goes
 * to v1 as in the original (study 290 Part D's stub test).
 * Check (with the three other fixes and the header line in place):
 *   tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c --variants staging/fixes/sc_ctrl__func_0018B130.c -f func_0018B130
 * then delete nonmatching/sc_ctrl/func_0018B130.c */
//@ func_0018B130 0x18b130
//== fix
void func_0018B130(int id, int a1, int a2, u8 *a3) {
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
