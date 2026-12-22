/* StatePreBattle.c -- 0x22FAA0-0x234E40 (27 functions, 0x53A0 bytes).
   Written in staging (harness only, batch 72), promoted in batch 75: the pre-battle state (state 0x11 of
   the state table at .rodata 0x374564: init func_00233C50, func_002340B0, update func_00234480,
   func_00234570, func_00234DB0, func_00234E10). It drives ScenePreBattle.c (loads / frees its
   files, fills its unit lists) and runs the briefing menu: func_00234160 dispatches on the
   menu state D_00598B00 (jtbl_0037C0C0) to the per-page handlers.
   Functions in address order. Notes: docs/notes/batch72.md, batch75.md, batch77.md.

   Status: 27 of 27 functions MATCH (--data clean: the four C rodata items, units.csv rodata
   0x37C0A0-0x37C150). All static.

   Data (docs/notes/batch72.md):
     .bss    0x598480-0x598CA0, 37 labels: kept as separate externs (incomplete arrays: they are
             lui-addressed; each store has its own lui), plus a cast view SPBV of the first one
             (SpbBss) where the original reaches a later object from D_00598480 (func_00231C50)
             or reads one again through a second symbol (func_00232CF0)
     .rodata "StatePreBattle.c" D_0037C0A0 (only func_00233A60) and jtbl_0037C0C0 (only
             func_00234160), jtbl_0037C0F0 / jtbl_0037C120 (only func_002345D0, batch 87) come
             from C; the stage tables D_00399710 .. D_00399EA0 and the
             message table D_00388EC0 (types.h) are externs */

#include "common.h"
#include "macros.h"
#include "types.h"
#include "linkdata.h"       /* func_001026A0 / 0x102930 / 0x102E90 / 0x102FD0 */
#include "tu_0017BFE0.h"    /* func_0017C020 / 0x17C0E0 / 0x17C150 / 0x17C170 */
#include "SeManager.h"      /* func_00244890 */
#include "SceneLoading.h"   /* func_003550D0 */
#include "BriefingCmnParts.h" /* func_0031DD00 / 0x31DD50 */
#include "StateBattle.h"    /* func_001DABD0 */
#include "tu_0023C8C0.h"    /* func_0023FD00 / 0x2401F0 / 0x240230 / 0x2406C0 / 0x2406E0 (batch 75) */
#include "ScenePreBattle.h" /* func_002CDBF0 .. func_002CFD40, D_005C5420 (batch 75); func_002345D0's draws (batch 87) */
#include "Stage.h"          /* func_00196040 (batch 87), func_00194670 (batch 89) */
#include "vu0.h"            /* func_0022FB10 (batch 89) */
#include "tu_001D5740.h"    /* func_001D83F0 (batch 117; was in types.h) */
#include "tu_00204B00.h"     /* func_00205D80 / 0x205DC0 (batch 167; was in types.h) */
#include "tu_0030BFF0.h"    /* func_00311E40 (T310Pl *; batch 213) */

/* MODE_NONE, Mode39C894 D_0039C894, pad_trig / pad1_trig, padn_trig, ready_4E5BCE, E3090(),
   stg_cur(): include/types.h */

/* ---- types ---- */

/* a player's record list (func_00311E40 fills it; StateShop.c ShopPl) */
typedef struct {
    u8 data[0x98];
    u8 n;           /* 0x98 (D_00598BB4 = [0].n) */
    u8 f99;
} SpbPl;

/* an item record of a character (0x13 bytes; ScenePreBattle.c PbItem): id, then eight
   (kind, value) pairs */
typedef struct {
    u8 id;          /* 0x00 */
    u8 f1;          /* 0x01 */
    u8 k[8];        /* 0x02 kinds (index into SpbRec.s[1..]) */
    u8 v[8];        /* 0x0A values */
    u8 f12;         /* 0x12 */
} SpbItem;

/* types.h GameChara (0xEC) as this unit reads it (ScenePreBattle.c PbChara) */
typedef struct {
    u8 pad0[0x2C];
    SpbItem f2C[8];     /* 0x2C the item list */
    u8 fC4;             /* 0xC4 the selected item */
    u8 fC5[0xEC - 0xC5];   /* 0xC5 item kind counts ([0x28] reaches 0xED, func_0022FB10) */
} SpbChara;

/* each player's own item (ScenePreBattle.c PbMine): f0 < 0x36 = set */
typedef struct {
    int f0;
    int f4;
} SpbMine;

/* the game state block seen by this unit (types.h GameState) */
typedef struct {
    SpbChara chara[0x24];       /* 0x0000 */
    u8 pad2130[0x4340 - 0x2130];
    GsPlayer pl[2];             /* 0x4340 */
    SpbMine f43D0[2];           /* 0x43D0 (D_004E2E80 / D_004E2E88 = [0].f0 / [1].f0) */
} SpbGs;
#define SPGS ((SpbGs *)&D_004DEAB0)

/* func_00231C50's sort record: an item, its list index and 11 sort keys */
typedef struct {
    SpbItem it;     /* 0x00 */
    u8 idx;         /* 0x13 */
    int s[11];      /* 0x14 */
} SpbRec;           /* 0x40 */

/* the unit's .bss seen from its first object D_00598480 (func_00231C50 reaches the record
   lists through it: `%lo(D_00598480)` + 0x734) */
typedef struct {
    u8 pad0[0x680];
    int f680;       /* 0x680 = D_00598B00 */
    int f684;       /* 0x684 = D_00598B04 */
    int f688;       /* 0x688 = D_00598B08 */
    int f68C;       /* 0x68C = D_00598B0C */
    void *f690[3];  /* 0x690 = D_00598B10 .. D_00598B18 */
    SpbPl pl[2];    /* 0x69C = D_00598B1C */
} SpbBss;
#define SPBV ((SpbBss *)D_00598480)

/* a unit (types.h Unit88; ScenePreBattle.c PbUnit) as func_00231540 reads it */
typedef struct {
    u8 pad0[0x28];
    u8 f28[8];      /* 0x28 position */
    u8 f30[8];      /* 0x30 position used with flag 0x20000 */
    u8 pad38[0x80 - 0x38];
    u32 flags;      /* 0x80 */
    u8 pad84[4];
} SpbUnit;

/* D_00598640 (0x464): the team record ScenePreBattle's func_002CEF70 fills (= PbTeam) */
typedef struct {
    int f0[3];              /* 0x000 units of each kind */
    int fC[3];              /* 0x00C */
    int f18[3][30];         /* 0x018 */
    SpbUnit *f180[3][30];   /* 0x180 the units of each kind */
    SpbUnit *f2E8[3][30];   /* 0x2E8 */
    SpbUnit *f450;          /* 0x450 */
    SpbUnit *f454;          /* 0x454 */
    u8 pad458[8];
    u8 f460;                /* 0x460 kinds in f461 */
    u8 f461[3];             /* 0x461 the kinds with units */
} SpbTeam;

/* D_0058DBA0 (types.h u8 []) as per-player records of 0x290: a flag bit at 0x283 */
typedef struct {
    u8 pad0[0x283];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;      /* 0x283 bit 2: no camera focus */
    u8 rest : 5;
    u8 pad284[0x290 - 0x284];
} SpbPlF;

/* the stage tables of func_002336A0 (SpbF2 / SpbF12, D_00399EA0 / D_00399B00 / D_00399710 /
   D_00399DA0) and func_0034BED0 / func_0034BE10 / func_0034BB30: types.h (batch 141) */

/* ---- data ---- */

