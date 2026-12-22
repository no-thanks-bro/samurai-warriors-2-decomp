/* StatePostBattle.c -- 0x22AF30-0x22FAA0 (19 functions, 0x4B70 bytes).
   The post-battle state (state 0x12 of the state table at .rodata 0x374588: init
   func_0022D460, exit func_0022DA90, update func_0022DAF0, func_0022F5C0, draw func_0022F5D0).
   It takes the battle result of each player (experience, items, money, the stage record),
   runs the result pages (W.f04) and draws them through ScenePreBattle-side drawing functions
   (func_002C....). Written from scratch as a staging file (batch 74), promoted in batch 77.
   Notes: docs/notes/batch74.md, docs/notes/batch77.md.

   Status: 19 of 19 functions MATCH: the small ones func_0022B490 .. func_0022F5C0
   (func_0022BD20 in batch 311), func_0022BE00 (batch 84's colour rule, applied in batch 85),
   func_0022AF30 (0x560, batch 83), func_0022C6A0 (0x5E0), func_0022CC80 (0x320), func_0022CFA0
   (0x4C0), func_0022D460 (0x630), func_0022F5D0 (0x4D0) and func_0022DAF0 (0x1AD0, batch 311).
   func_0022BEA0 last (batch 313).
   No pragmas.

   Data (docs/notes/batch74.md):
     .bss    0x597C20-0x598480: ONE work block `SpoWork W` (D_00597C20). The original reaches
             its per-player arrays from the first label (`%lo(D_00597C20)` + p * size + offset)
             and every other label of the range is a constant member (`%lo(D_00597C20 + off)`),
             so it is declared as one struct extern and every access is a member
     .rodata from C: jtbl_0037BEA0 (func_0022C3E0), "StatePostBattle.c" D_0037BF50 and
             jtbl_0037BF70 (func_0022D460), the three tables 0x37BFA0, 0x37BFC0, 0x37BFF0
             (func_0022DAF0); the message table D_00388EC0 (types.h) and
             the character table D_00378680 are externs */

#include "common.h"
#include "macros.h"
#include "types.h"
#include "SeManager.h"      /* func_00244890 */
#include "linkdata.h"       /* func_001026A0 / 0x102E90 */
#include "tu_0017BFE0.h"    /* func_0017C150 / 0x17C170 */
#include "BriefingCmnParts.h" /* func_0031DD00 / 0x31DD50 */
#include "saveload.h"       /* func_00323100, func_0031FE60 */
#include "StateShop.h"      /* func_002E60D0 */
#include "tu_002C2160.h"    /* func_002C2810 / 0x2CC990 (batch 189) */
#include "tu_003524F0.h"    /* func_00352660 (batch 229; was in types.h) */
#include "tu_0030BFF0.h"    /* func_00311E40 (T310Pl *; batch 213), func_00310490 / 0x310830 (T310Val *;
                               batch 219) */

/* ---- types ---- */

/* an item record (0x13 bytes; StatePreBattle.c SpbItem, ScenePreBattle.c PbItem) */
typedef struct {
    u8 id;          /* 0x00 */
    u8 f1;          /* 0x01 */
    u8 k[8];        /* 0x02 */
    u8 v[8];        /* 0x0A */
    u8 f12;         /* 0x12 */
} SpoItem;

/* an item dropped in the battle (D_004DEAB0 + 0x43E0, 8 of them) */
typedef struct {
    SpoItem it;     /* 0x00 */
    u8 owner;       /* 0x13 player, 2 = nobody */
} SpoDrop;          /* 0x14 */

/* a (kind, value) pick-up: D_004DEAB0 + 0x4480 (8 of them) and the work block's b[].e[] */
typedef struct {
    int id;         /* 0x0 */
    u8 v;           /* 0x4 */
    u8 f5;          /* 0x5 */
    u8 pad6[2];
} SpoGet;           /* 8 */

/* a character's status block (GameChara + 4) */
typedef struct {
    int f00;        /* +0x00 (chara + 0x04) */
    int f04[7];     /* +0x04 (chara + 0x08) */
    int exp;        /* +0x20 (chara + 0x24) */
    u8 lv;          /* +0x24 (chara + 0x28) level */
} SpoStat;          /* 0x28 */

/* types.h GameChara (0xEC) as this unit reads it */
typedef struct {
    u8 pad0[4];
    SpoStat st;         /* 0x04 */
    SpoItem r[8];       /* 0x2C the items carried (func_0022DAF0) */
    u8 padC4[0xC5 - 0xC4];
    u8 fC5[0x27];       /* 0xC5 per item kind (bit 7 kept) */
} SpoChara;             /* 0xEC */

/* types.h GsPlayer (0x48) as this unit reads it */
typedef struct {
    int chara;          /* 0x00 */
    int f04;            /* 0x04 */
    u8 pad08[4];
    int f0C;            /* 0x0C */
    u8 pad10[0x3E - 0x10];
    u16 f3E;            /* 0x3E */
    u8 pad40[8];
} SpoGsPl;              /* 0x48 */

/* each player's own item (StatePreBattle.c SpbMine) */
typedef struct {
    int f0;
    u32 f4;
} SpoMine;

/* the best result of each stage (D_004DEAB0 + 0x2150, by stage) */
typedef struct {
    u32 f0;         /* 0x0 kept smaller (SpoC.f84) */
    u32 f4;         /* 0x4 kept bigger (SpoC.f80) */
    u8 f8;
    u8 f9;          /* 0x9 kept smaller (SpoC.f94, the rank) */
    u8 padA[2];
} SpoStg;           /* 0xC */

