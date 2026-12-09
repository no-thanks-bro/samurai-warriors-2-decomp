/* func_001F51C0 (0x1F51C0, 0x2C0, tu_001F2180) - PARKED, batch 151. 97.1% (6 bad, 175 / 175);
 * the pragma sweep's best is the plain form (rebuildconditionals off 94.9%).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001F2180.c --variants staging/nonmatching/tu_001F2180/func_001F51C0.c
 * The nearest enemy unit of u that it can attack: over all 0x184 units, a live free enemy
 * (not flags & 0x100000) that func_001F75A0(u, v) accepts; an officer (flags & 0x8000) or a
 * unit with an officer entry (flags & 0x30) is returned at once; else a unit in u's cell or
 * one func_001F9BB0 accepts, of u's own kind (flags & 0x20000 equal), the nearest by
 * func_0018C890 (start 1.5625e10 = 125000^2) wins.
 * Exact: everything but the colouring of two s registers. Left: r (the result) and i (the
 * counter) are swapped (orig r = s2, i = s4; ours r = s4, i = s2).
 * Tried without a change (7 runs): eight declaration orders (r first / last, i before r,
 * initialised or not), r = NULL right after the position copy (that fixed the schedule),
 * the copies as u64, the loop as i first / v first / v++ first / v = &unit[i] in the body,
 * m initialised at its declaration or before the loop. */
//@ func_001F51C0 0x1f51c0
//== best
T1F2U *func_001F51C0(T1F2U *u) {
    UnitCell a;
        UnitCell b;
        T1F2XZ p;
        T1F2XZ q;
        u8 side = u->f79;
        T1F2U *r;
        T1F2U *v;
        u32 i;
        f32 m;
    p = *T1F2_POS(u);
        r = NULL;
    a.x = (s32)p.x / 5000;
    a.z = (s32)p.z / 5000;
    m = 1.5625e10f;
    for (v = T1F2_UNIT, i = 0; i < 0x184; i++, v++) {
        if (t1f2_unit_ok(v) && side != v->f79 && !(v->flags & 0x100000) && t1f2_free(v) && func_001F75A0(u, v)) {
            if (v->flags & 0x8000) {
                return v;
            }
            if (v->flags & 0x30) {
                return v;
            }
            q = *T1F2_POS(v);
            b.x = (s32)q.x / 5000;
            b.z = (s32)q.z / 5000;
            if (a.w == b.w || func_001F9BB0((u8 *)&b, u)) {
                if ((u->flags & 0x20000) == (v->flags & 0x20000)) {
                    f32 d = func_0018C890(&p, &q);
                    if (d < m) {
                        m = d;
                        r = v;
                    }
                }
            }
        }
    }
    return r;
}
