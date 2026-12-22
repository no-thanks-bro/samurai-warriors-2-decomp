/* What it is: does unit u fight group k - 1 if u fights a live member (or, for an officer, one entry of its chain targets the member's entry), or a live fighting member fights u the same way.
 *
 * func_001F4A20 (0x1F4A20, 0x260, tu_001F2180) - MATCH (149/149), study 334 Part L. Was 67.1%.
 *  - one entry variable (me) for both loops: the member's entry in the first, u's in the second (the original has both in t1);
 *  - u->f18 and the officer flag as locals before the first loop, in this order;
 *  - i declared first, then me, then g.
 * Edits outside the function: none. The unit's head comment ("48 C, func_001F4A20 parked") is stale once it is in.
 */
//@ func_001F4A20 0x1f4a20
//== fix
int func_001F4A20(T1F2U *u, int k) {
    u32 i;
    T1F2E *me;
    T1F2Grp *g = T1F2_GRP(k);
    T1F2E *e;
    if (u->f7A == 2) {
        T1F2U *t = u->f18;
        u32 att = u->flags & 0x20000;
        for (i = 0; i < 13; i++) {
            T1F2U *v = g->u[i];
            if (v && t1f2_unit_ok(v)) {
                if (t == v) {
                    return 1;
                }
                if (att && (v->flags & 0x30)) {
                    me = T1F2_E(v->f14);
                    for (e = T1F2_E(u->f14); e; e = e->f04) {
                        if (e->f08 == me) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    if (u->flags & 0x30) {
        me = T1F2_E(u->f14);
    }
    for (i = 0; i < 13; i++) {
        T1F2U *v = g->u[i];
        if (v && t1f2_unit_ok(v) && v->f7A == 2) {
            if (v->f18 == u) {
                return 1;
            }
            if ((u->flags & 0x30) && (v->flags & 0x20000)) {
                for (e = T1F2_E(v->f14); e; e = e->f04) {
                    if (e->f08 == me) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
