/* func_0022DAF0 - NON-MATCHING: best 74.6% since batch 233 (543 bad, compiled 1702 of 1714 insns): spo_seen's
 * store with a no-op `(s32)id` (guide §6 "A no-op cast stops the reuse") recomputes the address and
 * mask as the original does - 39 of the 51 missing instructions back; the rest below is batch 113's.
 * Batch 113: 516 bad, compiled 1663 of 1714 insns (74.4%), structure + scheduling.
 * The update (state table 0x374588): W.f0C steps the page transitions (jump table 0x37BFA0,
 * cases laid out 7 5 0 3 4 2 6, `default:` holds the page switch), W.f00 the page (0x37BFC0,
 * cases 0 3 2 4 5 6 1 7 8, 9 empty), W.f10 the save / pay dialog of page 8 (0x37BFF0).
 * What matches: the head (pads, u = 5 / 0 / 1), the whole f0C switch, the page cases 0 4 5 6 1
 * (same sizes), the jump tables. The 51 missing instructions are all in page 3 (40) and 2 (13):
 * - the seen-bit inline: the original recomputes `D_004E188E[id >> 3]` and `(u8)(1 << (id % 8))`
 *   for the store (13 insns per use); every form here (plain, `1U <<` test, a test inline and / or
 *   a store inline with their own parameter) let MWCC reuse the test's address and mask;
 * - after `it = <the slot>` (the 0x13-byte struct copy onto the stack) the original reloads
 *   `SPOGS->pl[W.p].chara` and recomputes the slot address for the next copy (keeps only W.p and
 *   f848 * 0x13); ours keeps the whole address (15 insns).
 * Also tried: the declaration order of trig / rep / a / pl (no effect), the order of the four
 * pointer assignments at the top (sel last gives the original's s0 pl / s1 a / s2 trig), an
 * inline for the 1-or-8 busy test of f0C case 6 (`spo_busy`, materialised 0 / 1 - matches),
 * u8 vs int parameter for it. 7 runs.
 * Needs: src/StatePostBattle.c's SpoChara.r[8] (batch 113, the items carried at 0x2C).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/StatePostBattle.c --variants nonmatching/StatePostBattle/func_0022DAF0.c --short
 */

//@ func_0022DAF0 0x22daf0
//== best
void func_0022BEA0(int p, SpoB *b);
void func_002C5E50(void);
void func_002C5250(SpoC *c, int p);
void func_002C68A0(SpoD *d, int p);
void func_002C9C30(void);
void func_002C81F0(void);
void func_0031FE60(int k);
extern u8 D_005C50D0[];
extern u8 D_004E188E[];
extern u8 D_004E584B[];
extern u8 D_005EC594[];
extern u8 D_005EC596[];
extern int D_005EC598[];
extern int D_005EC59C[];

/* 1 when item id was seen */
static inline int spo_isseen(int id)
{
    return D_004E188E[id >> 3] & (u8)(1 << (id % 8));
}

/* set the seen bit of item id */
static inline void spo_mark(int id)
{
    D_004E188E[id >> 3] |= (u8)(1 << (id % 8));
}

/* mark item id as seen (the bit array D_004E188E) */
static inline void spo_seen(int id)
{
    if (!(D_004E188E[id >> 3] & (u8)(1 << (id % 8)))) {
        D_004E188E[(s32)id >> 3] |= (u8)(1 << ((s32)id % 8));   /* batch 233: the no-op cast */
    }
}

/* the message box: buf from message k */
#define SPO_MSG(buf, k) \
    func_00120820(buf, D_00388EC0[k]); \
    func_001BF220(); \
    func_001B5390(1, buf, 1); \
    func_001B6640(1)

#define SPO_SE(k) func_00244890(k, 0, 0x2CDC, 0x2CDC, 0x1000)

/* the floor price index of the current floor */
static inline int spo_floor(void)
{
    int f = D_004E2FA8[0] / 10;
    if (f > 5) {
        f = 5;
    }
    return f;
}

/* 1 while the flag byte is 1 or 8 (a materialised 0 / 1, then the branch) */
static inline int spo_busy(u8 x)
{
    if (x == 1 || x == 8) {
        return 1;
    }
    return 0;
}

