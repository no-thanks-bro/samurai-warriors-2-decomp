/* func_0024F6B0 (tu_0024EDC0, 0x110) - MATCH, batch 288 Part C (study): the attack as a two-definition local a whose second definition comes after the quotient: m = 200.0f + (f32)s->fE; a = (f32)s->fA; m /= 400.0f; a = a + 5.0f; r = 250.0f * a * m / (f32)k; (tools/regwhatif.py: the quotient r38 after the attack cvt r40; the two-definition a also gives the add.s operand order). Every declaration order of m / a / r matches; with both a statements before or after m /= 400.0f the quotient keeps the dividend register. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_0024EDC0.c --variants staging/fixes/tu_0024EDC0__func_0024F6B0.c */
//@ func_0024F6B0 0x24f6b0
//== fix
u32 func_0024F6B0(u32 k, Chara *c) {
    T24Sub *s = &T24_ENT(c)->s;
    f32 m;
    f32 a;
    u32 r;
    m = 200.0f + (f32)s->fE;
    a = (f32)s->fA;
    m /= 400.0f;
    a = a + 5.0f;
    r = 250.0f * a * m / (f32)k;
    return r > 1 ? r : 1;
}
