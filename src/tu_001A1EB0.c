/* tu_001A1EB0: 0x1A1EB0-0x1A7980 (64 functions). Staging file (batch 148), written from scratch.
   The game state D_004DEAB0 (0x452C bytes; types.h's GameState): its reset (func_001A4E30,
   func_001A6F70), the battle / player resets (func_001A4F70, func_001A50E0), the per-player
   counters, the officers carried into a battle (func_001A4800 / 4910 / 4990), the stat sums of
   the characters and officers (func_001A5660 .. func_001A6070), the unlock bits
   (func_001A60E0) and the save copies (func_001A5260 / 52A0 / 5570 / 5640).

   This unit sees the game state through its own view T1AGs (`GS`, a cast of &D_004DEAB0;
   offsets [V] from this unit's code). It differs from types.h's GameState where GameState is
   coarser: the characters are 0x1A records of 0xEC from +4 (GameState.chara[0x24] starts 4
   bytes earlier and runs over the officers), then 0x36 officer records of 0x2C at 0x17FC.

   Data of this unit (extern where not marked C):
     .bss    0x4E02AA .. 0x4E2FE0  the game state D_004DEAB0 + 0x17FA .. + 0x4530 (types.h)
     .data   0x3635B0 .. 0x363610  the five tables of func_001A1F20 (C, 0x3635B0 .. 0x363600: the
                                   units.csv data column), D_00363600 of func_001A2C50 (extern)
     .sdata  0x39BFE8 .. 0x39C080  (func_001A2C50)
     .rodata 0x377BC0 .. 0x377D10  the jump tables of func_001A3880 (C, 0x377BC0 .. 0x377C00),
                                   func_001A3FA0 (C, 0x377C00) and func_001A60E0 (C, 0x377C60);
                                   the unit's range is 0x377BC0 .. 0x377CD0 (batch 152) */

#include "common.h"
#include "macros.h"         /* MIN / MAX */
#include "types.h"          /* GcItem, GameState D_004DEAB0, D_004E2F70 .., D_004E5BE0, D_00378680, stg_cur, func_00118BC0, func_00118E30 */
#include "SeManager.h"      /* func_002446F0, func_00245070, func_00245A50 */
#include "tu_0017BFE0.h"    /* func_0017C270 */
#include "tu_001A1EB0.h"     /* the stat functions other units call (batch 241) */
#include "sc_ubase.h"       /* D_004C7850, Unit88 */
#include "tu_00250FD0.h"    /* func_002513E0 */

/* ---- types ---- */

/* eight stats (copied as a whole from the constant table) */
typedef struct {
    u32 v[8];
} T1ASt; /* 0x20 */

/* a character as this unit reads it: D_004DEAB0 + 4 + 0xEC * c (types.h's GameChara starts
   4 bytes earlier: its f04 / f08[7] / f24 / f28 / r[8] / fC4 / fC5[] are st / exp / lv / r /
   sel / bon here) */
typedef struct {
    T1ASt st;           /* 0x00 */
    int exp;            /* 0x20 experience */
    u8 lv;              /* 0x24 level */
    u8 pad25[3];
    GcItem r[8];        /* 0x28 items */
    u8 sel;             /* 0xC0 */
    u8 bon[0x28];       /* 0xC1 a byte per item kind: count in bits 0..6, bit 7 = off */
    u8 fE9;             /* 0xE9 */
    u8 fEA;             /* 0xEA set when the character is unlocked (0 for 6 and 12; func_001A60E0) */
    u8 padEB;
} T1AChr; /* 0xEC */

/* an officer (0x36 of them after the characters; StateShop.c's ShopHead sees them from
   0x17F8) */
typedef struct {
    T1ASt st;           /* 0x00 */
    int exp;            /* 0x20 */
    u8 lv;              /* 0x24 */
    u8 pad25[4];
    u8 own;             /* 0x29 0 = free, 1 / 2 = taken into battle by player 0 / 1 */
    u8 pad2A[2];
} T1AOff; /* 0x2C */

typedef struct {
    u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
} T1ABit;

/* 0xC-byte records at 0x2150, one per id < 0x54 (func_001A4250: f8 = 4 / 1) */
typedef struct {
    u8 pad0[8];
    u8 f8;              /* 0x8 */
    u8 pad9[3];
} T1ARec12;

/* 4-byte records at 0x254A (SceneMugenSel.c's MsGs reads f1 as f2548[k][3], StateShop.c f0
   as [k][2]) */
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} T1ARec4;

/* a player's pad set-up (StateConfig.c PadRec) */
typedef struct {
    u8 key[0x11];       /* 0x00 */
    T1ABit fl;          /* 0x11 */
} T1APad; /* 0x12 */

/* the sound / display settings at 0x2E40 (types.h Flags4E18F0 = the first byte) */
typedef struct {
    u8 b0 : 1, b1 : 1, b2 : 1, f3 : 2, f5 : 2, b7 : 1;  /* 0x2E40 */
    u8 g0 : 2, grest : 6;                               /* 0x2E41 */
    u8 f2;              /* 0x2E42 */
    u8 f3v;             /* 0x2E43 (D_004E18F3) */
    u8 f4;              /* 0x2E44 */
    u8 f5v;             /* 0x2E45 */
    u8 f6;              /* 0x2E46 */
    u8 f7;
} T1ASnd; /* 8 */

/* a player (types.h GsPlayer) */
typedef struct {
    int chara;          /* 0x00 */
    u32 f04;            /* 0x04 (types.h: s16) */
    u32 f08;            /* 0x08 */
    u32 f0C;            /* 0x0C the maximum of f08 */
    u32 f10;            /* 0x10 experience into the level */
    int f14;            /* 0x14 */
    int active;         /* 0x18 */
    u32 f1C;            /* 0x1C bits 0..4: f20[] set */
    u32 f20[5];         /* 0x20 item-effect timers (u32: func_001A4AD0 compares them unsigned) */
    int f34;            /* 0x34 -1 = none */
    u16 f38;            /* 0x38 counter of f34 */
    u16 f3A;            /* 0x3A */
    u16 f3C;            /* 0x3C */
    u16 f3E;            /* 0x3E */
    u16 f40;            /* 0x40 */
    u8 f42;             /* 0x42 pad index */
    u8 f43;             /* 0x43 (9: func_001A4AD0 clears the gauge f88) */
    T1ABit f44;         /* 0x44 */
    u8 pad45[3];
} T1APl; /* 0x48 */

typedef struct {
    int f0;             /* 0x0 the officer taken (0x36 = none) */
    u32 f4;
} T1AMine;
typedef struct {
    GcItem it;          /* 0x00 */
    u8 owner;           /* 0x13 */
} T1ADrop;
typedef struct {
    int id;
    u8 v;
    u8 f5;
    u8 pad6[2];
} T1AGet;

/* a byte that is copied as a record (func_001A6FD0) */
typedef struct {
    u8 v;
} T1AByte; /* 0x1 */

/* the save copy at 0x3080 (D_004E1B30, func_001A6FD0) */
typedef struct {
    u32 money;          /* 0x000 */
    u32 f4;             /* 0x004 */
    T1AByte a[0x801];   /* 0x008 = GS 0x25AA .. */
    u8 b[0x11];         /* 0x809 = GS 0x2DBE .. */
    u8 c[10];           /* 0x81A = GS 0x2DCF .. */
    u8 d[5];            /* 0x824 = GS 0x2DD9 .. */
} T1ABuf; /* 0x82C */

/* the board-game block after its first word: GS + 0x2E4C (D_004E18FC) */
typedef struct {
    T1AChr chr[2];      /* 0x000 the two players' characters */
    T1AOff off[2];      /* 0x1D8 their officers */
    u8 ch[2];           /* 0x230 */
    u8 of[2];           /* 0x232 */
    T1ABuf buf;         /* 0x234 (0x3080) */
} T1ABd; /* 0xA60 */

/* a whole board-game snapshot: the game state's first word, then the block (GS + 0x2E48 is
   f2E48 + bd; the second one at GS + 0x38AC = D_004E235C, func_001A7580; StatePostBattle.c
   SpoSnap) */
typedef struct {
    u32 f0;             /* 0x000 */
    T1ABd bd;           /* 0x004 */
} T1ASnap; /* 0xA64 */