/* the unit's .bss (separate objects) */
extern u8 D_00598480[];         /* 0x1C0 the two sides' unit lists (ScenePreBattle func_002CF4C0) */
extern SpbTeam D_00598640;      /* team record (ScenePreBattle func_002CEF70) */
extern u8 D_00598AA4[];         /* 0x5C the scene's files (ScenePreBattle func_002CF960 / 0x2CFD40) */
extern u8 D_00598ADC[];         /* func_002DA5F0's y table (func_002345D0) */
extern void *D_00598AFC[];      /* the title's file (func_002D13E0, func_002345D0) */
extern int D_00598B00[];        /* menu page (func_00234160's jump table, 0..10) */
extern int D_00598B04[];        /* last request of func_0022FAA0 */
extern int D_00598B08[];        /* sub-state 0 / 1 / 2 (func_00234160) */
extern int D_00598B0C[];        /* the menu's player (argument of the page handlers) */
extern void *D_00598B10[];      /* LINKDATA 1/0x29 */
extern void *D_00598B14[];      /* LINKDATA 1/0x2B (game mode != 2) */
extern void *D_00598B18[];      /* LINKDATA 1/0x3B (game mode 2) */
extern SpbPl D_00598B1C[2];     /* 0x598B1C / 0x598BB6 record lists of the two players */
extern u8 D_00598C50[];         /* 0xC item list (func_00311EE0) */
extern u8 D_00598C58[];         /* its count */
extern u8 D_00598C5C[];         /* 0xC list (ScenePreBattle func_002CF860) */
extern u8 D_00598C68[];         /* 0x8 list (func_00311F70) */
extern u8 D_00598C6B[];         /* its count (func_00230F30, func_00233120) */
extern u8 D_00598C6C[];         /* per player (func_002345D0's page 10) */
extern u8 D_00598C70[];
extern u8 D_00598C71[];
extern u8 D_00598C72[];
extern u8 D_00598C73[];
extern u8 D_00598C74[];
extern u8 D_00598C75[];
extern u8 D_00598C76[];
extern u8 D_00598C77[];
extern u8 D_00598C78[];
extern u8 D_00598C79[];
extern u8 D_00598C7A[];
extern u8 D_00598C7B[];
extern u8 D_00598C7D[];
extern int D_00598C80[];
extern int D_00598C84[];
extern int D_00598C88[];        /* 1 = loaded (func_00234480) */
extern int D_00598C8C[];        /* [2] per player (D_00598C90 = [1]) */

/* other units */
extern void *D_0039C840;        /* .sbss (tu_0034B300) */
/* D_005F3BB0 (SpbCam) / D_005F3C70 (SpbObj), func_0034CC10: types.h (batch 125) */
/* D_004E2E80 / D_004E2E88 (player 0's / 1's item, < 0x36 = set), D_004E5BCC: types.h (batch 75) */
/* D_005C5420 (ScenePreBattle.c W.done): ScenePreBattle.h (batch 75) */
/* D_00399860 / D_003999B0 / D_00399C50 / D_00399F48 / D_00399F4C (func_0022FB10's table
   reads, batch 89) and D_005C5418 (ScenePreBattle.c W.f328): types.h (batch 157) */
extern char *const D_0038915C;  /* .rodata message pointers (func_00230F30's "no items" lines) */
extern char *const D_00389178;
extern char *const D_003890B4;  /* .rodata message pointer (func_00230900, button 0x10) */

/* ---- functions ---- */

/* other units. types.h (batch 75): func_0034C130, func_0019E2E0, func_00311EE0 /
   func_00311F70, func_0019D120, func_001B6660, func_001A4910, func_0030B810; SceneLoading.h:
   func_00355010; tu_0023C8C0.h: func_0023FD00 / 0x2401F0 / 0x240230 / 0x2406C0 / 0x2406E0 */
void func_0019E7D0(int a, int b);
void func_0019EFC0(int a);
/* the 0x9A record list (owner tu_00310490 is asm; StateShop.c ShopPl *, StatePostBattle.c
   SpoPl *): stays local until one record type is shared (docs/notes/batch75.md) */
void func_001A4800(int p, int item);        /* tu_001A1EB0.c */
/* func_0034C150 (tu_0034B300, asm; func_0022FB10): types.h (batch 157) */
void func_001A7580(void);                   /* tu_001A1EB0 (asm; func_0022FB10) */
/* ScenePreBattle.c's func_002CDBF0 / 0x2CEF70 / 0x2CF4C0 / 0x2CF860 / 0x2CF960 / 0x2CFD40:
   ScenePreBattle.h (batch 75; the defining unit's record types, cast at the calls here) */

/* this unit, defined later or still asm */
static void func_0022FB10(void);
static int func_00230900(int p);
static void func_00230F30(int p);
static void func_00231540(int p);
static void func_00231C50(int p, int k);
static void func_00232060(int p);
static void func_00232580(int p);
static void func_00232CF0(int p);
static void func_00233120(int p);
static int func_00234160(void);
static void func_002345D0(void);

/* ---- helpers ---- */

/* request mode m unless one is pending (StateBattle.c) */
static inline void mode_req(int m) {
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        D_0039C894.next = m;
    }
}

/* advance the mode block (StateBattle.c, StatePostBattle.c) */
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

/* stage word D_004E2DDC, the != 2 arm first (= Field.c stg_dd(); stg_cur() of types.h has the
   == 2 arm first) */
static inline int spb_dd(void) {
    if (D_004E2DC0[0] != 2) {
        return D_004E2DDC[0];
    }
    return D_004E2DDC[D_004E2FA8[0] % 5];
}

/* the same with the mode read as a GameState member: a second symbol for D_004E2DC0, and a
   member load is killed by the stores through `s` - the original reads the mode again after
   each group of stores of func_002336A0 */
static inline int spb_ddm(void) {
    if (D_004DEAB0.f4310 != 2) {
        return D_004E2DDC[0];
    }
    return D_004E2DDC[D_004E2FA8[0] % 5];
}

/* (moved up in batch 89: func_0022FB10 uses spb_on / SPB_HAS too) */
/* GameChara + 0xC5 + id seen from GameChara + 4 (StateShop's ShopCnt: the original's
   `addiu id, 0xC1` + `lbu 4(base)`) */
typedef struct {
    u8 padC1[0xC1];
    u8 cnt[0x27];
} SpbCnt;
#define SPB_CNT(c) ((SpbCnt *)((u8 *)&D_004DEAB0.chara[c] + 4))
/* the kind is counted and its flag bit 7 is clear (materialised 0 / 1) */
static inline int spb_on(u8 v)
{
    if (v == 0) {
        return 0;
    }
    return (v & 0x80) == 0;
}
/* the count bits are not zero (`and -0x81; andi 0xFF; blez`) */
#define SPB_HAS(v) ((u8)((v) & ~0x80) > 0)
/* the same byte for a variable id: as an integer sum with the index first - the original adds
   (id + 0xC1) to the base kept in s0 (`addu v1, a0, s0`); the member form puts the base first */
#define SPB_CNTV(c, id) (*(u8 *)((u32)((id) + 0xC1) + (u32)SPB_CNT(c)))

/* wait for the sound / file loads of the state start (func_00234480; its two `return 1`
   join inside the inline, then the caller jumps to its epilogue) */
static inline int spb_wait(void) {
    if (func_0017C020() == 0) {
        func_0017C170(0x19);
        return 1;
    }
    func_00102930(0);
    D_00598C88[0] = 1;
    func_001BF590(1, 6, 8);
    return 1;
}

//@ func_0022FAA0 0x22faa0
static void func_0022FAA0(int k)
{
    D_00598B04[0] = k;
    D_00598B08[0] = 1;
    if (k == 0xB) {
        func_0017C150();
        func_001BF590(0, 6, 8);
    }
    if (k == 0xC) {
        func_0017C0E0(1);
    }
}

