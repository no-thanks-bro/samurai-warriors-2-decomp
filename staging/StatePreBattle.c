/* StatePreBattle.c -- 0x22FAA0-0x234E40 (27 functions, 0x53A0 bytes).
   Staging copy (harness only, not in the build; batch 72): the pre-battle state (state 0x11 of
   the state table at .rodata 0x374564: init func_00233C50, func_002340B0, update func_00234480,
   func_00234570, func_00234DB0, func_00234E10). It drives ScenePreBattle.c (loads / frees its
   files, fills its unit lists) and runs the briefing menu: func_00234160 dispatches on the
   menu state D_00598B00 (jtbl_0037C0C0) to the per-page handlers.
   Functions in address order; a function still in asm is a placeholder comment.
   Notes: docs/notes/batch72.md.

   Status: 18 of 27 functions MATCH (harness, --data clean: the two C rodata items): all 17
   functions under 0x400 bytes plus func_00231540 (0x490); 2 parked in
   staging/nonmatching/StatePreBattle/ (func_00231C50 0x410 92.7%, func_00232CF0 0x430 96.2%);
   7 large ones not attempted (func_0022FB10 0xCF0 VU0, func_00230900 0x630, func_00230F30 0x520,
   func_00232060 0x520, func_00232580 0x770, func_00233120 0x580, func_002345D0 0x7E0).
   No statics, no pragmas.

   Data (docs/notes/batch72.md):
     .bss    0x598480-0x598CA0, 37 labels: kept as separate externs (incomplete arrays: they are
             lui-addressed; each store has its own lui), plus a cast view SPBV of the first one
             (SpbBss) where the original reaches a later object from D_00598480 (func_00231C50)
             or reads one again through a second symbol (func_00232CF0)
     .rodata "StatePreBattle.c" D_0037C0A0 (only func_00233A60) and jtbl_0037C0C0 (only
             func_00234160) come from C; the stage tables D_00399710 .. D_00399EA0 and the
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
    u8 padC5[0xEC - 0xC5];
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

/* D_005F3BB0 (owner asm, tu_0023C8C0 / tu_0034B300): as func_002336A0 sets it up */
typedef struct {
    QVec f00;       /* 0x00 */
    QVec f10;       /* 0x10 */
    u8 pad20[0x14];
    int f34;        /* 0x34 */
    int f38;        /* 0x38 */
    u8 pad3C[0x14];
    u8 f50[0x50];   /* 0x50 (func_0034BE10 / func_0034BB30) */
    f32 fA0;        /* 0xA0 */
    f32 fA4;        /* 0xA4 */
    f32 fA8;        /* 0xA8 */
    f32 fAC;        /* 0xAC */
    int fB0;        /* 0xB0 */
    int fB4;        /* 0xB4 */
    int fB8;        /* 0xB8 D_005F3C68 */
    u8 padBC[4];
} SpbCam;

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

/* D_005F3C70 (owner asm, follows D_005F3BB0) */
typedef struct {
    u8 pad0[0x1D0];
    QVec f1D0;      /* 0x1D0 */
} SpbObj;

/* D_0058DBA0 (types.h u8 []) as per-player records of 0x290: a flag bit at 0x283 */
typedef struct {
    u8 pad0[0x283];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;      /* 0x283 bit 2: no camera focus */
    u8 rest : 5;
    u8 pad284[0x290 - 0x284];
} SpbPlF;

/* the stage tables of func_002336A0 (another unit's .rodata, indexed by the stage word) */
typedef struct { f32 x, y; } SpbF2;            /* D_00399EA0 (D_00399EA4 = .y) */
typedef struct { f32 f0; u8 pad4[8]; } SpbF12;  /* D_00399DA0 */

/* ---- data ---- */

/* the unit's .bss (separate objects) */
extern u8 D_00598480[];         /* 0x1C0 the two sides' unit lists (ScenePreBattle func_002CF4C0) */
extern SpbTeam D_00598640;      /* team record (ScenePreBattle func_002CEF70) */
extern u8 D_00598AA4[];         /* 0x5C the scene's files (ScenePreBattle func_002CF960 / 0x2CFD40) */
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
extern SpbCam D_005F3BB0;
extern SpbObj D_005F3C70;
extern int D_004E2E80[];        /* D_004DEAB0 + 0x43D0: player 0's item (< 0x36 = set) */
extern int D_004E2E88[];        /* D_004DEAB0 + 0x43D8: player 1's item */
extern u8 D_004E5BCC[];         /* (SceneChapterTitle.c) */
extern int D_005C5420[4];       /* ScenePreBattle.c W.done (same type as tu_002BBF00.c) */
extern SpbF2 D_00399EA0[];
extern QVec D_00399B00[];
extern u8 D_00399710[][16];
extern SpbF12 D_00399DA0[];

/* ---- functions ---- */

