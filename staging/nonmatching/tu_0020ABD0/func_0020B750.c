/* func_0020B750 - NON-MATCHING (batch 126, harness): 18 bad of 83 (78.3%), 83 insns.
 * Class: scheduling / registers of the LCG rand block only (everything before it is exact).
 * The original loads D_004E18C5 first (lbu a3) and computes (D + 1) * 20 into a2 before the
 * mult; here the SPR seed load always comes first (a3), the D load sinks below the mult and
 * the * 20 is done after the divu. The result register of the final sltu is right (v0).
 * Tried (5 runs, ~35 versions): the rand inline vs the LCG written out, a u8 / int local for
 * D_004E18C5[0] (declared first, block scope), int lim = (D + 1) * 20 first, the compare
 * both ways round (< / > / >= / <=), (T20ABool) / (u32) casts, side compare forms.
 * The u8-local trick that matched 0x20C1A0 (a struct member load) does not work for this
 * global: the load is moved to its use. Not tried: D_004E18C5 read through a pointer local
 * or as a member of a larger struct (the symbol may be D_004E18C0 + 5).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_0020ABD0.c --variants staging/nonmatching/tu_0020ABD0/func_0020B750.c --short
 */
//@ func_0020B750 0x20B750
//== best
int func_0020B750(T20AE *e) {
    Chara *c = e->f14;
    Act *a = c->m.f30;
    Act *b = c->m.f34;
    T20AE *t;
    if (!(*(f32 *)c->m.pad5C < 2.0f) || (a != NULL && (a->f18 & 0x10)) ||
        (b != NULL && !(b->f18 & 0x10))) {
        return 0;
    }
    if (!(e->fBC & 0x80000)) {
        return 0;
    }
    t = e->f08;
    if (t == NULL || !(t->fB8 & 0xC)) {
        return 0;
    }
    if (e->f10->f79 == t->f10->f79) {
        return 0;
    }
    if (!(a->f18 & 4)) {
        return 0;
    }
    if (!((T20ABool)((D_004E18C5[0] + 1) * 20 > t20a_rand() % 100))) {
        return 0;
    }
    func_0020ABD0(e);
    return 1;
}