/* the game state as this unit sees it */
typedef struct {
    u32 f0000;                  /* 0x0000 = 0x846 */
    T1AChr chr[0x1A];           /* 0x0004 */
    T1AOff off[0x36];           /* 0x17FC */
    u8 flags[4];                /* 0x2144 unlock bits (func_001A60E0) */
    u32 money;                  /* 0x2148 */
    u32 f214C;                  /* 0x214C */
    T1ARec12 r2150[0x54];       /* 0x2150 one per id < 0x54 */
    s16 floor;                  /* 0x2540 */
    u8 pad2542[0x254A - 0x2542];
    T1ARec4 r254A[0x18];        /* 0x254A */
    T1AByte f25AA[0x801];       /* 0x25AA (saved by func_001A6FD0) */
    u8 pad2DAB[0x2DBE - 0x2DAB];
    u8 bits[0x2E0A - 0x2DBE];   /* 0x2DBE bit array (D_004E186E) */
    u8 l2E0A[8];                /* 0x2E0A */
    u8 l2E12[3];                /* 0x2E12 */
    u8 f2E15;                   /* 0x2E15 */
    u8 f2E16;                   /* 0x2E16 */
    u8 pad2E17;
    T1ABit f2E18[2];            /* 0x2E18 (types.h ShopBits D_004E18C8[]) */
    u8 pad2E1A[2];
    T1APad pad[2];              /* 0x2E1C */
    T1ASnd snd;                 /* 0x2E40 */
    u32 f2E48;                  /* 0x2E48 the board-game block (0xA64 bytes) */
    T1ABd bd;                   /* 0x2E4C */
    T1ASnap sn2;                /* 0x38AC (D_004E235C) the second snapshot */
    int mode;                   /* 0x4310 */
    int f4314;                  /* 0x4314 */
    int f4318[5];               /* 0x4318 */
    int f432C[5];               /* 0x432C */
    T1APl pl[2];                /* 0x4340 */
    T1AMine mine[2];            /* 0x43D0 */
    T1ADrop drop[8];            /* 0x43E0 */
    T1AGet get[8];              /* 0x4480 */
    u32 f44C0;                  /* 0x44C0 = D_004E2F70 */
    u32 f44C4;                  /* 0x44C4 */
    u32 f44C8;                  /* 0x44C8 */
    u8 pad44CC[0x44E4 - 0x44CC];
    u8 f44E4;                   /* 0x44E4 (= D_004E2F94) the drop level, < 8 (func_001A2C50) */
    u8 pad44E5[3];
    int f44E8;                  /* 0x44E8 (= D_004E2F98) */
    u8 pad44EC[0x451C - 0x44EC];
    u16 f451C;                  /* 0x451C */
    u16 f451E;                  /* 0x451E */
    u16 f4520;                  /* 0x4520 */
    u16 f4522;                  /* 0x4522 */
    u16 f4524;                  /* 0x4524 */
    u16 f4526;                  /* 0x4526 */
    u8 f4528;                   /* 0x4528 */
    u8 f4529;                   /* 0x4529 */
    u8 pad452A[2];
} T1AGs; /* 0x452C */
#define GS ((T1AGs *)&D_004DEAB0)

/* the constant table D_00378680 as this unit reads it */
typedef struct {
    u8 pad0[4];
    u8 kind[4];         /* 0x4 */
    u8 val[4];          /* 0x8 */
    u8 padC[0x14];
} T1ACRow; /* 0x20 */
/* the item a stage gives (func_001A32C0 builds a GcItem from it) */
typedef struct {
    u8 id;              /* 0x00 */
    u8 f1;              /* 0x01 */
    u8 n;               /* 0x02 */
    u8 k[8];            /* 0x03 kinds (< 10 = used) */
    u8 v[8];            /* 0x0B values */
} T1AItm; /* 0x13 */
/* GcItem as func_001A2830 reads it: the kinds and the values as two arrays */
typedef struct {
    u8 id;              /* 0x00 */
    u8 f1;              /* 0x01 */
    u8 k[8];            /* 0x02 GcItem.v[0..7] */
    u8 v[8];            /* 0x0A GcItem.v[8..15] */
    u8 n;               /* 0x12 */
} T1AIt; /* 0x13 */
typedef struct {
    int v;
} T1AKey; /* func_001A2830's sort key */
typedef struct {
    T1ASt cst[0x34];            /* 0x0000 */
    T1ASt ost[0x36];            /* 0x0680 the officers' stats */
    u8 pad0D40[0x1400 - 0xD40];
    u8 stg[0x18][0xE];          /* 0x1400 per stage: ids [0..5] (< 0x54 = set), [6] the last */
    T1ACRow crow[0x1A];         /* 0x1550 */
    u8 pad1890[0x1B98 - 0x1890];
    u8 kind[0x28][8];           /* 0x1B98 [k][7] = the rate of item kind k */
    u8 pad1CD8[0x1D28 - 0x1CD8];
    u32 exp[0x31];              /* 0x1D28 experience per level */
    u8 pad1DEC[0x1E60 - 0x1DEC];
    u8 st[0x38][0x22];          /* 0x1E60 stage records */
    T1AItm itm[0x1A];           /* 0x25D0 the item of each stage (func_001A32C0) */
} T1ATbl;
#define TBL ((T1ATbl *)D_00378680)

/* the gauge of a side's battle entry: D_004E5BE0.e[side].data + 0x80 (the original's
   pointer is to this block, offsets 0 / 2 / 4) */
typedef struct {
    s16 max;            /* 0x80 */
    s16 hp;             /* 0x82 */
    s16 f84;            /* 0x84 */
    s16 f86;            /* 0x86 */
    s16 f88;            /* 0x88 */
} T1AEnt;

/* the scale block of a battle entry (+0x98) */
typedef struct {
    f32 x;              /* 0x98 */
    f32 y;              /* 0x9C */
    u8 pad08[0x11 - 8];
    u8 f11;             /* 0xA9 */
    u8 pad12[2];
} T1ASc;

/* a side's battle entry D_004E5BE0.e[side] (types.h Obj4F5940, 0xC0) */
typedef struct {
    u8 pad00[0x80];
    T1AEnt g;           /* 0x80 */
    u8 pad8A[0x98 - 0x8A];
    T1ASc sc;           /* 0x98 */
    u8 padAC[0xBC - 0xAC];
    u32 fBC;            /* 0xBC bits 27..29: the item effects of func_001A4AD0 */
} T1ABe;
#define T1A_BE(k) ((T1ABe *)&D_004E5BE0.e[k])

/* D_00583100 as this unit reads it: a byte per item effect and side at +0x364 */
typedef struct {
    u8 b0, b1, b2, b3;  /* 0x364 */
    u8 pad4[0x1C - 4];
} T1AFxSide;
typedef struct {
    u8 pad000[0x364];
    T1AFxSide r[2];     /* 0x364 */
} T1AFx;

/* a side 0 / 1 as an enum: the index stays branches (an int is if-converted to sltu) */
typedef enum { T1A_S0, T1A_S1 } T1ASide;

/* a stage index as an enum: a loop over the stages keeps its constant-init guard (`slti;
   beqz` before the first pass) only with an enum counter (func_001A3C40, func_001A3FA0) */
typedef enum { T1A_STG0 } T1AStg;

/* ---- data ---- */

extern u8 D_004E186E[];             /* types.h */
extern u32 D_004E0BFC[];            /* = GS->f214C, a frame counter (stops at 0xCDFE5C4), read through its own symbol */
extern u32 D_004E2F74[];            /* game-state words after D_004E2F70: bits to set / clear in it at the frame's end */
extern u32 D_004E2F78[];
extern T1AFx D_00583100;            /* .bss (tu_00151020.c: Big583100) */
extern s16 D_004E2FCC[];            /* = GS->f451C .. f4522: the two sides' gauges kept by func_001A4460 */
extern s16 D_004E2FCE[];
extern s16 D_004E2FD0[];
extern s16 D_004E2FD2[];
extern s16 D_004E2FD4[];            /* = GS->f4524 (func_001A4F70 stores the tail words through their own symbols) */
extern s16 D_004E2FD6[];            /* = GS->f4526 */
extern u8 D_004E2FD9[];             /* = GS->f4529 */

/* ---- functions of other units ---- */

void func_00270420(int k);          /* tu_002691D0 (C): the player k */

/* ---- this unit ---- */

void func_001A2830(GcItem *it);
int func_001A3AF0(void);
int func_001A3B60(void);
int func_001A3BD0(void);
void func_001A4A30(int p);
static void func_001A4990(int p);
static void func_001A2790(void);
void func_001A27E0(void);
void func_001A4800(int p, int it);
static int func_001A3C40(void);
static int func_001A3FA0(void);
static int func_001A4250(int c);
int func_001A60E0(int c);
void func_001A63F0(int c);
static void func_001A6900(void);
static void func_001A6BB0(void);
void func_001A6CF0(int p);
static void func_001A6DA0(int p);
static void func_001A6E30(void);
static void func_001A6F70(void);

/* item byte b is set and not switched off */
static inline int t1a_on(u8 b) {
    if (b == 0) {
        return 0;
    }
    return (b & 0x80) == 0;
}

/* the counter's reset (the original passes both addresses) */
static inline void t1a_clr(int *s, u16 *t) {
    *s = -1;
    *t = 0;
}

//@ func_001A1EB0 0x1A1EB0
void func_001A1EB0(int p) {
    if ((D_004E2F70[0] & 0x1C) == 0) {
        if (GS->pl[p].f34 != -1) {
            GS->pl[p].f38++;
            if (GS->pl[p].f38 >= 0x2A30U) {
                t1a_clr(&GS->pl[p].f34, &GS->pl[p].f38);
                GS->pl[p].f3A = 0;
            }
        }
    }
}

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

/* the item a beaten officer drops: rolls for side p whether player k's character gets one of the
   three item kinds of the officer's record, puts it into a free pick-up slot and returns 1 (0 =
   nothing) */
//@ func_001A1F20 0x1a1f20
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

//@ func_001A2790 0x1A2790
static void func_001A2790(void) {
    GS->drop[0].owner = 2;
    GS->drop[1].owner = 2;
    GS->drop[2].owner = 2;
    GS->drop[3].owner = 2;
    GS->drop[4].owner = 2;
    GS->drop[5].owner = 2;
    GS->drop[6].owner = 2;
    GS->drop[7].owner = 2;
}