/* the update (state table 0x374588): W.f0C steps the page transitions, W.f00 the page */
int func_0022DAF0(void)
{
    u8 buf[0x100];
    SpoItem it;
    int k;
    int trig;
    int rep;
    SpoB *b;
    SpoA *a;
    SpoPl *pl;
    u8 *sel;
    int u;
    int s;

    b = &W.b[W.p];
    pl = &W.pl[W.p];
    a = &W.a[W.p];
    sel = W.f844;
    u = 5;
    if (W.p == 0) {
        k = 0;
    } else if (W.p == 1) {
        k = 4;
    }
    rep = padn_rep(k);
    trig = padn_trig(k);
    if (D_004E5723[0]) {
        u = 0;
    } else if (D_004E584B[0]) {
        u = 1;
    }
    W.f30++;
    switch (W.f0C) {
    case 7:
        W.f0C = 5;
        return 1;
    case 5:
        if (!ready_4E5BCE()) {
            func_0022CC80();
            W.f0C = 0;
        }
        return 1;
    case 0:
        if (D_005C50DC[0] == 0) {
            W.f0C = 1;
        } else if (W.f854 != 0 && (trig & 0x40)) {
            W.f854 = 0;
            if (W.f00 == 0) {
                SPO_SE(2);
                if (D_004E2DC0[0] == 2) {
                    func_002C5E50();
                } else {
                    func_002C5250(&W.c[W.p], W.p);
                }
            } else if (W.f00 == 1) {
                SPO_SE(2);
                func_002C68A0(&W.d[W.p], W.p);
            }
        }
        if (W.f00 == 6 && (trig & 0x40) && D_005C50DC[0] != 0) {
            func_002C9C30();
            SPO_SE(2);
            W.f0C = 1;
        }
        return 1;
    case 3:
        if (D_005C50DC[0] == 0) {
            W.f0C = 1;
        }
        return 1;
    case 4:
        if (D_005C50DC[0] == 0) {
            if (W.f04 == 1) {
                func_002C2160(5);
            }
            W.f0C = 3;
        }
        return 1;
    case 2:
        if (D_005C50DC[0] == 0) {
            if (W.f34 != 0) {
                W.f34--;
            } else {
                func_001BF590(0, 6, 8);
                W.f0C = 6;
            }
        }
        return 1;
    case 6:
        if (spo_busy(D_004E5723[0])) {
            return 1;
        }
        if (spo_busy(D_004E584B[0])) {
            return 1;
        }
        if (!ready_4E5BCE()) {
            func_0022C6A0();
            W.f0C = 5;
            func_001BF590(1, 6, 8);
        }
        return 1;
    default:
        switch (W.f00) {
        case 0:
            if (trig & 0x40) {
                func_0022BEA0(W.p, b);
                func_0022BE00(W.p, &W.b[W.p]);
                func_0022C3E0(1);
                SPO_SE(1);
            }
            return 1;
        case 3:
            s = u == 5 ? 0 : E3090(u).f120;
            if (u == 1) {
                if (s == 4) {
                    SpoAEnt *e = &a->e[W.f846];
                    SPOGS->chara[SPOGS->pl[W.p].chara].r[W.f848] = e->it;
                    spo_seen(e->it.id);
                    func_00311E40((T310Pl *)&W.pl[W.p], SPOGS->pl[W.p].chara);
                    func_002C2160(6);
                    W.f00 = 2;
                    D_005C50D0[0] = W.f847;
                    if (W.f846 < a->n - 1) {
                        W.f846++;
                        W.f0C = 4;
                        W.f849 = 0;
                        D_005EC598[0] = 1;
                        D_005EC594[0] = D_005EC596[0];
                        D_005EC59C[0] = 0;
                    } else {
                        W.f00 = 4;
                        W.f849 = 0xFF;
                    }
                }
                return 1;
            }
            if (trig & 0x40) {
                it = SPOGS->chara[SPOGS->pl[W.p].chara].r[W.f848];
                if ((u8)(it.id % 4) >= 3) {
                    SPO_MSG(buf, 0x96);
                    SPO_SE(4);
                    return 1;
                } else {
                    SpoAEnt *e = &a->e[W.f846];
                    SPOGS->chara[SPOGS->pl[W.p].chara].r[W.f848] = e->it;
                    spo_seen(e->it.id);
                    func_00311E40((T310Pl *)&W.pl[W.p], SPOGS->pl[W.p].chara);
                    func_002C2160(6);
                    W.f00 = 2;
                    D_005C50D0[0] = W.f847;
                    if (W.f846 < a->n - 1) {
                        W.f846++;
                        W.f0C = 4;
                        W.f849 = 0;
                        D_005EC594[0] = D_005EC596[0];
                        D_005EC598[0] = 1;
                        D_005EC59C[0] = 0;
                        SPO_SE(1);
                    } else {
                        W.f00 = 4;
                        W.f849 = 0xFF;
                        D_005EC594[0] = D_005EC596[0];
                        D_005EC598[0] = 0;
                        D_005EC59C[0] = 1;
                        SPO_SE(1);
                    }
                }
            } else if (trig & 0x10) {
                D_005EC594[0] = D_005EC596[0];
                D_005EC598[0] = 1;
                D_005EC59C[0] = 0;
                W.f00 = 2;
                W.f849 = 0;
                SPO_SE(2);
            } else if (rep & 0x1000) {
                if (W.f848 > 0) {
                    W.f848--;
                    SPO_SE(0);
                    if (W.f847 > 0) {
                        W.f847--;
                    }
                }
            } else if ((rep & 0x4000) && W.f848 < 7) {
                W.f848++;
                SPO_SE(0);
                if (W.f847 < 3) {
                    W.f847++;
                }
            }
            break;
        case 2:
            s = u == 5 ? 0 : E3090(u).f120;
            if (u == 1) {
                if (s == 4) {
                    func_002C2160(8);
                    if (W.f846 < a->n - 1) {
                        W.f0C = 4;
                        W.f846++;
                        W.f849 = 0;
                    } else {
                        W.f00 = 4;
                        W.f849 = 0xFF;
                    }
                }
                return 1;
            }
            if (trig & 0x40) {
                if (W.f849 == 0) {
                    if (pl->n >= 8) {
                        W.f00 = 3;
                        D_005EC598[0] = 0;
                        D_005EC594[0] = D_005EC596[0];
                        D_005EC59C[0] = 1;
                        SPO_SE(1);
                    } else {
                        SpoAEnt *e = &a->e[W.f846];
                        SPOGS->chara[SPOGS->pl[W.p].chara].r[pl->n] = e->it;
                        spo_seen(e->it.id);
                        func_00311E40((T310Pl *)&W.pl[W.p], SPOGS->pl[W.p].chara);
                        W.f848 = pl->n - 1;
                        W.f847 = SPO_MIN(pl->n - 1, 3);
                        D_005C50D0[0] = SPO_MIN(pl->n - 1, 3);
                        func_002C2160(7);
                        if (W.f846 < a->n - 1) {
                            W.f0C = 4;
                            W.f846++;
                            W.f849 = 0;
                            SPO_SE(1);
                        } else {
                            W.f00 = 4;
                            W.f849 = 0xFF;
                            SPO_SE(1);
                            D_005EC594[0] = D_005EC596[0];
                            D_005EC598[0] = 0;
                            D_005EC59C[0] = 1;
                        }
                    }
                } else if ((u8)(a->e[W.f846].it.id % 4) >= 3) {
                    SPO_MSG(buf, 0x96);
                    SPO_SE(4);
                    return 1;
                } else {
                    func_002C2160(8);
                    if (W.f846 < a->n - 1) {
                        W.f0C = 4;
                        W.f846++;
                        W.f849 = 0;
                    } else {
                        W.f00 = 4;
                        W.f849 = 0xFF;
                    }
                    SPO_SE(1);
                }
            } else if (!(trig & 0x10)) {
                if (rep & 0x1000) {
                    W.f849 = (W.f849 + 1) % 2;
                    SPO_SE(0);
                } else if (rep & 0x4000) {
                    SPO_SE(0);
                    W.f849 = (W.f849 + 1) % 2;
                }
            }
            break;
        case 4:
            if (trig & 0x40) {
                func_0022C3E0(2);
                SPO_SE(1);
            }
            break;
        case 5:
            if (u == 0) {
                return 0;
            }
            if (trig & 0x40) {
                SPO_SE(1);
                func_0022C3E0(3);
            }
            break;
        case 6:
            if (trig & 0x40) {
                if (D_005C50DC[0]) {
                    func_002C9C30();
                    SPO_SE(2);
                } else {
                    int r = b->n - sel[1];
                    if (r == 0) {
                        func_0022C3E0(4);
                        SPO_SE(1);
                    } else if (r == 1) {
                        sel[0] = 1;
                        sel[1] = sel[1] + 1;
                        func_002C81F0();
                        func_002C8960();
                        SPO_SE(1);
                    } else if (r >= 2) {
                        sel[0] = 2;
                        sel[1] = sel[1] + 2;
                        func_002C81F0();
                        func_002C8960();
                        SPO_SE(1);
                    }
                }
            }
            break;
        case 1:
            if (trig & 0x40) {
                if ((D_004E2F70[0] & 2) && W.p == 0) {
                    func_0022C3E0(0);
                } else {
                    func_0022C3E0(5);
                }
                SPO_SE(1);
            }
            break;
        case 7:
            switch (W.f14) {
            case 0:
                s = u == 5 ? 0 : E3090(u).f120;
                if (u == 1) {
                    if (s == 4) {
                        func_0031FD10();
                        W.f14 = 1;
                    } else if (s == 5) {
                        func_0022C3E0(6);
                    }
                }
                break;
            case 1:
                switch (func_00322ED0()) {
                case 0:
                    break;
                case 1:
                    func_0031FDF0();
                    func_0022C3E0(6);
                    break;
                case 2:
                    func_0031FDF0();
                    func_00352660();
                    SPO_MSG(buf, 0x7E);
                    W.f14 = 0;
                    break;
                }
                break;
            case 2:
                s = u == 5 ? 0 : E3090(u).f120;
                if (u == 1) {
                    if (s == 4) {
                        func_0022C3E0(6);
                    } else if (s == 5) {
                        func_0031FD10();
                        W.f14 = 1;
                    }
                }
                break;
            }
            break;
        case 8:
            switch (W.f10) {
            case 0:
                if (u == 0) {
                    return 0;
                }
                func_00352660();
                SPO_MSG(buf, 0x97);
                W.f10 = 4;
                break;
            case 1:
                s = u == 5 ? 0 : E3090(u).f120;
                if (u == 1) {
                    if (s == 4) {
                        func_0031FD10();
                        func_0031FE60(2);
                        W.f10 = 2;
                    } else if (s == 5) {
                        mode_req(5);
                        func_0022C3E0(6);
                    }
                }
                break;
            case 2:
                switch (func_00322ED0()) {
                case 0:
                    break;
                case 1:
                    func_0031FDF0();
                    func_0022C3E0(7);
                    break;
                case 2:
                    func_0031FDF0();
                    W.f10 = 1;
                    SPO_MSG(buf, 0x80);
                    break;
                }
                break;
            case 3:
                s = u == 5 ? 0 : E3090(u).f120;
                if (u == 1) {
                    if (s == 4) {
                        u32 price = D_00398E00[spo_floor()];
                        D_004E0BF8[0] = SPO_MAX(D_004E0BF8[0], price) - price;
                        mode_req(5);
                        func_0022C3E0(6);
                    } else if (s == 5) {
                        SPO_MSG(buf, 0x219);
                        W.f10 = 5;
                    }
                }
                break;
            case 5:
                s = u == 5 ? 0 : E3090(u).f120;
                if (u == 1) {
                    if (s == 4) {
                        func_00352660();
                        SPO_MSG(buf, 0x97);
                        W.f10 = 4;
                    } else if (s == 5) {
                        func_00120820(buf, D_00388EC0[0x218], D_004E0BF8[0], D_00398E00[spo_floor()]);
                        func_001BF220();
                        func_001B5390(1, buf, 1);
                        func_001B6640(1);
                        W.f10 = 3;
                    }
                }
                break;
            case 4:
                s = u == 5 ? 0 : E3090(u).f120;
                if (u == 1) {
                    if (s == 4) {
                        func_0031FD10();
                        W.f10 = 6;
                    } else if (s == 5) {
                        func_0022C3E0(7);
                    }
                }
                break;
            case 6:
                switch (func_00322ED0()) {
                case 0:
                    break;
                case 1:
                    func_0031FDF0();
                    func_0022C3E0(7);
                    break;
                case 2:
                    func_0031FDF0();
                    func_00352660();
                    SPO_MSG(buf, 0x7E);
                    W.f10 = 4;
                    break;
                }
                break;
            }
            break;
        case 9:
            break;
        }
        break;
    }
    return 1;
}
