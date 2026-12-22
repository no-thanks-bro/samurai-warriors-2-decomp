/* An enemy starts its character kind's own routine (func_0020ABD0) by chance: with a target on the other side, in (setting + 1) * 20 of 100 cases.
   func_0020B750 (tu_0020A1F0, 0x150): MATCH, study 328 Part G (was 78.3%). What did it: the setting byte read as the
   member D_004DEAB0.f2E15 (types.h), not as the array D_004E18C5 - a member load stays before the seed's load - and the
   chance as the argument of an inline. No edit outside the function but the inline below. */
/* n of 100 cases, as a plain compare (t20a_chance gives a materialised 0 / 1) */
static inline int t20a_roll(u32 n) {
    return t20a_rand() % 100 < n;
}
//@ func_0020B750 0x20B750
//== fix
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
    if (!t20a_roll((D_004DEAB0.f2E15 + 1) * 20)) {
        return 0;
    }
    func_0020ABD0(e);
    return 1;
}
