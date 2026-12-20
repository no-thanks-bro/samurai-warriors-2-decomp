/* func_0024E240 (tu_0024DFE0, 0x380) - MATCH, batch 292 Part C (study): the argument order of the call
 * func_00165450(c, o->f118, t24e_id(o), o->f158, e, f, g, 0) - the original loads d (a3), then chara
 * (andi a2), then kind (lw a1) last. Converted arguments are evaluated before the plain ones: with
 * `int kind` (o->f118 is an int: no conversion) and u32 for the rest (chara / d are u8 values: converted)
 * the two u8 arguments come first, the plain int last, as in the original; e, f, g are u32 block locals
 * (u8 locals add three andi). Batch 242's best was 99.1% with a u8 view (kind first).
 * NEEDS ONE EDIT OUTSIDE THIS FILE: src/tu_0024DFE0.c line 75, the unit's own declaration -
 *   void func_00165450(Chara *c, int kind, u32 chara, u32 d, u32 e, u32 f, u32 g, u32 h);
 * (was `u32 kind`; func_0024E5C0 stays matched with it - the whole unit then matches; the definition in
 * src/tu_001652F0.c keeps its u32 kind: a caller's view, the register is the same).
 * Check:
 *   mkdir -p scratch_x && cp src/tu_0024DFE0.c scratch_x/ &&
 *   sed -i 's/func_00165450(Chara \*c, u32 kind,/func_00165450(Chara *c, int kind,/' scratch_x/tu_0024DFE0.c
 *   tools/dk.sh python3 tools/mwcc_try.py scratch_x/tu_0024DFE0.c --variants staging/fixes/tu_0024DFE0__func_0024E240.c -f func_0024E240
 * then delete nonmatching/tu_0024DFE0/func_0024E240.c */
//@ func_0024E240 0x24E240
//== fix
void func_0024E240(Chara *c, T24EItem *t) {
    Chara *o;
    int back = 0;
    u8 s15A;
    u8 s15B;
    f32 s160;
    f32 s164;
    int i;
    if (c->b19C_7) {
        s15A = c->f15A;
        s15B = c->f15B;
        s160 = c->f160;
        s164 = c->f164;
        back = 1;
        o = &D_00484350[s15B];
    } else if (t->f2C & 0x20) {
        o = func_0024E100(c, 0, 0x1B, 0x40, 0x40);
        if (!o) {
            o = func_0024E100(c, 0x1C, 0x21, 0x2E, 0x38);
        }
        if (!o) {
            o = func_0024E100(c, 0x22, 0x32, 0x40, 0x40);
        }
    } else if (t->f2C & 0x10) {
        o = func_0024E100(c, 0x1C, 0x21, 0x2E, 0x38);
        if (!o) {
            o = func_0024E100(c, 0, 0x1B, 0x40, 0x40);
        }
        if (!o) {
            o = func_0024E100(c, 0x22, 0x32, 0x40, 0x40);
        }
    } else {
        o = func_0024E100(c, 0x22, 0x32, 0x40, 0x40);
        if (!o) {
            o = func_0024E100(c, 0, 0x1B, 0x40, 0x40);
        }
        if (!o) {
            o = func_0024E100(c, 0x1C, 0x21, 0x2E, 0x38);
        }
    }
    if (!o) {
        func_0015FB70(c, 0xF);
        return;
    }
    {
        u32 e = c->f156;
        u32 f = c->f154;
        u32 g = c->f14F;
        func_00165A90(c);
        func_00165450(c, o->f118, t24e_id(o), o->f158, e, f, g, 0);
    }
    func_00164F30(c, 1);
    if (back) {
        c->b19C_7 = 1;
        c->f160 = s160;
        c->f164 = s164;
        c->f15A = s15A;
        c->f15B = s15B;
        func_0025C9D0(c, s15A);
    }
    c->b19E_2 = 1;
    func_0015FB70(c, 0xF);
    func_0025C990(c);
    if (c->f14E < 2) {
        func_0016B970(c->f14E);
    }
    if (!c->b19C_7) {
        for (i = 0; i < 3; i++) {
            Chara *s = &D_00484350[c->f14E * 3 + 0x89 + i];
            if (s && s->b198_1) {
                func_0024E240(s, t);
            }
        }
    }
}