//@ func_001A27E0 0x1A27E0
void func_001A27E0(void) {
    GS->get[0].f5 = 2;
    GS->get[1].f5 = 2;
    GS->get[2].f5 = 2;
    GS->get[3].f5 = 2;
    GS->get[4].f5 = 2;
    GS->get[5].f5 = 2;
    GS->get[6].f5 = 2;
    GS->get[7].f5 = 2;
}

/* sorts the item's eight (kind, value) pairs: the key (10 - kind) * 100 + value, an insertion
   sort from the top, then back into the item. Only the GcItem view with two arrays matches
   (it->v[8 + i] gives other code, 17%); the key is a one-int struct (an int array: 92%), the held
   key a long (the dsll32 / dsra32 pair), the array one longer than used (the 0x150 frame) */
//@ func_001A2830 0x1a2830
void func_001A2830(GcItem *it0) {
    T1AIt *it = (T1AIt *)it0;
    T1AKey key[9];
    int i;
    int j;
    long x;
    for (i = 0; i < 8; i++) {
        key[i].v = (10 - it->k[i]) * 100 + it->v[i];
    }
    for (i = 1; i < 8; i++) {
        x = key[i].v;
        for (j = i - 1; j >= 0 && key[j].v < x; j--) {
            key[j + 1] = key[j];
        }
        key[j + 1].v = x;
    }
    for (i = 0; i < 8; i++) {
        it->k[i] = 10 - key[i].v / 100;
        it->v[i] = key[i].v % 100;
    }
}

/* func_001A2C50: a random item for player p into the first free drop slot (owner 2): the GcItem's
 * id (chara * 4 + a grade drawn from the row D_00363600[GS->f44E4], plus one by luck), f1, n (+ one
 * by luck), then n' = min(n, a draw) kinds (0..9; from the fourth on, a run of equal kinds is
 * broken) with values (rand % (D_004E2F98 + 18) + D_004E2F98 + 4) / 2 capped at 20, sorted by
 * func_001A2830. Batch 153 reached 92.2% (the LCG macro, the luck inline, the sized view of
 * D_004E2F98: docs/notes/batch153.md); batch 155 matched it: the side as a T1ASide enum set by
 * if / else (an int becomes sltu), fresh counters n / c for the last two loops (c declared before
 * fl; a reused i is a later web and takes the lower register), and the draw + v sum through a u32
 * local with two definitions. */
typedef struct { u8 v[8][2]; } T1AR16;
typedef struct { u8 v[5]; } T1AR5;
typedef struct { u8 v[8]; } T1AR8;
typedef struct { u8 v[4]; } T1AR4;
typedef struct { u8 pad[0x1A]; s16 f1A; } T1AEx;
typedef struct { u8 pad[0x68]; T1AEx *f68; } T1ABe2;
extern u8 D_00363600[];
extern u8 D_0039BFE8[5];
extern u8 D_0039BFF0[8];
extern u8 D_0039BFF8[4];
static inline int t1a_luck(T1ABe2 *be, int c) {
    return be->f68->f1A / 10 + (u8)(GS->chr[c].bon[0x24] & ~0x80) * TBL->kind[0x24][7];
}

//@ func_001A2C50 0x1a2c50
void func_001A2C50(int p) {
    T1AR16 r40 = *(T1AR16 *)D_00363600;
    T1AR5 r60 = *(T1AR5 *)D_0039BFE8;
    T1AR8 r58 = *(T1AR8 *)D_0039BFF0;
    T1AR4 r6C = *(T1AR4 *)D_0039BFF8;
    u8 lv = GS->f44E4;
    T1ABe2 *be;
    T1APl *pl;
    T1ADrop d;
    int k;
    int i;
    int m;
    int j;
    int c;
    int fl;
    int n;
    u32 r;
    int x;
    {
        T1ASide s;
        if (p == 0) {
            s = T1A_S0;
        } else {
            s = T1A_S1;
        }
        be = (T1ABe2 *)&D_004E5BE0.e[s];
    }
    for (k = 0; k < 8; k++) {
        if (GS->drop[k].owner == 2) {
            break;
        }
    }
    if (k < 8) {
        d.owner = p;
        r = t1a_rnd(100);
        for (i = 0; i < 2; i++) {
            if (r < r40.v[lv][i]) {
                break;
            }
        }
        if ((i < 2 && lv >= 2) || (i <= 0 && lv < 2)) {
            if (t1a_rnd(100) < t1a_luck(be, GS->pl[p].chara)) {
                i++;
            }
        }
        pl = &GS->pl[p];
        d.it.id = i + pl->chara * 4;
        r = t1a_rnd(100);
        for (j = 0; j < 5; j++) {
            if (r < r60.v[j]) {
                break;
            }
        }
        d.it.f1 = j;
        r = t1a_rnd(100);
        for (m = 0; m < 8; m++) {
            if (r < r58.v[m]) {
                break;
            }
        }
        d.it.n = m;
        if (d.it.n < 8) {
            if (t1a_rnd(100) < t1a_luck(be, pl->chara)) {
                d.it.n++;
            }
        }
        r = t1a_rnd(100);
        for (n = 0; n < 4; n++) {
            if (r < r6C.v[n]) {
                break;
            }
        }
        m = MIN(d.it.n, n);
        fl = 1;
        for (c = 0; c < 8; c++) {
            if (c < m) {
                d.it.v[c] = t1a_rnd(10);
                if (d.it.v[c] != d.it.v[c - 1 < 0 ? 0 : c - 1]) {
                    fl = 0;
                }
                if (c >= 3 && fl) {
                    d.it.v[c] += (u8)(t1a_rnd(9) + 1);
                    d.it.v[c] %= 10;
                }
                {
                    int v = (*(int (*)[4])D_004E2F98)[0];
                    u32 t;
                    t = t1a_rnd(v + 0x12);
                    t = t + v;
                    x = (t + 4) / 2;
                }
                d.it.v[8 + c] = MIN(x, 20);
            } else {
                d.it.v[c] = 10;
                d.it.v[8 + c] = 0;
            }
        }
        func_001A2830(&d.it);
        GS->drop[k] = d;
    }
}

/* the stage's item for player p: the stage index from the stage id (two sparse switches, the
   cases in body order - the compare chains run in reverse), the GcItem from TBL->itm[st] (kinds
   >= 10 become 10 / 0), into the first free drop slot. skip / st set in the code, not the
   declarations (st must be numbered first: skip gets a1, st a2) */
//@ func_001A32C0 0x1a32c0
void func_001A32C0(int p) {
    int st;
    int skip;
    T1ADrop d;
    int k;
    skip = 0;
    st = 0;
    if (D_004E2F70[0] & 4) {
        if (GS->pl[p].chara != 0xC && GS->pl[p].chara != 6) {
            return;
        }
        switch (D_004E2FC4[0]) {
        case 0x37: st = 0xC; break;
        case 0x12: st = 6; break;
        default: skip = 1; break;
        }
    } else {
        if (D_004E2DC0[0] != 0) {
            return;
        }
        if (D_004E18C5[0] < 2) {
            return;
        }
        switch (stg_cur()) {
        case 0xC: st = 0; break;
        case 0x3D: st = 1; break;
        case 0x36: st = 2; break;
        case 2: st = 3; break;
        case 0x20: st = 4; break;
        case 0x27: st = 5; break;
        case 0x18: st = 7; break;
        case 0x3A: st = 8; break;
        case 0x4E: st = 9; break;
        case 0x48: st = 0xA; break;
        case 4: st = 0xB; break;
        case 0x26: st = 0xD; break;
        case 0x47: st = 0xE; break;
        case 0x14: st = 0xF; break;
        case 0x2A: st = 0x10; break;
        case 7: st = 0x11; break;
        case 0xF: st = 0x12; break;
        case 0x2C: st = 0x13; break;
        case 0x32: st = 0x14; break;
        case 0x1F: st = 0x15; break;
        case 0x1E: st = 0x16; break;
        case 0x23: st = 0x17; break;
        case 0x13: st = 0x18; break;
        case 0x4B: st = 0x19; break;
        default: skip = 1; break;
        }
    }
    if (skip) {
        return;
    }
    {
        T1AItm *r = &TBL->itm[st];
        d.owner = 0;
        d.it.id = r->id;
        d.it.f1 = r->f1;
        d.it.n = r->n;
        for (k = 0; k < 8; k++) {
            if (r->k[k] < 10) {
                d.it.v[k] = r->k[k];
                d.it.v[8 + k] = r->v[k];
            } else {
                d.it.v[k] = 10;
                d.it.v[8 + k] = 0;
            }
        }
    }
    for (k = 0; k < 8; k++) {
        if (GS->drop[k].owner == 2) {
            break;
        }
    }
    if (k < 8) {
        func_001A2830(&d.it);
        GS->drop[k] = d;
    }
}

/* the game state as seen from player p's record: base + p * 0x48 */
typedef struct {
    u8 pad[0x4340];
    T1APl pl;           /* 0x4340 */
} T1AGv;

/* adds a to player p's counter f04 (at most 9999); every time the sum is a multiple of 100 the
   bonus 0x1F of the player's character (count * the kind's rate) goes onto the gauge of his
   side; then func_00270420 */
