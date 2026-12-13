/* func_001C2770 (tu_001BF8E0, 0x1C2770, 0xAE4) - PARKED (batch 201): `regs` 6 bad of 697
 * (99.1%), `shape` 10 bad (98.6%); 12 runs (a gen_variants template).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001BF8E0.c --variants nonmatching/tu_001BF8E0/func_001C2770.c --diff
 * Makes unit u from the W record w and the unit-base record id (sc_ubase.h D_004C7850): links,
 * flags (f, with the w->f0C bits when f & 8), the record and its original, the direction from
 * the angle table wrapped into -pi..pi, speed, life / troops / attack / defence from the record
 * (func_001F45D0 / func_001F46B0) clamped, the move kind by id or w->f11, the cells of w's x / z
 * (or of the free cell func_0021E060 gives when flags & 0x2000), func_001F63F0 / func_001F4010.
 * Exact in both: the f0C switch written case 0 .. 4 with fall-through (MWCC tests 4 first), the
 * two `w->f17 != 0` tests as a materialised T1BFBool, D_004E2F70 and D_004C7850 read through
 * sized views `(*(u32 (*)[1])D_004E2F70)[0]` / `(*(UBaseRec *(*)[1])D_004C7850)[0]` (the
 * original reloads them after the stores through u; the incomplete arrays are never killed -
 * guide "What forces a reload"), `int kind` (passed to func_001F8190 unmasked), `u8 c` set from
 * w->f0C before the switch, the wrap as an inline with returns and `6.2831855f + a` (t1bf_wrap2:
 * the add's operand order), the troops' term through a block local `s16 t`, the cells through
 * `.w`, switches for the 3 / 4 tests and the id-0xD/0x1A/0x1B test.
 * Left: (1) `shape` has the original's n block (an `int e = 0x184` in both arms of the f & 8 test,
 * stored after: the `b L; addiu v0, 0x184` of the inner join), but side and n swap s-registers
 * (orig side s1, n s6; ours s6 / s1) - no declaration order or definition form tried moved them
 * (24 orders, side / n declared or defined first, n = 0 at the top). `regs` has the registers
 * right with `(fl & 8) && D_004E2DC8[0] != 0 ? 0 : r->f1E` as one if, but not the block.
 * (2) the `b .+1` before the `2pi + a` add (the original lays out an empty block after it; a
 * three-return inline `if (pi < a) return a - 2pi; if (-pi < a) return a; return 2pi + a;`
 * gives the b but moves other code: 10 bad).
 */
