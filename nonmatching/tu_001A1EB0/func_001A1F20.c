/* func_001A1F20 (0x1A1F20, 0x870, tu_001A1EB0) - PARKED at 30.3% (501 bad, 551 / 540 insns)
 * in batch 157 (7 runs; parked by the rule: a large function under 70% after 3 runs).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants nonmatching/tu_001A1EB0/func_001A1F20.c
 * The battle drop roll of side p for player k: returns 0 when D_004E2F70 & 0x1C, clears the
 * players whose f34 is -1 and looks for the one whose f34 is the record index of the entry's
 * f68 (a 0x2C-byte UBaseRec, (f68 - D_004C7850[0]) / 44); k other than 0 / 1 clears both players'
 * words and returns 0. Then: a free GS->get slot (f5 == 2), up to three candidates from the
 * record's k[3] / v[3] (kind < 0x28 and the character's count below v), one picked with
 * t1a_rnd(n), the kind rules (kind 0x21: at least two kind-5 == 3 entries at v; kind-5 == 3: no
 * same-group entry below v; else v - count < 3), the chance from five .data tables
 * (0x3635B0 int[4], 0x3635C0 f32[4], 0x3635D0 f32[3], 0x3635E0 f32[4], 0x3635F0 f32[4]; the
 * original copies each to the stack with lwc1 / swc1, as written here), min.s with 100.0f,
 * T1A_RAND() % 100 < (u32)f, the pick copied into the free slot, func_002513E0(.., 0x1C, 6).
 * The logic is decoded completely; the diff is a cascade from the first block: the original
 * keeps every value in t-registers (frame 0x80, only ra saved, no s-register) and computes the
 * entry pointer before D_004C7850; ours saves s0 (frame 0x90) for the TBL->kind loop pointer.
 * Other forms tried: the tables as whole structs (lq / sq copies, 30.7%), unions indexed through
 * a cast (31.1%). Next: a loop counter / pointer form that keeps the TBL loops out of s0, then
 * the frame should drop to 0x80 and the rest can be compared. */
