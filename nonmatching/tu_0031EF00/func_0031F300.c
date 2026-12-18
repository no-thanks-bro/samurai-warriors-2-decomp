/* func_0031F300 - NON-MATCHING (batch 246): best 77.7% (40 bad of 172) against
 * src/tu_0031EF00.c as it is now (promoted in batch 245); diff class: register allocation of the character
 * pointer. The original loads c = e->f14 once into a1 (the second argument of the final
 * func_0031EF00 call) and copies it to a0 at the top (the first argument of func_001659F0);
 * the stage-word temporaries take a2 / a3. With a `Chara *c` local (version local_c, 49.7%)
 * the code is the original's instruction for instruction but c lands in v1 / a2 and every
 * call gets a `daddu a0, c`; without the local (best) e->f14 is reloaded at each use.
 * Exact: the goal points (u->f38 = 54090 / 22750, 59090 / 57750 or 60910 / 22250 by the
 * stage word D_004E2DDC and the cell row), the doubleword compare of the unit's point with
 * the goal (tef_same, the goal's address taken first), the VU0 part (vu0SubVector,
 * vu0DistanceXZ against SPR 0xC0 < 3.0f, vu0Normalize + vu0AddVector), and the second
 * stage-word read through D_004DEAB0.f4310 (types.h: a second symbol, so it is loaded again;
 * with D_004E2DC0[0] MWCC reuses the first load).
 * Tried (8 runs + the full pragma sweep, none better): c declared first / last / assigned
 * after the stage test; the stage word into a local first; u not a local; the stage test as
 * a ternary (both reads) or a switch; the unit's point picked by an inline.
 * Untried: c as a `Chara *const`; the stage test in an inline that takes c (so it lives in an
 * argument register); func_0031F300 with a second (unused) parameter.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0031EF00.c --variants nonmatching/tu_0031EF00/func_0031F300.c --diff
 */
extern f32 D_003772D0[];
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
static inline TefXZ *tef_pos(TefU *u)
{
    if (u->flags & 0x20000) {
        return &u->f30;
    }
    return &u->f28;
}
//@ func_0031F300 0x31F300
//== best
int func_0031F300(TefE *e) {
    TefU *u = e->f10;
    TefXZ *xz;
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
    if (u->flags & 0x20000) {
        xz = &u->f30;
    } else {
        xz = &u->f28;
    }
    if (!tef_same(xz, &u->f38)) {
        vu0SubVector(&d, &e->f20, &e->f14->f40);
        if (vu0DistanceXZ(&d, (void *)0x700000C0) < 3.0f) {
            func_001659F0(e->f14, &e->f20);
        } else {
            vu0Normalize(&d, &d);
            vu0AddVector(&d, &e->f14->f40, &d);
            func_001659F0(e->f14, &d);
        }
        func_0020D9B0(e, 0x30000000);
        e->fBC |= 0x100000;
        return 0;
    }
    func_0031EF00(e, e->f14, tef_dd2() == 5 ? D_003772D0[0] : D_003772D0[2]);
    return 1;
}
//== local_c
int func_0031F300(TefE *e) {
    TefU *u = e->f10;
    Chara *c = e->f14;
    TefXZ *xz;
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
    if (u->flags & 0x20000) {
        xz = &u->f30;
    } else {
        xz = &u->f28;
    }
    if (!tef_same(xz, &u->f38)) {
        vu0SubVector(&d, &e->f20, &c->f40);
        if (vu0DistanceXZ(&d, (void *)0x700000C0) < 3.0f) {
            func_001659F0(c, &e->f20);
        } else {
            vu0Normalize(&d, &d);
            vu0AddVector(&d, &c->f40, &d);
            func_001659F0(c, &d);
        }
        func_0020D9B0(e, 0x30000000);
        e->fBC |= 0x100000;
        return 0;
    }
    func_0031EF00(e, c, tef_dd2() == 5 ? D_003772D0[0] : D_003772D0[2]);
    return 1;
}
