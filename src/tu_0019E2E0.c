/* tu_0019E2E0: written from scratch as a staging file (batch 280). The character growth after
   src/tu_0019D020.c: the file-map rows tu_0019E2E0 (0x19E2E0-0x19F230), tu_0019F230
   (0x19F230-0x1A0380), tu_001A0380 (0x1A0380-0x1A0B20, batch 268's held-back row) and
   tu_001A0B20 (0x1A0B20-0x1A1CA0) as one file, 0x19E2E0-0x1A1CA0. Boundary:
   docs/notes/batch280.md, "Unit boundary: tu_0019E2E0".

   func_0019E2E0 / func_0019EFC0 fill a side's battle-entry bonus block (D_004E5BE0.e[k] + 0x98)
   from the player's character / officer, func_0019E7D0 the officer's sc_ubase record and battle
   stats (the twin of tu_0019D020.c's func_0019DA50), func_0019F230 / func_001A0B20 are the
   level-ups of a character / officer, func_001A0380 / func_001A0580 the
   player's rewards and experience, func_001A1B40 adds experience to the
   player's officer. */

#include "common.h"
#include "types.h"          /* D_004DEAB0, GcItem, GameChara, D_004E5BE0, D_00484350, D_00378680,
                               func_00118E30; tu_0019D020.h: func_0019D550, func_0019D650 */
#include "sc_ubase.h"       /* D_004C7850 */
#include "effect.h"         /* func_001CEF70 */
#include "macros.h"         /* MIN, MAX, SPR */
#include "tu_00250FD0.h"    /* func_002513E0 */
#include "tu_00260250.h"    /* func_00262740 */

/* ---- other units ---- */

/* tu_001A1EB0.c: an officer's stat k with his rank bonus (global, not in tu_001A1EB0.h) */
int func_001A5D60(int i);
int func_001A5DD0(int i);
int func_001A5E40(int i);
int func_001A5EB0(int i);
int func_001A5F20(int i);
int func_001A5F90(int i);
int func_001A6000(int i);
int func_001A6070(int i);

f32 func_001829C0(void);    /* sc_ctrl.c */
extern f32 D_004E2FA4[];    /* .bss (sc_ctrl.c) */
extern u8 D_0037A2B7[];     /* .rodata, one byte: the experience item's rate */
/* tu_001FEBA0.c: the big level number; u8 a, u8 lv there, but the caller here does not mask them */
void func_00201470(int a, int lv, int b2, int c2);

/* ---- types ---- */

/* the side of a battle entry, materialised with branches (tu_0019D020.c's T19DBool) */
typedef enum { T19E_P0, T19E_P1, T19E_P2, T19E_P3 } T19ESide;

/* a character as tu_001A1EB0.c reads it (T1AChr): D_004DEAB0 + 4 + 0xEC * c, types.h's
   GameChara starts 4 bytes earlier */
typedef struct {
    u32 st[8];          /* 0x00 */
    int exp;            /* 0x20 */
    u8 lv;              /* 0x24 */
    u8 pad25[3];
    GcItem r[8];        /* 0x28 */
    u8 sel;             /* 0xC0 */
    u8 bon[0x29];       /* 0xC1 a byte per item kind: count in bits 0..6, bit 7 = off */
    u8 fEA;             /* 0xEA */
    u8 padEB;
} T19EChr; /* 0xEC */

/* an officer (tu_001A1EB0.c's T1AOff): D_004DEAB0 + 0x17FC + 0x2C * i */
typedef struct {
    u32 st[8];          /* 0x00 */
    u32 exp;            /* 0x20 experience, at most 99999 */
    u8 lv;              /* 0x24 rank 0 .. 0x13 */
    u8 pad25[0x2C - 0x25];
} T19EOff; /* 0x2C */

/* a player (types.h GsPlayer) */
typedef struct {
    int chara;          /* 0x00 */
    u8 pad04[0x10 - 0x04];
    u32 f10;            /* 0x10 experience pool, at most 99999 */
    u8 pad14[0x1C - 0x14];
    u32 f1C;            /* 0x1C bit 0: item kind 0x27 on; bit k: f20[k] set */
    u32 f20[5];         /* 0x20 */
    u8 pad34[0x3C - 0x34];
    s16 f3C;            /* 0x3C divisor of the strength word */
    u16 f3E;            /* 0x3E at most 5000 */
    u8 pad40[0x48 - 0x40];
} T19EPl; /* 0x48 */

/* the game state as this unit reads it (a cast view: the offsets stay in the displacement) */
typedef struct {
    u32 f0000;                  /* 0x0000 */
    T19EChr chr[0x1A];          /* 0x0004 */
    T19EOff off[0x36];          /* 0x17FC */
    u8 pad2144[0x4340 - 0x2144];
    T19EPl pl[2];               /* 0x4340 */
    struct {
        int f0;                 /* 0x43D0 the officer taken (0x36 = none) */
        u32 f4;
    } mine[2];
} T19EGs;
#define T19E_GS ((T19EGs *)&D_004DEAB0)

