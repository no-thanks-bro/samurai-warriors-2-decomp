/* Picks the nearer of the two players as an enemy's target when he is on the other side, nearer than the target it has
   and within its reach (1 = taken).
   func_0020F690 (tu_0020A1F0, 0x230): MATCH, study 328 Part F (was 97.1%, with a pragma; none now). What did it: the
   position's address read back through its local (pos = *(QVec **)&pp), the first player's record from an inline that
   steps its own local, side first and the two distances set last. No edit outside the function but the inline below. */
/* a player's record: stepped in a local, so its address stays in a register of its own */
static inline T20AE *t20a_player(int i) {
    T20AE *p = (T20AE *)&D_004F5940;
    p += i;
    return p;
}
//@ func_0020F690 0x20F690
//== fix
int func_0020F690(T20AE *e) {
    u8 side = e->f10->f79;
    QVec *pp = &e->f14->f40;
    QVec *pos = *(QVec **)&pp;
    T20AE *t = e->f08;
    T20ABool has = t != NULL;
    f32 bd = 1.5625e10f;
    f32 d = bd;
    T20AE *best;
    T20AE *q;
    f32 d2;
    f32 r;
    f32 lim;
    if (has && ((t->fB8 & 0x200) || (e->fB8 & 0x2000))) {
        d = vu0Distance2XZ(pos, &t->f14->f90);
    }
    best = t20a_player(0);
    if (side != best->f10->f79) {
        bd = vu0Distance2XZ(pos, &best->f14->f90);
    }
    if (D_004E2F70[0] & 2) {
        q = &D_004F5940[1];
        if (side != q->f10->f79) {
            d2 = vu0Distance2XZ(pos, &q->f14->f90);
            if (d2 < bd) {
                bd = d2;
                best = q;
            }
        }
    }
    if (!(bd < d)) {
        return 0;
    }
    if (best->fB8 & 2) {
        return 0;
    }
    r = 10 - e->f7F;
    lim = 300.0f + 0.75f * (r * (r * r));
    if (!(bd <= lim * lim)) {
        return 0;
    }
    t20a_target(e, best);
    return 1;
}
