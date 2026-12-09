/* func_00254440 (0x254440, 0x350, tu_00250FD0) - PARKED, batch 166. 61.0% (115 bad, 209 / 251).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00250FD0.c --variants staging/nonmatching/tu_00250FD0/func_00254440.c
 * First draft with the scissor inline; 42 instructions too many - the flag tests are
 * probably written another way. Not studied further for lack of budget.
 * The pragma sweep (tools/pragma_variants.py): see docs/notes/batch166.md. */
//@ func_00254440 0x254440
//== best
void func_00254440(int k, int e) {
    T250Buf *b = D_005833E0[SPR(int, 0x150)];
    T250St *const s = &D_005833E8;
    T250E *r = T250_E(e);
    T250Off *o = r->f68;
    int id = o->id;
    int gauge = 0;
    int name = 0;
    Chara *c;
    int side;
    int al;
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
        func_00253D10(id, o->f2, &pos, col, al);
        name = 1;
    }
    if (D_004E18F0.b1 && (side != 0 || ((r->fB8 & 0x180) && (o->f28 & 2))) &&
        !(r->fB8 & 2) && r->f10) {
        func_00254090(r->f10->f79, r->f82, r->f80, &pos, al);
        gauge = 1;
    }
    if (!gauge) {
        b->bar[s->n].fill.xyz0 = 0;
        b->bar[s->n].fill.xyz1 = 0;
        b->bar[s->n].bar.v[0].xyz = 0;
        b->bar[s->n].bar.v[1].xyz = 0;
        b->bar[s->n].bar.v[2].xyz = 0;
        b->bar[s->n].bar.v[3].xyz = 0;
    }
    if (!name) {
        b->bar[s->n].num[0].xyz0 = 0;
        b->bar[s->n].num[0].xyz1 = 0;
        b->bar[s->n].num[1].xyz0 = 0;
        b->bar[s->n].num[1].xyz1 = 0;
    }
    if (gauge || name) {
        s->n = (u32)(s->n + 1) % 61;
    }
}