//@ func_001A1F20 0x1a1f20
#include "sc_ubase.h"
typedef struct {
    u8 pad00[0x22];
    u8 k[3];            /* 0x22 item kinds */
    u8 v[3];            /* 0x25 their values */
    u8 pad28[4];
} T1AUb; /* 0x2C: sc_ubase.h's UBaseRec */
typedef struct {
    u8 pad00[0x10];
    Unit88 *f10;        /* 0x10 */
    u8 pad14[0x68 - 0x14];
    T1AUb *f68;         /* 0x68 */
} T1ABe3;
extern f32 D_003635B0[];
extern f32 D_003635B4[];
extern f32 D_003635B8[];
extern f32 D_003635BC[];
extern f32 D_003635C0[];
extern f32 D_003635C4[];
extern f32 D_003635C8[];
extern f32 D_003635CC[];
extern f32 D_003635D0[];
extern f32 D_003635D4[];
extern f32 D_003635D8[];
extern f32 D_003635E0[];
extern f32 D_003635E4[];
extern f32 D_003635E8[];
extern f32 D_003635EC[];
extern f32 D_003635F0[];
extern f32 D_003635F4[];
extern f32 D_003635F8[];
extern f32 D_003635FC[];
extern int D_004E2E24[];
extern u16 D_004E2E28[];
extern u16 D_004E2E2A[];
extern int D_004E2E6C[];
extern u16 D_004E2E70[];
extern u16 D_004E2E72[];
void func_002513E0(int a, int b, int c);
static inline f32 t1a_fmin(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
#define T1A_RAND() (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039, (SPR(u32, 0x15C) >> 16) & 0xFFFF)
#define t1a_rnd(n) ((n) != 0 ? T1A_RAND() % (n) : 0)
#define T1A_CNT(ch, id) (*(u8 *)((u32)((id) + 0xC1) + (u32)(ch)))
//== base
int func_001A1F20(int p, int k) {
    T1ABe3 *be;
    f32 e[4];
    f32 d[4];
    f32 b[4];
    int a[4];
    T1AGet cand[3];
    f32 c3[3];
    T1AGet *pick;
    T1AChr *ch;
    int found;
    int i;
    int s;
    int c;
    int n;
    int id;
    int big;
    u8 t;
    f32 base;
    f32 pr;
    if (D_004E2F70[0] & 0x1C) {
        return 0;
    }
    be = (T1ABe3 *)&D_004E5BE0.e[p];
    found = 0;
    for (i = 0; i < 2; i++) {
        if (GS->pl[i].f34 == -1) {
            t1a_clr(&GS->pl[i].f34, &GS->pl[i].f38);
            GS->pl[i].f3A = 0;
        } else if (GS->pl[i].f34 == be->f68 - (T1AUb *)D_004C7850[0]) {
            found = 1;
        }
    }
    if (!found) {
        return 0;
    }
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
        if (GS->get[i].f5 == 2) {
            break;
        }
    }
    if (i >= 8) {
        return 0;
    }
    n = 0;
    for (i = 0; i < 3; i++) {
        int kk;
        u8 vv;
        cand[i].id = 0x28;
        kk = be->f68->k[i];
        cand[i].v = 0;
        vv = be->f68->v[i];
        cand[i].f5 = 2;
        if (kk < 0x28 && (u8)(GS->chr[c].bon[kk] & ~0x80) < vv) {
            cand[n].id = kk;
            cand[n].v = vv;
            cand[n].f5 = s;
            n++;
        }
    }
    if (n == 0) {
        return 0;
    }
    pick = &cand[t1a_rnd(n)];
    id = pick->id;
    if (id >= 0x28) {
        return 0;
    }
    if (TBL->kind[id][5] == 3 && pick->v == 3 && D_004E18C5[0] < 2) {
        return 0;
    }
    if (id == 0x21) {
        n = 0;
        for (i = 0; i < 0x28; i++) {
            if (TBL->kind[i][5] == 3 && (u8)(GS->chr[c].bon[i] & ~0x80) >= pick->v) {
                n++;
            }
        }
        if (n < 2) {
            return 0;
        }
    } else if (TBL->kind[id][5] == 3) {
        u8 g = TBL->kind[id][4];
        n = 0;
        for (i = 0; i < 0x28; i++) {
            if (TBL->kind[i][4] == g && TBL->kind[i][5] != 3 && (u8)(GS->chr[c].bon[i] & ~0x80) < pick->v) {
                n++;
                break;
            }
        }
        if (n != 0) {
            return 0;
        }
    } else if (pick->v - (u8)(T1A_CNT(&GS->chr[c], id) & ~0x80) >= 3) {
        return 0;
    }
    *(f32 *)&a[0] = D_003635B0[0];
    *(f32 *)&a[1] = D_003635B4[0];
    *(f32 *)&a[2] = D_003635B8[0];
    *(f32 *)&a[3] = D_003635BC[0];
    b[0] = D_003635C0[0];
    b[1] = D_003635C4[0];
    b[2] = D_003635C8[0];
    b[3] = D_003635CC[0];
    c3[0] = D_003635D0[0];
    c3[1] = D_003635D4[0];
    c3[2] = D_003635D8[0];
    d[0] = D_003635E0[0];
    d[1] = D_003635E4[0];
    d[2] = D_003635E8[0];
    d[3] = D_003635EC[0];
    e[0] = D_003635F0[0];
    e[1] = D_003635F4[0];
    e[2] = D_003635F8[0];
    e[3] = D_003635FC[0];
    big = 0;
    if ((u32)GS->pl[s].f34 < 0x1DU) {
        big = 1;
    }
    ch = &GS->chr[c];
    {
        u8 dd = pick->v - (u8)(T1A_CNT(ch, id) & ~0x80);
        int ix = dd - 1;
        base = (f32)a[pick->v - 1] * b[ix < 3 ? ix : 3];
    }
    pr = base;
    if (big) {
        t = GS->pl[s].f38 / 1200;
    } else {
        t = GS->pl[s].f38 / 900;
    }
    pr = pr + base * c3[t < 2 ? t : 2];
    if (big || (be->f10->flags & 0x200)) {
        t = GS->pl[s].f3A / 50;
    } else {
        t = GS->pl[s].f3A / 25;
    }
    pr = pr + base * c3[t < 2 ? t : 2];
    {
        u8 b23 = ch->bon[0x23];
        if (t1a_on(b23)) {
            t = b23 & ~0x80;
            pr = pr + base * d[t < 3 ? t : 3];
        }
    }
    t = GS->chr[c].st.v[7] / 50;
    pr = t1a_fmin(100.0f, pr + base * e[t < 3 ? t : 3]);
    if (!(t1a_rnd(100) < (u32)pr)) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        if (GS->get[i].f5 == 2) {
            break;
        }
    }
    GS->get[i] = *pick;
    func_002513E0(D_00484350[s].f14E, 0x1C, 6);
    return 1;
}
