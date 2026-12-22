/* func_0022DAF0 (0x22DAF0, 0x1AD0) - batch 324 Part A: MATCH (was 74.6%).
 * What it is: the update of the post-battle state (state table 0x374588): W.f0C steps the page transitions, W.f00 the page, W.f14 / W.f10 the save dialogs of pages 7 / 8.
 *
 * Edits outside the function: `#include "SeManager.h"` (func_00244890's prototype). The three jump tables (0x37BFA0, 0x37BFC0, 0x37BFF0) come
 * from C; the unit's .rodata range 0x37BEA0-0x37C060 in config/units.csv already holds them.
 * By hand: the unit's head comment (18 of 19 functions, the parked line, the jump tables).
 * Stays global: the state table holds its address.
 * The local prototypes keep this unit's record types (tu_002C2160.c defines func_002C5250 /
 * func_002C68A0 with its own T2C2C / T2C2D). */
#include "SeManager.h"      /* func_00244890 */
void func_0022BEA0(int p, SpoB *b);
void func_002C5E50(void);
void func_002C5250(SpoC *c, int p);
void func_002C68A0(SpoD *d, int p);
void func_002C9C30(void);
void func_002C81F0(void);
void func_0031FE60(int k);
extern u8 D_005C50D0[];
extern u8 D_004E188E[];         /* D_004DEAB0 + 0x2DDE: bit array, the items seen */
extern u8 D_004E584B[];

/* mark item id as seen; the no-op casts make MWCC compute the byte and the mask again for the
   store, as the original does */
static inline void spo_seen(int id)
{
    if (!(D_004E188E[id >> 3] & (u8)(1 << (id % 8)))) {
        D_004E188E[(s32)id >> 3] |= (u8)(1 << ((s32)id % 8));
    }
}

/* put the item of a's entry W.f846 into slot `slot` of player pn's character, mark it as seen
   and rebuild the player's record list. c and src are locals of the FUNCTION, set at each use:
   MWCC then keeps their order (the character, the source, the destination). The cast of p keeps
   the second read of the character apart from the first */
#define SPO_GIVE(pn, slot, a) { \
    int p = pn; \
    c = SPOGS->pl[p].chara; \
    src = &(a)->e[W.f846].it; \
    SPOGS->chara[c].r[slot] = *src; \
    spo_seen(src->id); \
    func_00311E40((T310Pl *)&W.pl[W.p], SPOGS->pl[(s32)p].chara); \
}

/* the message box: buf from message k */
#define SPO_MSG(buf, k) \
    func_00120820(buf, D_00388EC0[k]); \
    func_001BF220(); \
    func_001B5390(1, buf, 1); \
    func_001B6640(1)

#define SPO_SE(k) func_00244890(k, 0, 0x2CDC, 0x2CDC, 0x1000)

/* 1 while the flag byte is 1 or 8 (a materialised 0 / 1, then the branch) */
static inline int spo_busy(u8 x)
{
    if (x == 1 || x == 8) {
        return 1;
    }
    return 0;
}

//@ func_0022DAF0 0x22daf0
//== fix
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
    int c;
    SpoItem *src;

    b = &W.b[W.p];
    a = &W.a[W.p];
    pl = &W.pl[W.p];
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
            break;
        case 3:
            s = u == 5 ? 0 : E3090(u).f120;
            if (u == 1) {
                if (s == 4) {
                    SPO_GIVE(W.p, W.f848, a);
                    func_002C2160(6);
                    D_005C50D0[0] = W.f847;
                    W.f00 = 2;
                    if (W.f846 < a->n - 1) {
                        W.f0C = 4;
                        W.f846++;
                        W.f849 = 0;
                        D_005EC594[0] = D_005EC596[0];
                        D_005EC598[0] = 1;
                        D_005EC59C[0] = 0;
                    } else {
                        W.f00 = 4;
                        W.f849 = 0xFF;
                    }
                }
                return 1;
            }
            if (trig & 0x40) {
                c = SPOGS->pl[(u32)W.p].chara;     /* (u32): not merged with SPO_GIVE's read */
                it = SPOGS->chara[c].r[W.f848];
                if ((u8)(it.id % 4) >= 3) {
                    SPO_MSG(buf, 0x96);
                    SPO_SE(4);
                    return 1;
                } else {
                    SPO_GIVE(W.p, W.f848, a);
                    func_002C2160(6);
                    D_005C50D0[0] = W.f847;
                    W.f00 = 2;
                    if (W.f846 < a->n - 1) {
                        W.f0C = 4;
                        W.f846++;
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
                        D_005EC594[0] = D_005EC596[0];
                        D_005EC598[0] = 0;
                        D_005EC59C[0] = 1;
                        SPO_SE(1);
                    } else {
                        SPO_GIVE(W.p, pl->n, a);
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
                    } else if (r > 1) {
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
        case 8: {
            int fl = D_004E2FA8[0];     /* the floor, read before the switch */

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
                        int g = fl / 10;
                        if (g > 5) {
                            g = 5;
                        }
                        D_004E0BF8[0] = SPO_MAX((u64)D_004E0BF8[0], (u64)D_00398E00[g]) - D_00398E00[g];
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
                        int g = fl / 10;
                        u32 m = D_004E0BF8[0];

                        func_00120820(buf, D_00388EC0[0x218], m, D_00398E00[SPO_MIN(g, 5)]);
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
        }
        case 9:
            break;
        }
        break;
    }
    return 1;
}
