/* func_001D34B0 - NON-MATCHING (batch 264): best 95.1% (7 bad of 142) against
 * src/tu_001D34B0.c (promoted in batch 255) as it is now. The hit of attacker p (or none) on o with the motion m:
 * the damage of func_0020E140 (8 arguments, the last a cleared int), the motion's flag
 * 0x20000000 copied to the entry's 0x80000, the effect 5 in a cut-scene state, and the gauge
 * drain of a kind-4 attacker (f2 -= 2 * level, at least 1, clamped to 0..f0, high mark f4).
 * Diff class: register allocation of the drained value only - the original keeps the s16
 * value in v0 and uses its sign-extended copy v1 in both MIN arms (`daddu v0, v1` /
 * `daddu a0, v1`); ours keeps the value in a1 and uses it there (7 instructions, all in
 * the block after `if (v <= 0) v = 1`).
 * Tried (8 runs): h s16 / int / (s16) cast of the call, t by if / else or ?:, the third
 * argument as t ? 0 : 5 / !t ? 5 : 0 / t == NULL ? 5 : 0, four declaration orders (t before
 * e fixed the e / t registers), the drain as one expression, through an s16 local of the
 * product, as an int, a u8 level local, << 1, negated, v = f2 then v -= (the best), the
 * clamp as an inline with an s16 parameter (ItemModel.c's im_set82) with and without the
 * floor; the full pragma sweep (--set all): best stays 95.1%.
 * Untried: v as a u16 / int with the clamp written out without MIN / MAX; the floor as
 * `v = (v <= 0) ? 1 : v`; the whole drain in an inline taking the entry.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001D34B0.c --variants nonmatching/tu_001D34B0/func_001D34B0.c --short
 */
//@ func_001D34B0 0x1d34b0
//== best
int func_001D34B0(Chara *o, Chara *p, T1D3Mot *m, QVec *pos) {
    int tmp = 0;
    T1D3E *t;
    T1D3E *e = T1D3_E(o->f178);
    T1D3Life *l = &e->f80;
    int h;
    s16 v;
    s16 d;
    int iv;
    u8 lv;
    if (p) {
        t = T1D3_E(p->f178);
    } else {
        t = NULL;
    }
    h = (s16)func_0020E140(t, e, m, t == NULL ? 5 : 0, 0, 0, 0, &tmp);
    if (m->f2C & 0x20000000) {
        e->fBC |= 0x80000;
    } else {
        e->fBC &= ~0x80000;
    }
    if (D_004E2F70[0] & 0x14280000) {
        SPR(int, 0xD60) = 1;
        func_001CE920(5, &o->f90, NULL, 8, o->f14E);
        return h;
    }
    if (p && p->f17E == 4 && !(t->fB8 & 2)) {
        v = l->f2;
        v -= (s16)(p->f17F * 2);
        if (v <= 0) {
            v = 1;
        }
        l->f2 = MAX(MIN(l->f0, v), 0);
        if (l->f4 < l->f2) {
            l->f4 = l->f2;
        }
    }
    return h;
}
