/* func_003372D0 (tu_00332E20, 0x420) - MATCH, batch 288 Part C (study): the parked best with the first length test written as the fabs asm statement T33_FABS(ab, l) into a declared local ab and the test as an inline on ab (t33_s, the if / return 0 / return 1 form of t33_small); the second test stays t33_small(l). tools/regwhatif.py: the length web r34 after the fabs result r46 - the declared local is numbered before the nested inline expansion. Both tests in the new form match too; the !(0.0001f <= a) inline loses the branch layout ([flow]). T33_FABS is the same macro as in the func_003355B0 fix (guarded here). Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00332E20.c --variants staging/fixes/tu_00332E20__func_003372D0.c */
/* func_003372D0 (0x3372D0, 0x414, tu_00332E20) - PARKED, batches 143 / 145. 98.1% (5 bad, 261 / 261)
 * Batch 288 (regwhatif: renumber - the first length's FPR web r34 = t33_small's x after the fabs
 * result r46; 2 forms, 14 versions, nothing moved): a local for the fabs inside the inline, a
 * copy of x, the fabs as the inline's argument, a ternary / no inline, a fabs local with two
 * definitions (both tests).
 * with func_00332310 as the static C function above it in src/tu_00332E20.c (since batch 145,
 * when the unit was widened to start at 0x332310); with it extern it was 49.6%.
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00332E20.c --variants nonmatching/tu_00332E20/func_003372D0.c
 *
 * The parts of an object fly off from a character's hit (class D_00399020): per entry of the
 * object record a part task at the entry's point turned by c's bone 0 (vu0Micro70 by pi, then
 * c's matrix), a random direction scaled to 300 (or SPR 0x20 * 300 when it is near zero) and a
 * random spin of length 0..2pi.
 *
 * The original keeps r in a1 and the second length in f2 across `jal func_00332310` (a random
 * float lo..hi, static, the unit's first function) - batch 80's rule, solved by the boundary
 * change of batch 145 (docs/notes/batch143.md "Unit boundary").
 *
 * Exact: everything but the first length test's two FPRs: the original has the length in f1 and
 * its fabs_bits in f2 (mtc1 t1,f1 / mfc1 t2,f1 / mtc1 t2,f2 / c.le.s f0,f2 / div.s f0,f0,f1),
 * ours f2 / f1 (the second test matches: f2 / f1). The same class as the parked 0x3355B0. Tried
 * (4 runs + the pragma sweep, 58 forms, nothing moved): the test inline as if / return,
 * `return !(..)`, `<`, with a local for the fabs; the first length as its own variable declared
 * before / after `l`, as a later web of a variable that held pi or a random value, the block as
 * an inline. Matched on the way: declaration order m, q, a (stack 0x70 / 0x60 / 0xB8), the for
 * increment `e = func_002082B0(e), i++`, the test inline `if (0.0001f <= fabs_bits(x)) return 0;
 * return 1;` (the b / li 0 / li 1 layout).
 * Batch 145 (1 run, 72 forms, all 98.1% or worse): the first length as its own variable (block
 * or function scope, declared first / last), the fabs result as a declared local (before / after
 * the length) passed to an inline `if (0.0001f <= fa)`, the length re-used through `fa = l;
 * fa = fabs_bits(fa)`, the inline taking `f32 *` (96.6%) - the two FPRs never moved. */
extern T33A50 D_0039C2E8;   /* .sdata: the argument of the parts below (prm, entry) */
void *func_00169370(Chara *c, u8 k);                 /* tu_00167600 (asm): matrix of c's bone k */
static inline int t33_small(f32 x) {
    if (0.0001f <= fabs_bits(x)) {
        return 0;
    }
    return 1;
}
static inline int t33_s(f32 a) {
    if (0.0001f <= a) {
        return 0;
    }
    return 1;
}
#ifndef T33_FABS
#define T33_FABS(r, x) __asm__ __volatile__(VU0_NR \
        "mfc1 $t2, %1\n" \
        "lui $t1, 0x7FFF\n" \
        "ori $t1, $t1, 0xFFFF\n" \
        "and $t2, $t2, $t1\n" \
        "mtc1 $t2, %0\n" \
        VU0_RE : "=f"(r) : "f"(x) : "t1", "t2")
#endif
//@ func_003372D0 0x3372D0
//== fix
void func_003372D0(O33 *o, Chara *c) {
    T33Mat m;
    T33Vec q;
    T33A50 a;
    Rec2081F0 *h;
    u32 i;
    int n;
    u16 *e;
    f32 l;
    f32 ab;
    a = D_0039C2E8;
    h = func_002081F0(func_002081D0(o->f54));
    n = h->f4;
    e = h->e;
    i = 0;
    vu0Micro70(&m, func_00169370(c, 0), 3.1415927f);
    vu0MulMatrix(&m, c, &m);
    func_00300980(&q, &m);
    for (; i < n; e = func_002082B0(e), i++) {
        T33R50 *r;
        a.f4 = e;
        r = (T33R50 *)func_0024EB20(o, (T24Class *)D_00399020, &a);
        if (r != NULL) {
            vu0ApplyMatrix(&r->f10, &m, (u8 *)e + 0x10);
            vu0CopyVector(&r->f20, &q);
            r->f30.x = func_00332310(-1.0f, 1.0f);
            r->f30.y = func_00332310(-1.0f, 1.0f);
            r->f30.z = func_00332310(-1.0f, 1.0f);
            r->f30.w = 0.0f;
            l = vu0Distance(&r->f30, (void *)0x700000C0);
            T33_FABS(ab, l);
            if (t33_s(ab)) {
                vu0ScaleVector(&r->f30, (void *)0x70000020, 300.0f);
            } else {
                vu0ScaleVector(&r->f30, &r->f30, 300.0f / l);
            }
            r->f40.x = func_00332310(-1.0f, 1.0f);
            r->f40.y = func_00332310(-1.0f, 1.0f);
            r->f40.z = func_00332310(-1.0f, 1.0f);
            r->f40.w = 0.0f;
            l = vu0Distance(&r->f40, (void *)0x700000C0);
            if (!t33_small(l)) {
                vu0ScaleVector(&r->f40, &r->f40, func_00332310(0.0f, 6.2831855f) / l);
            }
        }
    }
}
