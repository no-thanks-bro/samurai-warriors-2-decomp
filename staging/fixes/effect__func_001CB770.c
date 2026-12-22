/* What it is: builds a sprite's four corners in this frame's view block and copies them to the other frame's block.
 *
 * func_001CB770 (0x1CB770, 0x1C0, effect) - MATCH (110/110), study 330 Part H. Was 61.8% (with a pragma; none is needed now).
 *  - one u32 counter for both loops, but pointers of their own in each loop;
 *  - the other view's block o2 set before the flag words, the first loop's source after them, its target only in the `for`;
 *  - the second loop's six pointers are declared in another order (after the counter) than they are set: the declarations give the
 *    registers, the assignments the order of the `addiu`s.
 * No edit outside the function: its three static callees are defined below it, so their prototypes go in with it. No data range,
 * stays global (its callers func_001C99C0 / func_001C9FE0 are in the unit: a static candidate, not tried).
 */
static void func_001CB930(FxSub *s, FxVtx *o, u32 f);
static void func_001CC1C0(FxVtx *o, FxSub *s, int f, f32 k);
static void func_001CC290(FxVtx *o, int f, f32 k);
#define FXV_W(v, o) (*(int *)((v)->b + (o)))  /* flag words at FxView + 0x50..0x5C */
//@ func_001CB770 0x1cb770
//== fix
void func_001CB770(FxSub *s) {
    u32 f = s->f270;
    int g = s->f274;
    int c = s->f278;
    FxView *v = &s->view[SPR(int, 0x150)];
    FxView *w = &s->view[SPR(int, 0x150) ^ 1];
    FxVtx *o = (FxVtx *)(v->b + 0x60);
    FxVtx *o2 = (FxVtx *)(w->b + 0x60);
    Vec *src, *dst;
    u32 i;
    f32 x, h;
    int *sc, *dc;
    Vec *dpos, *suv, *duv, *spos;  /* this order gives the registers */
    FXV_W(v, 0x50) = FXV_W(w, 0x50) = (f & 4) != 0;
    FXV_W(v, 0x54) = FXV_W(w, 0x54) = (f & 8) != 0;
    FXV_W(v, 0x58) = FXV_W(w, 0x58) = (g & 0x400000) != 0;
    FXV_W(v, 0x5C) = FXV_W(w, 0x5C) = (f & 0x80000000) != 0;
    src = &o[1].v;
    x = s->f290 / 2.0f;
    h = s->f294 / 2.0f;
    o[1].v.x = x;
    o[1].v.y = h;
    o[1].v.z = 0.0f;
    for (dst = &o[2].v, i = 1; i < 4; i++, dst += 3) {
        vu0CopyVector(dst, src);
    }
    func_001CB930(s, o, f);
    func_001CC1C0(o, s, c | 0x10A, s->f2A0);
    func_001CC290(o, f | 2, h);
    sc = o->c;
    dc = o2->c;
    spos = &o[1].v;
    suv = (Vec *)&o[0].s;
    dpos = &o2[1].v;
    duv = (Vec *)&o2[0].s;
    for (i = 0; i < 4; i++, spos += 3, dpos += 3, suv += 3, duv += 3, sc++, dc++) {
        vu0CopyVector(dpos, spos);
        vu0CopyVector(duv, suv);
        *dc = *sc;
    }
}