/* D_00598C50 seen as ScenePreBattle.c's PbList (a byte list and its count): through this cast
   view the count is read as 8(base), not folded into %lo (func_0022FB10, case 9) */
typedef struct {
    u8 id[8];
    u8 n;
} SpbList;

/* the battle camera at each step of the pre-battle sequence (batch 89; written as the
   template scratch: case 8 walks the chara's count bytes with a u8 pointer in a while loop,
   case 9 compares through a local `c`, case 7 stores C74 before C73) */
//@ func_0022FB10 0x22fb10
static void func_0022FB10(void)
{
    QVec v;
    QVec d;
    QVec a;
    QVec p;
    QVec *b;
    u8 *pp = func_00194670();
    SpbCam *const s = &D_005F3BB0;
    f32 len;

    func_0030C0C0();
    func_0030C100();
    {
        f32 y = D_005F3C70.f204;
        f32 x = D_005F3C70.f200;
        D_005F3BB0.fB0 = 0;
        D_005F3BB0.fA4 = y;
        D_005F3BB0.fA0 = x;
        D_005F3BB0.f34 = 0;
    }
    D_005F3BB0.f00 = *(QVec *)&D_005F3C70.f1D0;
    b = &D_005F3C70.f1D0;
    vu0SubVector(&d, &D_005F3C70.f1C0, b);
    len = vu0Distance(&d, (void *)0x700000C0);
    vu0ScaleVector(&d, &d, 1.0f / len);
    func_0034BE10(s->f50, &d, len);
    func_0034BB30(s->f50, &D_00399710[spb_ddm()], 0xF, D_00399DA0[spb_ddm()].f0);
    D_00598C74[0] = 0;
    switch (D_00598B04[0]) {
    case 0:
        func_002CDBF0(4);
        D_005F3BB0.fB8 = 2;
        {
            f32 y = D_00399EA0[spb_ddm()].y;
            f32 x = D_00399EA0[spb_ddm()].x;
            s->fA8 = x;
            s->fAC = y;
            s->fB4 = 0xF;
        }
        vu0CopyVector(&v, &D_00399B00[spb_ddm()]);
        s->f38 = 0xF;
        s->f10 = v;
        func_0034BB30(s->f50, &D_00399710[spb_ddm()], 0xF, D_00399DA0[spb_ddm()].f0);
        D_00598C84[0] = 1;
        if (D_00598B00[0] == 2) {
            D_005F3BB0.fB8 = 0;
        } else {
            func_0034C150(s->f50, 2);
        }
        break;
    case 1:
        func_002CDBF0(6);
        func_002CDBF0(1);
        if (D_00598B00[0] == 0) {
            func_002CDBF0(3);
        }
        if (D_00598B04[0] > D_00598B00[0]) {
            D_00598C72[0] = 0;
        }
        break;
    case 2:
        D_005F3BB0.fB8 = 0;
        {
            f32 y = D_00399F4C[0];
            f32 x = D_00399F48[0];
            s->fB4 = 0xF;
            s->fAC = y;
            s->fA8 = x;
        }
        vu0CopyVector(&v, &D_00399C50[spb_ddm()]);
        s->f38 = 0xF;
        s->f10 = v;
        func_0034BB30(s->f50, &D_00399860[spb_ddm()], 0xF, D_00399DA0[spb_ddm()].f4);
        func_002CDBF0(0x12);
        if (D_00598B00[0] == 0) {
            func_002CDBF0(1);
            func_002CDBF0(3);
        }
        D_005C5418[0] = D_00598B0C[0];
        D_00598C84[0] = 1;
        break;
    case 3:
        /* written C75 first: the original stores C76 first and these two stores come out in
           reverse order (the harness masks the %lo and says MATCH* either way; only the
           sha1 check told them apart) */
        D_00598C75[0] = 0;
        D_00598C76[0] = 0;
        D_00598C79[0] = 0;
        if (!((SpbPlF *)D_0058DBA0)[D_00598B0C[0]].b2) {
            D_005F3BB0.fB8 = 1;
            s->fB4 = 0xF;
            s->fA8 = 2048.0f;
            s->fAC = 2048.0f;
            {
                SpbTeam *const t = &D_00598640;
                SpbUnit *u = t->f180[t->f461[D_00598C75[0]]][D_00598C76[0]];
                func_001914B0(&p, (u->flags & 0x20000) ? u->f30 : u->f28);
            }
            s->f38 = 0xF;
            s->f10 = p;
            func_0034BB30(s->f50, &D_003999B0[spb_ddm()], 0xF, D_00399DA0[spb_ddm()].f8);
            func_0034C150(s->f50, 1);
            D_00598C84[0] = 1;
        } else {
            s->fA8 = 2048.0f;
            s->fB4 = 0xF;
            s->fAC = 2020.0f;
            vu0AddVector(&a, pp, pp + 0x10);
            vu0ScaleVector(&a, &a, 0.5f);
            vu0CopyVector(&v, &a);
            s->f38 = 0xF;
            s->f10 = v;
            {
                int k = spb_ddm();
                s->f88 = 0xF;
                s->f60 = D_003999B0[k];
            }
            func_0034C150(s->f50, 1);
            D_00598C84[0] = 1;
        }
        D_005C5418[0] = D_00598B0C[0];
        func_002CDBF0(0x14);
        if (D_00598B00[0] == 0) {
            func_002CDBF0(1);
            func_002CDBF0(3);
        }
        break;
    case 4:
        func_002CDBF0(0x16);
        if (D_00598B00[0] == 0) {
            func_002CDBF0(1);
            func_002CDBF0(3);
        }
        break;
    case 5:
        func_002CDBF0(0x18);
        if (D_00598B00[0] == 0) {
            func_002CDBF0(1);
            func_002CDBF0(3);
        }
        break;
    case 7:
        func_002CDBF0(0xC);
        func_002CDBF0(1);
        D_00598C74[0] = SPGS->chara[SPGS->pl[D_00598B0C[0]].chara].fC4;
        D_00598C73[0] = 0xFF;
        break;
    case 8:
        D_005EC5D8[0] = D_00598B0C[0];
        func_002CDBF0(8);
        func_002CDBF0(1);
        {
            int i;
            u8 *ch = (u8 *)&SPGS->chara[SPGS->pl[D_00598B0C[0]].chara];
            if (SPB_HAS(ch[0xED]) && spb_on(ch[0xED])) {
                D_00598C74[0] = 0xFF;
            } else {
                D_00598C74[0] = 0;
                i = 0;
                while (i < 0x28) {
                    if (SPB_HAS(ch[0xC5]) && spb_on(ch[0xC5])) {
                        D_00598C74[0] = i;
                        break;
                    }
                    i++;
                    ch++;
                }
            }
        }
        break;
    case 9:
        func_002CDBF0(0xE);
        func_002CDBF0(1);
        {
            int it = SPGS->f43D0[D_00598B0C[0]].f0;
            int i;
            if (it == 0x36) {
                D_00598C74[0] = 0;
            } else {
                SpbList *l = (SpbList *)D_00598C50;
                D_00598C74[0] = 0;
                for (i = 0; i < l->n; i++) {
                    int c = l->id[i];
                    if (c == it) {
                        D_00598C74[0] = i;
                        break;
                    }
                }
            }
        }
        break;
    case 10:
        func_002CDBF0(0x10);
        func_002CDBF0(1);
        if (D_00598C6C[D_00598B0C[0]] >= 3) {
            D_00598C74[0] = 0;
        } else {
            D_00598C74[0] = D_00598C6C[D_00598B0C[0]];
        }
        break;
    case 11:
        func_001A6FD0();
        func_001A7580();
        mode_step();
        break;
    case 12:
        mode_step();
        func_001D83F0();
        break;
    }
    D_00598B00[0] = D_00598B04[0];
}

