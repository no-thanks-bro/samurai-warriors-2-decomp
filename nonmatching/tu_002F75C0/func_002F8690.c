/* func_002F8690 (0x2F8690, 0x290, tu_002F75C0) - PARKED, batch 163. 93.9% (13 bad, 163 / 163),
 * version q; the natural form a is 93.3% (18 bad). 8 runs (~60 versions).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_002F75C0.c --variants nonmatching/tu_002F75C0/func_002F8690.c
 * The officer's charge test (called by func_002F8970 for distance class 0 / 1): a percent
 * chance from the kind table D_00397FE0 (column 2 for unit-base record 0x22F, else column 3),
 * a target in front within 45 degrees (the t20a_wrap form of the angle, abs.s in place), a
 * clear line (func_001FC170), then a sound and the 0x10000 / 0x40000 flags for the whole
 * group (e and its f04 list).
 * Exact: everything from the has test on (pointer locals cp / tp, `r = &e->f14->f50`, the
 * character reloaded for the sound: `c = e->f14; func_002EADC0(c->f14E, ...)`).
 * Left: the row block's schedule. The original loads e->f7B first, computes k * 7 (sll / subu
 * into a1 / a3) before the magic division of `e->f68 - D_004C7850[0]` and keeps e->f68 in t0;
 * here e->f68 is in a1 and k * 7 comes after the mult (in q the f7B load comes after the f68
 * load). Tried: row as a local before / after the compare, the index in an int local, a
 * UBaseRec local for e->f68 or D_004C7850[0], a ternary, the table indexed in both arms,
 * `row += 2 / 3` (86.5%), the f7B load through a volatile pointer, `k *= 7`, D_00397FE0 as
 * const (needed by func_002F8FC0; no change here).
 * Lead: a different form of the record-index test (an inline shared with tu_0020ABD0.c's
 * f68 switches?) - the same block is in no other matched function of this unit. */
//@ func_002F8690 0x2F8690
//== 01_10_e_q_01_c
int func_002F8690(T2F7E *e) {
    QVec d;
    QVec *r;
    Chara *tc;
    Chara *c;
    QVec *tp;
    QVec *cp;
    f32 x;
    if (!(e->fB8 & 0x180)) {
        return 0;
    }
    {
        const u8 *row = (const u8 *)D_00397FE0;
        u32 n;
        row += e->f7B * 7;
        if (e->f68 - D_004C7850[0] == 0x22F) {
            n = row[2];
        } else {
            n = row[3];
        }
        if (!t2f7_chance(n)) {
            return 0;
        }
    }
    {
        T2F7Bool has = e->f08 != NULL;
        if (!has) {
            return 0;
        }
    }
    cp = &e->f14->f40;
    tp = &e->f08->f14->f40;
    vu0SubVector(&d, tp, cp);
    r = &e->f14->f50;
    x = vu0Micro30(d.x, d.z) - r->y;
    if (x > 3.1415927f) {
        x -= 6.2831855f;
    } else if (x < -3.1415927f) {
        x += 6.2831855f;
    }
    x = t2f7_fabs_m(x);
    if (!(x <= 0.7853982f)) {
        return 0;
    }
    if (!func_001FC170(cp, tp)) {
        return 0;
    }
    c = e->f14;
    func_002EADC0(c->f14E, (t2f7_rand() & 1) ? 0x14 : 0x15);
    for (; e != NULL; e = e->f04) {
        e->fBC |= 0x10000;
        func_0020D9B0(e, 0x40000);
        func_0020D9E0(e, 1);
        e->fBC &= ~1;
    }
    return 1;
}
//== 01_10_e_a_01_c
int func_002F8690(T2F7E *e) {
    QVec d;
    QVec *r;
    Chara *tc;
    Chara *c;
    QVec *tp;
    QVec *cp;
    f32 x;
    if (!(e->fB8 & 0x180)) {
        return 0;
    }
    {
        const u8 *row = D_00397FE0[e->f7B];
        u32 n;
        if (e->f68 - D_004C7850[0] == 0x22F) {
            n = row[2];
        } else {
            n = row[3];
        }
        if (!t2f7_chance(n)) {
            return 0;
        }
    }
    {
        T2F7Bool has = e->f08 != NULL;
        if (!has) {
            return 0;
        }
    }
    cp = &e->f14->f40;
    tp = &e->f08->f14->f40;
    vu0SubVector(&d, tp, cp);
    r = &e->f14->f50;
    x = vu0Micro30(d.x, d.z) - r->y;
    if (x > 3.1415927f) {
        x -= 6.2831855f;
    } else if (x < -3.1415927f) {
        x += 6.2831855f;
    }
    x = t2f7_fabs_m(x);
    if (!(x <= 0.7853982f)) {
        return 0;
    }
    if (!func_001FC170(cp, tp)) {
        return 0;
    }
    c = e->f14;
    func_002EADC0(c->f14E, (t2f7_rand() & 1) ? 0x14 : 0x15);
    for (; e != NULL; e = e->f04) {
        e->fBC |= 0x10000;
        func_0020D9B0(e, 0x40000);
        func_0020D9E0(e, 1);
        e->fBC &= ~1;
    }
    return 1;
}
