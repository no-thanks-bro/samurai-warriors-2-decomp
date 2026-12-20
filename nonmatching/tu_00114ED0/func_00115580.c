/* func_00115580 - NON-MATCHING (batch 272): best 93.0% (4 bad, orig 42 / compiled 43 insns)
 * against staging/tu_00114ED0.c (a --variants file: the version below replaces the
 * function's placeholder there). Diff class: prologue schedule only - the original loads the
 * init flag D_0039C438 first, before `sd ra` / `sq s0`, and fills the branch delay slot with
 * `sq s0`; ours keeps the saves first and puts a nop between the load and the branch. The
 * body (the sema parameter stores max_count then init_count, the loops, the calls) is the
 * original's.
 * Tried (4 runs + the full pragma sweep on one form, none better): an early `return 0`
 * (82.2%), `== 0` / `!` tests, init_count before max_count (88.4%); no pragma moves the load.
 * Lead: the flag is probably a static of this file in the original (a known-local object
 * may let the scheduler hoist the load above the save stores) - .sbss from C is not
 * supported yet, so this waits for that.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00114ED0.c --variants staging/nonmatching/tu_00114ED0/func_00115580.c --short
 */
//@ func_00115580 0x115580
//== best
int func_00115580(void)
{
    T114Sema s;
    int r;

    if (D_0039C438 == 0) {
        s.max_count = 1;
        s.init_count = 1;
        s.option = 0;
        D_0039C430 = CreateSema(&s);
        r = func_0010D440(0);
        func_00114ED0();
        if (r < 0) {
            DeleteSema(D_0039C430);
            return -1;
        }
        func_00115020(0);
        func_00114ED0();
        while (!func_0011AC90(2)) {
        }
        func_001168E0();
        D_0039C438 = 1;
    }
    return 0;
}
