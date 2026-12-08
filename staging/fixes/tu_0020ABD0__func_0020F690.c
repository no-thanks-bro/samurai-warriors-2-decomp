/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_0020F690 (0x20f690, tu_0020ABD0) -- NOT A MATCH. Parked attempt: nonmatching/tu_0020ABD0/func_0020F690.c (variants form, best `best`), plain 94.2% (10 bad).
   97.1% (5 bad: residual (2) of the parked header is gone; residual (1), the early `lw a1, 0x14(a0)` of pos, is left); a second pragma on top (57 tried) and a 120-order permutation of t / side / has / best / pos under the pragma change nothing.
   Versions: `fix` = #pragma opt_propagation off; `plain` = the parked best unchanged.
   Each pragma version is the function between `#pragma push` / `#pragma <name> <value>` /
   `#pragma pop` (the setting only for this function).
   Check (against the unit, in place of its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_0020ABD0.c --variants staging/fixes/tu_0020ABD0__func_0020F690.c
     -> fix   diff     5 bad  comp 139   97.1%
     -> plain diff    10 bad  comp 139   94.2%  inconsistent: D_004F5940
   Apply (NOT A MATCH): make `fix` the parked file's `//== best` (or the standalone file's
   definition) with its new score, keep the old best as another version; delete this file. */
//@ func_0020F690 0x20F690
//== fix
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

//== plain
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