/* bytes of a character's row in the constant table */
enum {
    T19E_ROW_TYPE = 0,          /* how he grows: column of func_0019F230's tables */
    T19E_ROW_LV = 2,            /* the level that brings item kind 0x28 */
    T19E_ROW_ITEM = 0x0C,       /* [10] the item kinds of levels 4, 9, 14 ... (0x28.. = none) */
    T19E_ROW_N = 0x16           /* [10] ... and their counts */
};

/* the constant table D_00378680 (tu_001A1EB0.c's T1ATbl) */
typedef struct {
    int base[0x1A][8];          /* 0x0000 a character's eight stats at level 1 */
    u32 cap[0x1A][8];           /* 0x0340 ... and their limits */
    int obase[0x36][8];         /* 0x0680 an officer's eight stats at rank 0 */
    u32 ocap[0x36][8];          /* 0x0D40 ... and their limits */
    u8 pad1400[0x1550 - 0x1400];
    u8 crow[0x1A][0x20];        /* 0x1550 a row per character */
    u8 orow[0x36][12];          /* 0x1890 a row per officer: [0] = how he grows */
    u8 pad1B18[0x1B98 - 0x1B18];
    u8 kind[0x28][8];           /* 0x1B98 [k][7] = the rate of item kind k */
    u8 pad1CD8[0x1D28 - 0x1CD8];
    u32 exp[0x32];              /* 0x1D28 experience per rank / level */
} T19ETbl;
#define T19E_TBL ((T19ETbl *)D_00378680)

/* a battle entry's bonus block: D_004E5BE0.e[k] + 0x98 (ItemModel.c's ImE98, tu_001A1EB0.c's
   T1ASc) */
typedef struct {
    f32 f0;             /* 0x98 */
    f32 f4;             /* 0x9C */
    f32 f8;             /* 0xA0 */
    u8 padC[0xE - 0xC];
    u8 fE;              /* 0xA6 */
    u8 fF;              /* 0xA7 */
    u8 f10;             /* 0xA8 */
    u8 f11;             /* 0xA9 */
    u8 f12;             /* 0xAA */
    u8 f13;             /* 0xAB */
    u8 f14;             /* 0xAC */
    u8 f15;             /* 0xAD */
    u8 f16;             /* 0xAE */
    u8 f17;             /* 0xAF */
    u8 f18;             /* 0xB0 */
    u8 f19;             /* 0xB1 */
    u8 f1A;             /* 0xB2 */
    u8 f1B;             /* 0xB3 */
    u8 f1C;             /* 0xB4 */
} T19EBon;
#define T19E_BON(k) ((T19EBon *)(D_004E5BE0.e[k].data + 0x98))

/* a battle entry's stats: D_004E5BE0.e[k] + 0x80 (tu_0019D020.c's T19DSt) */
typedef struct {
    s16 hp;             /* 0x80 */
    u8 pad82[0x86 - 0x82];
    s16 f06;            /* 0x86 */
    u8 pad88[0x8A - 0x88];
    s16 f0A;            /* 0x8A */
    s16 f0C;            /* 0x8C */
    s16 f0E;            /* 0x8E */
    f32 f10;            /* 0x90 */
    f32 f14;            /* 0x94 */
} T19ESt;
#define T19E_ST(k) ((T19ESt *)(D_004E5BE0.e[k].data + 0x80))

/* a record of sc_ubase's table D_004C7850 (0x2C; tu_0019D020.c's T19DRec) */
typedef struct {
    u8 pad00[0x0C];
    s16 st[8];          /* 0x0C the eight stats, clamped */
    u8 pad1C[0x28 - 0x1C];
    u32 f28;            /* 0x28 bit 31: being set up */
} T19ERec; /* 0x2C */
#define T19E_REC(i) (&((T19ERec *)D_004C7850[0])[i])

/* v limited to 1 .. n (tu_0019D020.c's T19D_CLAMP) */
#define T19E_CLAMP(v, n) MAX(MIN(n, v), 1)

/* ---- this unit ---- */

void func_0019E7D0(int p, int b);
void func_0019EFC0(int p);
static void func_001A0380(int pl);
static void func_001A0B20(int p, u8 lv);

/* item byte b is set and not switched off (tu_001A1EB0.c's t1a_on) */
static inline int t19e_on(u8 b) {
    if (b == 0) {
        return 0;
    }
    return (b & 0x80) == 0;
}