/* 4-byte records at D_004DEAB0 + 0x2548 indexed by D_004E2DC4 */
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} SpoB4;

/* the game state block D_004DEAB0 (types.h GameState) as this unit reads it */
typedef struct {
    SpoChara chara[0x24];       /* 0x0000 */
    u8 pad2130[0x2150 - 0x2130];
    SpoStg f2150[0x54];         /* 0x2150 */
    u8 pad2540[0x2548 - 0x2540];
    SpoB4 f2548[0x40];          /* 0x2548 */
    u8 pad2648[0x4340 - 0x2648];
    SpoGsPl pl[2];              /* 0x4340 */
    SpoMine f43D0[2];           /* 0x43D0 (D_004E2E80 / D_004E2E88 = [0].f0 / [1].f0) */
    SpoDrop f43E0[8];           /* 0x43E0 */
    SpoGet f4480[8];            /* 0x4480 */
} SpoGs;
#define SPOGS ((SpoGs *)&D_004DEAB0)

/* the two players' characters as they were before the battle (D_004E235C = D_004DEAB0 +
   0x38AC) and the money before it */
typedef struct {
    SpoChara c[2];      /* 0x000 */
    u8 pad1D8[0x238 - 0x1D8];
    u32 money;          /* 0x238 */
} SpoSnap;

/* a player's record list (func_00311E40 fills it; StateShop.c ShopPl, StatePreBattle.c SpbPl) */
typedef struct {
    u8 data[0x98];
    u8 n;           /* 0x98 */
    u8 f99;
} SpoPl;            /* 0x9A */

/* the work block's per-player records */
typedef struct {
    SpoItem it;     /* 0x00 */
    u8 pad13[5];
} SpoAEnt;          /* 0x18 */
typedef struct {
    SpoAEnt e[8];   /* 0x00 the items this player got */
    u8 n;           /* 0xC0 */
    u8 padC1[3];
} SpoA;             /* 0xC4 */

typedef struct {
    SpoGet e[41];   /* 0x000 */
    u8 n;           /* 0x148 */
    u8 pad149[3];
} SpoB;             /* 0x14C */

typedef struct {
    f32 f00[9];     /* 0x00 func_00310BC0(chara, i) */
    int f24;        /* 0x24 level + 1 */
    int f28;        /* 0x28 */
    int f2C[8];     /* 0x2C */
    u8 f4C[0x28];   /* 0x4C func_00310490 */
    u32 f74;        /* 0x74 money */
    u32 f78;        /* 0x78 money won */
    int f7C;        /* 0x7C */
    int f80;        /* 0x80 */
    int f84;        /* 0x84 */
    int f88;        /* 0x88 */
    int f8C;        /* 0x8C */
    int f90;        /* 0x90 */
    u8 f94;         /* 0x94 rank 0..4 */
    u8 f95;         /* 0x95 */
    u8 f96;         /* 0x96 */
    u8 pad97;
    int f98;        /* 0x98 (D_0059816C / D_0059820C = c[0] / c[1]) */
    int f9C;        /* 0x9C */
} SpoC;             /* 0xA0 */

typedef struct {
    u8 pad0[0x24];
    u8 f24[0x28];   /* 0x24 func_00310830 */
    int f4C;        /* 0x4C */
    int f50;        /* 0x50 */
    int f54;        /* 0x54 */
    int f58;        /* 0x58 */
    int f5C;        /* 0x5C */
    int f60;        /* 0x60 */
    int f64;        /* 0x64 (D_00598278 / D_005982E4 = d[0] / d[1]) */
    int f68;        /* 0x68 */
} SpoD;             /* 0x6C */

/* the free-mode result (D_005982EC) */
typedef struct {
    int f00;        /* 0x00 */
    int f04;        /* 0x04 */
    int f08;        /* 0x08 */
    int f0C[7];     /* 0x0C */
    int f28;        /* 0x28 */
    int f2C;        /* 0x2C */
    u32 f30;        /* 0x30 D_0059831C */
    int f34;        /* 0x34 */
    int f38;        /* 0x38 */
    int f3C;        /* 0x3C */
    u8 f40;
    u8 f41;         /* 0x41 */
    u8 f42;         /* 0x42 */
    u8 pad43;
} SpoE;             /* 0x44 */

/* 14-byte rows of the .rodata table D_00378680 at +0x1400 (by character; func_0022C6A0) */
typedef struct {
    u8 f0[6];
    u8 f6;          /* 0x6 stage */
    u8 pad7[7];
} SpoTR;            /* 0xE */
typedef struct {
    u8 pad0[0x1400];
    SpoTR r[1];     /* 0x1400 */
} SpoTbl;

/* the unit's .bss 0x597C20-0x598480 */
typedef struct {
    int f00;            /* 0x000 D_00597C20 state */
    int f04;            /* 0x004 D_00597C24 page */
    int f08;            /* 0x008 D_00597C28 */
    int f0C;            /* 0x00C D_00597C2C */
    int f10;            /* 0x010 D_00597C30 */
    int f14;            /* 0x014 D_00597C34 */
    int p;              /* 0x018 D_00597C38 the player */
    void *f1C;          /* 0x01C D_00597C3C LINKDATA 1/0x2D */
    void *f20;          /* 0x020 D_00597C40 1/0x29 */
    void *f24;          /* 0x024 D_00597C44 1/0x2E */
    void *f28;          /* 0x028 D_00597C48 1/func_0022CFA0() */
    void *f2C;          /* 0x02C D_00597C4C 1/0x3C */
    int f30;            /* 0x030 D_00597C50 */
    int f34;            /* 0x034 D_00597C54 */
    u8 pad38[0x94 - 0x38];
    SpoA a[2];          /* 0x094 */
    SpoB b[2];          /* 0x21C */
    SpoC c[2];          /* 0x4B4 D_005980D4 */
    SpoD d[2];          /* 0x5F4 */
    SpoE e;             /* 0x6CC D_005982EC */
    SpoPl pl[2];        /* 0x710 D_00598330 / D_005983CA */
    u8 f844[2];         /* 0x844 D_00598464 */
    u8 f846;            /* 0x846 */
    u8 f847;            /* 0x847 */
    u8 f848;            /* 0x848 */
    u8 f849;            /* 0x849 */
    u8 f84A;            /* 0x84A */
    u8 pad84B;
    u8 f84C;            /* 0x84C */
    u8 pad84D[0x854 - 0x84D];
    int f854;           /* 0x854 D_00598474 */
    u8 pad858[8];
} SpoWork;              /* 0x860 */

