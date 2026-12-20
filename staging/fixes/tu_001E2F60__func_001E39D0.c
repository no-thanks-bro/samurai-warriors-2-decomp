/* func_001E39D0 (tu_001E2F60, 0x1C0) - MATCH, batch 292 Part C (study): the argument order of
 * func_001499F0(m, m0, &r->m[1]) - the third argument passed through `(int)` was evaluated before the
 * plain m0 (a2 before a1); with a pointer third parameter it is a plain argument and the loads come in
 * source order (idioms.md "Prototypes decide the order", batch 87). NEEDS TWO EDITS OUTSIDE THIS FILE:
 *   include/model.h:  void func_001499F0(ModelInst2 *p, Model *m, Model *m2);   (was `int a`; the
 *                     callee's own definition in src/tu_00147B30.c takes a pointer, T147Mdl *m2)
 *   src/tu_00164810.c func_00164F30:  func_001499F0((ModelInst2 *)o->c.f11C, mb, &res->fE0);
 *                     (was `(int)&res->fE0`; the unit stays 8/8 with it)
 * The other callers pass 0 and stay matched (src/tu_002EC250.c 15/15, src/Weapon.c 23/23, line 793 of
 * src/tu_001E2F60.c). Batch 130's best was 99.1% (2 bad).
 * Check (a header copy with the one line changed):
 *   mkdir -p scratch_x/inc && cp include/*.h scratch_x/inc/ &&
 *   sed -i 's/Model \*m, int a);/Model *m, Model *m2);/' scratch_x/inc/model.h
 *   tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants staging/fixes/tu_001E2F60__func_001E39D0.c -f func_001E39D0 -I scratch_x/inc
 * then delete nonmatching/tu_001E2F60/func_001E39D0.c */
//@ func_001E39D0 0x1E39D0
//== fix
E2Mi *func_001E39D0(u16 k, u16 id) {
    E2Mi *m;
    E2Res *r;
    Model *m0;
    int i = id;
    if (i == 0x3C) {
        m = (E2Mi *)func_001C5940();
    } else if ((u32)(i - 0x3D) < 3) {
        m = (E2Mi *)func_001C5BC0();
    } else if (D_0051F8A0[i].m[1].f8) {
        m = (E2Mi *)func_001C5990();
    } else {
        m = (E2Mi *)func_001C5940();
    }
    r = &D_0051F8A0[i];
    m0 = &r->m[0];
    if (func_00216A80() || func_00216AB0()) {
        m = (E2Mi *)func_001C59E0();
    }
    if (m == NULL) {
        return NULL;
    }
    if ((u32)(i - 0x3D) < 3) {
        m->f208 = m->f1F0;
        func_00197370((ModelInst2 *)m);
    } else if (D_0051F8A0[i].m[1].f8) {
        func_001499F0((ModelInst2 *)m, m0, &r->m[1]);
    } else {
        func_001499F0((ModelInst2 *)m, m0, 0);
    }
    m->used = 1;
    func_00149AF0((ModelInst2 *)m);
    m->b2 = 1;
    return m;
}