/* one-instruction EE FPU min / max (tu_0019D020.c's t19d_fmin / t19d_fmax) */
static inline float t19e_fmin(float a, float b) {
    float r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline float t19e_fmax(float a, float b) {
    float r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* func_0019E2E0: a bonus byte from the character's item kind k */
#define T19E_B(dst, k)                                 \
    if (t19e_on(h->bon[k])) {                           \
        b->dst = h->bon[k] & ~0x80;                     \
    } else {                                            \
        b->dst = 0;                                     \
    }

//@ func_0019E2E0 0x19e2e0
void func_0019E2E0(int p)
{
    int c = T19E_GS->pl[p].chara;
    T19EBon *b;
    GameChara *g;
    T19EChr *h;
    u8 x;
    GcItem it;
    {
        T19ESide k;
        if (p == 0) {
            k = T19E_P0;
        } else {
            k = T19E_P1;
        }
        b = T19E_BON(k);
    }
    b->f0 = 1.0f;
    b->f4 = 1.0f;
    b->f11 = 0;
    g = &D_004DEAB0.chara[c];
    h = (T19EChr *)&g->f04;
    x = g->fC5[0x14];
    if (t19e_on(x)) {
                s16 v = func_0019D650(c, 9);
                u32 m = (u8)(x & ~0x80) * T19E_TBL->kind[0x14][7];
                m += v;
                b->f8 = m;
    } else {
        b->f8 = func_0019D650(c, 9);
    }
    if (t19e_on(h->bon[0x15])) {
        b->fF = (u8)(h->bon[0x15] & ~0x80) * T19E_TBL->kind[0x15][7];
    } else {
        b->fF = 0;
    }
    T19E_B(f10, 0x16)
    T19E_B(f12, 0x17)
    T19E_B(f13, 0x18)
    T19E_B(f14, 0x19)
    T19E_B(f15, 0x1A)
    T19E_B(f16, 0x1B)
    T19E_B(f17, 0x1C)
    T19E_B(f18, 0x1D)
    T19E_B(fE, 0x20)
    T19E_B(f19, 0x21)
    if (t19e_on(h->bon[0x27])) {
        T19E_GS->pl[p].f1C |= 1;
    } else {
        T19E_GS->pl[p].f1C &= ~1;
    }
    if (t19e_on(((u8 *)g)[0xED])) {
        b->f1A = c;
    } else {
        b->f1A = 0x1A;
    }
    b->f1B = T19E_TBL->crow[c][1];
    it = *(GcItem *)((u8 *)g + g->fC4 * 19 + 0x2C);
    b->f1C = it.f1;
}

/* the officer's record: his sc_ubase record 0x1A4 + i copied to the player's slot 0x250 + p, the
 * eight stats clamped into it and, with b, set in the battle entry (tu_0019D020.c's func_0019DA50
 * is the character's twin). The enum index makes the item byte's address again. */
//@ func_0019E7D0 0x19E7D0
void func_0019E7D0(int p, int b)
{
    T19ESt *s;
    T19ERec *r;
    s16 b1;
    s16 b2;
    int i;
    s16 v;
    {
        T19ESide k;
        if (p == 0) {
            k = T19E_P2;
        } else {
            k = T19E_P3;
        }
        s = T19E_ST(k);
    }
    i = T19E_GS->mine[p].f0;
    r = T19E_REC(p + 0x250);
    func_00118E30(r, T19E_REC(i + 0x1A4), 0x2C);
    r->f28 |= 0x80000000;
    b2 = 0;
    b1 = 0;
    {
        int c = T19E_GS->pl[p].chara;
        if (t19e_on(T19E_GS->chr[c].bon[8])) {
            u8 n = T19E_GS->chr[(T19ESide)c].bon[8] & ~0x80;
            b1 = n * T19E_TBL->kind[8][7];
            b2 = n * 5;
        }
    }
    v = func_001A5D60(i) + b1;
    if (r->f28 & 0x80000000) {
        r->st[0] = T19E_CLAMP(v, 0x1AE);
    }
    if (b) {
        s->hp = v;
    }
    v = func_001A5DD0(i) + b1;
    if (r->f28 & 0x80000000) {
        r->st[1] = T19E_CLAMP(v, 0x1AE);
    }
    if (b) {
        s->f06 = v;
    }
    v = func_001A5E40(i) + b2;
    v = v - (0x15E - v) / 8;
    if (r->f28 & 0x80000000) {
        r->st[2] = T19E_CLAMP(v, 0x15E);
    }
    if (b) {
        s->f0A = T19E_CLAMP(v, 1000);
    }
    v = func_001A5EB0(i) + b2;
    v = v - (300 - v) / 7;
    if (r->f28 & 0x80000000) {
        r->st[3] = T19E_CLAMP(v, 300);
    }
    if (b) {
        s->f0C = T19E_CLAMP(v, 1000);
    }
    v = func_001A5F20(i) + b2;
    v = v - (300 - v) / 7;
    if (r->f28 & 0x80000000) {
        r->st[4] = T19E_CLAMP(v, 300);
    }
    if (b) {
        s->f0E = T19E_CLAMP(v, 300);
    }
    v = func_001A5F90(i) + b2;
    v = v / 3 + 80;
    if (r->f28 & 0x80000000) {
        r->st[5] = T19E_CLAMP(v, 300);
    }
    if (b) {
        s->f10 = t19e_fmax(t19e_fmin(0.1f * v, 24.0f), 1.0f);
    }
    v = func_001A6000(i) + b2;
    v = v / 3 + 80;
    if (r->f28 & 0x80000000) {
        r->st[6] = T19E_CLAMP(v, 300);
    }
    if (b) {
        s->f14 = t19e_fmax(t19e_fmin(0.1f * v, 24.0f), 1.0f);
    }
    v = func_001A6070(i) + b2;
    v = v - (300 - v) / 7;
    if (r->f28 & 0x80000000) {
        r->st[7] = T19E_CLAMP(v, 300);
    }
    r->f28 &= ~0x80000000;
}

//@ func_0019EFC0 0x19EFC0
void func_0019EFC0(int p)
{
    int i = T19E_GS->mine[p].f0;
    T19EBon *b;
    u8 n;
    {
        T19ESide k;
        if (p == 0) {
            k = T19E_P2;
        } else {
            k = T19E_P3;
        }
        b = T19E_BON(k);
    }
    b->f0 = 1.0f;
    b->f4 = 1.0f;
    b->f11 = 0;
    n = func_0019D550(i, 0x14);
    if (n > 0) {
        b->f8 = n * T19E_TBL->kind[0x14][7];
    } else {
        b->f8 = 0.0f;
    }
    n = func_0019D550(i, 0x15);
    if (n > 0) {
        b->fF = n * T19E_TBL->kind[0x15][7];
    } else {
        b->fF = 0;
    }
    n = func_0019D550(i, 0x16);
    if (n > 0) {
        b->f10 = n;
    } else {
        b->f10 = 0;
    }
    n = func_0019D550(i, 0x17);
    if (n > 0) {
        b->f12 = n * T19E_TBL->kind[0x17][7];
    } else {
        b->f12 = 0;
    }
    n = func_0019D550(i, 0x18);
    if (n > 0) {
        b->f13 = n * T19E_TBL->kind[0x18][7];
    } else {
        b->f13 = 0;
    }
    n = func_0019D550(i, 0x19);
    if (n > 0) {
        b->f14 = n * T19E_TBL->kind[0x19][7];
    } else {
        b->f14 = 0;
    }
    n = func_0019D550(i, 0x1A);
    if (n > 0) {
        b->f15 = n * T19E_TBL->kind[0x1A][7];
    } else {
        b->f15 = 0;
    }
    n = func_0019D550(i, 0x1B);
    if (n > 0) {
        b->f16 = n * T19E_TBL->kind[0x1B][7];
    } else {
        b->f16 = 0;
    }
    n = func_0019D550(i, 0x1C);
    if (n > 0) {
        b->f17 = n * T19E_TBL->kind[0x1C][7];
    } else {
        b->f17 = 0;
    }
    n = func_0019D550(i, 0x1D);
    if (n > 0) {
        b->f18 = n * T19E_TBL->kind[0x1D][7];
    } else {
        b->f18 = 0;
    }
    b->f1A = 0x1A;
    b->f1B = 1;
    b->f1C = 0;
}

/* a draw 0..0xFFFF (tu_001A1EB0.c's T1A_RAND) */
#define T19E_RAND() (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039, (SPR(u32, 0x15C) >> 16) & 0xFFFF)

/* raises an item byte to count n, the off switch kept */
static inline void t19e_give(u8 *b, u8 n) {
    n |= (u8)(*b & 0x80);
    *b = n;
}

/* the steps of 1 / d a stat lacks to its curve (the early return keeps the result a late temp) */
static inline int t19e_step(int base, int lv, f32 rate, int cur, f32 d) {
    int x = ((f32)base + (lv - 1) * rate - (f32)cur) / d;
    if (x < 0) {
        return 0;
    }
    return x;
}

/* 0..2 by a pair of cumulated percentages */
static inline int t19e_pick(u8 *p) {
    u32 r = T19E_RAND() % 100;
    int j;
    for (j = 0; j < 2; j++) {
        if (r < p[j]) {
            break;
        }
    }
    return j;
}

/* one more point by the luck of item kind k */
static inline int t19e_luck(T19EChr *h, int k) {
    u8 b = h->bon[k];
    if (!t19e_on(b)) {
        return 0;
    }
    if (T19E_RAND() % 100 < (u8)(b & ~0x80) * T19E_TBL->kind[k][7]) {
        return 1;
    }
    return 0;
}

/* character c's status through GameChara: another address than T19E_GS->chr[c] to the compiler,
   func_0019F230 needs both */
#define T19E_CH(c) ((T19EChr *)&D_004DEAB0.chara[c].f04)

/* stat i: p, q = the character's status (q: read for the sum); d and a = the step and the fixed
   part, r0..r2 the rate and p0..p5 the percentages per growth type; pre = a statement after the
   tables (stat 0 sets h there) */
#define T19E_UP(p, q, pre, i, d, a, r0, r1, r2, p0, p1, p2, p3, p4, p5)                        \
    {                                                                                          \
        f32 rate[3] = {r0, r1, r2};                                                            \
        u8 pct[3][2] = {{p0, p1}, {p2, p3}, {p4, p5}};                                         \
        int x;                                                                                 \
        u64 m;                                                                                 \
        u64 s;                                                                                 \
        pre                                                                                    \
        x = t19e_step(T19E_TBL->base[c][i], lv, rate[t], (p)->st[i], d);                       \
        x += t19e_pick(pct[t]);                                                                \
        x += t19e_luck(h, 0xA + i);                                                            \
        x += a;                                                                                \
        m = T19E_TBL->cap[c][i];                                                               \
        s = (u64)(q)->st[i] + (u32)x;                                                          \
        (p)->st[i] = m < s ? m : s;                                                            \
    }

/* character c reaches level lv: his eight stats grow (level 0x31: they take their limits) and,
   with f, he gets the items of the level; returns 1 when he got one */
//@ func_0019F230 0x19f230
int func_0019F230(int c, u8 lv, int f)
{
    int got = 0;
    u8 *row = T19E_TBL->crow[c];
    u8 t = row[T19E_ROW_TYPE];
    GameChara *g = &D_004DEAB0.chara[c];
    T19EChr *h;
    int i;

    g->f28 = lv;
    if (D_004DEAB0.f4310 != 3) {
        D_004E2FA4[0] = func_001829C0();
    }
    if (lv == 0x31) {
        for (i = 0; i < 8; i++) {
            T19E_GS->chr[c].st[i] = ((u32 *)(D_00378680 + 0x340 + c * 32))[i];
        }
        if (f) {
            for (i = 0; i < 10; i++) {
                int k = (D_00378680 + 0x1550 + c * 32)[i + T19E_ROW_ITEM];
                if (k < 0x28) {
                    u8 n = (D_00378680 + 0x1550 + c * 32)[i + T19E_ROW_N];
                    if ((u8)(D_004DEAB0.chara[c].fC5[k] & ~0x80) < n) {
                        t19e_give(&D_004DEAB0.chara[c].fC5[k], n);
                        got = 1;
                    }
                }
            }
        }
        return got;
    }
    T19E_UP(T19E_CH(c), h, h = (T19EChr *)&g->f04;, 0, 5.0f, 3, 3.7f, 4.0f, 3.4f, 40, 90, 30, 70, 60, 100)
    T19E_UP(&T19E_GS->chr[c], &T19E_GS->chr[c], , 1, 5.0f, 3, 4.0f, 3.6f, 4.4f, 30, 70, 40, 100, 0, 60)
    T19E_UP(&T19E_GS->chr[c], &T19E_GS->chr[c], , 2, 4.0f, 1, 2.0f, 2.2f, 1.8f, 30, 70, 20, 60, 40, 80)
    T19E_UP(&T19E_GS->chr[c], &T19E_GS->chr[c], , 3, 4.0f, 1, 2.0f, 2.2f, 1.8f, 30, 70, 20, 60, 40, 80)
    T19E_UP(&T19E_GS->chr[c], &T19E_GS->chr[c], , 4, 4.0f, 1, 2.0f, 2.0f, 2.0f, 30, 70, 30, 70, 30, 70)
    T19E_UP(&T19E_GS->chr[c], &T19E_GS->chr[c], , 5, 4.0f, 1, 1.4f, 1.3f, 1.5f, 60, 100, 70, 100, 50, 100)
    T19E_UP(&T19E_GS->chr[c], &T19E_GS->chr[c], , 6, 4.0f, 1, 1.4f, 1.3f, 1.5f, 60, 100, 70, 100, 50, 100)
    T19E_UP(&T19E_GS->chr[c], &T19E_GS->chr[c], , 7, 4.0f, 1, 2.0f, 2.0f, 2.0f, 30, 70, 30, 70, 30, 70)
    if (f) {
        if ((lv + 1) % 5 == 0) {
            int k;
            i = (lv + 1) / 5 - 1;
            k = ((u8 (*)[1])row)[i + T19E_ROW_ITEM][0];    /* row[i + ..]; the index is added apart */
            if (k < 0x28) {
                u8 n = ((u8 (*)[1])row)[i + T19E_ROW_N][0];
                u8 b = ((u8 *)h)[k + 0xC1];     /* h->bon[k] */
                if ((u8)(b & ~0x80) < n) {
                    n |= (u8)(b & 0x80);
                    ((u8 *)&T19E_GS->chr[c])[k + 0xC1] = n;
                    got = 1;
                }
            }
        }
        if (lv == T19E_TBL->crow[c][T19E_ROW_LV]) {
            t19e_give(&T19E_GS->chr[c].bon[0x28], 1);
            got = 1;
        }
    }
    return got;
}

/* item kind k: its rate (T19ETbl.kind) */
static inline int t19e_rate(int k) {
    return T19E_TBL->kind[k][7];
}

/* character c's count of item kind k (the enum index: the record's address is made again) */
static inline u8 t19e_cnt(T19ESide c, int k) {
    return T19E_GS->chr[c].bon[k] & ~0x80;
}

void func_001D7F30(Chara *o);    /* tu_001D5740.c */

/* timer k of player pl runs for at least t frames (ItemModel.c's IM_TIMER) */
#define T19E_TIMER(k, t)                                \
    {                                                   \
        u32 *tm;                                        \
        u32 v;                                          \
        T19E_GS->pl[pl].f1C |= 1 << (k);                \
        tm = &q->f20[k];                                \
        v = t;                                          \
        if (*tm < v) {                                  \
            *tm = v;                                    \
        }                                               \
    }

/* Player pl's four item timers (ItemModel.c's items 8 .. 12) run for at least 300 frames, longer
   by his item kind 0x26 */
//@ func_001A0380 0x1a0380
static void func_001A0380(int pl)
{
    T19EPl *q = &T19E_GS->pl[pl];
    u8 x = T19E_GS->chr[q->chara].bon[0x26];
    f32 m = 1.0f;

    if (t19e_on(x)) {
        m += (f32)(u8)(x & ~0x80) / (f32)D_0037A34F[0];
    }
    T19E_TIMER(1, 300.0f * m)
    T19E_TIMER(2, 300.0f * m)
    T19E_TIMER(4, 300.0f * m)
    T19E_TIMER(3, 300.0f * m)
    func_001D7F30(&D_00484350[pl]);
}

/* the rate of the experience item (item kind 0x13), read through an inline */
static inline u8 t19e_exprate(void) {
    return D_0037A2B7[0];
}

/* a - b, not below 0 (64-bit arguments: the first one is converted first) */
static inline u32 t19e_less(u64 a, u64 b) {
    return MAX(a, b) - b;
}

/* func_001A0580: gives player p n experience points (item kind 0x13 adds a share) and levels his
   character up when he has enough; f = 1: no item message, no level-up effects. Returns 1 on a
   level-up. l is u32: the u8 level is copied into it and kept across the calls */
//@ func_001A0580 0x1a0580
int func_001A0580(int p, int n, int f)
{
    T19EPl *q = &T19E_GS->pl[p];
    GameChara *c = &D_004DEAB0.chara[q->chara];
    u8 lv = c->f28;
    int next;
    u32 l;
    int nl;
    int old;
    int r;
    int k;
    u32 *e;
    T19ESt *h;

    if (lv >= 0x31) {
        next = 100000;
    } else {
        next = T19E_TBL->exp[(u8)(lv + 1)];
    }
    l = lv;
    if (D_004E2F70[0] & 0x18) {
        return 0;
    }
    if (!f) {
        k = 6;
        if (t19e_on(T19E_GS->chr[(T19ESide)q->chara].bon[0x13])) {
            switch ((u8)(c->fC5[0x13] & ~0x80)) {
            case 1:
                k = 1;
                break;
            case 2:
                k = 3;
                break;
            case 3:
                k = 4;
                break;
            case 4:
                k = 5;
                break;
            }
        }
        switch (n) {
        case 50:
            func_002513E0((u8)p, 0x17, k);
            break;
        case 100:
            func_002513E0((u8)p, 0x18, k);
            break;
        case 200:
            func_002513E0((u8)p, 0x19, k);
            break;
        case 300:
            func_002513E0((u8)p, 0x1A, k);
            break;
        }
    }
    if (t19e_on(T19E_GS->chr[(T19ESide)q->chara].bon[0x13])) {
        n += (int)(0.1f * (n * (f32)(u32)(t19e_cnt(q->chara, 0x13) * t19e_exprate())));
    }
    {
        u64 s = n + (u64)T19E_GS->pl[p].f10;
        if (s > 99999) {
            s = 99999;
        }
        T19E_GS->pl[p].f10 = s;
    }
    {
        u64 s = n + (u64)T19E_GS->pl[p].f3E;
        if (s > 5000) {
            s = 5000;
        }
        T19E_GS->pl[p].f3E = s;
    }
    {
        u64 s;
        e = (u32 *)&c->f24;
        s = *e;
        s += (u32)n;
        if (s > 99999) {
            s = 99999;
        }
        *e = s;
    }
    if (lv >= 0x31) {
        int half = (T19E_TBL->exp[0x31] - T19E_TBL->exp[0x30]) >> 1;
        if (T19E_GS->pl[p].f10 < half) {
            return 0;
        }
        T19E_GS->pl[p].f10 = t19e_less(T19E_GS->pl[p].f10, half);
        if (!f) {
            func_001A0380(p);
        }
        return 0;
    }
    if (*e < next) {
        return 0;
    }
    nl = (u8)(l + 1);
    r = func_0019F230(q->chara, nl, 1);
    if (!f) {
        T19ESide side;
        if (p == 0) {
            side = T19E_P0;
        } else {
            side = T19E_P1;
        }
        h = T19E_ST(side);
        old = h->f06 / T19E_GS->pl[p].f3C;
        func_0019DA50(p, 1);
        if (old < h->f06 / T19E_GS->pl[p].f3C) {
            func_00262740(p);
        }
        func_0019E2E0(p);
        func_001A0380(p);
        T19E_GS->pl[p].f10 = t19e_less(T19E_GS->pl[p].f10, next);
        k = 0;
        if ((u8)nl % 3 == 0 && (u8)nl < 0x13) {
            k = 1;
        }
        func_00201470(p, nl, k, r);
        SPR(int, 0xD60) = 0;
        func_001CEF70(0x25, &D_00484350[p], 0, 0x204);
    }
    return 1;
}

/* 1 with a chance of n in 100 */
static inline int t19e_hit(u32 n) {
    return T19E_RAND() % 100 < n;
}

/* t19e_step with the growth in a local of its own (it is worked out before the base) */
static inline int t19e_ostep(int base, int lv, f32 rate, int cur, f32 d) {
    f32 up = (lv - 1) * rate;
    int x = (up + (f32)base - (f32)cur) / d;
    if (x < 0) {
        return 0;
    }
    return x;
}

/* officer k; the enum index makes the record's address again, stats 1 .. 7 share that one */
#define T19E_OF(k) (&T19E_GS->off[(T19ESide)(k)])

/* stat i of officer k: o = his status, decl = a declaration after the tables (stat 0 sets its
   pointer there), n = the columns of the percentage table, luck = 0 / 1, d and a = the step and
   the fixed part */
#define T19E_UPO(o, decl, i, n, luck, d, a)                                                    \
    {                                                                                          \
        f32 rate[11] = T19E_OR##i;                                                             \
        u8 pct[11][n] = T19E_OP##i;                                                            \
        int x;                                                                                 \
        u64 m;                                                                                 \
        u64 s;                                                                                 \
        decl                                                                                   \
        x = t19e_ostep(T19E_TBL->obase[k][i], lv, rate[t], (o)->st[i], d);                     \
        x += t19e_pick(pct[t]);                                                                \
        x += a;                                                                                \
        m = T19E_TBL->ocap[k][i];                                                              \
        s = (u64)(o)->st[i] + (u32)(x + luck);                                                 \
        (o)->st[i] = m < s ? m : s;                                                            \
    }

/* the growth rates (stat i, a column per officer type) and the cumulated percentages of the
   random part */
#define T19E_OR0 {6.3f, 6.1f, 6.1f, 5.9f, 5.9f, 5.7f, 5.7f, 5.5f, 6.5f, 5.9f, 6.1f}
#define T19E_OP0 {{0, 70}, {0, 90}, {0, 90}, {10, 100}, {10, 100}, {30, 100}, \
                  {30, 100}, {50, 100}, {0, 50}, {10, 100}, {0, 90}}
#define T19E_OR1 {5.7f, 5.9f, 6.3f, 6.1f, 5.9f, 6.1f, 6.3f, 6.5f, 5.5f, 5.7f, 6.3f}
#define T19E_OP1 {{30, 100}, {10, 100}, {0, 70}, {0, 90}, {10, 100}, {0, 90}, \
                  {0, 70}, {0, 50}, {50, 100}, {30, 100}, {0, 70}}