//@ func_001C2770 0x1C2770
static inline f32 t1bf_wrap2(f32 a) {
    if (3.1415927f < a) {
        return a - 6.2831855f;
    }
    if (!(-3.1415927f < a)) {
        return 6.2831855f + a;
    }
    return a;
}
//== regs
void func_001C2770(T1BFW *w, T1BFU *u, int id, u32 f) {
    UnitCell cell;
    UnitCell cell2;
    T1BFXZ pos;
    int kind = w->f08;
    u8 side = w->f16;
    T1BFRec *r;
    u8 c;
    u8 st;
    int n;
    s16 hp;
    f32 sc;
    f32 a;
    s16 v;
    u8 *p;
    f32 x;
    f32 z;
    u32 k;
    f |= 1;
    if (f & 8) {
        u->f00 = NULL;
        w->f14 = u - T1BF_U(0);
        c = w->f0C;        switch (w->f0C) {
        case 0:
            f |= 0x200;
        case 1:
        case 2:
        case 3:
            f |= 0x400;
        case 4:
            f |= 0x800;
            break;
        default:
            f |= 0x1000;
            break;
        }
        if (w->f0C == 0 && side != 0) {
            st = 3;
        } else {
            st = 0;
        }
    } else {
        T1BFBool tmp = w->f17 != 0;
        if (tmp) {
            u->f00 = NULL;
        } else {
            u->f00 = T1BF_U(w->f14);
        }
        c = 6;
        st = 0;
    }
    r = (T1BFRec *)&(*(UBaseRec *(*)[1])D_004C7850)[0][id];
    u->f84 = 0;
    u->flags = 0;
    u->flags |= f;
    u->f7C = c;
    u->f7E = st;
    u->f08 = r;
    u->f0C = (T1BFRec *)&(*(UBaseRec *(*)[1])D_004C7850)[0][r->f20];
    {
        T1BFBool tmp = w->f17 != 0;
        if (tmp) {
            u->f04 = NULL;
        } else {
            u->f04 = w;
        }
    }
    u->f18 = NULL;
    u->f84 |= 0x10;
    u->f1C = NULL;
    u->f84 |= 0x10;
    if ((*(u32 (*)[1])D_004E2F70)[0] & 8) {
        k = ((u8 *)w - D_004C7950[0]) / 32;
        if (k < 27) {
            u->f18 = T1BF_U(0);
            u->f84 |= 0x10;
            u->f1C = T1BF_U(0);
            u->f84 |= 0x10;
        } else if (k >= 27 && k < 54) {
            u->f18 = (T1BFU *)D_004E5C68;
            u->f84 |= 0x10;
            u->f1C = (T1BFU *)D_004E5C68;
            u->f84 |= 0x10;
        }
    }
    a = D_003772B0[w->f0E];
    u->f20 = t1bf_wrap2(a);
    u->f24 = t1bf_fmax(t1bf_fmin(10.0f, 20.0f), 1.0f);
    u->f10 = 0x70;
    u->f14 = 0x8F;
    if (((*(u32 (*)[1])D_004E2F70)[0] & 8) && D_004E2DC8[0] != 0) {
        n = 0;
    } else {
        n = r->f1E;
    }
    u->f4A = 0x184;
    if (u->flags & 0x1B0) {
        u->f74 = 0;
    } else {
        u->f74 = T1BF_MIN((u8)n, 9);
    }
    if (u->flags & 0x1B0) {
        sc = 1.0f;
    } else {
        sc = func_001F45D0(u, 1);
    }
    hp = func_001F46B0(u, 1);
    u->f4C = T1BF_MAX(T1BF_MIN(hp, 1000), 0);
    u->f4E = T1BF_MAX((s16)T1BF_MIN(hp, u->f4C), 0);
    {
        s16 t = func_001F46B0(u, 0);
        v = hp + t * n;
    }
    u->f50 = T1BF_MAX(T1BF_MIN(v, 10000), 0);
    u->f52 = T1BF_MAX((s16)T1BF_MIN(v, u->f50), 0);
    v = sc * r->f10;
    u->f54 = T1BF_MAX(T1BF_MIN(v, 1000), 1);
    v = sc * r->f12;
    u->f56 = T1BF_MAX(T1BF_MIN(v, 1000), 1);
    u->f5C = 1.0f;
    u->f58 = 1.0f;
    u->f60 = 0;
    u->f64 = 0;
    u->f68 = 0;
    u->f6C = D_004E2FAC[0];
    u->f78 = kind;
    u->f79 = side;
    u->f7A = 0;
    if (id == 0x1E4 || id == 0x1E6) {
        u->f7B = 5;
    } else if (id == 0x1E2) {
        u->f7B = 4;
        u->f38 = *T1BF_POS(u);
        u->f84 |= 0x10;
    } else {
        c = w->f11;
        u->f7B = c;
        switch (c) {
        case 3:
        case 4:
            u->f38 = *T1BF_POS(u);
            u->f84 |= 0x10;
            break;
        }
    }
    switch (r->f09) {
    case 0x7D:
        c = 2;
        break;
    case 0x7E:
        c = 3;
        break;
    default:
        c = (u->flags & 0x81800) ? 4 : 1;
        break;
    }
    u->f7D = c;
    if ((*(u32 (*)[1])D_004E2F70)[0] & 4) {
        c = D_004E2FBB[side];
    } else if ((*(u32 (*)[1])D_004E2F70)[0] & 8) {
        c = t1bf_rand() % 10;
    } else {
        c = func_001F8190(kind);
    }
    u->f7F = c;
    x = 100.0f * w->f02;
    z = 100.0f * w->f04;
    pos.x = x;
    pos.z = z;
    cell.x = (int)x / 5000;
    cell.z = (int)z / 5000;
    cell2.x = (int)x / 1000;
    cell2.z = (int)z / 1000;
    if (u->flags & 0x2000) {
        p = func_0021E060((u8 *)&cell);
        if (p != NULL) {
            x = (int)p[2] * 1000.0f + 500.0f;
            z = (int)p[3] * 1000.0f + 500.0f;
    pos.x = x;
    pos.z = z;
    cell.x = (int)x / 5000;
    cell.z = (int)z / 5000;
    cell2.x = (int)x / 1000;
    cell2.z = (int)z / 1000;
        }
    }
    u->f28 = pos;
    u->f30 = pos;
    u->f40.w = cell.w;
    u->f42.x = 0;
    u->f42.z = 0;
    u->f46.w = cell2.w;
    switch (u->f7B) {
    case 3:
    case 4:
        u->f38 = pos;
        u->f84 |= 0x10;
        u->f44.w = cell.w;
        u->f48.w = cell2.w;
        u->f84 |= 0x100000;
        break;
    default:
        u->f38.x = 0;
        u->f38.z = 0;
        u->f84 |= 0x10;
        u->f44.x = 0;
        u->f44.z = 0;
        u->f48.x = 0;
        u->f48.z = 0;
        break;
    }
    switch (r - (T1BFRec *)(*(UBaseRec *(*)[1])D_004C7850)[0]) {
    case 0xD:
    case 0x1A:
    case 0x1B:
        u->f70 = 1;
        break;
    default:
        u->f70 = 0;
        break;
    }
    if (u->flags & 0x400000) {
        func_001F63F0(u);
    }
    func_001F4010(u);
}
//== shape
void func_001C2770(T1BFW *w, T1BFU *u, int id, u32 f) {
    UnitCell cell;
    UnitCell cell2;
    T1BFXZ pos;
    int kind = w->f08;
    u8 side = w->f16;
    T1BFRec *r;
    s16 hp;
    int n;
    u8 c;
    u8 st;
    f32 sc;
    f32 a;
    s16 v;
    u8 *p;
    f32 x;
    f32 z;
    u32 k;
    f |= 1;
    if (f & 8) {
        u->f00 = NULL;
        w->f14 = u - T1BF_U(0);
        c = w->f0C;        switch (w->f0C) {
        case 0:
            f |= 0x200;
        case 1:
        case 2:
        case 3:
            f |= 0x400;
        case 4:
            f |= 0x800;
            break;
        default:
            f |= 0x1000;
            break;
        }
        if (w->f0C == 0 && side != 0) {
            st = 3;
        } else {
            st = 0;
        }
    } else {
        T1BFBool tmp = w->f17 != 0;
        if (tmp) {
            u->f00 = NULL;
        } else {
            u->f00 = T1BF_U(w->f14);
        }
        c = 6;
        st = 0;
    }
    r = (T1BFRec *)&(*(UBaseRec *(*)[1])D_004C7850)[0][id];
    u->f84 = 0;
    u->flags = 0;
    u->flags |= f;
    u->f7C = c;
    u->f7E = st;
    u->f08 = r;
    u->f0C = (T1BFRec *)&(*(UBaseRec *(*)[1])D_004C7850)[0][r->f20];
    {
        T1BFBool tmp = w->f17 != 0;
        if (tmp) {
            u->f04 = NULL;
        } else {
            u->f04 = w;
        }
    }
    u->f18 = NULL;
    u->f84 |= 0x10;
    u->f1C = NULL;
    u->f84 |= 0x10;
    if ((*(u32 (*)[1])D_004E2F70)[0] & 8) {
        k = ((u8 *)w - D_004C7950[0]) / 32;
        if (k < 27) {
            u->f18 = T1BF_U(0);
            u->f84 |= 0x10;
            u->f1C = T1BF_U(0);
            u->f84 |= 0x10;
        } else if (k >= 27 && k < 54) {
            u->f18 = (T1BFU *)D_004E5C68;
            u->f84 |= 0x10;
            u->f1C = (T1BFU *)D_004E5C68;
            u->f84 |= 0x10;
        }
    }
    a = D_003772B0[w->f0E];
    u->f20 = t1bf_wrap2(a);
    u->f24 = t1bf_fmax(t1bf_fmin(10.0f, 20.0f), 1.0f);
    u->f10 = 0x70;
    u->f14 = 0x8F;
    {
        int e;
        if ((*(u32 (*)[1])D_004E2F70)[0] & 8) {
            if (D_004E2DC8[0] == 0) {
                n = r->f1E;
            } else {
                n = 0;
            }
            e = 0x184;
        } else {
            n = r->f1E;
            e = 0x184;
        }
        u->f4A = e;
    }
    if (u->flags & 0x1B0) {
        u->f74 = 0;
    } else {
        u->f74 = T1BF_MIN((u8)n, 9);
    }
    if (u->flags & 0x1B0) {
        sc = 1.0f;
    } else {
        sc = func_001F45D0(u, 1);
    }
    hp = func_001F46B0(u, 1);
    u->f4C = T1BF_MAX(T1BF_MIN(hp, 1000), 0);
    u->f4E = T1BF_MAX((s16)T1BF_MIN(hp, u->f4C), 0);
    {
        s16 t = func_001F46B0(u, 0);
        v = hp + t * n;
    }
    u->f50 = T1BF_MAX(T1BF_MIN(v, 10000), 0);
    u->f52 = T1BF_MAX((s16)T1BF_MIN(v, u->f50), 0);
    v = sc * r->f10;
    u->f54 = T1BF_MAX(T1BF_MIN(v, 1000), 1);
    v = sc * r->f12;
    u->f56 = T1BF_MAX(T1BF_MIN(v, 1000), 1);
    u->f5C = 1.0f;
    u->f58 = 1.0f;
    u->f60 = 0;
    u->f64 = 0;
    u->f68 = 0;
    u->f6C = D_004E2FAC[0];
    u->f78 = kind;
    u->f79 = side;
    u->f7A = 0;
    if (id == 0x1E4 || id == 0x1E6) {
        u->f7B = 5;
    } else if (id == 0x1E2) {
        u->f7B = 4;
        u->f38 = *T1BF_POS(u);
        u->f84 |= 0x10;
    } else {
        c = w->f11;
        u->f7B = c;
        switch (c) {
        case 3:
        case 4:
            u->f38 = *T1BF_POS(u);
            u->f84 |= 0x10;
            break;
        }
    }
    switch (r->f09) {
    case 0x7D:
        c = 2;
        break;
    case 0x7E:
        c = 3;
        break;
    default:
        c = (u->flags & 0x81800) ? 4 : 1;
        break;
    }
    u->f7D = c;
    if ((*(u32 (*)[1])D_004E2F70)[0] & 4) {
        c = D_004E2FBB[side];
    } else if ((*(u32 (*)[1])D_004E2F70)[0] & 8) {
        c = t1bf_rand() % 10;
    } else {
        c = func_001F8190(kind);
    }
    u->f7F = c;
    x = 100.0f * w->f02;
    z = 100.0f * w->f04;
    pos.x = x;
    pos.z = z;
    cell.x = (int)x / 5000;
    cell.z = (int)z / 5000;
    cell2.x = (int)x / 1000;
    cell2.z = (int)z / 1000;
    if (u->flags & 0x2000) {
        p = func_0021E060((u8 *)&cell);
        if (p != NULL) {
            x = (int)p[2] * 1000.0f + 500.0f;
            z = (int)p[3] * 1000.0f + 500.0f;
    pos.x = x;
    pos.z = z;
    cell.x = (int)x / 5000;
    cell.z = (int)z / 5000;
    cell2.x = (int)x / 1000;
    cell2.z = (int)z / 1000;
        }
    }
    u->f28 = pos;
    u->f30 = pos;
    u->f40.w = cell.w;
    u->f42.x = 0;
    u->f42.z = 0;
    u->f46.w = cell2.w;
    switch (u->f7B) {
    case 3:
    case 4:
        u->f38 = pos;
        u->f84 |= 0x10;
        u->f44.w = cell.w;
        u->f48.w = cell2.w;
        u->f84 |= 0x100000;
        break;
    default:
        u->f38.x = 0;
        u->f38.z = 0;
        u->f84 |= 0x10;
        u->f44.x = 0;
        u->f44.z = 0;
        u->f48.x = 0;
        u->f48.z = 0;
        break;
    }
    switch (r - (T1BFRec *)(*(UBaseRec *(*)[1])D_004C7850)[0]) {
    case 0xD:
    case 0x1A:
    case 0x1B:
        u->f70 = 1;
        break;
    default:
        u->f70 = 0;
        break;
    }
    if (u->flags & 0x400000) {
        func_001F63F0(u);
    }
    func_001F4010(u);
}