/* ---- data ---- */

extern SpoWork D_00597C20;
#define W D_00597C20

extern SpoSnap D_004E235C;
/* D_004E186E, D_004E2FC8, D_004E2F98, D_004E0FF0 (highest floor): types.h (batch 77);
   D_004E2E80 / D_004E2E88 (D_004DEAB0 + 0x43D0 / 0x43D8, the players' items): types.h (batch 75) */
extern u8 *D_004CA8AC[];        /* (sc_ctrl.c; SeManager.c: Obj4CA8AC *) */
extern int D_005C50E0[];
extern int D_005C50DC[];
extern int D_005C50BC[];
/* D_005C5418 (ScenePreBattle.c W.f328): types.h (batch 157) */
extern u8 D_004E0FF2[];         /* D_004DEAB0 + 0x2542: bit array */
extern u8 D_004E0FF9[];         /* D_004DEAB0 + 0x2549 */
extern u32 D_004CA8B8[];        /* .bss u32 (sc_ctrl.c: inside its D_004CA8B0 point pairs; func_0022AF30) */

/* ---- functions ---- */

/* other units (the func_002C.... page / draw functions are tu_002C2160.c, func_00310490 .. 0x311F70 tu_0030BFF0.c; func_001A6FD0, func_00105670, func_001A4460: types.h, func_00352660:
   tu_003524F0.h,
   func_002E60D0: StateShop.h (batch 77)) */
int func_001A1B40(int p, u32 n, int f);    /* tu_0019E2E0 (batch 269: n is u32 at the definition) */
void func_002C2160(int k);
void func_002C5EA0(SpoE *e);
void func_002C5F30(SpoE *e);
void func_002C5310(SpoC *c);
void func_002C72D0(SpoD *d);
void func_002C6960(SpoD *d);
void func_002C8960(void);
void func_001A7570(void);
/* func_00310830 / func_00310490: tu_0030BFF0.h (batch 219; func_00310BC0: types.h, batch 83) */
void func_0017C2F0(int a, int b, int c);
void func_002C2FA0(void *a, void *b, int ch, int d, u32 e);    /* u32 e: W.f30 loaded first */
void func_002C5FC0(void *a, int p, SpoE *e);
void func_002C5390(void *a, int p, SpoC *c);
void func_002C7B50(void *a, void *b, void *c, u8 d, u8 e, u8 f, int g, SpoA *h, SpoPl *i, u8 j);
void func_002CD5D0(void *a, void *b, int c, int d, int p, SpoC *e);
void func_002C9C80(void *a, void *b, SpoGet *e, u8 n);
void func_002C7350(void *a, void *b, void *c, int p, SpoD *d);
void func_002C69E0(void *a, void *b, void *c, int p, SpoD *d);
void func_001A3880(void);

/* this unit, defined later */
static int func_0022BD20(int p);

/* ---- helpers ---- */

/* upper clamp (float: `c.le.s v, m; bc1t` to the v arm) */
#define SPO_CLGT(v, m) ((v) > (m) ? (m) : (v))
/* the game's MIN / MAX (func_0022AF30: nested, the inner one evaluated twice) */
#define SPO_MIN(a, b) ((a) > (b) ? (b) : (a))
#define SPO_MAX(a, b) ((a) > (b) ? (a) : (b))

/* request mode m unless one is pending (StateBattle.c, StatePreBattle.c) */
static inline void mode_req(int m) {
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        D_0039C894.next = m;
    }
}

/* advance the mode block (StateBattle.c) */
static inline void mode_step(void) {
    if (D_0039C894.req < MODE_NONE && D_0039C894.cur != D_0039C894.req) {
        D_0039C894.prev = D_0039C894.cur;
        D_0039C894.cur = D_0039C894.req;
        D_0039C894.next = MODE_NONE;
    } else {
        D_0039C894.prev = D_0039C894.cur;
        D_0039C894.cur = D_0039C894.next;
        D_0039C894.next = D_0039C894.req;
    }
}

/* stage word D_004E2DDC, the != 2 arm first (= StatePreBattle.c spb_dd(), Field.c stg_dd();
   types.h stg_cur() has the == 2 arm first) */
static inline int spo_dd(void) {
    if (D_004E2DC0[0] != 2) {
        return D_004E2DDC[0];
    }
    return D_004E2DDC[D_004E2FA8[0] % 5];
}