//@ func_001A36D0 0x1a36d0
void func_001A36D0(int p, u32 a) {
    T1AGv *g = (T1AGv *)((u8 *)GS + p * 0x48);
    u32 t;
    u64 v;
    v = (u64)a + g->pl.f04;
    if (v > 9999) {
        v = 9999;
    }
    t = v;
    g->pl.f04 = t;
    if (t % 100 == 0) {
        u8 b = GS->chr[g->pl.chara].bon[0x1F];
        if (t1a_on(b)) {
            T1ASide s = p == 0 ? T1A_S0 : T1A_S1;
            T1AEnt *e = &T1A_BE(s)->g;
            u32 n = e->hp;
            s16 v1;
            s16 h;
            n += (u8)(b & ~0x80) * TBL->kind[0x1F][7];
            v1 = MIN(n, e->max);
            h = MAX(MIN(e->max, v1), 0);
            e->hp = h;
            if (e->f84 < h) {
                e->f84 = h;
            }
        }
    }
    func_00270420(p);
}

//@ func_001A3880 0x1A3880
void func_001A3880(void) {
    switch (TBL->st[D_004E2FC4[0]][0x1F]) {
    case 9:
        GS->f2E16 = 2;
        break;
    case 6:
        if (func_001A3AF0()) {
            D_004E18C8[0].b7 = 1;
        }
        break;
    case 4:
        D_004E18C8[0].b5 = 1;
        break;
    case 8:
        if (func_001A3BD0()) {
            D_004E18C8[1].b1 = 1;
        }
        break;
    case 5:
        D_004E18C8[0].b6 = 1;
        break;
    case 11:
        GS->f2E16 = 3;
        break;
    case 7:
        if (func_001A3B60()) {
            D_004E18C8[1].b0 = 1;
        }
        break;
    case 10:
        GS->f2E16 = 1;
        break;
    case 0:
        D_004E18C8[0].b1 = 1;
        break;
    case 1:
        D_004E18C8[0].b2 = 1;
        break;
    case 12:
        D_004E18C8[0].b4 = 1;
        func_001A60E0(0xC);
        break;
    }
}

//@ func_001A3A70 0x1A3A70
int func_001A3A70(void) {
    return !D_004E18C8[0].b1;
}

//@ func_001A3A90 0x1A3A90
int func_001A3A90(void) {
    return !D_004E18C8[0].b2;
}

//@ func_001A3AB0 0x1A3AB0
int func_001A3AB0(void) {
    return !D_004E18C8[0].b5;
}

//@ func_001A3AD0 0x1A3AD0
int func_001A3AD0(void) {
    return !D_004E18C8[0].b6;
}

//@ func_001A3AF0 0x1A3AF0
int func_001A3AF0(void) {
    int c = D_004E2DF0[0];
    if (D_004E18C8[0].b7) {
        return 0;
    }
    return (u8)(GS->chr[c].bon[9] & ~0x80) >= 3;
}

//@ func_001A3B60 0x1A3B60
int func_001A3B60(void) {
    int c = D_004E2DF0[0];
    if (D_004E18C8[1].b0) {
        return 0;
    }
    return (u8)(GS->chr[c].bon[0x13] & ~0x80) >= 3;
}

//@ func_001A3BD0 0x1A3BD0
int func_001A3BD0(void) {
    int c = D_004E2DF0[0];
    if (D_004E18C8[1].b1) {
        return 0;
    }
    return (u8)(GS->chr[c].bon[0x25] & ~0x80) >= 3;
}

/* the stages' unlocks: for each stage cleared (state >= 2) the characters it unlocks; returns
   the last func_001A60E0 result (r lives in v0 through the loop: the compare chain never uses
   v0, and the guard path sets it to 0) */
//@ func_001A3C40 0x1a3c40
static int func_001A3C40(void) {
    T1AStg k;
    int r = 0;
    for (k = 0; k < 0x18; k++) {
        switch (k) {
        case 0:
            if (GS->r254A[k].f1 >= 2) {
                r = func_001A60E0(0x16);
            }
            break;
        case 3:
            if (GS->r254A[k].f1 >= 2) {
                r = func_001A60E0(7);
            }
            break;
        case 5:
            if (GS->r254A[k].f1 >= 2) {
                r = func_001A60E0(0x12);
            }
            break;
        case 14:
            if (GS->r254A[k].f1 >= 2) {
                r = func_001A60E0(0xE);
            }
            break;
        case 15:
            if (GS->r254A[k].f1 >= 2) {
                r = func_001A60E0(0x13);
                r = func_001A60E0(0xD);
            }
            break;
        case 19:
            if (GS->r254A[k].f1 >= 2) {
                r = func_001A60E0(0x14);
            }
            break;
        case 22:
            if (GS->r254A[k].f1 >= 2) {
                r = func_001A60E0(0xB);
            }
            break;
        case 12:
            if (GS->r254A[k].f1 >= 2) {
                r = func_001A60E0(0xF);
            }
            break;
        case 11:
            if (GS->r254A[k].f1 >= 2) {
                r = func_001A60E0(0x17);
            }
            break;
        case 6:
            if (GS->r254A[k].f1 >= 2) {
                r = func_001A60E0(2);
                r = func_001A60E0(9);
            }
            break;
        case 20:
            if (GS->r254A[k].f1 >= 2) {
                r = func_001A60E0(1);
                r = func_001A60E0(4);
            }
            break;
        case 2:
            if (GS->r254A[k].f1 >= 2) {
                r = func_001A60E0(0xA);
            }
            break;
        case 4:
            if (GS->r254A[k].f1 >= 2) {
                r = func_001A60E0(8);
            }
            break;
        }
    }
    return r;
}

/* stage s may be opened */
static inline int t1a_open_r(T1AStg s) {
    int r = 0;
    switch (s) {
    case 0: case 1: case 2: case 3:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14:
    case 16: case 17:
    case 19: case 20: case 21: case 22: case 23:
        if (GS->r254A[s].f1 >= 2) {
            r = 1;
        }
        break;
    case 4:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[7][3] >= 5) {
            r = 1;
        }
        break;
    case 5:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[9][3] >= 5) {
            r = 1;
        }
        break;
    case 6:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[8][3] >= 2) {
            r = 1;
        }
        break;
    case 7:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[4][3] >= 2) {
            r = 1;
        }
        break;
    case 15:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[0x14][3] >= 2 && D_004DEAB0.f2548[0][3] >= 2) {
            r = 1;
        }
        break;
    case 18:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[0][3] >= 5) {
            r = 1;
        }
        break;
    }
    return r;
}

/* opens the stages - for each stage whose condition holds (played, for six stages also another
   stage's result) the state becomes at least 3, the last id of its row is marked, and the index
   of that id in the row (-1 = none) is kept in f0 / f2; returns the last stage's condition */
//@ func_001A3FA0 0x1a3fa0
static int func_001A3FA0(void) {
    T1AStg s;
    int r;
    u8 *row;
    u8 *q;
    u8 *p;
    int c;
    int i;
    int ok;
    for (s = 0; s < 0x18; s++) {
        row = TBL->stg[s];
        ok = t1a_open_r(s);
        if (ok) {
            p = &GS->r254A[s].f1;
            if (*p < 3) {
                *p = 3;
            }
            c = row[6];
            GS->r2150[c].f8 = 1;
            q = (u8 *)row;
            for (i = 0; i < 6; i++) {
                if (q[i] >= 0x54) {
                    break;
                }
                if (c == q[i]) {
                    r = i;
                    goto done;
                }
            }
            if ((u8)c == c) {
                r = i;
                goto done;
            }
            r = -1;
        done:
            GS->r254A[s].f0 = r;
            GS->r254A[s].f2 = r;
        }
    }
    return ok;
}

/* the game state as seen from stage s's progress record: base + s * 4 */
typedef struct {
    u8 pad[0x254A];
    T1ARec4 r;          /* 0x254A */
} T1ASv;
#define T1A_MIN6(a) ((a) > 6 ? 6 : (a))
/* the index of id c in a stage's row (6 = the last id, -1 = not there) */
static inline int t1a_find(u8 *row, int c) {
    int i;
    for (i = 0; i < 6; i++) {
        if (row[i] >= 0x54) {
            break;
        }
        if (c == row[i]) {
            return i;
        }
    }
    if (row[6] == c) {
        return i;
    }
    return -1;
}

/* the officer id c (< 0x54) is beaten on the current stage - marks it (f8 = 4) and moves the
   stage's progress on: the stage's last id gives state 5, an earlier one only the next index,
   else the next id opens (f8 = 1) or the stage is complete (state 2); returns 1 when nothing is
   left to do on the stage, 0 while an id follows */
