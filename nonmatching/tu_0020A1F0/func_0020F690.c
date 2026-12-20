/* func_0020F690 - NON-MATCHING (batch 126, harness): 10 bad of 139 (94.2%), 139 insns.
 * best 97.1% (5 bad) since batch 139: batch 138's pragma sweep - `#pragma opt_propagation off` around the
 * function (staging/fixes/tu_0020ABD0__func_0020F690.c, applied here); the version before it is kept as
 * `nopragma`. If it matches one day, keep a comment saying the pragma matched it.
 * Class: scheduling. (1) The original loads e->f14 into a1 before e->f08 and puts pos
 * (f14 + 0x40) in v1 at once; here f14 goes to v1 and the add comes after the beqz.
 * (2) best = &D_004F5940[0] stays in a1 and best->f10 is read through it (lui a1; addiu
 * a1; lw 0x10(a1)); here the read is folded to its own lui / %lo(D+0x10) and the addiu
 * moves into the beq delay slot (the original has a nop there).
 * What helped: the declaration order t, side, has, best, pos (120-way permutation, 75.5% ->
 * 94.2%).
 * Tried (5 runs): all orders of the five declarations (and with d), best = D_004F5940 /
 * &D_004F5940[0] / via q, the side compare both ways, best initialised at its declaration
 * or before the f08 block, an inline for the per-player distance.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0020A1F0.c --variants nonmatching/tu_0020A1F0/func_0020F690.c --short
 * no declaration-order sweep (regwhatif: graph differs, batch 292) - a lower colour free: r53 needs
 * a2, v1 comes first in ours.
 */
//@ func_0020F690 0x20F690
//== best
#pragma push
#pragma opt_propagation off
int func_0020F690(T20AE *e) {
    f32 bd = 1.5625e10f;
    f32 d = bd;
    T20AE *t = e->f08;
    u8 side = e->f10->f79;
    T20ABool has = t != NULL;
    T20AE *best;
    QVec *pos = &e->f14->f40;
    T20AE *q;
    f32 d2;
    f32 r;
    f32 lim;
    if (has && ((t->fB8 & 0x200) || (e->fB8 & 0x2000))) {
        d = vu0Distance2XZ(pos, &t->f14->f90);
    }
    best = &D_004F5940[0];
    if (side != best->f10->f79) {
        bd = vu0Distance2XZ(pos, &best->f14->f90);
    }
    if (D_004E2F70[0] & 2) {
        q = &D_004F5940[1];
        if (side != q->f10->f79) {
            d2 = vu0Distance2XZ(pos, &q->f14->f90);
            if (d2 < bd) {
                bd = d2;
                best = q;
            }
        }
    }
    if (!(bd < d)) {
        return 0;
    }
    if (best->fB8 & 2) {
        return 0;
    }
    r = 10 - e->f7F;
    lim = 300.0f + 0.75f * (r * (r * r));
    if (!(bd <= lim * lim)) {
        return 0;
    }
    t20a_target(e, best);
    return 1;
}
#pragma pop

//== nopragma
int func_0020F690(T20AE *e) {
    f32 bd = 1.5625e10f;
    f32 d = bd;
    T20AE *t = e->f08;
    u8 side = e->f10->f79;
    T20ABool has = t != NULL;
    T20AE *best;
    QVec *pos = &e->f14->f40;
    T20AE *q;
    f32 d2;
    f32 r;
    f32 lim;
    if (has && ((t->fB8 & 0x200) || (e->fB8 & 0x2000))) {
        d = vu0Distance2XZ(pos, &t->f14->f90);
    }
    best = &D_004F5940[0];
    if (side != best->f10->f79) {
        bd = vu0Distance2XZ(pos, &best->f14->f90);
    }
    if (D_004E2F70[0] & 2) {
        q = &D_004F5940[1];
        if (side != q->f10->f79) {
            d2 = vu0Distance2XZ(pos, &q->f14->f90);
            if (d2 < bd) {
                bd = d2;
                best = q;
            }
        }
    }
    if (!(bd < d)) {
        return 0;
    }
    if (best->fB8 & 2) {
        return 0;
    }
    r = 10 - e->f7F;
    lim = 300.0f + 0.75f * (r * (r * r));
    if (!(bd <= lim * lim)) {
        return 0;
    }
    t20a_target(e, best);
    return 1;
}