//@ func_0022AF30 0x22af30
static void func_0022AF30(int p)
{
    f32 t = 60.0f * (u32)D_004CA8AC[0][0x29];
    f32 u = D_004E2FAC[0] / 60.0f;
    SpoC *c = &W.c[p];
    SpoSnap *const sn = &D_004E235C;
    SpoStat *st = &sn->c[p].st;
    f32 a;
    f32 b;
    int m;
    int r;
    u8 q;
    int i;

    c->f9C = 0;
    for (i = 0; i < 9; i++) {
        c->f00[i] = func_00310BC0(SPOGS->pl[p].chara, i);
    }
    c->f24 = st->lv + 1;
    c->f28 = st->exp;
    c->f2C[0] = st->f00;
    c->f2C[1] = st->f04[0];
    c->f2C[2] = st->f04[1];
    c->f2C[3] = st->f04[2];
    c->f2C[4] = st->f04[3];
    c->f2C[5] = st->f04[4];
    c->f2C[6] = st->f04[5];
    c->f2C[7] = st->f04[6];
    func_00310490(SPOGS->pl[p].chara, (T310Val *)c->f4C);
    c->f74 = D_004E0BF8[0];
    c->f7C = c->f74 - sn->money;
    r = st->lv / 3;
    c->f95 = r > 6 ? 6 : r;
    q = SPOGS->chara[SPOGS->pl[p].chara].st.lv / 3;
    c->f96 = q > 6 ? 6 : q;
    c->f80 = SPOGS->pl[p].f04;
    c->f88 = SPOGS->pl[p].f0C;
    c->f84 = D_004E2FAC[0];
    a = SPO_MAX(0.0f, SPO_MIN(1000.0f, 1500.0f * ((f32)c->f80 / (f32)D_004CA8B8[0])));
    b = SPO_MAX(0.0f, SPO_MIN(1000.0f, 2000.0f - 1000.0f * (u / t)));
    m = SPO_MIN(500, c->f88);
    { int x3 = (int)SPO_MAX(0.0f, SPO_MIN(1000.0f, (f32)(1000 - m) * m / 250.0f)); c->f8C = c->f90 = x3 + ((int)a + (int)b); }
    if (c->f8C >= 2500) {
        c->f94 = 0;
    } else if (c->f8C >= 2000) {
        c->f94 = 1;
    } else if (c->f8C >= 1500) {
        c->f94 = 2;
    } else if (c->f8C >= 1000) {
        c->f94 = 3;
    } else {
        c->f94 = 4;
    }
    switch (D_004E18C5[0]) {
    case 0:
    case 1:
        c->f78 = c->f8C / 3;
        break;
    case 2:
        c->f78 = c->f8C;
        break;
    case 3:
        c->f78 = c->f8C * 2;
        break;
    }
}

//@ func_0022B490 0x22b490
static void func_0022B490(int p)
{
    SpoC *c = &W.c[p];
    int n = c->f8C;
    int k;

    while (n > 0) {
        k = n > 200 ? 200 : n;
        if (func_001A0580(p, k, 1)) {
            c->f9C = 1;
        }
        n -= k;
    }
    {
        u64 s = D_004E0BF8[0] + (u64)c->f78;
        if (s > 9999999) {
            s = 9999999;
        }
        D_004E0BF8[0] = s;
    }
}

//@ func_0022B580 0x22b580
static void func_0022B580(int p)
{
    SpoE *const e = &W.e;
    SpoSnap *const sn = &D_004E235C;
    SpoStat *st = &sn->c[p].st;
    int r;
    u8 q;

    r = st->lv / 3;
    e->f41 = r > 6 ? 6 : r;
    q = SPOGS->chara[SPOGS->pl[p].chara].st.lv / 3;
    e->f42 = q > 6 ? 6 : q;
    e->f00 = st->lv + 1;
        e->f04 = st->exp;
        e->f08 = st->f00;
        e->f0C[0] = st->f04[0];
        e->f0C[1] = st->f04[1];
        e->f0C[2] = st->f04[2];
        e->f0C[3] = st->f04[3];
        e->f0C[4] = st->f04[4];
        e->f0C[5] = st->f04[5];
        e->f0C[6] = st->f04[6];
        e->f38 = e->f3C = SPOGS->chara[SPOGS->pl[p].chara].st.exp - st->exp;
        e->f28 = D_004E2FC8[0];
    if (!(D_004E186E[0] & 1) && W.c[p].f98 != 0) {
        e->f2C = func_003238C0(D_004E2FA8[0] - 4, D_004E2FC4[0]);
    } else {
        e->f2C = 0;
    }
    e->f30 = e->f28 + e->f2C;
    e->f34 = sn->money;
}

//@ func_0022B780 0x22b780
static void func_0022B780(void)
{
    u64 s = D_004E0BF8[0] + (u64)W.e.f30;
    if (s > 9999999) {
        s = 9999999;
    }
    D_004E0BF8[0] = s;
}

//@ func_0022B7D0 0x22b7d0
static void func_0022B7D0(int p)
{
    int id = SPOGS->f43D0[p].f0;
    SpoMine *m = &SPOGS->f43D0[p];
    SpoD *d = &W.d[p];
    Unit88 *u;
    f32 k;

        switch (p) {
        case 0:
            u = &D_004E5BE0.unit[2];
            break;
        case 1:
            u = &D_004E5BE0.unit[3];
            break;
        }
    d->f68 = 0;
    func_00310830(m->f0, (T310Val *)d->f24);
    d->f4C = id;
    if (u->flags & 2) {
        k = 0.4f;
    } else {
        k = 1.0f;
    }
    if (D_004E2DC0[0] == 2) {
        f32 v = k * ((u32)SPOGS->pl[p].f3E / 10.0f);
        d->f50 = (int)SPO_CLGT(v, 1000.0f);
        v = 10.0f * SPOGS->f43D0[p].f4;
        d->f54 = (int)SPO_CLGT(v, 500.0f);
        d->f58 = 0;
        d->f5C = d->f60 = d->f50 + d->f54;
    } else {
        f32 v = k * ((u32)SPOGS->pl[p].f3E / 10.0f);
        d->f50 = (int)SPO_CLGT(v, 1000.0f);
        v = 10.0f * SPOGS->f43D0[p].f4;
        d->f54 = (int)SPO_CLGT(v, 500.0f);
        v = 20.0f * (D_004E2F98[0] + 6);
        d->f58 = (int)SPO_CLGT(v, 500.0f);
        d->f5C = d->f60 = d->f58 + (d->f50 + d->f54);
    }
}

