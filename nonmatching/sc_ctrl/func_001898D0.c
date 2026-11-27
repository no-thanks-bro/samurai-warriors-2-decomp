/* 2026-11-28 batch 39: pragma recipe (opt_rebuildconditionals off / opt_propagation off; with empty then-arm, !(fl & 4) block, return-else and goto forms; 2 runs) - no change (6 bad, 63 insns, every form). */
/* func_001898D0 - NON-MATCHING (batch 37).
 * 6 bad of 65 (90.8%, 8 runs). Residual: branch layout of one early return - the original
 * tests `fl & 4` as `beqz v1, L; nop; b epilogue+4; ld ra` (a skip over an unconditional return
 * branch), ours `bnez v1, epilogue` (2 insns shorter). Everything else matches; the `return;`
 * after the call if/else (below) fixed the second spot (`b epilogue; nop` after the
 * func_001DC140 call, as in the matched 0x189BA0).
 * Tried for the & 4 test: early return, nested ifs / && for the 1 and 2 tests, an empty
 * then-arm `if (fl & 4) {} else {...}` with and without the final return, `if (!(fl & 4)) {...}
 * return;`, if/else-if chains, goto to a final label, the flag tests in inline helpers (much
 * worse), u->flags per test instead of the fl local, early return of the func_00185E20 test.
 * Uses the types / prototypes of src/sc_ctrl.c (func_001DC140 / func_001F42B0 declared there):
 * paste it over the INCLUDE_ASM line and run
 * tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c -f func_001898D0 --short
 */
//@ func_001898D0 0x1898d0
void func_001898D0(u16 *p) {
    int i = func_00185E40(p[0]);
    if (!func_00185E20(i)) {
        Unit88 *u = &D_004E5BE0.unit[i];
        u32 fl = u->flags;
        if (!(fl & 1)) { return; }
        if (fl & 2) { return; }
        if (fl & 4) { return; }
        if (fl & 0x30) { return; }
        if (p[3] == 0 && u->f10 < 0x70) {
            func_001DC140(&D_004E5BE0.grp[u->f10], p[1], p[2] == 1);
        } else {
            func_001F42B0(u, p[1], p[2] == 1);
        }
        return;
    }
}
