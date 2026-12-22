/* What it is: script command - binds a free link to a horse model and joins the link's two objects between the two models.
 * func_001E5D60 (0x1E5D60, 0x2B0, tu_001E2F60) - MATCH 171/171, batch 324 Part H (was 89.5%).
 *
 * No edit outside the function; the head adds the prototype of func_0034A040 and two inlines.
 * What matched it: the bone models through the unit's e2_mi (u16 index), the kind test as an inline whose model table and kind
 * table are read into pointer locals (as e2_valid2) with the count read through the macro, not through the record local. */
void func_0034A040(E2Obj *a, E2Obj *b, void *m0, void *m1);
/* vu0CopyVector with the target's address formed before the source's */
static inline void e2_cp(QVec *d, QVec *s) {
    vu0CopyVector(d, s);
}
/* model k of the side exists and is of kind 0x3C */
static inline int e2_kind3C(u16 k) {
    E2Set *r = E2_SET;
    E2Mi **t;
    u16 *u;
    return (k < E2_SET->n ? (t = r->f00, t[k] != NULL) : 0) ? (u = r->f18, u[k] == 0x3C) : 0;
}
//@ func_001E5D60 0x1E5D60
//== fix
void func_001E5D60(E2Scr *s) {
    int i;
    E2Link *p = func_001E31A0();
    u16 id;
    e2_arg(s, &p->fC);
    e2_arg(s, &id);
    if (!e2_kind3C(id) || p == NULL || !e2_valid2(p->fC)) {
        return;
    }
    p->f8 = (int)func_001E2FB0(id);
    p->fE = 1;
    p->fF = 0;
    func_001E73A0(p->fC, 0.0f);
    func_001E73A0(((E2Slot *)p->f8)->id, 0.0f);
    {
        void *m0 = func_0014FBE0(e2_mi(p->fC), 0x15);
        func_0034A040(p->f0, p->f4, m0, func_0014FBE0(e2_mi(((E2Slot *)p->f8)->id), 0x11));
    }
    for (i = 0; i < p->f0->f1C; i++) {
        e2_cp(&p->f0->f14[i], &p->f0->f10[i]);
    }
    for (i = 0; i < p->f4->f1C; i++) {
        e2_cp(&p->f4->f14[i], &p->f4->f10[i]);
    }
    func_001E3900();
}