//@ func_0022BB60 0x22bb60
static void func_0022BB60(int p)
{
    SpoD *d = &W.d[p];
    int n = d->f5C;
    int k;

    while (n > 0) {
        k = n > 200 ? 200 : n;
        if (func_001A1B40(p, k, 1)) {
            d->f68 = 1;
        }
        n -= k;
    }
}

//@ func_0022BC20 0x22bc20
static void func_0022BC20(int p)
{
        SpoA *a = &W.a[p];
        int i;
        SpoAEnt *q;
        a->n = 0;
        q = a->e;
        for (i = 0; i < 8; i++) {
            SpoDrop r = SPOGS->f43E0[i];
            if (r.owner == p && SPOGS->f43E0[i].owner != 2) {
                q->it = r.it;
                q++;
                a->n++;
            }
        }
        if (a->n < 8) {
            q->it.id = 0x7F;
        }
}

/* Whether player p's character went up a rank in the battle: MIN(level / 3, 6) before the battle
   (the snapshot) < the same now */
//@ func_0022BD20 0x22bd20
static int func_0022BD20(int p)
{
    SpoChara *c = &D_004E235C.c[p];
    int r = c->st.lv / 3;
    u8 a = r > 6 ? 6 : r;
    int n = SPOGS->chara[SPOGS->pl[p].chara].st.lv;

    if (n / 3 > 6) {
        n = 6;
    } else {
        n = n / 3;
    }
    return a < (u8)n;
}

//@ func_0022BE00 0x22be00
static void func_0022BE00(int p, SpoB *b)
{
    int i;

    for (i = 0; i < b->n; i++) {
        SpoGet *e = &b->e[i];
        int id = e->id;
        if (id < 0x28 || id >= 0x35) {
            int v = e->v;
            int c = *(volatile int *)&SPOGS->pl[p].chara;
            v = v | (u8)(SPOGS->chara[c].fC5[id] & 0x80);
            SPOGS->chara[c].fC5[id] = v;
        }
    }
}

/* 0x20-byte rows of the .rodata table D_00378680 at +0x1550 (by character) */
typedef struct {
    u8 f0[3];
    u8 f3;          /* 0x3 */
    u8 pad4[0x1C];
} SpoTR2;           /* 0x20 */
typedef struct {
    u8 pad0[0x1550];
    SpoTR2 r[1];    /* 0x1550 */
} SpoTbl2;

/* a pick-up's f5: 0 when the kind was not there before the battle */
typedef enum { SPO_F0, SPO_F1 } SpoF5;
#define SPO_F5(dst, x) { SpoF5 f_ = (x) == 0 ? SPO_F0 : SPO_F1; (dst) = f_; }

static inline SpoGet *spo_get(int p, int i)
{
    return &W.b[p].e[i];
}

static inline SpoGet *spo_get_l(int p, int i)
{
    SpoGet *l = W.b[p].e;
    return &l[i];
}

/* Builds the list of a player's new pick-ups (at most 41) after the battle */
//@ func_0022BEA0 0x22bea0
static void func_0022BEA0(int p, SpoB *unused)
{
    int ch = SPOGS->pl[p].chara;
    SpoB *b = &W.b[p];
    u8 *o = (u8 *)&D_004E235C.c[p].st;
    int i;
    int j;
    int id;
    int m;
    SpoGet *q;
    SpoGet *e;
    u8 c;

    e = b->e;
    for (i = 0; i < 41; i++) {
        b->e[i].id = 0xFF;
        b->e[i].f5 = 2;
        b->e[i].v = 4;
        b->n = 0;
    }
    b->n = 0;
    c = SPOGS->chara[ch].fC5[0x28] & ~0x80;
    if (o[0xC1 + 0x28] < c) {
        e->id = ((SpoTbl2 *)D_00378680)->r[SPOGS->pl[p].chara].f3 + 0x28;
        e->f5 = 0;
        e++;
        b->n++;
    }
    for (i = 0; i < 40; i++) {
        c = SPOGS->chara[ch].fC5[i] & ~0x80;
        if (o[0xC1 + i] < c) {
            e->id = i;
            e->v = c;
            SPO_F5(e->f5, o[0xC1 + e->id]);
            e++;
            b->n++;
        }
    }
    if (W.c[p].f98 != 0) {
        for (i = 0; i < 8; i++) {
            SpoGet g = SPOGS->f4480[i];
            if (g.f5 == p && SPOGS->f4480[i].f5 != 2) {
                q = W.b[p].e;
                for (j = 0;; j++) {
                    id = q->id;
                    if (!(id < g.id || (id >= 0x28 && id < 0x35))) {
                        break;
                    }
                    q++;
                }
                if (id == g.id) {
                    q->v = q->v > g.v ? q->v : g.v;
                } else {
                    for (m = b->n; m > j; m--) {
                        *spo_get_l(p, m) = *spo_get(p, m - 1);
                    }
                    q = spo_get_l(p, m);
                    q->id = g.id;
                    q->v = g.v;
                    SPO_F5(q->f5, o[0xC1 + g.id]);
                    e++;
                    b->n++;
                }
            }
        }
    }
}

