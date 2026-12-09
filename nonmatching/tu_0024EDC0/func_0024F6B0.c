/* func_0024F6B0 - PARKED (batch 146): 5 bad of 68 (92.6%), FPR colouring only.
 * Damage function 2 of the table D_0036C390: 250 * (attack + 5) * ((200 + level) / 400) / k,
 * at least 1. Everything matches except one register choice: the original puts the quotient
 * (200 + level) / 400 into $f2 (the register of the 400.0f constant) and then reuses $f3 for
 * the attack; this C puts it into $f3 and the attack into $f2 (div.s / mtc1 / cvt / add.s /
 * final mul.s differ only in the register numbers).
 * Tried (all 5-14 bad): one expression in every operand order (L*P, P*L, 5+A / A+5, the 250
 * on either side), a local m and `m = 200 + E; m /= 400;` (the form that matched
 * func_0024F580), `x *= m`, `m *= ...`, inline helpers for the level factor and for the
 * attack part, T24Ent vs T24Sub base pointer, the pragma sweep (tools/pragma_variants.py:
 * nothing better).
 * Batch 147 (3 runs, 96 forms, all <= 92.6%): the E read through a volatile (quotient first in one
 * expression), m = 400.0f first and m = (200 + E) / m (the divisor's web, constant-folded), the
 * cvt into m first, the attack as a two-definition local `a = (f32)A; a = a + 5.0f;` (gives the
 * original's add.s operand order, cvt first) - the quotient always lands in the dividend's $f3.
 * Re-run (a variants file; it replaces the INCLUDE_ASM line of src/tu_0024EDC0.c; promoted in batch 147):
 *   tools/dk.sh python3 tools/mwcc_try.py src/tu_0024EDC0.c --variants nonmatching/tu_0024EDC0/func_0024F6B0.c
 */
//@ func_0024F6B0 0x24f6b0
//== best
u32 func_0024F6B0(u32 k, Chara *c) {
    T24Sub *s = &T24_ENT(c)->s;
    f32 m;
    u32 r;
    m = 200.0f + (f32)s->fE;
    m /= 400.0f;
    r = 250.0f * ((f32)s->fA + 5.0f) * m / (f32)k;
    return r > 1 ? r : 1;
}