//@ func_00230800 0x230800
static void func_00230800(int p)
{
    if (D_004E2F70[0] & 2) {
        if (D_00598C8C[(p + 1) % 2] != 0) {
            mode_req(7);
            func_0022FAA0(0xB);
        } else if (D_00598C8C[p] == 0) {
            D_00598C8C[p] = 1;
        }
    } else {
        mode_req(7);
        func_0022FAA0(0xB);
    }
}

/* the side page of player p (D_00598C70[p] = its cursor; 3 entries in game mode 2, else 5):
   0x40 opens the entry's page, 0x800 jumps to the last entry / acts on it, 0x1000 / 0x4000 move;
   outside mode 2 a pending "ready" flag (D_004E2F70 bit 2, D_00598C8C[p] == 1) is cleared by 0x10
   first, and 0x10 shows the message D_003890B4. Returns 1 when a button was taken. Batch 81:
   template, MATCH in 2 runs - the mode-2 arm falls through to the function's shared `return 0`
   (an if / else, not an early return 0), cases written in ascending order for the reverse compare
   chains, the mode re-tests inside the else arm (`if (D_004E2DC0[0] != 2)`) are the original's */
//@ func_00230900 0x230900
static int func_00230900(int p)
{
    char buf[0x100];
    int k;
    int trig;
    int rep;

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    rep = padn_rep(k);
    if (D_004E2DC0[0] == 2) {
        if (trig & 0x40) {
            switch (D_00598C70[p] + 5) {
            case 5:
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00598C72[0] = 0;
                func_0022FAA0(1);
                break;
            case 6:
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005EC5D8[0] = p;
                func_0022FAA0(5);
                break;
            case 7:
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                mode_req(8);
                func_0022FAA0(0xB);
                break;
            }
            return 1;
        } else if (trig & 0x800) {
            if (D_00598C70[p] != 2) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00598C70[p] = 2;
            } else {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                mode_req(7);
                func_0022FAA0(0xB);
            }
            return 1;
        } else if (rep & 0x1000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C70[p] = (D_00598C70[p] + 2) % 3;
        } else if (rep & 0x4000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C70[p] = (D_00598C70[p] + 1) % 3;
        }
    } else {
        if ((D_004E2F70[0] & 2) && D_00598C8C[p] == 1) {
            if (trig & 0x10) {
                D_00598C8C[p] = 0;
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                return 1;
            }
            return 0;
        }
        if (trig & 0x40) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            switch (D_00598C70[p]) {
            case 0:
                D_00598C72[0] = 0;
                func_0022FAA0(1);
                break;
            case 1:
                if (D_004E2DC0[0] != 2) {
                    func_0022FAA0(2);
                }
                break;
            case 2:
                if (D_004E2DC0[0] != 2) {
                    func_0022FAA0(3);
                }
                break;
            case 3:
                D_005EC5D8[0] = p;
                func_0022FAA0(5);
                break;
            case 4:
                func_00230800(p);
                break;
            }
            D_00598B0C[0] = p;
            return 1;
        } else if (trig & 0x10) {
            if (D_004E2DC0[0] != 2) {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_00120C98(buf, D_003890B4);
                func_001B5390(1, (u8 *)buf, 1);
                func_001B6660(1, k);
                return 1;
            }
        } else if (trig & 0x800) {
            if (D_00598C70[p] != 4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00598C70[p] = 4;
                return 1;
            }
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00230800(p);
            return 1;
        } else if (rep & 0x1000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C70[p] = (D_00598C70[p] + 4) % 5;
        } else if (rep & 0x4000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C70[p] = (D_00598C70[p] + 1) % 5;
        }
        func_0034CC10(k);
    }
    return 0;
}

/* the main menu page: button 0x40 opens the page of entry D_00598C72 (3 entries in game mode 2,
   else 4; the item pages only when their lists are not empty), 0x10 goes back, 0x1000 / 0x4000
   move.
   The compare chains test the cases in reverse source order (batch 72 idiom) */
//@ func_00230F30 0x230f30
static void func_00230F30(int p)
{
    int k;
    int trig;
    int rep;

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    rep = padn_rep(k);
    if (D_004E2DC0[0] == 2) {
        if (trig & 0x40) {
            switch (D_00598C72[0] + 0xC) {
            case 0xC:
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_0022FAA0(7);
                break;
            case 0xD:
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_0022FAA0(8);
                break;
            case 0xE:
                if (D_00598C58[0] > 0) {
                    func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    func_0022FAA0(9);
                } else {
                    func_001B5390(0, (u8 *)D_0038915C, 1);
                    func_001B6640(0);
                    func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
                break;
            }
        } else if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0022FAA0(0);
        } else if (rep & 0x1000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C72[0] = (D_00598C72[0] + 2) % 3;
        } else if (rep & 0x4000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C72[0] = (D_00598C72[0] + 1) % 3;
        }
    } else {
        if (trig & 0x40) {
            switch (D_00598C72[0] + 8) {
            case 8:
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_0022FAA0(7);
                break;
            case 9:
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_0022FAA0(8);
                break;
            case 0xA:
                if (D_00598C58[0] > 0) {
                    func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    func_0022FAA0(9);
                } else {
                    func_001B5390(0, (u8 *)D_0038915C, 1);
                    func_001B6660(0, k);
                    func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
                break;
            case 0xB:
                if (D_00598C6B[0] > 0) {
                    func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    func_0022FAA0(0xA);
                } else {
                    func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                    func_001B5390(0, (u8 *)D_00389178, 1);
                    func_001B6660(0, k);
                }
                break;
            }
        } else if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0022FAA0(0);
        } else if (rep & 0x1000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C72[0] = (D_00598C72[0] + 3) % 4;
        } else if (rep & 0x4000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C72[0] = (D_00598C72[0] + 1) % 4;
        }
    }
}

//@ func_00231450 0x231450
static void func_00231450(int p)
{
    int k;
    int t;

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    t = padn_trig(k);
    if (!(t & 0x40) && (t & 0x10)) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0022FAA0(0);
    }
    func_0034CC10(k);
}