//@ func_001A4250 0x1a4250
static int func_001A4250(int c) {
    int s;
    u8 *row;
    T1ASv *g;
    int n;
    int i;
    int ok;
    int r;
    s = D_004E2DC4[0];
    row = TBL->stg[s];
    GS->r2150[c].f8 = 4;
    g = (T1ASv *)((u8 *)GS + s * 4);
    n = g->r.f0;
    ok = 1;
    r = 0;
    i = t1a_find(row, c);
    if (c == row[6]) {
        u8 *p = &g->r.f1;
        if (*p < 5) {
            *p = 5;
        }
        func_001A3FA0();
        func_001A3C40();
        r = 1;
    } else if (i < n) {
        int m = T1A_MIN6(i + 1);
        g->r.f2 = m;
        if (m < 6 && row[m] < 0x54) {
            r = 0;
        } else {
            r = 1;
        }
    } else {
        n = T1A_MIN6(n + 1);
        if (n < 6 && row[n] < 0x54) {
            ok = 0;
        }
        if (ok) {
            u8 *p = &g->r.f1;
            if (*p < 2) {
                *p = 2;
            }
            func_001A3FA0();
            func_001A3C40();
            r = 1;
        } else {
            g->r.f0 = n;
            g->r.f2 = n;
            if (g->r.f0 < 6) {
                c = row[g->r.f0];
                if (c >= 0x54) {
                    c = row[6];
                }
            } else {
                c = row[6];
            }
            GS->r2150[c].f8 = 1;
        }
    }
    return r;
}

/* f08 = v and f0C = max(f0C, f08), f08 read back (batch 148: keeps the original's v1 = 0
   compare and its stray nop; with the parameter the compare is folded away) */
static inline void t1a_set08m(T1APl *q, u32 v) {
    q->f08 = v;
    if (q->f0C < q->f08) {
        q->f0C = q->f08;
    }
}

/* the battle start by game mode (3 / 1: reset; 2: the endless mode's floor step, a reset every
   fifth floor; 0: the stage's unlocks through func_001A4250 first; others: return 0): the
   players' counters and timers, then bits 4..29 of D_004E2F70 and the words after it.
   g is one pointer reused for both gauges (two pointer locals put the second one's base in
   t1, the original's is the later web in a3); n is the floor read once after the wrap */
//@ func_001A4460 0x1a4460
int func_001A4460(void) {
    int ok = 0;
    int r = 0;
    int i;
    int k;
    if (D_004E2DC0[0] == 3) {
        ok = 1;
    } else if (D_004E2DC0[0] == 2) {
        T1AEnt *g0;
        int n;
        g0 = &T1A_BE(0)->g;
        D_004E2FCC[0] = g0->hp;
        D_004E2FCE[0] = g0->f88;
        g0 = &T1A_BE(2)->g;
        D_004E2FD0[0] = g0->hp;
        D_004E2FD2[0] = g0->f88;
        if (++D_004E2FA8[0] == 0x3F2) {
            D_004E2FA8[0] = 0x3E8;
        }
        n = D_004E2FA8[0];
        if ((u32)(D_004E2F80[0] - 8) < 2) {
            s16 f = MIN((s16)n, 999);
            if (D_004E0FF0[0] < f) {
                D_004E0FF0[0] = f;
            }
        }
        if (n % 5 == 0) {
            D_004E2FC8[0] = 0;
            D_004E2FD0[0] = 0;
            D_004E2FD2[0] = 0;
            ok = 1;
        }
    } else if (D_004E2DC0[0] == 0) {
        if (D_004E2F80[0] == 0) {
            r = func_001A4250(stg_cur());
        }
        ok = 1;
    } else if (D_004E2DC0[0] == 1) {
        ok = 1;
    } else {
        return 0;
    }
    if (ok) {
        for (i = 0; i < 2; i++) {
            GS->pl[i].f04 = 0;
            t1a_set08m(&GS->pl[i], 0);
            GS->pl[i].f0C = 0;
            func_001A4A30(i);
            for (k = 0; k < 5; k++) {
                GS->pl[i].f1C &= ~(1 << k);
                GS->pl[i].f20[k] = 0;
            }
            GS->pl[i].f34 = -1;
            GS->pl[i].f38 = 0;
            GS->pl[i].f3A = 0;
            GS->pl[i].f3E = 0;
            GS->mine[i].f4 = 0;
        }
        func_001A2790();
        func_001A27E0();
    }
    for (k = 4; k < 30; k++) {
        D_004E2F70[0] &= ~(1 << k);
    }
    D_004E2F74[0] = 0;
    D_004E2F78[0] = 0;
    D_004E2FAC[0] = 0;
    D_004E2FB0[0] = 0;
    return r;
}

/* the officers player p took into the battle are free again */
/* (the mine slots are read through the GameState member here; the cast view gives other code) */
static inline void t1a_free(int want) {
    int i;
    int k;
    for (i = 0; i < 0x36; i++) {
        if (want == GS->off[i].own) {
            GS->off[i].own = 0;
            for (k = 0; k < 2; k++) {
                if (i == D_004DEAB0.f43D0[k].f0) {
                    D_004DEAB0.f43D0[k].f0 = 0x36;
                }
            }
        }
    }
}


//@ func_001A4800 0x1A4800
void func_001A4800(int p, int it) {
    int other = p == 0 ? 2 : 1;
    u8 *own = &GS->off[it].own;
    int want;
    if (other == *own) {
        T1ASide o = p == 0 ? T1A_S1 : T1A_S0;
        *own = 0;
        GS->mine[o].f0 = 0x36;
    }
    want = p == 0 ? 1 : 2;
    t1a_free(want);
    GS->mine[p].f0 = it;
    *own = want;
}

//@ func_001A4910 0x1A4910
void func_001A4910(int p) {
    int want = p == 0 ? 1 : 2;
    int i;
    int k;
    for (i = 0; i < 0x36; i++) {
        if (want == GS->off[i].own) {
            GS->off[i].own = 0;
            for (k = 0; k < 2; k++) {
                if (i == D_004DEAB0.f43D0[k].f0) {
                    D_004DEAB0.f43D0[k].f0 = 0x36;
                }
            }
        }
    }
}

/* looks the officer player p has taken into battle up in the officer table (own = 1 / 2) and
   keeps its index */
//@ func_001A4990 0x1a4990
static void func_001A4990(int p) {
    int want = p == 0 ? 1 : 2;
    int i;
    for (i = 0; i < 0x36; i++) {
        if (want == GS->off[i].own) {
            GS->mine[p].f0 = i;
        }
    }
}

//@ func_001A49F0 0x1A49F0
void func_001A49F0(void) {
    D_004E2DF0[0] = 0x1A;
    D_004E2E38[0] = 0x1A;
    D_004E2F70[0] = (D_004E2F70[0] | 1) & ~2;
}

//@ func_001A4A30 0x1A4A30
void func_001A4A30(int p) {
    int c = GS->pl[p].chara;
    if (c < 0x1A) {
        if (GS->chr[c].lv < 0x31) {
            u32 d = GS->chr[c].exp - TBL->exp[GS->chr[c].lv];
            if (d < 100000) {
                GS->pl[p].f10 = d;
            }
        } else {
            GS->pl[p].f10 = 0;
        }
    } else {
        GS->pl[p].f10 = 0;
    }
}

/* the game state as seen from one timer of a player: a T1AGv + k * 4 */
typedef struct {
    u8 pad[0x4360];
    u32 t;              /* 0x4360 = T1APl.f20[k] */
} T1AGt;
/* the level of a running item effect */
typedef enum { T1A_LV0, T1A_LV1, T1A_LV2 } T1ALv;

/* the item effects of both players, once per frame - per player the battle entry's scale and
   effect bits are reset, then each of the five timers that runs is counted down (-1 = for ever)
   and gives its effect (scale x / y, gauge, f11) with the level 2 in its last 300 frames, else
   1; then the frame counter and the pending bits of D_004E2F70 */
//@ func_001A4AD0 0x1a4ad0
void func_001A4AD0(void) {
    int p;
    if (D_0039C4A8 == 0 && !(D_004E2F70[0] & 0x2BE0000) && !ready_4E5BCE()) {
        for (p = 0; p < 2; p++) {
            T1ASide s;
            T1ABe *e;
            T1AEnt *g;
            T1ASc *sc;
            int k;
            T1AGv *v = (T1AGv *)((u8 *)GS + p * 0x48);
            func_001A1EB0(p);
            s = p == 0 ? T1A_S0 : T1A_S1;
            e = T1A_BE(s);
            g = &e->g;
            sc = &e->sc;
            e->sc.x = 1.0f;
            e->sc.y = 1.0f;
            e->sc.f11 = 0;
            e->fBC &= 0xC7FFFFFF;
            for (k = 0; k < 5; k++) {
                u32 bit = 1 << k;
                if (bit & v->pl.f1C) {
                    u32 *t = &((T1AGt *)((u8 *)(k * 4) + (u32)v))->t;
                    if (*t != -1) {
                        *t = MAX(*t, 1) - 1;
                    }
                    if (v->pl.f20[k] == 0) {
                        v->pl.f1C &= ~bit;
                    } else {
                        T1ALv lv;
                        if (v->pl.f20[k] < 300) {
                            lv = T1A_LV2;
                        } else {
                            lv = T1A_LV1;
                        }
                        if (k == 1) {
                            D_00583100.r[p].b0 = lv;
                            sc->x = 2.0f;
                            e->fBC |= 0x8000000;
                        } else if (k == 2) {
                            D_00583100.r[p].b1 = lv;
                            sc->y = 2.0f;
                            e->fBC |= 0x10000000;
                        } else if (k == 3) {
                            D_00583100.r[p].b3 = lv;
                            g->f88 = g->f86;
                        } else if (k == 4) {
                            D_00583100.r[p].b2 = lv;
                            sc->f11 = 1;
                            e->fBC |= 0x20000000;
                        }
                    }
                }
            }
            if ((D_004E2F70[0] & 8) && v->pl.f43 == 9) {
                g->f88 = MAX((s16)MIN(g->f86, 0), 0);
            }
        }
    }
    {
        u64 n = D_004E0BFC[0] + 1UL;
        if (n > 0xCDFE5C4) {
            n = 0xCDFE5C4;
        }
        D_004E0BFC[0] = n;
    }
    D_004E2F70[0] &= ~D_004E2F78[0];
    D_004E2F70[0] |= D_004E2F74[0];
    D_004E2F78[0] = 0;
    D_004E2F74[0] = 0;
}