//@ func_0022C3E0 0x22c3e0
static void func_0022C3E0(int k)
{
    int p = W.p;
    SpoA *a = &W.a[p];
    SpoB *b = &W.b[p];
    SpoC *c = &W.c[p];

    D_005C50E0[0] = 1;
    switch (k) {
    case 0:
        W.f08 = k;
        if (D_004E2DC0[0] == 2) {
            func_002C2160(1);
        } else {
            func_002C2160(0);
        }
        break;
    case 1:
        if (a->n == 0 || c->f98 == 0) {
            func_0022C3E0(2);
        } else {
            func_002C2160(2);
            W.f08 = k;
            W.f00 = 2;
            W.f846 = 0;
            W.f847 = 0;
            W.f848 = 0;
            W.f849 = 0;
        }
        break;
    case 2:
        if (!func_0022BD20(p)) {
            func_0022C3E0(3);
        } else {
            W.f08 = k;
            func_002C2160(0xB);
        }
        break;
    case 3:
        if (b->n == 0) {
            func_0022C3E0(4);
        } else {
            W.f08 = k;
            func_002C2160(0xA);
        }
        break;
    case 4:
        if (c->f98 != 0) {
            if (SPOGS->f43D0[p].f0 >= 0x36) {
                if ((D_004E2F70[0] & 2) && p == 0) {
                    func_0022C3E0(0);
                } else {
                    func_0022C3E0(5);
                }
            } else {
                W.f08 = k;
                if (D_004E2DC0[0] == 2) {
                    func_002C2160(0xD);
                } else {
                    func_002C2160(0xC);
                }
            }
        } else {
            if ((D_004E2F70[0] & 2) && p == 0) {
                func_0022C3E0(0);
            } else {
                func_0022C3E0(5);
            }
        }
        break;
    case 5:
        func_0017C150();
        W.f08 = k;
        break;
    case 6:
        W.f08 = k;
        break;
    case 7:
        W.f08 = k;
        break;
    }
    W.f0C = 2;
}

/* Result page 5 / 6 / 7 step (W.f04 = W.f08): the stage-clear bonus (func_0017C2F0 / func_0017BD10 by the character table D_00378680 + 0x1400), then the mode request by game mode, or the mode step. (batch 74; MATCH since the batch 75 harness pairing fix) */

//@ func_0022C6A0 0x22c6a0
static void func_0022C6A0(void)
{
    int p = W.p;
    SpoC *c = &W.c[p];

    W.f04 = W.f08;
    W.f854 = 1;
    D_005C50E0[0] = 0;
    if (p == 0 && W.f04 == 0) {
        W.p = 1;
        D_005C5418[0] = 1;
        return;
    }
    if (W.f04 == 5) {
        if (func_001A4460()) {
            int k = 0;
            SpoTR *t;
            switch (D_004E2DF0[0]) {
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
            case 11: k = 0xA; break;
            case 12: k = 0x18; break;
            case 13: k = 0xB; break;
            case 14: k = 0xC; break;
            case 15: k = 0xD; break;
            case 16: k = 0xE; break;
            case 17: k = 0xF; break;
            case 18: k = 0x10; break;
            case 19: k = 0x11; break;
            case 20: k = 0x12; break;
            case 21: k = 0x13; break;
            case 22: k = 0x14; break;
            case 23: k = 0x15; break;
            case 24: k = 0x16; break;
            case 25: k = 0x17; break;
            }
            t = &((SpoTbl *)D_00378680)->r[k];
                        {
                            int a = D_004E2DC4[0];
                            func_0017C2F0(3, a, stg_cur());
                        }
            if (t->f6 == stg_cur()) {
                func_0017BD10(0x4C);
            } else {
                func_0017BD10(0x4B);
            }
            if (SPOGS->f2548[D_004E2DC4[0]].f3 < 2) {
                SPOGS->f2548[D_004E2DC4[0]].f3 = 2;
            }
            mode_req(1);
        } else {
            func_002E60D0(0);
            if (D_004E2F70[0] & 2) {
                func_002E60D0(1);
            }
            if (D_004E2DC0[0] == 0) {
                if (D_004E2F80[0] == 0) {
                                        {
                                            int a = D_004E2DC4[0];
                                            func_0017C2F0(2, a, stg_cur());
                                        }
                }
                mode_req(3);
            } else if (D_004E2DC0[0] == 1) {
                mode_req(4);
            } else if (D_004E2DC0[0] == 2) {
                if (c->f98 == 0) {
                    mode_req(1);
                } else if (D_004E2FA8[0] - 1 == 99) {
                    func_0017BD10(0x4C);
                }
            } else {
                mode_req(1);
            }
        }
    } else if (W.f04 == 6) {
        mode_step();
    } else if (W.f04 == 7) {
        mode_req(1);
        mode_step();
    }
}

/* Result page handler by W.f04 (jump table jtbl_0037BF30 from C): the page set-ups (func_002C2160 / func_002C5EA0 / ...), the save message (sprintf of D_00388EC0[0x80] / [0x7E] into a 0x100 stack buffer). (batch 74; MATCH since the batch 75 harness pairing fix) */

