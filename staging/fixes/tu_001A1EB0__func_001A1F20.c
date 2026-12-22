/* What it is: the item a beaten officer drops: rolls for side p whether player k's character gets one of the three item kinds of the officer's record, puts it into a free pick-up slot and returns 1 (0 = nothing).
 * func_001A1F20 (0x1A1F20, 0x870, tu_001A1EB0) - MATCH 540/540, batch 326 Part D (was 30.3%). Stays global (called by func_001D37B0).
 *
 * Edits outside the function:
 * - config/units.csv, row tu_001A1EB0: the data column 0x3635B0-0x363600 (the five tables are initialised local arrays;
 *   only this function uses the range; D_00363600 behind it stays extern).
 * - the two #include lines go to the unit's head (tidier; it also compiles as it is);
 * - T1A_RAND and t1a_rnd are defined a second time, the same text, above t1a_luck: that copy can go.
 * What matched it: the battle entry through an inline accessor held in a pointer local inside the loop (its address is
 * hoisted after i and found); the first loop and the candidate loop as inlines; the count of the last rule through the block
 * at +4 of the character, the index an enum; the group's byte through the symbol, not TBL (id * 8 is shared, the address
 * is not); the free slot search as a direct member of D_004DEAB0; the rate built in two statements. */
#include "sc_ubase.h"       /* D_004C7850, Unit88 */
#include "tu_00250FD0.h"    /* func_002513E0 */
/* the officer's record (sc_ubase.h's UBaseRec) as this function reads it */
typedef struct {
    u8 pad00[0x22];
    u8 k[3];            /* 0x22 item kinds (< 0x28 = set) */
    u8 v[3];            /* 0x25 their values */
    u8 pad28[4];
} T1AUb; /* 0x2C */
/* a side's battle entry D_004E5BE0.e[side] */
typedef struct {
    u8 pad00[0x10];
    Unit88 *f10;        /* 0x10 */
    u8 pad14[0x68 - 0x14];
    T1AUb *f68;         /* 0x68 */
} T1ABe3;
/* an item kind */
typedef enum { T1A_K0, T1A_KNONE = 0x28 } T1AKnd;
extern int D_004E2E24[];            /* = GS->pl[0].f34, f38, f3A */
extern u16 D_004E2E28[];
extern u16 D_004E2E2A[];
extern int D_004E2E6C[];            /* = GS->pl[1].f34, f38, f3A */
extern u16 D_004E2E70[];
extern u16 D_004E2E72[];
static inline f32 t1a_fmin(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
#define T1A_RAND() (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039, (SPR(u32, 0x15C) >> 16) & 0xFFFF)
#define t1a_rnd(n) ((n) != 0 ? T1A_RAND() % (n) : 0)
/* the count of item kind id in a character's block, the address as id + base */
#define T1A_CNT(ch, id) (*(u8 *)((u32)((id) + 0xC1) + (u32)(ch)))
static inline T1ABe3 *t1a_be3(int p) {
    return (T1ABe3 *)&D_004E5BE0.e[p];
}
/* clears the players without a target; 1 when a player's target is side p's officer */
static inline int t1a_istgt(int p) {
    int i;
    int found = 0;
    for (i = 0; i < 2; i++) {
        if (GS->pl[i].f34 == -1) {
            t1a_clr(&GS->pl[i].f34, &GS->pl[i].f38);
            GS->pl[i].f3A = 0;
        } else {
            T1ABe3 *q = t1a_be3(p);
            if (GS->pl[i].f34 == q->f68 - (T1AUb *)D_004C7850[0]) {
                found = 1;
            }
        }
    }
    return found;
}
/* collects the record's kinds that character c has fewer of than the record's value */
static inline int t1a_cand(T1AGet *cd, T1AUb *u, int c, int s) {
    int i;
    int n = 0;
    for (i = 0; i < 3; i++) {
        u8 vv;
        int kk;
        cd[i].id = 0x28;
        cd[i].v = 0;
        cd[i].f5 = 2;
        kk = u->k[i];
        vv = u->v[i];
        if (kk < 0x28 && (u8)(GS->chr[c].bon[kk] & ~0x80) < vv) {
            cd[n].id = kk;
            cd[n].v = vv;
            cd[n].f5 = s;
            n++;
        }
    }
    return n;
}
/* how many kinds of rank 3 character c has at least v of */
static inline int t1a_rank3(int c, u8 v) {
    int i;
    int n = 0;
    for (i = 0; i < 0x28; i++) {
        if (TBL->kind[i][5] == 3 && v <= (u8)(GS->chr[c].bon[i] & ~0x80)) {
            n++;
        }
    }
    return n;
}
//@ func_001A1F20 0x1a1f20
//== fix
int func_001A1F20(int p, int k) {
    T1AGet cand[3];
    T1AGet *pick;
    T1AChr *ch;
    T1ABe3 *be;
    int i;
    int s;
    int c;
    int n;
    T1AKnd id;
    u8 v;
    int r;
    int big;
    u8 t;
    f32 pr;
    f32 base;
    if (D_004E2F70[0] & 0x1C) {
        return 0;
    }
    if (!t1a_istgt(p)) {
        return 0;
    }
    be = t1a_be3(p);
    if (k == 0) {
        s = 0;
    } else if (k == 1) {
        s = 1;
    } else {
        t1a_clr(D_004E2E24, D_004E2E28);
        D_004E2E2A[0] = 0;
        t1a_clr(D_004E2E6C, D_004E2E70);
        D_004E2E72[0] = 0;
        return 0;
    }
    c = GS->pl[s].chara;
    for (i = 0; i < 8; i++) {
        if (D_004DEAB0.f4480[i].f5 == 2) {
            break;
        }
    }
    if (i >= 8) {
        return 0;
    }
    n = t1a_cand(cand, be->f68, c, s);
    if (n == 0) {
        return 0;
    }
    r = t1a_rnd(n);
    v = cand[r].v;
    pick = &cand[r];
    id = pick->id;
    if (id >= 0x28) {
        return 0;
    }
    if (TBL->kind[id][5] == 3 && v == 3 && D_004E18C5[0] < 2) {
        return 0;
    }
    if (id == 0x21) {
        /* kind 0x21 needs two of rank 3 */
        n = t1a_rank3(c, v);
        if (n < 2) {
            return 0;
        }
    } else if (TBL->kind[id][5] == 3) {
        /* rank 3 needs every other kind of its group at v */
        i = 0;
        for (r = 0; r < 0x28; r++) {
            if (D_00378680[0x1B9C + id * 8] == D_00378680[0x1B9C + r * 8] && D_00378680[0x1B9D + r * 8] != 3 &&
                (u8)(GS->chr[c].bon[r] & ~0x80) < v) {
                i++;
                break;
            }
        }
        if (i != 0) {
            return 0;
        }
    } else if (v - (u8)(((T1AChr *)&((GameChara *)GS)[c].f04)->bon[id] & ~0x80) >= 3) {
        return 0;
    }
    {
        int a[4] = {20, 10, 5, 0};                  /* by the value */
        f32 b[4] = {1.0f, 0.5f, 0.25f, 0.0f};       /* by the steps to it */
        f32 c3[3] = {0.6f, 0.3f, 0.0f};             /* by the time and the hits */
        f32 d[4] = {0.0f, 0.2f, 0.4f, 0.6f};        /* by the count of kind 0x23 */
        f32 e[4] = {0.0f, 0.2f, 0.4f, 0.6f};        /* by the character's eighth stat */
        u8 dd;
        int ix;
        u8 b23;
        big = 0;
        if ((u32)GS->pl[s].f34 < 0x1DU) {
            big = 1;
        }
        big = big != 0;
        ch = &GS->chr[c];
        base = (f32)a[pick->v - 1];
        dd = pick->v - (u8)(T1A_CNT(ch, id) & ~0x80);
        ix = dd - 1;
        base *= b[ix < 3 ? ix : 3];
        pr = base;
        if (big) {
            t = GS->pl[s].f38 / 1200U;
        } else {
            t = GS->pl[s].f38 / 900U;
        }
        pr = pr + base * c3[t < 2 ? t : 2];
        if (big || (be->f10->flags & 0x200)) {
            t = GS->pl[s].f3A / 50U;
        } else {
            t = GS->pl[s].f3A / 25U;
        }
        pr = pr + base * c3[t < 2 ? t : 2];
        b23 = ch->bon[0x23];
        if (t1a_on(b23)) {
            t = b23 & ~0x80;
            pr = pr + base * d[t < 3 ? t : 3];
        }
        t = GS->chr[c].st.v[7] / 50;
        ix = t < 3 ? t : 3;
        pr = pr + base * e[ix];
        pr = t1a_fmin(100.0f, pr);
        if (!(t1a_rnd(100) < (u32)pr)) {
            return 0;
        }
        for (i = 0; i < 8; i++) {
            if (D_004DEAB0.f4480[i].f5 == 2) {
                break;
            }
        }
        GS->get[i] = *pick;
        func_002513E0(((Chara *)((u8 *)D_00484350 + s * 0x630))->f14E, 0x1C, 6);
        return 1;
    }
}
