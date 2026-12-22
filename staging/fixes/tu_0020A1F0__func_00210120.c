/* A follower takes its leader's place and heading: the leader's position goes to func_0020FE90 / func_0020FB30.
   func_00210120 (tu_0020A1F0, 0x100): MATCH, study 328 Part F (was 85.9%). What did it: func_0020F9B0 gets the leader's
   record, not e (the original leaves it in a0; the parked version had the wrong argument), and the heading's address
   comes from an inline that changes its own parameter. No edit outside the function but the inline below. */
/* a vector of a record by its offset: the parameter is changed, so the address is not folded into the load */
static inline QVec *t20a_vec(void *c, int o) {
    c = (u8 *)c + o;
    return c;
}
//@ func_00210120 0x210120
//== fix
int func_00210120(T20AE *e) {
    if (!(e->fB8 & 0xC5EC)) {
        T20AU *u = e->f10;
        if (!(u->flags & 0x4000000)) {
            if (u->f7A == 0 || u->f7A == 1 || (u->f7A == 2 && e->f7C == 3)) {
                QVec pos;
                T20AE *t = T20A_E(u->f14);
                Chara *c = t->f14;
                QVec *rot;
                vu0CopyVector(&pos, &t->f14->f90);
                rot = t20a_vec(c, 0x50); /* f50 */
                func_0020FE90(e, &pos, !(func_0020F9B0(t) != 0), rot->y);
                func_0020FB30(e, &pos);
                e->fBC |= 4;
                return 1;
            }
        }
    }
    return 0;
}
