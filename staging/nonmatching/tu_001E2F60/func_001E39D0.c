/* func_001E39D0 (0x1E39D0, 0x1C0) -- PARKED, batch 130: best 99.1% (2 bad, comp 112 vs orig 112).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001E2F60.c --variants staging/nonmatching/tu_001E2F60/func_001E39D0.c --short
   Picks the model instance by id (0x3C: func_001C5940; 0x3D-0x3F: func_001C5BC0; resource with
   a second model: func_001C5990; else func_001C5940; func_001C59E0 when func_00216A80 /
   func_00216AB0), then binds the resource's models and sets the used / b2 bits.
   What decided the rest (4 runs): the range test is `(u32)(i - 0x3D) < 3` (addiu -0x3D;
   sltiu 3 - the `>= 0x3D && < 0x40` form gives slti / bnez / slti: 23 bad -> 9 bad); the id
   copied into `int i = id;` (the original masks the parameter once into s2 and never keeps
   the raw value; with the u16 parameter used directly it keeps it in s0: 9 bad -> 2 bad).
   Residual (2 bad, scheduling only): in the call func_001499F0(m, m0, (int)&r->m[1]) the
   original sets a1 (m0) before a2 (`addiu a2, s0, 0xE0`), ours a2 first. Tried without effect:
   (int)(r->m + 1), (u32) / (s32) casts, &D_0051F8A0[i].m[1], and a function-pointer cast with a
   Model * third parameter (94.7%). Next: a Model *m1 local, or the call's arguments through an
   inline. */
//@ func_001E39D0 0x1E39D0
//== best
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
        func_001499F0((ModelInst2 *)m, m0, (int)&r->m[1]);
    } else {
        func_001499F0((ModelInst2 *)m, m0, 0);
    }
    m->used = 1;
    func_00149AF0((ModelInst2 *)m);
    m->b2 = 1;
    return m;
}
