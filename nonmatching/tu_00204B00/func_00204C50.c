/* func_00204C50 (0x204C50, 0x340, tu_00204B00) - PARKED, batch 168. 98.0% (6 bad, 205 / 205).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00204B00.c --variants nonmatching/tu_00204B00/func_00204C50.c
 * Needs func_00204B00 `static` and defined above it (the original keeps a3 = &p across the
 * calls). The only miss: before the third call the original recomputes &y (`addiu v0, sp, 0x60`);
 * MWCC here reuses a1 from the second call (`daddu v0, a1, zero`), i.e. it knows the static
 * callee keeps a1, while the original did not reuse it. Tried: other store orders of q / p,
 * a block-local pointer to y (98.0%), `p[1] = (QVec *)((u8 *)&x - 0x10)` (98.5%, not kept);
 * the pragma sweep changed nothing. Lead: a different signature / body of func_00204B00 that
 * makes MWCC treat a1 as written (its stores through a1 are the vu0 asm).
 * batch 292 (1 form): an empty asm statement with a "$5" clobber in func_00204B00 (end / early
 * return / both) keeps the callee matched and changes nothing in the caller - MWCC does not take
 * a static callee's kept registers from asm clobbers. Our callee writes neither a1 nor a3, yet the
 * original keeps only a3: look for what the original callee did with b (a1) - a reassigned
 * parameter, another helper - not for clobbers. */
//@ func_00204C50 0x204c50
//== best
u8 *func_00204C50(u8 *d, void *m, int a, int b, int c)
{
    T204Mat lm;
    T204Mat cm;
    QVec v;
    QVec w;
    QVec u;
    QVec x;
    QVec y;
    QVec *p[2];
    QVec *q[2];
    if (t204_on(a)) {
        p[0] = func_002210F0(2, a);
        q[0] = &D_00399570[c];
        p[1] = func_002210F0(2, b);
        q[1] = T204_CAMV;
        func_00204B00(&v, &w, q, p);
        if (t204_on(b)) {
            p[0] = func_002210F0(2, b);
            q[0] = &D_00399570[(c + 4) & 7];
            p[1] = func_002210F0(2, a);
            q[1] = T204_CAMV;
            func_00204B00(&x, &y, q, p);
            p[1] = &y;
            q[0] = &v;
            p[0] = &w;
            q[1] = &x;
            func_00204B00(&v, &w, q, p);
        }
    } else if (t204_on(b)) {
        p[0] = func_002210F0(2, b);
        q[0] = &D_00399570[(c + 4) & 7];
        p[1] = func_002210F0(2, a);
        q[1] = T204_CAMV;
        func_00204B00(&v, &w, q, p);
    } else {
        vu0CopyVector(&v, T204_CAMV);
        vu0CopyVector(&w, func_002210F0(2, a));
    }
    p[0] = func_002210F0(1, a);
    p[1] = func_002210F0(1, b);
    vu0MinVector(&u, p[0], p[1]);
    func_001434E8(&lm, &v, T204_SPRV, T204_SPRV);
    func_001435A8(&cm, &w, T204_SPRV, T204_SPRV, &u);
    vu0MulMatrix(&lm, &cm, &lm);
    vu0MulMatrix3(d, &lm, m);
    return d + 0x40;
}
