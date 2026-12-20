/* func_0018ADD0 (sc_ctrl, 0x60) - MATCH, batch 294 Part D (study). The third of four fix files
 * for src/sc_ctrl.c (order: func_0018AAF0, func_0018AC90, func_0018ADD0, func_0018B130).
 * Linkage: static (callers func_0018B130 and the asm func_0018B1B0, both sc_ctrl): its prototype
 * at the top of src/sc_ctrl.c (`void func_0018ADD0(ScEnts *d, u32 n);`) becomes `static void ...`.
 * It keeps d / n in t6 / t5 across `jal func_0018AAF0` - MWCC does that only because the static
 * func_0018AAF0 above it (fix file 1) never writes those registers.
 * What made it match (2 runs): the test as a stored u8 compare `u8 ok = d->f1724 < 16; if (ok)`
 * (sltiu v1, v1, 0x10; `if (d->f1724 < 16)`, `<= 15`, `!(>= 16)`, `16 >` all give sltiu at).
 * Check (with the first two fixes and the header line in place):
 *   tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c --variants staging/fixes/sc_ctrl__func_0018ADD0.c -f func_0018ADD0
 * then delete nonmatching/sc_ctrl/func_0018ADD0.c */
//@ func_0018ADD0 0x18add0
//== fix
static void func_0018ADD0(ScEnts *d, u32 n) {
    u8 ok = d->f1724 < 16;
    if (ok) {
        func_0018AAF0(d);
    }
    d->f1724 = n;
    d->f1728 = 0;
    func_0018AC90(d, &d->e[n]);
}