/* func_001A4E30: batch 285 (study 294 Part B) - the player stores in the natural order, the tail words through their own symbols */
//@ func_001A4E30 0x1a4e30
void func_001A4E30(void) {
    func_00118BC0(&D_004DEAB0, 0x452C);
    func_001A6F70();
    D_004E2DC0[0] = 8;
    GS->pl[0].chara = 0x1A;
    GS->pl[0].f34 = -1;
    GS->pl[0].f38 = 0;
    GS->pl[0].f3A = 0;
    GS->pl[0].f3E = 0;
    GS->pl[0].f42 = 0;
    GS->mine[0].f0 = 0x36;
    GS->pl[1].chara = 0x1A;
    GS->pl[1].f34 = -1;
    GS->pl[1].f38 = 0;
    GS->pl[1].f3A = 0;
    GS->pl[1].f3E = 0;
    GS->pl[1].f42 = 0;
    GS->mine[1].f0 = 0x36;
    func_001A4800(0, 0);
    func_001A4800(1, 0xC);
    func_001A2790();
    func_001A27E0();
    D_004E2F70[0] = 0;
    D_004E2F74[0] = 0;
    D_004E2F78[0] = 0;
    D_004E2F7C[0] = 0;
    D_004E2F80[0] = 0;
    D_004E2FCC[0] = 0;
    D_004E2FCE[0] = 0;
    D_004E2FD0[0] = 0;
    D_004E2FD2[0] = 0;
}

//@ func_001A4F60 0x1A4F60
void func_001A4F60(void) {
}

/* func_001A4F70: batch 285 (study 294 Part B) - the six tail words each through its own symbol, not the GS view */
//@ func_001A4F70 0x1a4f70
void func_001A4F70(void) {
    int i;
    int k;
    if (D_004E2DC0[0] != 3) {
        GS->pl[0].f42 = 0;
        GS->pl[1].f42 = 4;
    }
    for (i = 0; i < 2; i++) {
        GS->pl[i].f04 = 0;
        t1a_set08m(&GS->pl[i], 0);
        GS->pl[i].f0C = 0;
        func_001A4A30(i);
        for (k = 0; k < 5; k++) {
            GS->pl[i].f1C &= ~(1 << k);
            GS->pl[i].f20[k] = 0;
        }
        GS->pl[i].f34 = -1;
        GS->pl[i].f38 = 0;
        GS->pl[i].f3A = 0;
        GS->pl[i].f44.b0 = 0;
        GS->pl[i].f3E = 0;
        GS->mine[i].f4 = 0;
    }
    func_001A2790();
    func_001A27E0();
    D_004E2F80[0] = 0;
    D_004E2FAC[0] = 0;
    D_004E2FB0[0] = 0;
    D_004E2FD4[0] = 0;
    D_004E2FD6[0] = 0;
    D_004E2FD9[0] = 0;
}

extern u8 D_004E2FD8[];             /* = GS->f4528, the battle count */

/* the new-game reset of both players (as func_001A4F70, plus the character, f10 and the officer
   taken) and of the battle words, then func_001A4990 for both players */
//@ func_001A50E0 0x1a50e0
void func_001A50E0(void) {
    int i;
    int k;
    GS->pl[0].f42 = 0;
    GS->pl[1].f42 = 4;
    D_004E2FC4[0] = 0;
    D_004E2FC8[0] = 0;
    for (i = 0; i < 2; i++) {
        GS->pl[i].chara = 0x1A;
        GS->pl[i].f04 = 0;
        t1a_set08m(&GS->pl[i], 0);
        GS->pl[i].f0C = 0;
        GS->pl[i].f10 = 0;
        for (k = 0; k < 5; k++) {
            GS->pl[i].f1C &= ~(1 << k);
            GS->pl[i].f20[k] = 0;
        }
        GS->pl[i].f34 = -1;
        GS->pl[i].f38 = 0;
        GS->pl[i].f3A = 0;
        GS->pl[i].f3E = 0;
        GS->pl[i].f42 = 0;
        GS->mine[i].f0 = 0x36;
        GS->mine[i].f4 = 0;
    }
    func_001A2790();
    func_001A27E0();
    D_004E2F70[0] = 0;
    D_004E2F74[0] = 0;
    D_004E2F78[0] = 0;
    D_004E2F7C[0] = 0;
    D_004E2F80[0] = 0;
    D_004E2FA8[0] = 0;
    D_004E2FAC[0] = 0;
    D_004E2FB0[0] = 0;
    D_004E2FD8[0] = 0;
    func_001A4990(0);
    func_001A4990(1);
}

//@ func_001A5260 0x1A5260
u8 *func_001A5260(u8 *dst) {
    func_00118E30(dst, &D_004DEAB0, 0x452C);
    return dst + 0x452C;
}

/* a load: the game state from the save buffer src, the options kept - the two pad set-ups, the
   setting bits and the five setting bytes are saved in front of the copy and written back */
typedef struct { T1APad p[2]; } T1APads;
typedef struct {
    T1APads pads;       /* 0x00 */
    T1ASnd b;          /* 0x24: only its bits are used */
} T1ASave2;

static inline void t1a_getb(T1ASnd *q) {
    q->b0 = D_004E18F0.b0;
    q->b1 = D_004E18F0.b1;
    q->b2 = D_004E18F0.b2;
    q->f3 = D_004E18F0.f3;
    q->f5 = D_004E18F0.f5;
    q->g0 = D_004E18F0.g0;
}

//@ func_001A52A0 0x1A52A0
void func_001A52A0(u8 *src) {
    T1ASave2 sv;
    u8 f2, f3, f4;
    s8 f5, f6;

    sv.pads = *(T1APads *)&D_004DEAB0.pad2E16[6];
    t1a_getb(&sv.b);
    f2 = D_004E18F2[0];
    f3 = D_004E18F3[0];
    f4 = D_004E18F4[0];
    f5 = D_004E18F5[0];
    f6 = D_004E18F6[0];
    func_00118E30(&D_004DEAB0, src, 0x452C);
    *(T1APads *)&D_004DEAB0.pad2E16[6] = sv.pads;
    D_004E18F0.b0 = sv.b.b0;
    D_004E18F0.b1 = sv.b.b1;
    D_004E18F0.b2 = sv.b.b2;
    D_004E18F0.f3 = sv.b.f3;
    D_004E18F0.f5 = sv.b.f5;
    D_004E18F0.g0 = sv.b.g0;
    D_004E18F2[0] = f2;
    D_004E18F3[0] = f3;
    D_004E18F4[0] = f4;
    D_004E18F5[0] = f5;
    D_004E18F6[0] = f6;
}

/* the save record of the battle settings (12 bytes) */
typedef struct {
    int f0;             /* 0x0 */
    s16 f4;             /* 0x4 */
    u8 f6;              /* 0x6 */
    u8 f7;              /* 0x7 */
    u8 f8;              /* 0x8 */
    u8 f9;              /* 0x9 */
    u8 fA;              /* 0xA */
    u8 fB;              /* 0xB */
} T1ASave;

//@ func_001A5570 0x1A5570
u8 *func_001A5570(u8 *dst) {
    T1ASave r;
    r.f0 = D_004E2FAC[0];
    r.f4 = D_004E2FA8[0];
    r.f6 = D_004E2DC0[0];
    r.f7 = D_004E2DC4[0];
    r.f8 = stg_cur();
    r.f9 = D_004E18C5[0];
    r.fA = D_004E2DF0[0];
    r.fB = D_004E2E38[0];
    func_00118E30(dst, &r, 0xC);
    return dst + 0xC;
}

//@ func_001A5640 0x1A5640
void func_001A5640(u8 *dst, u8 *src) {
    func_00118E30(dst, src, 0xC);
}

//@ func_001A5660 0x1A5660
int func_001A5660(int ch) {
    T1AChr *c = &GS->chr[ch];
    int s = c->st.v[0];
    if (t1a_on(c->bon[9])) {
        s += (u8)(c->bon[9] & ~0x80) * TBL->kind[9][7];
    }
    if (t1a_on(c->bon[0])) {
        s += (u8)(c->bon[0] & ~0x80) * TBL->kind[0][7];
    }
    return s + func_0019D650(ch, 0);
}

//@ func_001A5740 0x1A5740
int func_001A5740(int ch) {
    T1AChr *c = &GS->chr[ch];
    int s = c->st.v[1];
    if (t1a_on(c->bon[1])) {
        s += (u8)(c->bon[1] & ~0x80) * TBL->kind[1][7];
    }
    if (t1a_on(c->bon[9])) {
        s += (u8)(c->bon[9] & ~0x80) * TBL->kind[9][7];
    }
    return s + func_0019D650(ch, 1);
}