#define T19E_OR2 {4.1f, 4.1f, 3.9f, 3.9f, 3.7f, 3.6f, 3.6f, 3.4f, 4.2f, 3.7f, 3.9f}
#define T19E_OP2 {{0, 90}, {0, 90}, {10, 100}, {10, 100}, {30, 100}, {40, 100}, \
                  {40, 100}, {60, 100}, {0, 80}, {30, 100}, {10, 100}}
#define T19E_OR3 {4.1f, 3.9f, 3.7f, 3.7f, 3.6f, 3.6f, 3.6f, 3.4f, 3.9f, 3.7f, 3.7f}
#define T19E_OP3 {{0, 90}, {10, 100}, {30, 100}, {30, 100}, {40, 100}, {40, 100}, \
                  {40, 100}, {60, 100}, {10, 100}, {30, 100}, {30, 100}}
#define T19E_OR4 {4.1f, 3.9f, 4.1f, 3.9f, 3.6f, 3.6f, 3.6f, 3.4f, 3.4f, 3.4f, 4.1f}
#define T19E_OP4 {{0, 90}, {10, 100}, {0, 90}, {10, 100}, {40, 100}, {40, 100}, \
                  {40, 100}, {60, 100}, {60, 100}, {60, 100}, {0, 90}}
#define T19E_OR5 {3.7f, 3.9f, 4.1f, 4.2f, 3.6f, 3.7f, 3.6f, 3.6f, 3.4f, 3.6f, 4.1f}
#define T19E_OP5 {{30, 100}, {10, 100}, {0, 90}, {0, 80}, {40, 100}, {30, 100}, \
                  {40, 100}, {40, 100}, {60, 100}, {40, 100}, {0, 90}}