//@ func_00231540 0x231540
static void func_00231540(int p)
{
    SpbObj *const o = &D_005F3C70;
    SpbCam *const s = &D_005F3BB0;
    SpbTeam *const t = &D_00598640;
    QVec v;
    int k;
    int trig;
    int n;

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    {
        /* the cursor byte read as volatile: the original reads it (and the kind) again for
           func_0030B810's last argument */
        int c = t->f0[t->f461[*(volatile u8 *)D_00598C75]];
        n = MIN(c, 11);
    }
    D_00598C79[0] = 0;
    if (trig & 0x40) {
    } else if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0022FAA0(0);
    } else if (trig & 0x8000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00598C79[0] = 1;
        D_00598C74[0] = 0;
        D_00598C76[0] = 0;
        D_00598C75[0] = (D_00598C75[0] + t->f460 - 1) % t->f460;
        /* the camera focus block, three copies (as the original) */
        if (!((SpbPlF *)D_0058DBA0)[p].b2) {
            SpbUnit *u = t->f180[t->f461[D_00598C75[0]]][D_00598C76[0]];
            func_001914B0(&v, (u->flags & 0x20000) ? u->f30 : u->f28);
            s->f38 = 0xF;
            s->f34 = 0;
            s->f00 = o->f1D0;
            D_00598C84[0] = 1;
            s->f10 = v;
        }
    } else if (trig & 0x2000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_00598C79[0] = 2;
        D_00598C74[0] = 0;
        D_00598C76[0] = 0;
        D_00598C75[0] = (D_00598C75[0] + 1) % t->f460;
        if (!((SpbPlF *)D_0058DBA0)[p].b2) {
            SpbUnit *u = t->f180[t->f461[D_00598C75[0]]][D_00598C76[0]];
            func_001914B0(&v, (u->flags & 0x20000) ? u->f30 : u->f28);
            s->f38 = 0xF;
            s->f34 = 0;
            s->f00 = o->f1D0;
            D_00598C84[0] = 1;
            s->f10 = v;
        }
    } else if (func_0030B810(k, D_00598C74, D_00598C76, n, t->f0[t->f461[*(volatile u8 *)D_00598C75]])) {
        if (!((SpbPlF *)D_0058DBA0)[p].b2) {
            SpbUnit *u = t->f180[t->f461[D_00598C75[0]]][D_00598C76[0]];
            func_001914B0(&v, (u->flags & 0x20000) ? u->f30 : u->f28);
            s->f38 = 0xF;
            s->f34 = 0;
            s->f00 = o->f1D0;
            D_00598C84[0] = 1;
            s->f10 = v;
        }
    }
}

//@ func_002319D0 0x2319d0
static void func_002319D0(int p)
{
    int t;
    int r;

    if (p == 0) {
        t = pad_trig();
        r = pad_rep();      /* unused: leaves the original's `beqz a0` of pad_ok() */
    } else if (p == 1) {
        t = pad1_trig();
    }
    if (!(t & 0x40) && (t & 0x10)) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0022FAA0(0);
    }
}

//@ func_00231AD0 0x231ad0
static void func_00231AD0(int p)
{
    int t;
    int r;

    if (p == 0) {
        t = pad_trig();
        r = pad_rep();      /* unused: leaves the original's `beqz a0` of pad_ok() */
    } else if (p == 1) {
        t = pad1_trig();
    }
    if (!(t & 0x40) && (t & 0x10)) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0022FAA0(0);
    }
}

//@ func_00231BD0 0x231bd0
static int func_00231BD0(SpbRec *a, SpbRec *b, int *idx, int i)
{
    int k = idx[i];

    if (a->s[k] < b->s[k]) {
        return 1;
    }
    if (a->s[k] == b->s[k]) {
        if (i < 10) {
            return func_00231BD0(a, b, idx, i + 1);
        }
        return 0;
    }
    return 0;
}

/* the record count of player p, read through the unit's first .bss object */
#define SPB_N(p) (((SpbBss *)D_00598480)->pl[p].n)

/* sorts the item list of player p's character by eleven keys per item, key k first
   (func_00231BD0 compares), and keeps the index of the selected item */
//@ func_00231C50 0x231c50
static void func_00231C50(int p, int k)
{
    SpbRec rec[8];
    SpbRec t;
    int order[11];
    SpbChara *gc = &SPGS->chara[SPGS->pl[p].chara];
    u8 sel = gc->fC4;
    int i;
    int j;
    int n;

    order[0] = k;
    for (i = 0, j = 1; i < 11 && j < 11; i++) {
        if (i != k) {
            order[j++] = i;
        }
    }
    for (i = 0; i < SPB_N(p); i++) {
        rec[i].idx = i;
        rec[i].it = gc->f2C[i];
        for (j = 0; j < 11; j++) {
            if (j == 3) {
                rec[i].s[j] = (D_00378680 + rec[i].it.id)[0x1B18];
            } else {
                rec[i].s[j] = 0;
            }
        }
        rec[i].s[0] = (u8)(rec[i].it.id % 4);
        for (j = 0; j < 8; j++) {
            SpbRec *r = &rec[i];
            r->s[r->it.k[j] + 1] += r->it.v[j];
        }
    }
    for (i = 1; i < SPB_N(p); i++) {
        t = rec[i];
        for (j = i - 1; j >= 0 && func_00231BD0(&rec[j], &t, order, 0); j--) {
            rec[j + 1] = rec[j];
        }
        rec[j + 1] = t;
    }
    n = SPB_N(p);
    for (i = 0; i < n; i++) {
        if (sel == rec[i].idx) {
            ((u8 *)gc)[0xC4] = i;       /* gc->fC4 */
        }
        gc->f2C[i] = rec[i].it;
    }
}

/* the character page: with no slot open (D_00598C73 == 0xFF) button 0x40 selects list entry
   D_00598C74 as the character's item, 0x20 opens slot 0; with a slot open 0x40 stores it
   (func_00231C50) and rebuilds the player's record list */
//@ func_00232060 0x232060
static void func_00232060(int p)
{
    GsPlayer *g = &SPGS->pl[p];
    int c = g->chara;
    int trig;
    int rep;

    if (p == 0) {
        trig = pad_trig();
        rep = pad_rep();
    } else if (p == 1) {
        trig = pad1_trig();
        rep = pad1_rep();
    }
    if (D_00598C73[0] == 0xFF) {
        if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0022FAA0(1);
        } else if (trig & 0x40) {
            u8 *s = &SPGS->chara[c].fC4;

            if (D_00598C74[0] != *s) {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                *s = D_00598C74[0];
            } else {
                func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else if (trig & 0x20) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C73[0] = 0;
            func_002CDBF0(2);
        } else if (rep & 0x1000) {
            if (D_00598B1C[D_00598B0C[0]].n > 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_00598C74[0] = (D_00598C74[0] + D_00598B1C[D_00598B0C[0]].n - 1) % D_00598B1C[D_00598B0C[0]].n;
        } else if (rep & 0x4000) {
            if (D_00598B1C[D_00598B0C[0]].n > 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_00598C74[0] = (D_00598C74[0] + 1) % D_00598B1C[D_00598B0C[0]].n;
        }
    } else if (D_00598C73[0] < 0xB) {
        if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C73[0] = 0xFF;
        } else if (trig & 0x40) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00231C50(p, D_00598C73[0]);
            func_00311E40((T310Pl *)&SPBV->pl[p], g->chara);
            func_002CDBF0(0xC);
            D_00598C73[0] = 0xFF;
        } else if (trig & 0x20) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C73[0] = 0xFF;
        } else if (rep & 0x1000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C73[0] = (D_00598C73[0] + 10) % 11;
        } else if (rep & 0x4000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C73[0] = (D_00598C73[0] + 1) % 11;
        }
    }
}

/* the item-kind page of player p: with no number entered (D_00598C74 == 0xFF) buttons 0x40 / 0x80
   clear / set the flag bit 7 of kind 0x28's count byte of the player's character, else of kind
   D_00598C74; 0x10 goes back; 0x4000 / 0x1000 / 0x2000 / 0x8000 edit a two-digit number in
   D_00598C74 (tens column = 0xFF, tens kept in D_00598C77; StateTreasures func_001EF4C0's shape),
   each change redrawn by func_002CDBF0(0xA). Batch 81: template, MATCH in 7 runs - the variable-id
   count byte as an integer sum with the index first (SPB_CNTV), the constant one through the view,
   spb_on() in if-return form with the zero test first, `(u8)(v & ~0x80) > 0` for the count test */

