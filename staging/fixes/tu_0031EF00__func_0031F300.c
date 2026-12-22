/* Sends a battle object toward its unit's goal point; returns 1 once it stands there.
   func_0031F300 (tu_0031EF00, 0x31F300, 0x2B0) - MATCH, study 314 Part E (was parked at 77.7%).
   Matched with: the character pointer in two locals, c and its copy o (o for the calls and the
   sum in the walking arm, c for the difference and the last call: the original's a1 and a0); the
   goal's address in a local of its own, taken before the choice of the unit's point; one of the
   two stage-word reads through D_004DEAB0.f4310 (which one does not matter).
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0031EF00__func_0031F300.c */
static inline int tef_dd2(void)
{
    if (D_004DEAB0.f4310 != 2) {
        return D_004E2DDC[0];
    }
    return D_004E2DDC[D_004E2FA8[0] % 5];
}
static inline int tef_same(TefXZ *a, TefXZ *b)
{
    return a->w == b->w;
}
//@ func_0031F300 0x31F300
//== fix
int func_0031F300(TefE *e) {
    TefU *u = e->f10;
    Chara *c = e->f14;
    Chara *o = c;
    TefXZ *xz;
    TefXZ *g;
    QVec d;
    if (tef_dd() == 5) {
        if (u->f40.z < 8) {
            u->f38.p.x = 54090.0f;
            u->f38.p.z = 22750.0f;
            u->f84 |= 0x10;
        } else {
            u->f38.p.x = 59090.0f;
            u->f38.p.z = 57750.0f;
            u->f84 |= 0x10;
        }
    } else {
        u->f38.p.x = 60910.0f;
        u->f38.p.z = 22250.0f;
        u->f84 |= 0x10;
    }
    g = &u->f38;
    if (u->flags & 0x20000) {
        xz = &u->f30;
    } else {
        xz = &u->f28;
    }
    if (!tef_same(xz, g)) {
        vu0SubVector(&d, &e->f20, &c->f40);
        if (vu0DistanceXZ(&d, (void *)0x700000C0) < 3.0f) {
            func_001659F0(o, &e->f20);
        } else {
            vu0Normalize(&d, &d);
            vu0AddVector(&d, &o->f40, &d);
            func_001659F0(o, &d);
        }
        func_0020D9B0(e, 0x30000000);
        e->fBC |= 0x100000;
        return 0;
    }
    func_0031EF00(e, c, tef_dd2() == 5 ? D_003772D0[0] : D_003772D0[2]);
    return 1;
}
