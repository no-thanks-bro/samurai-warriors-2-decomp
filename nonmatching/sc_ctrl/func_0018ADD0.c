/* Score (batch 165, tools/check_parked.sh): best 15.4% today against src/sc_ctrl.c (its callee func_0018AAF0 is asm; the 36.4% below was with that callee as a static draft). */
/* func_0018ADD0 - NOT TUNED (batch 33): drafted with its callee, compiled once (36.4%, 14 bad)
 * while func_0018AAF0 was a non-matching static draft, then put back to asm with it.
 * The original keeps a1 / a0 in t5 / t6 across `jal func_0018AAF0`, which MWCC only does for
 * a static callee defined earlier whose register use it knows - so this one waits for
 * func_0018AAF0 (see func_0018AAF0.c) to match as static C. The text below is the draft.
 * Uses the types of src/sc_ctrl.c; paste over the INCLUDE_ASM line there.
 */
//@ func_0018ADD0 0x18add0
void func_0018ADD0(ScEnts *d, u32 n) {
    if (d->f1724 < 16) {
        func_0018AAF0(d);
    }
    d->f1724 = n;
    d->f1728 = 0;
    func_0018AC90(d, &d->e[n]);
}
