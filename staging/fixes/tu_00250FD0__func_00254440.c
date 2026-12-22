/* func_00254440 (0x254440, 0x350) -- MATCH against src/tu_00250FD0.c (batch 334 Part E).
   What it is: draws the name and the gauge of D_004E5BE0.e[e] over its character in view k and hides the parts that are not drawn.
   What made it match: the hidden packets through pointer locals, `id`, `nm` (the name's second id)
   and `al` in locals of the callee's narrow types, `side` an int.
   Outside the function: the prototype becomes static (its callers are in the unit). */
//@ func_00254440 0x254440
//== fix
static void func_00254440(int k, int e) {
    T250Buf *b = D_005833E0[SPR(int, 0x150)];
    T250St *const s = &D_005833E8;
    T250E *r = T250_E(e);
    T250Off *o = r->f68;
    u16 id = o->id;
    int gauge = 0;
    int name = 0;
    Chara *c;
    u8 al;
    int side;
    u16 nm;
    QVec pos;
    if (id >= 0x298 && !D_004E18F0.b1) {
        return;
    }
    c = r->f14;
    if (!func_00250FD0(k, &pos, c, 60.0f)) {
        return;
    }
    {
        T250Hdr *h = &b->bar[s->n].h;
        func_00105190(h->tag);
        h->sc = t250_scissor(k);
        h->reg = 0x41;
    }
    al = c->f14D;
    side = r->f10->f79;
    nm = o->f2;
    if (id < 0x298 && (o->f28 & 2)) {
        int col;
        if (r->fB8 & 0x60) {
            col = 0xF;
        } else if (side == 0) {
            col = 0xC;
        } else if (side == 1) {
            col = 0xD;
        } else {
            col = 0xE;
        }
        func_00253D10(id, nm, &pos, col, al);
        name = 1;
    }
    if (D_004E18F0.b1 && (side != 0 || ((r->fB8 & 0x180) && (o->f28 & 2))) &&
        !(r->fB8 & 2) && r->f10) {
        func_00254090(r->f10->f79, r->f82, r->f80, &pos, al);
        gauge = 1;
    }
    if (!gauge) {
        T250Quad *q = &b->bar[s->n].fill;
        T250Strip *g;
        q->xyz0 = 0;
        q->xyz1 = 0;
        g = &b->bar[s->n].bar;
        g->v[0].xyz = 0;
        g->v[1].xyz = 0;
        g->v[2].xyz = 0;
        g->v[3].xyz = 0;
    }
    if (!name) {
        T250Quad *q = &b->bar[s->n].num[0];
        q->xyz0 = 0;
        q->xyz1 = 0;
        q = &b->bar[s->n].num[1];
        q->xyz0 = 0;
        q->xyz1 = 0;
    }
    if (gauge || name) {
        s->n = (u32)(s->n + 1) % 61;
    }
}