#define T1A_STAT(name, k)                                                   \
int name(int ch) {                                                          \
    T1AChr *c = &GS->chr[ch];                                               \
    int s = c->st.v[k];                                                     \
    if (t1a_on(c->bon[9])) {                                                \
        s += (u8)(c->bon[9] & ~0x80) * 4;                                   \
    }                                                                       \
    if (t1a_on(c->bon[k])) {                                                \
        s += (u8)(c->bon[k] & ~0x80) * TBL->kind[k][7];                     \
    }                                                                       \
    return s + func_0019D650(ch, k);                                        \
}

//@ func_001A5820 0x1A5820
T1A_STAT(func_001A5820, 2)

//@ func_001A5900 0x1A5900
T1A_STAT(func_001A5900, 3)

//@ func_001A59E0 0x1A59E0
T1A_STAT(func_001A59E0, 4)

//@ func_001A5AC0 0x1A5AC0
T1A_STAT(func_001A5AC0, 5)

//@ func_001A5BA0 0x1A5BA0
T1A_STAT(func_001A5BA0, 6)

//@ func_001A5C80 0x1A5C80
T1A_STAT(func_001A5C80, 7)

#define T1A_OSTAT(name, k)                                                  \
int name(int i) {                                                           \
    int s = GS->off[i].st.v[k];                                             \
    int n = func_0019D550(i, k);                                            \
    if (n > 0) {                                                            \
        s += n * TBL->kind[k][7];                                           \
    }                                                                       \
    return s;                                                               \
}

//@ func_001A5D60 0x1A5D60
T1A_OSTAT(func_001A5D60, 0)

//@ func_001A5DD0 0x1A5DD0
T1A_OSTAT(func_001A5DD0, 1)

//@ func_001A5E40 0x1A5E40
T1A_OSTAT(func_001A5E40, 2)

//@ func_001A5EB0 0x1A5EB0
T1A_OSTAT(func_001A5EB0, 3)

//@ func_001A5F20 0x1A5F20
T1A_OSTAT(func_001A5F20, 4)

//@ func_001A5F90 0x1A5F90
T1A_OSTAT(func_001A5F90, 5)

//@ func_001A6000 0x1A6000
T1A_OSTAT(func_001A6000, 6)

//@ func_001A6070 0x1A6070
T1A_OSTAT(func_001A6070, 7)

/* the stage of character c (0x18 = none) */
static inline int t1a_cstg(int c) {
    int k = 0;
    switch (c) {
    case 0: k = 0; break;
    case 1: k = 1; break;
    case 2: k = 2; break;
    case 3: k = 3; break;
    case 4: k = 4; break;
    case 5: k = 5; break;
    case 6: k = 0x18; break;
    case 7: k = 6; break;
    case 8: k = 7; break;
    case 9: k = 8; break;
    case 10: k = 9; break;
    case 11: k = 10; break;
    case 12: k = 0x18; break;
    case 13: k = 11; break;
    case 14: k = 12; break;
    case 15: k = 13; break;
    case 16: k = 14; break;
    case 17: k = 15; break;
    case 18: k = 16; break;
    case 19: k = 17; break;
    case 20: k = 18; break;
    case 21: k = 19; break;
    case 22: k = 20; break;
    case 23: k = 21; break;
    case 24: k = 22; break;
    case 25: k = 23; break;
    }
    return k;
}

/* unlock character c (0 = it was unlocked already): its bit, fEA, its stage; when every
   character but 6 and 12 is unlocked, character 0x19 and stage 0x17 too. The bit array
   through the direct member first (D_004E0BF4), the loop through the cast view; k is one
   variable for the stage and then the stage's first id (a separate local for the id swaps
   the id and the constant 1) */
//@ func_001A60E0 0x1a60e0
int func_001A60E0(int c) {
    int k;
    int i;
    if (D_004DEAB0.flags[c >> 3] & (u8)(1 << (c % 8))) {
        return 0;
    }
    D_004DEAB0.flags[c >> 3] |= (u8)(1 << (c % 8));
    if (c == 6 || c == 12) {
        GS->chr[c].fEA = 0;
    } else {
        GS->chr[c].fEA = 1;
    }
    k = t1a_cstg(c);
    if (k != 0x18) {
        if (GS->r254A[k].f1 == 0) {
            if (GS->r254A[k].f1 <= 0) {
                GS->r254A[k].f1 = 1;
            }
            k = TBL->stg[k][0];
            GS->r2150[k].f8 = 1;
        }
    }
    for (i = 0; i < 0x19; i++) {
        if (i != 6 && i != 12 && !(GS->flags[i >> 3] & (u8)(1 << (i % 8)))) {
            return 1;
        }
    }
    if (!(D_004DEAB0.flags[3] & 2)) {
        D_004DEAB0.flags[3] |= 2;
        D_004DEAB0.chara[0x1A].pad0[2] = 1;     /* GS->chr[0x19].fEA (D_004E02AA) as a direct member */
        if (D_004DEAB0.f2548[0x17][3] == 0) {
            if (D_004DEAB0.f2548[0x17][3] <= 0) {
                D_004DEAB0.f2548[0x17][3] = 1;
            }
            k = D_00378680[0x1400 + 0x17 * 0xE];
            GS->r2150[k].f8 = 1;
        }
    }
    return 1;
}

/* sets up character c for a new game - clears the record, copies the eight stats of the constant
   table, empties the eight items (id 0x7F), then item 0 = the character's own weapon (id c * 4)
   with its bit in the items-seen array and the four start bonuses of the table (kind < 0x28; bit
   7 of the bonus byte stays) */
//@ func_001A63F0 0x1a63f0
void func_001A63F0(int c) {
    int k;
    GameChara *h;
    GcItem it;
    T1ASt *r = &TBL->cst[c];
    GameChara *g = (GameChara *)&D_004DEAB0 + c;
    u32 *st = (u32 *)g + 1;
    func_00118BC0(st, 0xEC);
    for (k = 0; k < 8; k++) {
        ((u32 *)g)[1 + k] = r->v[k];
    }
    g->f24 = 0;
    g->f28 = 0;
    it.id = 0x7F;
    h = &D_004DEAB0.chara[c];
    for (k = 0; k < 8; k++) {
        h->r[k] = it;
    }
    it.id = c * 4;
    it.f1 = 0;
    for (k = 0; k < 8; k++) {
        it.v[k] = 0xA;
        it.v[8 + k] = 0;
    }
    it.n = 0;
    h->r[0] = it;
    h->fC4 = 0;
    D_004E188E[it.id >> 3] |= (u8)(1 << (it.id % 8));
    for (k = 0; k < 4; k++) {
        if (D_00378680[0x1554 + c * 0x20 + k] < 0x28) {
            u8 v = D_00378680[0x1558 + c * 0x20 + k];
            v |= g->fC5[D_00378680[0x1554 + c * 0x20 + k]] & 0x80;
            g->fC5[D_00378680[0x1554 + c * 0x20 + k]] = v;
        }
    }
}

/* Sets character c back to its start values: the eight stats of the constant table, experience
   and level 0, the bonus bytes 0, then the four start bonuses of the table (kind < 0x28) */
//@ func_001A6730 0x1a6730
void func_001A6730(int c) {
    int k;
    for (k = 0; k < 8; k++) {
        GS->chr[c].st.v[k] = TBL->cst[c].v[k];
    }
    GS->chr[c].exp = 0;
    GS->chr[c].lv = 0;
    for (k = 0; k < 0x28; k++) {
        GS->chr[c].bon[k] = 0;
    }
    GS->chr[c].fE9 = 0;
    for (k = 0; k < 4; k++) {
        if (D_00378680[0x1554 + c * 0x20 + k] < 0x28) {
            u8 v = D_00378680[0x1558 + c * 0x20 + k];
            v |= GS->chr[c].bon[D_00378680[0x1554 + c * 0x20 + k]] & 0x80;
            GS->chr[c].bon[D_00378680[0x1554 + c * 0x20 + k]] = v;
        }
    }
}

//@ func_001A6840 0x1A6840
static void func_001A6840(int i) {
    int k;
    T1ASt *r = &TBL->ost[i];
    T1AOff *o = &GS->off[i];
    func_00118BC0(o, 0x2C);
    o->st.v[0] = r->v[0];               /* the first word through the cleared record's address */
    for (k = 1; k < 8; k++) {
        GS->off[i].st.v[k] = r->v[k];
    }
    GS->off[i].exp = 0;
    GS->off[i].lv = 0;
}

/* stage k is open from the start: unlock bit, state at least 1, its first id marked (f8 = 2);
   the GameState bytes through direct members (a lui per access), the first id through the
   table symbol (D_00378680 + 0x1400 + 0xE * k folds into %lo); c is one local reused for every
   stage (a block-local c per stage swaps its register with the constant 2) */
#define T1A_OPEN(k, f, bit)                                     \
    D_004DEAB0.flags[f] |= bit;                                 \
    if (D_004DEAB0.f2548[k][3] <= 0) {                          \
        D_004DEAB0.f2548[k][3] = 1;                             \
    }                                                           \
    c = D_00378680[0x1400 + (k) * 0xE];                         \
    GS->r2150[c].f8 = 2;

