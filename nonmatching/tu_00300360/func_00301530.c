/* func_00301530 - NON-MATCHING (batch 118, harness; in nonmatching/ since batch 119): 11 bad of 137 (92.0%), same insns.
 * Class: FP register numbering only. The original keeps vn in f23, d in f22, dt (the
 * parameter's copy) in f21 and dep (fn[3]'s result) in f20; this keeps dt in f20 and vn
 * in f21 whatever the declaration order (dep / d swap with it).
 * What made it 43 -> 11 bad: the energy vn * (vn * mass) computed into its own variable e
 * right after d -= dep (the original calls func_00300C80 before the vector adds).
 * Tried (all 11 or 14 bad): every order of dep / d / vn / e; e or vn declared in the
 * if blocks; vn reused for the energy; dep first used for pl.w (a later web); d computed
 * as d = ...; d -= pl.w.
 * Batch 121 (batch 120's deferral lever, one run): the 24 orders of dep / d / vn / e with the
 * second inner product (ip) and func_00300C80's result (m) as named FP locals declared before or
 * after them (48 forms): 11 or 14 bad, no move - the lever does not reach it.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00300360.c --variants nonmatching/tu_00300360/func_00301530.c --short
 * Batch 290 Part D: unchanged with the static same-unit callee(s) made global - not linkage.
 */
//@ func_00301530 0x301530
//== best
int func_00301530(T305Phys *c, QVec *n, f32 dt)
{
    T305Gnd g;
    QVec p;
    QVec r;
    QVec pl;
    QVec u;
    QVec w;
    QVec s;
    f32 dep;
    f32 d;
    f32 vn;
    f32 e;

    g.pos = c->pos;
    func_001FA780(&g);
    vu0CopyVector(&p, c->pos);
    vu0CopyVector(&pl, &g.nrm);
    p.y = g.hit.x;
    pl.w = vu0InnerProduct(&p, &g.nrm);
    dep = ((T301Contact)c->fn[3])(c, &pl, &r);
    p.y = g.hit.y;
    d = vu0InnerProduct(&p, &g.nrm) - pl.w;
    if (dep <= d) {
        func_00300B40((Mat *)c->pos, &r, &u);
        vn = vu0InnerProduct(&u, &g.nrm);
        if (d < dep - vn) {
            d -= dep;
            e = vn * (vn * func_00300C80(c));
            vu0ScaleVector(&w, &g.nrm, d);
            vu0AddVector(&w, &r, &w);
            vu0AddVector(&w, c->pos, &w);
            func_003003E0(g.f04, &w, e * c->f124);
        }
    }
    if (dep < 0.0f) {
        func_00300F80(c, &r, &g.nrm, dt);
        vu0ScaleVector(&s, &g.nrm, -dep);
        vu0AddVector(c->pos, c->pos, &s);
        if (n != NULL) {
            vu0CopyVector(n, &g.nrm);
        }
        return 1;
    }
    return 0;
}
