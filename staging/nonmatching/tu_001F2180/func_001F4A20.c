/* func_001F4A20 (0x1F4A20, 0x260, tu_001F2180) - PARKED, batch 151. 67.1% (53 bad, 149 / 147);
 * the pragma sweep changes nothing (67.1%).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001F2180.c --variants staging/nonmatching/tu_001F2180/func_001F4A20.c
 * Does unit u fight group k: 1 if (u fights, f7A == 2) one live member is u's target or,
 * for an officer u (flags & 0x20000) and a member with an officer entry (flags & 0x30),
 * one entry in u's battle-entry chain (e->f04) targets that member's entry; or if a live
 * fighting member targets u, or (u has an entry, flags & 0x30) one entry in an officer
 * member's chain targets u's entry. 0 otherwise.
 * Exact: control flow, both loops, the entry chains, the second loop's hoisted
 * `u->flags & 0x30` and u's entry. Left: the original hoists u->flags & 0x20000 (v1) and
 * u->f18 (a1) out of the first loop; ours loads them in the loop. With both as locals
 * before the loop (version `hoist`) the loads match but the colouring does not (g in t3,
 * not t0; the constant 1 in v0, not t5): 65.8%.
 * Tried without a change (5 runs): four declaration orders, the hoisted locals in both
 * orders and as int, the first loop over a T1F2U ** pointer (two spellings) or by moving g,
 * the inner chain test with the member's entry inline. */
//@ func_001F4A20 0x1f4a20
//== best
int func_001F4A20(T1F2U *u, int k) {
    T1F2Grp *g = T1F2_GRP(k);
    T1F2E *me;
        T1F2E *e;
        u32 i;
    if (u->f7A == 2) {
        for (i = 0; i < 13; i++) {
            T1F2U *v = g->u[i];
            if (v && t1f2_unit_ok(v)) {
                if (u->f18 == v) {
                    return 1;
                }
                if ((u->flags & 0x20000) && (v->flags & 0x30)) {
                    T1F2E *te = T1F2_E(v->f14);
                                        for (e = T1F2_E(u->f14); e; e = e->f04) {
                                            if (e->f08 == te) {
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
//== hoist
int func_001F4A20(T1F2U *u, int k) {
    T1F2Grp *g = T1F2_GRP(k);
    u32 i;
        T1F2E *e;
        T1F2E *me;
    if (u->f7A == 2) {
        u32 att = u->flags & 0x20000;
                T1F2U *t = u->f18;
        for (i = 0; i < 13; i++) {
            T1F2U *v = g->u[i];
            if (v && t1f2_unit_ok(v)) {
                if (t == v) {
                    return 1;
                }
                if (att && (v->flags & 0x30)) {
                    T1F2E *te = T1F2_E(v->f14);
                                        for (e = T1F2_E(u->f14); e; e = e->f04) {
                                            if (e->f08 == te) {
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