//@ func_00232580 0x232580
static void func_00232580(int p)
{
    GsPlayer *g = &SPGS->pl[p];
    int c = g->chara;
    int trig;
    int rep;

    if (p == 0) {
        trig = pad_trig();
        rep = pad_rep();
    } else if (p == 1) {
        trig = pad1_trig();
        rep = pad1_rep();
    }
    if (trig & 0x40) {
        if (D_00598C74[0] == 0xFF) {
            if (SPB_HAS(SPB_CNT(c)->cnt[0x28])) {
                if (!spb_on(SPB_CNT(c)->cnt[0x28])) {
                    func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    SPB_CNT(c)->cnt[0x28] &= 0x7F;
                } else {
                    func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            } else {
                func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else {
            
            if (SPB_HAS(SPB_CNTV(c, D_00598C74[0]))) {
                if (!spb_on(SPB_CNTV(c, D_00598C74[0]))) {
                    func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    SPB_CNTV(c, D_00598C74[0]) &= 0x7F;
                } else {
                    func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            } else {
                func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        }
    } else if (trig & 0x80) {
        if (D_00598C74[0] == 0xFF) {
            if (SPB_HAS(SPB_CNT(c)->cnt[0x28])) {
                if (spb_on(SPB_CNT(c)->cnt[0x28])) {
                    func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    SPB_CNT(c)->cnt[0x28] |= 0x80;
                } else {
                    func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            } else {
                func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else {
            
            if (SPB_HAS(SPB_CNTV(c, D_00598C74[0]))) {
                if (spb_on(SPB_CNTV(c, D_00598C74[0]))) {
                    func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    SPB_CNTV(c, D_00598C74[0]) |= 0x80;
                } else {
                    func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            } else {
                func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        }
    } else if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0022FAA0(1);
    } else if (rep & 0x4000) {
        if (D_00598C74[0] == 0xFF) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C74[0] = D_00598C77[0] * 10;
            func_002CDBF0(0xA);
        } else if (D_00598C74[0] % 10 < 9) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C74[0]++;
            func_002CDBF0(0xA);
        }
    } else if (rep & 0x1000) {
        if (D_00598C74[0] != 0xFF) {
            if (D_00598C74[0] % 10 == 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00598C77[0] = D_00598C74[0] / 10;
                D_00598C74[0] = 0xFF;
                func_002CDBF0(0xA);
            } else {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00598C74[0]--;
                func_002CDBF0(0xA);
            }
        }
    } else if (rep & 0x2000) {
        if (D_00598C74[0] != 0xFF && D_00598C74[0] < 0x1E) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C74[0] += 10;
            func_002CDBF0(0xA);
        }
    } else if (rep & 0x8000) {
        if (D_00598C74[0] != 0xFF && D_00598C74[0] >= 10) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00598C74[0] -= 10;
            func_002CDBF0(0xA);
        }
    }
}

/* the item menu input (button 0x40: use / give, 0x80: drop); both item compares read the player word
   first through a volatile pointer (batch 76 scheduling rule; guide section 6) */
//@ func_00232CF0 0x232cf0
static void func_00232CF0(int p)
{
    u8 msg[0x100];
    u8 buf[0x80];
    int o = (SPBV->f68C + 1) % 2;
    int k;
    int trig;
    int rep;

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    rep = padn_rep(k);
    if (trig & 0x40) {
        int me;
        int m = SPGS->f43D0[me = *(volatile int *)D_00598B0C].f0;
        if (D_00598C50[D_00598C74[0]] == m) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        } else if (D_00598C50[D_00598C74[0]] == SPGS->f43D0[o].f0) {
            if (D_004E2F70[0] & 2) {
                char *nm = func_0019D120((char *)buf, SPGS->pl[o].chara);
                int j = o + 0x204;
                func_00120820(msg, D_00388EC0[j], nm);
                func_001B5390(0, msg, 1);
                func_001B6660(0, k);
                func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            } else {
                func_001A4800(me, D_00598C50[D_00598C74[0]]);
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001A4800(D_00598B0C[0], D_00598C50[D_00598C74[0]]);
        }
        func_00311EE0(D_00598C50);
    } else if (trig & 0x80) {
        int m = SPGS->f43D0[*(volatile int *)D_00598B0C].f0;
        if (D_00598C50[D_00598C74[0]] == m) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001A4910(D_00598B0C[0]);
        } else {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    } else if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0022FAA0(1);
    } else if (rep & 0x1000) {
        if (D_00598C58[0] > 1) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        D_00598C74[0] = (D_00598C74[0] + D_00598C58[0] - 1) % D_00598C58[0];
    } else if (rep & 0x4000) {
        if (D_00598C58[0] > 1) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        D_00598C74[0] = (D_00598C74[0] + 1) % D_00598C58[0];
    }
}

/* whose owner bit of D_004E18C2 */
typedef enum { SPB_PL0, SPB_PL1 } SpbWho;
/* take player pl's owner bit off item i */
static inline void spb_clr(SpbWho pl, int i)
{
    if (pl == SPB_PL1) {
        D_004E18C2[i] &= 0xBF;
    } else {
        D_004E18C2[i] &= 0x7F;
    }
}
/* give item i to player pl */
static inline void spb_set(SpbWho pl, int i)
{
    if (pl == SPB_PL1) {
        D_004E18C2[i] |= 0x40;
    } else {
        D_004E18C2[i] |= 0x80;
    }
}

/* the second item menu's input (list D_00598C68): 0x40 takes the entry under the cursor (from
   the other player too, or says no), 0x80 gives it back, 0x10 goes back, 0x1000 / 0x4000 move */
//@ func_00233120 0x233120
static void func_00233120(int p)
{
    u8 msg[0x100];
    u8 buf[0x80];
    int o = (SPBV->f68C + 1) % 2;
    int k;
    int trig;
    int rep;

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    rep = padn_rep(k);
    if (trig & 0x40) {
        if (D_00598C74[0] == D_00598C6C[p]) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        } else if (D_00598C74[0] == D_00598C6C[o]) {
            if (D_004E2F70[0] & 2) {
                char *nm = func_0019D120((char *)buf, SPGS->pl[o].chara);
                int j = o + 0x206;
                func_00120820(msg, D_00388EC0[j], nm);
                func_001B5390(0, msg, 1);
                func_001B6660(0, k);
                func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            } else {
                spb_clr(o, D_00598C74[0]);
                spb_set(D_00598B0C[0], D_00598C74[0]);
                if (D_00598C6C[p] < 3) {
                    spb_clr(D_00598B0C[0], D_00598C6C[p]);
                }
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            spb_set(D_00598B0C[0], D_00598C74[0]);
            if (D_00598C6C[p] < 3) {
                spb_clr(D_00598B0C[0], D_00598C6C[p]);
            }
        }
        func_00311F70(D_00598C68);
    } else if (trig & 0x80) {
        if (D_00598C74[0] == D_00598C6C[p]) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            spb_clr(D_00598B0C[0], D_00598C74[0]);
        } else {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        func_00311F70(D_00598C68);
    } else if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0022FAA0(1);
    } else if (rep & 0x1000) {
        if (D_00598C6B[0] > 1) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        D_00598C74[0] = (D_00598C74[0] + D_00598C6B[0] - 1) % D_00598C6B[0];
    } else if (rep & 0x4000) {
        if (D_00598C6B[0] > 1) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        D_00598C74[0] = (D_00598C74[0] + 1) % D_00598C6B[0];
    }
}

//@ func_002336A0 0x2336a0
static void func_002336A0(void)
{
    SpbCam *const s = &D_005F3BB0;

    func_00311EE0(D_00598C50);
    func_002CF860((struct PbList *)D_00598C5C);
    func_002CEF70((struct PbTeam *)&D_00598640);
    func_002CF4C0((struct PbSide *)D_00598480);
    func_0034BED0();
    {
        f32 y = D_00399EA0[spb_ddm()].y;
        f32 x = D_00399EA0[spb_ddm()].x;
        s->fA0 = x;
        s->fA4 = y;
        s->fB0 = 0;
    }
    {
        f32 y = D_00399EA0[spb_ddm()].y;
        f32 x = D_00399EA0[spb_ddm()].x;
        s->fA8 = x;
        s->fAC = y;
        s->fB4 = 0;
    }
    s->f10 = s->f00 = D_00399B00[spb_ddm()];
    s->f34 = 0;
    s->f38 = 0;
    func_0034BE10(s->f50, &D_00399710[spb_ddm()], D_00399DA0[spb_ddm()].f0);
    func_0034BB30(s->f50, &D_00399710[spb_ddm()], 0, D_00399DA0[spb_ddm()].f0);
    func_002CDBF0(0);
    func_0030C0C0();
    func_0030C100();
}

//@ func_00233A60 0x233a60
static void func_00233A60(void)
{
    D_004E5BCE[0] = 0;
    D_004E5BCC[0] = 1;
    D_00598B0C[0] = 0;
    D_00598B00[0] = 0;
    D_00598B04[0] = 0;
    D_00598B08[0] = 0;
    D_00598C7D[0] = 0;
    D_00598C72[0] = 0;
    D_00598C73[0] = 0;
    D_00598C74[0] = 0;
    D_00598C75[0] = 0;
    D_00598C76[0] = 0;
    D_00598C77[0] = 0;
    D_00598C78[0] = 0;
    D_00598C79[0] = 0;
    D_00598C7A[0] = 0;
    D_00598C7B[0] = 0;
    D_00598C70[0] = 0;
    D_00598C71[0] = 0;
    D_00598C8C[0] = 0;
    D_00598C8C[1] = 0;
    D_00598C80[0] = 0;
    D_00598C84[0] = 0;
    D_005F3BB0.fB8 = 0;
    func_00311E40((T310Pl *)&D_00598B1C[0], D_004E2DF0[0]);
    func_00311F70(D_00598C68);
    if (D_004E2F70[0] & 2) {
        func_00311E40((T310Pl *)&D_00598B1C[1], D_004E2E38[0]);
    }
    func_00102FD0(0);
    D_00598B10[0] = func_001026A0(1, 0x29, 0, 1, 0, 0, "StatePreBattle.c", 0x6A8);
    if (D_004E2DC0[0] != 2) {
        D_00598B14[0] = func_001026A0(1, 0x2B, 0, 1, 0, 0, "StatePreBattle.c", 0x6AB);
    } else {
        D_00598B18[0] = func_001026A0(1, 0x3B, 0, 1, 0, 0, "StatePreBattle.c", 0x6AF);
    }
    func_0031DD00();
    func_002CF960((struct PbFiles *)D_00598AA4);
    func_00102FD0(1);
}

//@ func_00233C50 0x233c50
static void func_00233C50(void)
{
    if (func_0017C020() != 0) {
        func_0017C150();
    }
    func_00101440(1);
    D_00598C88[0] = 0;
    switch (D_004E2DC0[0]) {
    case 2:
        func_00355010(D_004E2DF0[0], 0x16);
        break;
    case 3:
        break;
    default:
        if (spb_dd() == 0xD) {
            if (stg_cur() == 0x37 || stg_cur() == 0x38) {
                func_00355010(D_004E2DF0[0], 0xD);
            } else {
                func_00355010(D_004E2DF0[0], 0x18);
            }
        } else if (spb_dd() == 0x13) {
            if (stg_cur() == 0x4E) {
                func_00355010(D_004E2DF0[0], 0x13);
            } else {
                func_00355010(D_004E2DF0[0], 0x15);
            }
        } else {
            int a = D_004E2DF0[0];      /* loaded before the inline's stage word */
            func_00355010(a, spb_dd());
        }
        break;
    }
    switch (D_004E2F7C[0]) {
    case 0:
    case 2:
        func_00233A60();
        func_001DABD0();
        break;
    case 1:
        func_001DABD0();
        func_0023FD00();
        func_001BF590(1, 6, 8);
        break;
    }
    func_002336A0();
}

//@ func_00233F60 0x233f60
static void func_00233F60(void)
{
    void *c = D_0039C840;

    if (D_0039C894.cur == 7 || D_0039C894.cur == 8) {
        func_0019DA50(0, 1);
        func_0019E2E0(0);
        if (D_004E2E80[0] < 0x36) {
            func_0019E7D0(0, 1);
            func_0019EFC0(0);
        }
        if (D_004E2F70[0] & 2) {
            func_0019DA50(1, 1);
            func_0019E2E0(1);
            if (D_004E2E88[0] < 0x36) {
                func_0019E7D0(1, 1);
                func_0019EFC0(1);
            }
        }
    }
    D_0039C4C0 = c;
    func_00102FD0(0);
    func_002CFD40((struct PbFiles *)D_00598AA4);
    func_0031DD50();
    if (D_004E2DC0[0] != 2) {
        func_00102E90(D_00598B14[0]);
    } else {
        func_00102E90(D_00598B18[0]);
    }
    func_00102E90(D_00598B10[0]);
    func_00102FD0(1);
    if (D_0039C894.cur == 3 || D_0039C894.cur == 4 || D_0039C894.cur == 5) {
        func_003550D0();
    }
}

//@ func_002340B0 0x2340b0
static void func_002340B0(void)
{
    int m;

    switch (D_004E2F7C[0]) {
    case 0:
    case 2:
        func_00233F60();
        break;
    case 1:
        func_002401F0();
        break;
    }
    m = D_0039C894.cur;
    if (m == 3 || m == 4 || m == 5 || (D_004E2F7C[0] == 1 && m == 1)) {
        func_003550D0();
    }
}

//@ func_00234160 0x234160
static int func_00234160(void)
{
    int k;
    int v;

    k = 5;
    if (E3090(0).f11F) {
        k = 0;
    } else if (E3090(1).f11F) {
        k = 1;
    }
    if (k == 5) {
        v = 0;
    } else {
        v = E3090(k).f120;
    }
    if (k == 0) {
        return 1;
    }
    if (k == 1) {
        if (v == 4) {
            if (D_004E2DC0[0] == 0) {
                mode_req(3);
            } else if (D_004E2DC0[0] == 1) {
                mode_req(4);
            }
            func_0022FAA0(0xC);
        }
        return 1;
    }
    switch (D_00598B08[0]) {
    case 0:
        if (D_005C5420[0] == 0 && !ready_4E5BCE()) {
            D_00598B08[0] = 2;
        }
        /* the original stores 2 twice: volatile keeps the second store (a second symbol
           for the first one, D_00598B00[2], matches too) */
        *(volatile int *)D_00598B08 = 2;
        return 1;
    case 1:
        if (D_005C5420[0] == 0 && !ready_4E5BCE()) {
            func_0022FB10();
            D_00598B08[0] = 0;
        }
        return 1;
    case 2:
    default:
        switch (D_00598B00[0]) {
        case 0:
            if (func_00230900(0) == 0 && (D_004E2F70[0] & 2)) {
                func_00230900(1);
            }
            break;
        case 1:
            func_00230F30(D_00598B0C[0]);
            break;
        case 2:
            func_00231450(D_00598B0C[0]);
            break;
        case 3:
            func_00231540(D_00598B0C[0]);
            break;
        case 4:
            func_002319D0(0);
            break;
        case 5:
            func_00231AD0(D_00598B0C[0]);
            break;
        case 6:
            break;
        case 7:
            func_00232060(D_00598B0C[0]);
            break;
        case 8:
            func_00232580(D_00598B0C[0]);
            break;
        case 9:
            func_00232CF0(D_00598B0C[0]);
            break;
        case 10:
            func_00233120(D_00598B0C[0]);
            break;
        }
        return 1;
    }
}

//@ func_00234480 0x234480
static int func_00234480(void)
{
    if (D_00598C88[0] == 0) {
        return spb_wait();
    }
    switch (D_004E2F7C[0]) {
    case 0:
    case 2:
        return func_00234160();
    case 1:
        return func_00240230();
    }
    return 1;
}

//@ func_00234540 0x234540
static void func_00234540(void)
{
    if (D_004E2DC0[0] != 2) {
        func_0034C130();
    }
}

//@ func_00234570 0x234570
static void func_00234570(void)
{
    switch (D_004E2F7C[0]) {
    case 0:
    case 2:
        func_00234540();
        break;
    case 1:
        func_002406C0();
        break;
    }
}

/* func_002345D0 (0x7E0, batch 87): the briefing draw (func_00234DB0, once the files are loaded):
   ScenePreBattle's header panel and two GS set-ups, outside game mode 2 the stage map
   (func_002D48F0 / func_002D3850 between func_00205D80 / 0x205DC0), the page D_00598B00's panel
   (first switch, jtbl_0037C120), the title (func_002D13E0) and the page's help line (second
   switch, jtbl_0037C0F0 - MWCC puts the later switch's table first). Template, MATCH in 11 runs:
   the prototypes of ScenePreBattle.h decide the argument load order (pointer parameters for
   func_002D9B60's p2 / p5 and func_002DA820's second one - the `(int)` casts were loaded first -
   and u8 for func_002DA990's p3, which loads the bytes in source order), and the page 9 test
   reads the item word through a volatile pointer as its own statement (the original loads it
   before the list byte but compares list byte first: every non-volatile spelling either loaded
   the byte first or swapped the `bne` operands) */
#define SPB_MSG(i) func_001AD6D0(D_00388EC0[i], 0x80, 1)

//@ func_002345D0 0x2345d0
static void func_002345D0(void)
{
    int c = SPGS->pl[D_00598B0C[0]].chara;
    u8 *l5c = D_00598C5C;
    u8 *s80 = D_00598480;
    u64 *p;
    if (D_00598C88[0] == 0) {
        return;
    }
    func_002D1EF0(D_00598B10[0], 0);
    p = func_001051D0();
    p[2] = 0x32001;
    p[3] = 0x48;
    func_00105490(p);
    p = func_00105510();
    p[4] = 0x79007000;
    p[5] = 0x87009000;
    p[3] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    func_00105670(p);
    p = func_001051D0();
    p[2] = 0x5000D;
    p[3] = 0x48;
    func_00105490(p);
    if (D_004E2DC0[0] != 2) {
        if (D_00598C84[0]) {
            D_00598C84[0] = func_0034CB00();
            D_00598C84[0] = func_0034C1E0() || D_00598C84[0];
        }
        func_00196040();
        func_00205D80();
        func_002D48F0((int)l5c, (struct PbSide *)s80);
        func_002D3850((struct PbTeam *)&D_00598640);
        func_00205DC0();
    }
    switch (D_00598B00[0]) {
    case 0:
        if (D_004E2DC0[0] == 2) {
            func_002DAD00(D_00598B10[0], D_00598B18[0], D_00598C70[0]);
        } else {
            func_002D9870(D_00598B10[0], D_00598C70, (struct PbList *)D_00598C5C,
                          (struct PbTeam *)&D_00598640, D_00598C8C);
        }
        break;
    case 1:
        if (D_004E2DC0[0] == 2) {
            func_002DB390(D_00598B10[0], (struct PbFiles *)D_00598AA4, D_00598C72[0], D_00598B0C[0]);
        } else {
            func_002D9B60(D_00598B10[0], (struct PbFiles *)D_00598AA4, D_00598B14[0],
                          D_00598C72[0], D_00598B0C[0], D_00598C68);
        }
        break;
    case 2:
        func_002DA820((struct PbSide *)D_00598480, D_00598C5C, 0);
        break;
    case 3:
        func_002DA990(D_00598B0C[0], D_00598C74[0], D_00598C76[0], D_00598C79[0], D_00598C75[0],
                      (struct PbTeam *)&D_00598640);
        break;
    case 4:
        func_002DB870();
        break;
    case 5:
        func_002DAAA0(SPGS->pl[D_00598B0C[0]].chara);
        break;
    case 6:
        break;
    case 7:
        func_002D9EA0(D_00598B10[0], (void **)(D_00598AA4 + D_00598B0C[0] * 16 + 0x18), D_00598C74[0],
                      D_00598C73[0], D_00598B0C[0]);
        break;
    case 8:
        func_002DA280(SPGS->pl[D_00598B0C[0]].chara, D_00598C74[0]);
        break;
    case 9:
        func_002DA5F0((int)D_00598B10[0], (int *)D_00598ADC, D_00598C74[0], D_00598B0C[0],
                      (struct PbList *)D_00598C50);
        break;
    case 10:
        func_002DA3F0((int)D_00598B10[0], (int)D_00598B14[0], D_00598C74[0], D_00598B0C[0],
                      (struct PbSel *)D_00598C68);
        break;
    }
    func_002D13E0(D_00598B10[0], D_00598AFC[0], 1, D_00598B00[0], D_00598B0C[0]);
    switch (D_00598B00[0]) {
    case 0:
        if (D_004E2DC0[0] == 2) {
            SPB_MSG(0x137);
            return;
        }
        SPB_MSG(0x11C);
        break;
    case 1:
        SPB_MSG(0x11D);
        break;
    case 2:
        SPB_MSG(0x126);
        break;
    case 3:
        SPB_MSG(0x127);
        break;
    case 4:
        SPB_MSG(0x126);
        break;
    case 5:
        SPB_MSG(0x128);
        break;
    case 6:
        break;
    case 7:
        if (D_00598C73[0] == 0xFF) {
            SPB_MSG(0x11E);
        } else {
            SPB_MSG(0x11D);
        }
        break;
    case 8:
        if (D_00598C74[0] == 0xFF) {
            if (SPB_HAS(SPB_CNT(c)->cnt[0x28])) {
                if (spb_on(SPB_CNT(c)->cnt[0x28]) == 1) {
                    SPB_MSG(0x120);
                } else {
                    SPB_MSG(0x121);
                }
            } else {
                SPB_MSG(0x11F);
            }
        } else {
            if (SPB_HAS(SPB_CNTV(c, D_00598C74[0]))) {
                if (spb_on(SPB_CNTV(c, D_00598C74[0])) == 1) {
                    SPB_MSG(0x120);
                } else {
                    SPB_MSG(0x121);
                }
            } else {
                SPB_MSG(0x11F);
            }
        }
        break;
    case 9:
        {
            int m = *(volatile int *)&SPGS->f43D0[D_00598B0C[0]].f0;
            if (D_00598C50[D_00598C74[0]] == m) {
                SPB_MSG(0x122);
            } else {
                SPB_MSG(0x123);
            }
        }
        break;
    case 10:
        if (D_00598C74[0] == D_00598C6C[D_00598B0C[0]]) {
            SPB_MSG(0x125);
        } else {
            SPB_MSG(0x124);
        }
        break;
    }
}

//@ func_00234DB0 0x234db0
static void func_00234DB0(void)
{
    switch (D_004E2F7C[0]) {
    case 0:
    case 2:
        func_002345D0();
        break;
    case 1:
        func_002406E0();
        break;
    }
}

//@ func_00234E10 0x234e10
static void func_00234E10(void)
{
    D_004E2F80[0] = 7;
    func_001D83F0();
}