//@ func_0022CC80 0x22cc80
static void func_0022CC80(void)
{
    SpoB *const b = &W.b[W.p];
    SpoD *const d = &W.d[W.p];
    u8 *const q = W.f844;
    u8 buf[0x100];

    switch (W.f04) {
    case 0:
        if (W.c[0].f98 != 0) {
            if (D_004E2DC0[0] == 2) {
                func_002C2160(1);
                func_002C5EA0(&W.e);
            } else {
                func_002C2160(0);
                func_002C5310(&W.c[W.p]);
            }
        } else if (D_004E2DC0[0] == 2) {
            func_002C2160(1);
            func_002C5F30(&W.e);
        }
        W.f00 = 0;
        break;
    case 1:
        W.f846 = 0;
        W.f00 = 2;
        D_005C50DC[0] = 1;
        break;
    case 2:
        W.f00 = 5;
        func_002CC990();
        break;
    case 3:
        q[1] = 0;
        D_005C50BC[0] = W.p;
        if (b->n == 1) {
            q[0] = 1;
            q[1]++;
        } else {
            q[0] = 2;
            q[1] += 2;
        }
        W.f00 = 6;
        func_002C8960();
        break;
    case 4:
        if (W.c[0].f98 != 0) {
            if (D_004E2DC0[0] == 2) {
                func_002C2160(0xD);
                func_002C72D0(d);
            } else {
                W.f00 = 1;
                func_002C2160(0xC);
                func_002C6960(d);
            }
        }
        W.f00 = 1;
        break;
    case 5:
        func_0017C150();
        if (D_004E2DC0[0] == 2 && W.c[0].f98 != 0) {
            W.f10 = 1;
            func_00120820(buf, D_00388EC0[0x80]);
            func_001BF220();
            func_001B5390(1, buf, 1);
            func_001B6640(1);
            W.f00 = 8;
            func_001A6FD0();
        } else {
            func_00352660();
            func_001A6FD0();
            func_00120820(buf, D_00388EC0[0x7E]);
            func_001BF220();
            func_001B5390(1, buf, 1);
            func_001B6640(1);
            W.f14 = 0;
            W.f00 = 7;
        }
        break;
    case 6:
        W.f00 = 9;
        break;
    }
}

//@ func_0022CFA0 0x22cfa0
static int func_0022CFA0(void)
{
    if (D_004E2DC0[0] == 2) {
        return 0x55;
    }
        if (spo_dd() < 0xD) {
            return spo_dd() + 0x3E;
        } else if (spo_dd() == 0xD) {
            if (stg_cur() == 0x35 || stg_cur() == 0x36) {
                return 0x4B;
            }
            if (stg_cur() == 0x37 || stg_cur() == 0x38) {
                return 0x4C;
            }
        } else if (spo_dd() < 0x13) {
            return spo_dd() + 0x3F;
        } else if (spo_dd() == 0x13) {
            if (stg_cur() == 0x4E) {
                return 0x52;
            }
            if (stg_cur() == 0x4C || stg_cur() == 0x4D || stg_cur() == 0x4F) {
                return 0x53;
            }
        } else if (spo_dd() == 0x14) {
            return 0x54;
        }
    return 0;
}

//@ func_0022D460 0x22d460
static void func_0022D460(void)
{
    func_00101440(1);
    W.f1C = func_001026A0(1, 0x2D, 0, 1, 0, 0, "StatePostBattle.c", 0x3E1);
    W.f20 = func_001026A0(1, 0x29, 0, 1, 0, 0, "StatePostBattle.c", 0x3E2);
    W.f24 = func_001026A0(1, 0x2E, 0, 1, 0, 0, "StatePostBattle.c", 0x3E3);
    W.f2C = func_001026A0(1, 0x3C, 0, 1, 0, 0, "StatePostBattle.c", 0x3E4);
    W.f28 = func_001026A0(1, func_0022CFA0(), 0, 1, 0, 0, "StatePostBattle.c", 0x3E5);
    func_0031DD00();
        W.f00 = 0;
        W.f04 = 0;
        W.f08 = 0;
        W.f0C = 7;
        W.f847 = 0;
        W.f848 = 0;
        W.f849 = 0;
        W.f30 = 0;
        W.p = 0;
        D_005C5418[0] = 0;
        W.f84A = 0;
        W.f84C = 0;
        W.f854 = 1;
    switch (D_004E2F80[0]) {
    case 0:
    case 8:
        if (D_004E2DC0[0] == 2) {
            if (!(D_004E186E[0] & 1)) {
                func_001A3880();
                D_004E0FF2[D_004E2FC4[0] >> 3] |= (u8)(1 << (D_004E2FC4[0] % 8));
            }
            {
                int n = D_004E2FA8[0] + 1;
                if (n % 10 == 0 && n < 0x33 && D_004E0FF0[0] < n) {
                    D_004E0FF9[0] = 1;
                }
            }
        }
        W.c[0].f98 = 1;
        W.d[0].f64 = 1;
        if (D_004E2F70[0] & 2) {
            W.c[1].f98 = 1;
            W.d[1].f64 = 1;
        } else {
            W.c[1].f98 = 0;
            W.d[1].f64 = 0;
        }
        func_0017C170(0x1A);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        func_0017C170(0x1A);
        W.c[0].f98 = 0;
        W.d[0].f64 = 0;
        W.c[1].f98 = 0;
        W.d[1].f64 = 0;
        D_005C50DC[0] = 0;
        break;
    case 5:
    case 6:
    case 7:
        mode_req(1);
        mode_step();
        W.c[0].f98 = 0;
        W.d[0].f64 = 0;
        W.c[1].f98 = 0;
        W.d[1].f64 = 0;
        break;
    case 9:
        break;
    }
    func_0022BC20(0);
    func_00311E40((T310Pl *)&W.pl[0], D_004E2DF0[0]);
    if (D_004E2E80[0] < 0x36) {
        func_0022B7D0(0);
        if (W.d[0].f64 != 0) {
            func_0022BB60(0);
        }
    }
    if (D_004E2DC0[0] == 2) {
        func_0022B580(0);
        func_0022B780();
        func_002C2160(1);
    } else {
        func_0022AF30(0);
        if (W.c[0].f98 != 0) {
            func_0022B490(0);
        }
        func_002C2160(0);
    }
    if (D_004E2F70[0] & 2) {
        func_0022BC20(1);
        func_00311E40((T310Pl *)&W.pl[1], D_004E2E38[0]);
        if (D_004E2E88[0] < 0x36) {
            func_0022B7D0(1);
            if (W.d[1].f64 != 0) {
                func_0022BB60(1);
            }
        }
        func_0022AF30(1);
        if (W.c[1].f98 != 0) {
            func_0022B490(1);
        }
    }
    if (D_004E2DC0[0] == 1 && W.c[0].f98 != 0) {
                int k = stg_cur();
                SpoC *c = &W.c[0];
                if (SPOGS->f2150[k].f0 == 0) {
                    SPOGS->f2150[k].f0 = c->f84;
                    SPOGS->f2150[k].f4 = c->f80;
                    SPOGS->f2150[k].f9 = c->f94;
                } else {
                    SPOGS->f2150[k].f0 = SPOGS->f2150[k].f0 < c->f84 ? SPOGS->f2150[k].f0 : c->f84;
                    SPOGS->f2150[k].f4 = c->f80 > SPOGS->f2150[k].f4 ? c->f80 : SPOGS->f2150[k].f4;
                    SPOGS->f2150[k].f9 = (u32)c->f94 > SPOGS->f2150[k].f9 ? SPOGS->f2150[k].f9 : c->f94;
                }
    }
    D_005C50E0[0] = 0;
    func_001BF590(1, 6, 8);
}