//@ func_001A6900 0x1A6900
static void func_001A6900(void) {
    int i;
    int c;
    for (i = 0; i < 0x1A; i++) {
        func_001A63F0(i);
    }
    for (i = 0; i < 0x36; i++) {
        func_001A6840(i);
    }
    T1A_OPEN(0, 0, 1)
    T1A_OPEN(3, 0, 8)
    T1A_OPEN(5, 0, 0x20)
    T1A_OPEN(14, 2, 1)
    T1A_OPEN(15, 2, 2)
    T1A_OPEN(19, 2, 0x20)
    T1A_OPEN(22, 3, 1)
}

//@ func_001A6BB0 0x1A6BB0
static void func_001A6BB0(void) {
    int i;
    GS->f2E15 = 1;
    for (i = 0; i < 0x18; i++) {
        GS->r254A[i].f0 = 0;
        GS->r254A[i].f2 = 0;
    }
    GS->l2E0A[3] = 0x36;
    GS->l2E0A[4] = 0x36;
    GS->l2E0A[5] = 0x36;
    GS->l2E0A[6] = 0x36;
    GS->l2E0A[7] = 0x36;
    GS->l2E12[0] = 0x10;
    GS->l2E12[1] = 0x10;
    GS->l2E12[2] = 0x10;
    GS->l2E0A[0] = 0;
    GS->bits[0x30] |= 1;
    GS->l2E0A[1] = 0xC;
    GS->bits[0x31] |= 0x10;
    GS->l2E0A[2] = 0x1B;
    GS->bits[0x33] |= 8;
    GS->bits[0x1A] |= 0x20;
    GS->bits[0x1F] |= 4;
}

//@ func_001A6CF0 0x1A6CF0
void func_001A6CF0(int p) {
    int i;
    for (i = 0; i < 0x10; i++) {
        GS->pad[p].key[i] = 10;
    }
    GS->pad[p].key[7] = 0;
    GS->pad[p].key[4] = 1;
    GS->pad[p].key[5] = 2;
    GS->pad[p].key[3] = 3;
    GS->pad[p].key[2] = 4;
    GS->pad[p].key[6] = 5;
    GS->pad[p].key[1] = 6;
    GS->pad[p].key[0] = 7;
    GS->pad[p].key[0xB] = 8;
    GS->pad[p].key[9] = 9;
}

//@ func_001A6DA0 0x1A6DA0
static void func_001A6DA0(int p) {
    func_001A6CF0(p);
    GS->pad[p].key[0x10] = 0;
    GS->pad[p].fl.b0 = 0;
    GS->pad[p].fl.b1 = 1;
    GS->pad[p].fl.b2 = 1;
}

/* the option defaults: every bitfield through the symbol D_004E18F0 (a lui per store; the cast
   view GS->snd keeps one address register) in the store order b0, b1, b2, f3, f5, g0 */
//@ func_001A6E30 0x1A6E30
static void func_001A6E30(void) {
    int a;
    int b;
    func_001A6DA0(0);
    func_001A6DA0(1);
    D_004E18F0.b0 = 0;
    D_004E18F0.b1 = 1;
    D_004E18F0.b2 = 0;
    D_004E18F0.f3 = 1;
    D_004E18F0.f5 = 1;
    D_004E18F0.g0 = 2;
    func_00245A50(2);
    D_004E18F0.pad[0] = 0xF;
    func_0017C270(0xF, 0);
    D_004E18F0.pad[1] = 0xF;
    func_00245070(0xF);
    D_004E18F0.pad[2] = 0xF;
    func_002446F0(0xF);
    func_00100F60(&a, &b);
    D_004E18F0.pad[3] = a;
    D_004E18F0.pad[4] = b;
}

//@ func_001A6F70 0x1A6F70
static void func_001A6F70(void) {
    func_00118BC0(&GS->f2E48, 0xA64);
    func_00118BC0(&D_004DEAB0, 0x2E48);
    GS->f0000 = 0x846;
    func_001A6900();
    func_001A6BB0();
    func_001A6E30();
}

extern u32 D_004E18F8[];
extern u8 D_004E1889[];
extern u8 D_004E188A[];
extern u8 D_004E188B[];
extern u8 D_004E188C[];
extern u8 D_004E188D[];
/* byte i of the game state's block at 0x25AA */
static inline T1AByte *t1a_byte(int i) {
    return &GS->f25AA[i];
}

/* Saves the board block into the first save copy of the game state (0x2E48): the money words,
   the byte arrays, and both players' characters and officers */
//@ func_001A6FD0 0x1a6fd0
void func_001A6FD0(void) {
    T1ABuf *b = &GS->bd.buf;
    T1ABd *d;
    int i;
    b->money = D_004E0BF8[0];
    b->f4 = D_004E0BFC[0];
    for (i = 0; i < 0x801; i++) {
        b->a[i] = *t1a_byte(i);
    }
    for (i = 0; i < 0x11; i++) {
        b->b[i] = D_004DEAB0.pad2648[0x2DBE - 0x2648 + i];
    }
    for (i = 0; i < 10; i++) {
        b->c[i] = D_004DEAB0.pad2648[0x2DCF - 0x2648 + i];
    }
    b->d[0] = D_004E1889[0];
    b->d[1] = D_004E188A[0];
    b->d[2] = D_004E188B[0];
    b->d[3] = D_004E188C[0];
    b->d[4] = D_004E188D[0];
    d = &GS->bd;
    for (i = 0; i < 2; i++) {
        d->ch[i] = GS->pl[i].chara;
        if (d->ch[i] < 0x1A) {
            GS->bd.chr[i] = GS->chr[d->ch[i]];
        }
        d->of[i] = GS->mine[i].f0;
        if (d->of[i] < 0x36) {
            GS->bd.off[i] = GS->off[d->of[i]];
        }
    }
    D_004E18F8[0] = GS->f0000;
}

void func_001A7570(void);

/* Puts the first save copy (0x2E48) back into the game state when its first word fits, the
   inverse of func_001A6FD0 */
//@ func_001A72A0 0x1a72a0
void func_001A72A0(void) {
    T1ABuf *b;
    T1ABd *d;
    int i;
    if (D_004E18F8[0] == GS->f0000) {
        b = &GS->bd.buf;
        D_004E0BF8[0] = b->money;
        D_004E0BFC[0] = b->f4;
        for (i = 0; i < 0x801; i++) {
            *t1a_byte(i) = b->a[i];
        }
        for (i = 0; i < 0x11; i++) {
            D_004DEAB0.pad2648[0x2DBE - 0x2648 + i] = b->b[i];
        }
        for (i = 0; i < 10; i++) {
            D_004DEAB0.pad2648[0x2DCF - 0x2648 + i] = b->c[i];
        }
        D_004E1889[0] = b->d[0];
        D_004E188A[0] = b->d[1];
        D_004E188B[0] = b->d[2];
        D_004E188C[0] = b->d[3];
        D_004E188D[0] = b->d[4];
        d = &GS->bd;
        for (i = 0; i < 2; i++) {
            if (d->ch[i] < 0x1A) {
                GS->chr[d->ch[i]] = GS->bd.chr[i];
            }
            if (d->of[i] < 0x36) {
                GS->off[d->of[i]] = GS->bd.off[i];
            }
        }
        func_001A7570();
    }
}

//@ func_001A7570 0x1A7570
void func_001A7570(void) {
    GS->f2E48 = 0;
}

/* Saves the board block into the second save copy of the game state (0x38AC), as func_001A6FD0
   does into the first */
//@ func_001A7580 0x1a7580
void func_001A7580(void) {
    T1ASnap *s = &GS->sn2;
    int i;
    s->bd.buf.money = D_004E0BF8[0];
    s->bd.buf.f4 = D_004E0BFC[0];
    for (i = 0; i < 0x801; i++) {
        s->bd.buf.a[i] = *t1a_byte(i);
    }
    for (i = 0; i < 0x11; i++) {
        s->bd.buf.b[i] = D_004DEAB0.pad2648[0x2DBE - 0x2648 + i];
    }
    for (i = 0; i < 10; i++) {
        s->bd.buf.c[i] = D_004DEAB0.pad2648[0x2DCF - 0x2648 + i];
    }
    s->bd.buf.d[0] = D_004E1889[0];
    s->bd.buf.d[1] = D_004E188A[0];
    s->bd.buf.d[2] = D_004E188B[0];
    s->bd.buf.d[3] = D_004E188C[0];
    s->bd.buf.d[4] = D_004E188D[0];
    for (i = 0; i < 2; i++) {
        s->bd.ch[i] = GS->pl[i].chara;
        if (s->bd.ch[i] < 0x1A) {
            s->bd.chr[i] = GS->chr[s->bd.ch[i]];
            {
                int j;
                for (j = 0; j < 8; j++) {
                    s->bd.chr[i].st.v[j] = GS->chr[s->bd.ch[i]].st.v[j];
                }
            }
        }
        s->bd.of[i] = GS->mine[i].f0;
        if (s->bd.of[i] < 0x36) {
            s->bd.off[i] = GS->off[s->bd.of[i]];
        }
    }
    s->f0 = GS->f0000;
}