/* other units */
void func_0034C130(void);           /* tu_0034B300 (asm; tu_0023C8C0.c) */
void func_001D83F0(void);           /* (asm; StateBattle.c) */
void func_002406C0(void);           /* tu_0023C8C0.c */
void func_002406E0(void);           /* tu_0023C8C0 (asm) */
void func_002401F0(void);           /* tu_0023C8C0 (asm) */
int func_00240230(void);            /* tu_0023C8C0 (asm) */
void func_0023FD00(void);           /* tu_0023C8C0 (asm) */
void func_0034CC10(int k);          /* tu_0034CB00 (asm) */
void func_0019E2E0(int a);          /* tu_0019E2E0 (asm; StateDemo.c) */
void func_0019E7D0(int a, int b);
void func_0019EFC0(int a);
void func_00311E40(SpbPl *p, int chara);    /* (StateShop.c: ShopPl *) */
void func_00311EE0(u8 *l);          /* (StateShop.c) */
void func_00311F70(u8 *l);          /* (StateShop.c) */
void func_00355010(int a, int b);   /* SceneLoading.c (StateDemo.c has a local copy) */
void func_0034BED0(void);           /* tu_0034B300 (asm) */
char *func_0019D120(char *buf, int id);     /* tu_0019D020 (asm; staging/SceneCharaSel.c) */
void func_001B6660(int a, int k);   /* tu_001B5390 (asm) */
void func_001A4800(int p, int item);        /* tu_001A1EB0 (asm) */
void func_001A4910(int p);          /* (asm; StateDemo.c) */
int func_0030B810(int k, u8 *pos, u8 *cur, u8 m, u8 n);    /* list cursor (asm; StateShop.c) */
void func_0034BE10(void *p, void *t, f32 v);
void func_0034BB30(void *p, void *t, int a, f32 v);
/* ScenePreBattle.c (each takes its own record type there) */
void func_002CDBF0(int a);
void func_002CEF70(void *t);
void func_002CF4C0(void *s);
void func_002CF860(void *l);
void func_002CF960(void *f);
void func_002CFD40(void *f);

/* this unit, defined later or still asm */
void func_0022FB10(void);
int func_00230900(int p);
void func_00230F30(int p);
void func_00231540(int p);
void func_00232060(int p);
void func_00232580(int p);
void func_00232CF0(int p);
void func_00233120(int p);
int func_00234160(void);
void func_002345D0(void);

/* ---- helpers ---- */

/* request mode m unless one is pending (StateBattle.c) */
static inline void mode_req(int m) {
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        D_0039C894.next = m;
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
void func_0022FAA0(int k)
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

/* func_0022FB10: asm */

//@ func_00230800 0x230800
void func_00230800(int p)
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

/* func_00230900: asm */

/* func_00230F30: asm */

//@ func_00231450 0x231450
void func_00231450(int p)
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
void func_00231540(int p)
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
void func_002319D0(int p)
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
void func_00231AD0(int p)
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
int func_00231BD0(SpbRec *a, SpbRec *b, int *idx, int i)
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

/* func_00231C50: asm -- PARKED 92.7% (register colouring of two loop IVs), staging/nonmatching/StatePreBattle/func_00231C50.c */

/* func_00232060: asm */

/* func_00232580: asm */

/* func_00232CF0: asm -- PARKED 96.2% (load order / bne operands of the two item compares), staging/nonmatching/StatePreBattle/func_00232CF0.c */

/* func_00233120: asm */

//@ func_002336A0 0x2336a0
void func_002336A0(void)
{
    SpbCam *const s = &D_005F3BB0;

    func_00311EE0(D_00598C50);
    func_002CF860(D_00598C5C);
    func_002CEF70(&D_00598640);
    func_002CF4C0(D_00598480);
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
    func_0034BE10(s->f50, D_00399710[spb_ddm()], D_00399DA0[spb_ddm()].f0);
    func_0034BB30(s->f50, D_00399710[spb_ddm()], 0, D_00399DA0[spb_ddm()].f0);
    func_002CDBF0(0);
    func_0030C0C0();
    func_0030C100();
}

//@ func_00233A60 0x233a60
void func_00233A60(void)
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
    func_00311E40(&D_00598B1C[0], D_004E2DF0[0]);
    func_00311F70(D_00598C68);
    if (D_004E2F70[0] & 2) {
        func_00311E40(&D_00598B1C[1], D_004E2E38[0]);
    }
    func_00102FD0(0);
    D_00598B10[0] = func_001026A0(1, 0x29, 0, 1, 0, 0, "StatePreBattle.c", 0x6A8);
    if (D_004E2DC0[0] != 2) {
        D_00598B14[0] = func_001026A0(1, 0x2B, 0, 1, 0, 0, "StatePreBattle.c", 0x6AB);
    } else {
        D_00598B18[0] = func_001026A0(1, 0x3B, 0, 1, 0, 0, "StatePreBattle.c", 0x6AF);
    }
    func_0031DD00();
    func_002CF960(D_00598AA4);
    func_00102FD0(1);
}

//@ func_00233C50 0x233c50
void func_00233C50(void)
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
void func_00233F60(void)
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
    func_002CFD40(D_00598AA4);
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
void func_002340B0(void)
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
int func_00234160(void)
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
int func_00234480(void)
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
void func_00234540(void)
{
    if (D_004E2DC0[0] != 2) {
        func_0034C130();
    }
}

//@ func_00234570 0x234570
void func_00234570(void)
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

/* func_002345D0: asm */

//@ func_00234DB0 0x234db0
void func_00234DB0(void)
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
void func_00234E10(void)
{
    D_004E2F80[0] = 7;
    func_001D83F0();
}