//@ func_0022DA90 0x22da90
static void func_0022DA90(void)
{
    func_0031DD50();
    func_00102E90(W.f28);
    func_00102E90(W.f2C);
    func_00102E90(W.f24);
    func_00102E90(W.f20);
    func_00102E90(W.f1C);
    func_001A7570();
}

static void func_0022BEA0(int p, SpoB *b);
void func_002C5E50(void);
void func_002C5250(SpoC *c, int p);
void func_002C68A0(SpoD *d, int p);
void func_002C9C30(void);
void func_002C81F0(void);
extern u8 D_005C50D0[];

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

/* the update of the post-battle state (state table 0x374588): W.f0C steps the page transitions,
   W.f00 the page, W.f14 / W.f10 the save dialogs of pages 7 / 8 */
//@ func_0022DAF0 0x22daf0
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

//@ func_0022F5C0 0x22f5c0
static void func_0022F5C0(void)
{
}

/* The draw (state table, draw slot): the background (func_002C2FA0), three GS packets, the page's draw function by W.f04 (jtbl_0037C030), the help line by page (jtbl_0037C010), func_002C2810. (batch 74; MATCH since the batch 75 harness pairing fix) */

//@ func_0022F5D0 0x22f5d0
static void func_0022F5D0(void)
{
    SpoB *const b = &W.b[W.p];
    u8 *const q = W.f844;
    u64 *pk;

        if (W.f04 >= 5) {
            func_00323100();
            return;
        }
    func_002C2FA0(W.f1C, W.f28, SPOGS->pl[W.p].chara, 0, W.f30);
    pk = func_001051D0();
    pk[2] = 0x32001;
    pk[3] = 0x48;
    func_00105490(pk);
    pk = func_00105510();
    pk[4] = 0x79007000;
    pk[5] = 0x87009000;
    pk[3] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    func_00105670(pk);
    pk = func_001051D0();
    pk[2] = 0x5000D;
    pk[3] = 0x48;
    func_00105490(pk);
    switch (W.f04) {
    case 0:
        if (D_004E2DC0[0] == 2) {
            func_002C5FC0(W.f1C, W.p, &W.e);
        } else {
            func_002C5390(W.f1C, W.p, &W.c[W.p]);
        }
        break;
    case 1:
        func_002C7B50(W.f20, W.f24, W.f1C, W.f847, W.f848, W.f849, W.f00, &W.a[W.p], &W.pl[W.p], W.f846);
        break;
    case 2:
        func_002CD5D0(W.f20, W.f1C, 0, 0, W.p, &W.c[W.p]);
        break;
    case 3:
        func_002C9C80(W.f20, W.f1C, &b->e[q[1] - q[0]], q[0]);
        break;
    case 4:
        if (D_004E2DC0[0] == 2) {
            func_002C7350(W.f20, W.f1C, W.f2C, W.p, &W.d[W.p]);
        } else {
            func_002C69E0(W.f20, W.f1C, W.f2C, W.p, &W.d[W.p]);
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
    switch (W.f04) {
    case 0:
        func_001AD6D0(D_00388EC0[0x12E], 0x80, 0);
        break;
    case 1:
        if (W.f00 == 2) {
            func_001AD6D0(D_00388EC0[0x12F], 0x80, 0);
        } else if (W.f00 == 3) {
            func_001AD6D0(D_00388EC0[0x130], 0x80, 0);
        } else if (W.f00 == 4) {
            func_001AD6D0(D_00388EC0[0x12E], 0x80, 0);
        }
        break;
    case 2:
        func_001AD6D0(D_00388EC0[0x12E], 0x80, 0);
        break;
    case 3:
        func_001AD6D0(D_00388EC0[0x12E], 0x80, 0);
        break;
    case 4:
        func_001AD6D0(D_00388EC0[0x12E], 0x80, 0);
        break;
    case 5:
        break;
    }
    func_002C2810(W.f1C, W.f04, D_004CA8AC[0][4], 0);
}
