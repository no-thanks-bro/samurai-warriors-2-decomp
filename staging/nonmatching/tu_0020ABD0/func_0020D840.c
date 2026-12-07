/* func_0020D840 - NON-MATCHING (batch 126, harness): 4 bad of 17 (88.2%), 17 insns.
 * Class: scheduling of one instruction. The original computes &e->f20 and loads e->f14
 * before the destination address (addiu a1, sp, 0x10); MWCC here computes &d first.
 * Tried (4 runs, 22 versions): QVec *a / *b / *dp locals in all orders and scopes, Chara *c,
 * u32 k, int kk copy, d.y = 0 / 0.0f, an inline wrapper over func_00150660, an inline with
 * (a, b, d) parameter order, an inline doing the sub and the y store.
 * Not tried: a vu0.h variant of vu0SubVector with the asm operands in another order.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_0020ABD0.c --variants staging/nonmatching/tu_0020ABD0/func_0020D840.c --short
 */
//@ func_0020D840 0x20D840
//== best
void func_0020D840(T20AE *e, int k) {
    QVec d;
    vu0SubVector(&d, &e->f20, &e->f14->f40);
    d.y = 0.0f;
    func_00150660(e->f14, &d, k);
}
