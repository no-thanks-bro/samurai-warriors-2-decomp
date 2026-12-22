/* Sets a battle entry's life block (life, attack, defence, speeds) from its unit and its unit-base record.
   What it is: sets a battle entry's life block (life, attack, defence, speeds) from its unit and its unit-base record.
   func_001C0380 (tu_001BF8E0, 0x1C0380, 0x4F4): MATCH, batch 324 Part D (317 of 317 instructions; was 93.1%).
   What made it match: the maximum in an int local that l->f0 is set through (`l->f0 = max = a`), compared as
   `(s16)max` but selected as `max` in the outer clamp, the parameter a itself in the inner one; f2 read into a
   local before the clamp of f4 (the original loads it before f0).
   Edits outside the function: the head adds the macro T1BF_LIFE_CUR; no include, extern or prototype. */
/* the current life: at least 1, at most the maximum */
#define T1BF_LIFE_CUR(a, b) ((s16)T1BF_MAX((s16)MIN(a, b), 1))
//@ func_001C0380 0x1C0380
//== fix
void func_001C0380(T1BFE *e, T1BFU *u, T1BFRec *r, s16 a, s16 b) {
    T1BFLife *l = &e->f80;
    int max;
    f32 sc;
    f32 m;
    int atk;
    int def;
    s16 hp;
    f32 x;
    f32 y;
    s16 v;
    if (e->fB8 & 0x6C) {
        sc = 1.0f;
    } else {
        sc = func_001F45D0(u, 2);
    }
    if (e->fB8 & 0x80) {
        func_001F9230(u->f7E, &m);
    } else {
        m = 1.0f;
    }
    if (e->fB8 & 0x8000) {
        atk = u->f54;
        def = u->f56;
    } else {
        atk = m * (sc * r->f10);
        def = m * (sc * r->f12);
    }
    hp = r->f14;
    x = 0.1f * r->f16;
    y = 0.1f * r->f18;
    l->f0 = max = a;
    l->f2 = T1BF_MAX((s16)((s16)max < T1BF_LIFE_CUR(a, b) ? max : T1BF_LIFE_CUR(a, b)), 0);
    if (l->f4 < l->f2) {
        l->f4 = l->f2;
    }
    v = l->f2;
    l->f4 = T1BF_MAX((s16)MIN(l->f0, v), 0);
    v = r->f0E;
    l->f6 = v;
    l->f8 = T1BF_MAX((s16)MIN(v, 0), 0);
    l->fA = T1BF_MAX(T1BF_MIN((s16)atk, 1000), 1);
    l->fC = T1BF_MAX(T1BF_MIN((s16)def, 1000), 1);
    l->fE = T1BF_MAX(T1BF_MIN(hp, 300), 1);
    l->f10 = t1bf_fmax(t1bf_fmin(x, 24.0f), 1.0f);
    l->f14 = t1bf_fmax(t1bf_fmin(y, 24.0f), 1.0f);
}