#define T19E_OR6 {3.7f, 3.9f, 4.1f, 4.2f, 3.6f, 3.7f, 3.6f, 3.6f, 3.4f, 3.6f, 4.1f}
#define T19E_OP6 {{30, 100}, {10, 100}, {0, 90}, {0, 80}, {40, 100}, {30, 100}, \
                  {40, 100}, {40, 100}, {60, 100}, {40, 100}, {0, 90}}
#define T19E_OR7 {3.7f, 3.9f, 3.7f, 3.9f, 3.7f, 3.9f, 4.1f, 4.2f, 3.6f, 3.6f, 3.7f}
#define T19E_OP7 {{30, 100}, {10, 100}, {30, 100}, {10, 100}, {30, 100}, {10, 100}, \
                  {0, 90}, {0, 80}, {40, 100}, {40, 100}, {30, 100}}

/* player p's officer reaches rank lv: his eight stats grow (rank 0x13: they take their limits);
   the player's character adds luck by his item kind 0x12, one draw for stats 0 / 1 and one for
   the others */
//@ func_001A0B20 0x1a0b20
static void func_001A0B20(int p, u8 lv)
{
    int k = T19E_GS->mine[p].f0;
    u8 t = T19E_TBL->orow[k][0];
    int luck0;
    int luck1;
    int i;

    T19E_GS->off[k].lv = lv;
    if (lv == 0x13) {
        for (i = 0; i < 8; i++) {
            T19E_GS->off[k].st[i] = T19E_TBL->ocap[k][i];
        }
        return;
    }
    luck0 = 0;
    luck1 = 0;
    if (t19e_on(T19E_GS->chr[T19E_GS->pl[p].chara].bon[0x12])) {
        if (t19e_hit(t19e_cnt(T19E_GS->pl[p].chara, 0x12) * t19e_rate(0x12))) {
            luck0 = 1;
        }
        if (t19e_hit(t19e_cnt(T19E_GS->pl[p].chara, 0x12) * 25)) {
            luck1 = 1;
        }
    }
    T19E_UPO(o, T19EOff *o = &T19E_GS->off[k];, 0, 2, luck0, 6.0f, 5)
    T19E_UPO(T19E_OF(k), , 1, 3, luck0, 6.0f, 5)
    T19E_UPO(T19E_OF(k), , 2, 2, luck1, 5.0f, 3)
    T19E_UPO(T19E_OF(k), , 3, 2, luck1, 5.0f, 3)
    T19E_UPO(T19E_OF(k), , 4, 2, luck1, 5.0f, 3)
    T19E_UPO(T19E_OF(k), , 5, 2, luck1, 5.0f, 3)
    T19E_UPO(T19E_OF(k), , 6, 2, luck1, 5.0f, 3)
    T19E_UPO(T19E_OF(k), , 7, 2, luck1, 5.0f, 3)
}

//@ func_001A1B40 0x1a1b40
int func_001A1B40(int p, u32 n, int f)
{
    int i = T19E_GS->mine[p].f0;
    u8 lv = T19E_GS->off[i].lv;
    u32 max;
        u64 e;
    if (lv >= 0x13) {
        max = 100000;
    } else {
        max = T19E_TBL->exp[(u8)(lv + 1)];
    }
        e = (u64)T19E_GS->off[i].exp + n;
        if (e > 99999) {
            e = 99999;
        }
        T19E_GS->off[i].exp = e;
    if (lv >= 0x13) {
        return 0;
    }
    if (T19E_GS->off[i].exp < max) {
        return 0;
    }
    func_001A0B20(p, lv + 1);
    func_0019E7D0(p, 1);
    func_0019EFC0(p);
    if (f == 0) {
        SPR(int, 0xD60) = 0;
        func_001CEF70(0x25, &D_00484350[p + 2], 0, 0x204);
    }
    return 1;
}
