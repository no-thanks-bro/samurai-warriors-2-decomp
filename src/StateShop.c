/* StateShop.c -- 0x2DD390-0x2E6190 (43 functions, 0x8E00 bytes).
   The shop state (buying items with the money word D_004E0BF8, two players). Written from
   scratch in staging (batch 57, docs/notes/batch57.md), promoted into the build in batch 60
   (docs/notes/batch60.md). Functions tagged "//@ name 0xADDR" for tools/mwcc_try.py.

   Status: 43 of 43 functions MATCH; no parked file left.
   The game state D_004DEAB0: GS = the GameState cast view (an access through a pointer), SGS =
   this unit's ShopGs view, and direct members of types.h GameState where the original needs an
   access to the object itself (0x2E04D0's record copy; types.h, batch 79).
   `static`: func_002E18D0 / func_002E3700 (the 12-byte copies; their only callers,
   func_002E18F0 / func_002E3720, keep registers across the call; the asm callers link to the
   local symbols), func_002DE5C0 (batch 69) and func_002DE520 (batch 71: func_002DFF40 keeps
   t0 across it). No pragmas.
   Globals called from outside: the two state tables in .rodata 0x3743B8 / 0x374668 (asm data)
   and func_002E60D0 (StatePostBattle, tu_00278E50).

   Data the C emits (config/units.csv rodata 0x38ECE0-0x38EFF0 since batch 101, was 0x38ED10-;
   jtbl_0038ECE0 is func_002DD770's 10-word table; batch 65): the jump tables
   jtbl_0038ED10 (func_002DE4C0, 10 words), jtbl_0038ED40 (func_002DE5C0, 17 words),
   jtbl_0038ED90 (func_002DE620, 17 words), "StateShop.c" (0x38EF28, func_002E5200),
   jtbl_0038EF40 (func_002E57C0, 17 words), jtbl_0038EF90 / jtbl_0038EFC0 (func_002E5BD0's second /
   first switch, 10 words each - MWCC puts the later switch's table first); since batch 71 also
   jtbl_0038EDE0 / jtbl_0038EE50 (func_002DFF40's second / first switch, 26 words each), and
   since batch 93 jtbl_0038EEC0 (func_002E2980, 26 words; it migrated into the INCLUDE_ASM file
   while the function was asm).
   Data used through externs:
     .bss  0x5C5430-0x5C5C30  D_005C5430, the unit's work block (ShopWork, 0x800); every splat
                              label 0x5C5434 .. 0x5C5C28 is one of its members
     .sbss 0x39C748 / 74C / 74D  D_0039C748 (int), D_0039C74C (u8 sub-state), D_0039C74D (u8)
     .rodata 0x38EC50 / 70 / A0  tables of func_002DD4F0 (only user, kept extern)
     .rodata D_00378680       the game's big constant table (item / chara records) */

#include "common.h"
#include "macros.h"
#include "types.h"
#include "linkdata.h"     /* func_00102E90 */
#include "SeManager.h"    /* func_00244890 */
#include "SceneTitle.h"   /* func_002A6DE0, func_002A6910 .. func_002A6F30 */
#include "tu_0017BFE0.h"  /* func_0017C150 / func_0017C170 */
#include "BriefingCmnParts.h" /* func_0031DD50 */
#include "SceneMugenSel.h" /* func_00326250, func_00326E30 / 0x326EE0 / 0x326FC0 / 0x3270C0 */
#include "cmnparts.h"     /* func_001B2840 */
#include "StateShop.h"     /* func_002E60D0 (checked against its header) */
#include "ScenePreBattle.h" /* func_002DA280 */
#include "SceneStageSel.h"  /* func_002B6C40 */
#include "sc_ctrl.h"       /* func_00183090 (batch 71) */
#include "SceneCharaSel.h"  /* func_002AF330 / 0x2AF3A0 / 0x2AF460 / 0x2AF680 (batch 73) */
#include "tu_002ED2E0.h"    /* the shop's screens func_002ED2E0 .. func_002F3540 (batch 171) */
#include "tu_0030BFF0.h"    /* func_00311E40 (T310Pl *; batch 213) */

/* ---- types ---- */

/* one of the 8 19-byte records at GameChara + 0x2C (copied whole, byte loop): types.h GcItem
   (batch 79; was this unit's own struct with `f0` for the id) */
typedef GcItem ShopRec19;

/* GameChara (0xEC) seen by the shop */
typedef struct {
    u8 pad0[0x2C];
    ShopRec19 r[8]; /* 0x2C */
    u8 fC4;
    u8 fC5[0xEC - 0xC5];    /* 0xC5 per item id: count in bits 0..6, bit 7 a flag (func_002DF5C0) */
} ShopChara;

/* the game state block D_004DEAB0 seen by the shop (cast view; GameState in types.h has
   chara[] / f4318 / f432C / pl[] but not these) */
typedef struct {
    ShopChara chara[0x24];      /* 0x0000 */
    u8 pad2130[0x2548 - 0x2130];
    u8 f2548[0x24][4];          /* 0x2548: byte 2 = count (func_002DE520) */
    u8 pad25D8[0x2E0A - 0x25D8];
    u8 l2E0A[8];                /* 0x2E0A = D_004E18BA item list (sorted) */
    u8 l2E12[3];                /* 0x2E12 = D_004E18C2 list; bits 6 / 7 = the marks at
                                   D.f630 / D.f631 */
    u8 f2E15;                   /* 0x2E15 = D_004E18C5 */
    u8 pad2E16[0x44F8 - 0x2E16];
    int f44F8;                  /* 0x44F8 = D_004E2FA8 */
    u8 pad44FC[0x4514 - 0x44FC];
    int f4514;                  /* 0x4514 = D_004E2FC4 */
} ShopGs;
#define GS  ((GameState *)&D_004DEAB0)
#define SGS ((ShopGs *)&D_004DEAB0)

/* flag byte 0x4E18C9 (ShopBits: types.h since batch 73). func_002E35F0 reads two bits through a
   cast, `((ShopBits *)X)->b4`: each bit gets its own hoisted `lbu`; `X[0].b4` / `X->b4` load the
   byte once and add an `andi 0xFF` per bit */

/* the pads at 0x43FA00 (Pad68 D_0043FA00[]) and padn_ok / padn_trig / padn_rep: types.h */

/* item slot of a player's grid (D.item[p][4][5]) */
typedef struct {
    int id;         /* 0x0 < 0x28 = used */
    int price;      /* 0x4 */
    u8 f8;          /* 0x8 */
    u8 pad9[3];
    int fC;         /* 0xC */
} ShopItem;

/* entry of the two sale lists (D.e280[8], D.e2E0[]) */
typedef struct {
    u32 price;      /* 0x0 */
    u8 id;          /* 0x4 */
    u8 pad5[3];
    int f8;         /* 0x8 == 1: 80% */
} ShopEnt;

/* a player's record list entry (D.rec[p][8]) */
typedef struct {
    int price;      /* 0x00 */
    ShopRec19 rec;  /* 0x04 copy of the chara's record */
    u8 f17;         /* 0x17 entries of rec.v[] below 10 */
    int f18;        /* 0x18 */
} ShopRec;

typedef struct {
    u8 data[0x98];
    u8 n;           /* 0x98 */
    u8 f99;
} ShopPl;

/* .bss 0x5C5430: the unit's work block */
typedef struct {
    ShopItem item[2][4][5];     /* 0x000 */
    ShopEnt e280[8];            /* 0x280 D_005C56B0 */
    ShopEnt e2E0[32];           /* 0x2E0 D_005C5710 */
    ShopRec rec[2][8];          /* 0x460 */
    u8 a620[8];                 /* 0x620 D_005C5A50 (func_00311EE0) */
    u8 n628;                    /* 0x628 D_005C5A58 */
    u8 pad629[3];
    u8 a62C[3];                 /* 0x62C D_005C5A5C (func_00311F70) */
    u8 n62F;                    /* 0x62F D_005C5A5F */
    u8 f630;                    /* 0x630 D_005C5A60 */
    u8 f631;                    /* 0x631 D_005C5A61 */
    u8 pad632[2];
    ShopPl pl[2];               /* 0x634 D_005C5A64 (n: D_005C5AFC / D_005C5B96) */
    int f768;                   /* 0x768 D_005C5B98 */
    int f76C;                   /* 0x76C D_005C5B9C */
    int f770;                   /* 0x770 D_005C5BA0 sub-mode (func_002DE5C0) */
    int f774;                   /* 0x774 D_005C5BA4 */
    int f778;                   /* 0x778 D_005C5BA8 */
    int f77C;                   /* 0x77C D_005C5BAC */
    int f780;                   /* 0x780 D_005C5BB0 */
    int f784;                   /* 0x784 D_005C5BB4 */
    int f788;                   /* 0x788 D_005C5BB8 */
    void *f78C;                 /* 0x78C D_005C5BBC buffers freed by func_002E5620 */
    void *f790;                 /* 0x790 D_005C5BC0 */
    void *f794;                 /* 0x794 D_005C5BC4 */
    void *f798;                 /* 0x798 D_005C5BC8 */
    void *f79C;                 /* 0x79C D_005C5BCC */
    u8 f7A0[2][4];              /* 0x7A0 D_005C5BD0 per player (func_002E5BD0 passes &f7A0[p]) */
    u8 cnt[2];                  /* 0x7A8 D_005C5BD8 entries in rec[p] */
    u8 n7AA;                    /* 0x7AA D_005C5BDA entries in e280 */
    u8 n7AB;                    /* 0x7AB D_005C5BDB entries in e2E0 */
    u8 f7AC;                    /* 0x7AC D_005C5BDC */
    u8 f7AD;
    u8 f7AE;
    u8 f7AF;                    /* 0x7AF D_005C5BDF */
    u8 f7B0;
    u8 f7B1;                    /* 0x7B1 D_005C5BE1 cursor in e280 */
    u8 f7B2;                    /* 0x7B2 D_005C5BE2 */
    u8 f7B3;                    /* 0x7B3 D_005C5BE3 cursor in e2E0 */
    u8 f7B4;                    /* 0x7B4 D_005C5BE4 */
    u8 f7B5;
    u8 f7B6;
    u8 f7B7;
    u8 f7B8;                    /* 0x7B8 D_005C5BE8 */
    u8 pad7B9[3];
    int f7BC;                   /* 0x7BC D_005C5BEC */
    int f7C0;                   /* 0x7C0 D_005C5BF0 */
    int f7C4;                   /* 0x7C4 D_005C5BF4 */
    int f7C8;                   /* 0x7C8 D_005C5BF8 */
    int f7CC;                   /* 0x7CC D_005C5BFC */
    int f7D0[8];                /* 0x7D0 D_005C5C00 .. the marks of the a620 list (func_002E3ED0) */
    int f7F0[3];                /* 0x7F0 D_005C5C20 .. D_005C5C28 the marks of the a62C list
                                   (func_002E2310; batch 75). func_002E3ED0's remove loop shifts
                                   THIS array up to f7F0[7] (0x80C, past the block): the game's
                                   copy of func_002E2310's loop, not a second 8-entry array */
    u8 pad7FC[4];
} ShopWork;
extern ShopWork D_005C5430;
#define D D_005C5430

typedef struct {
    s16 lo;
    s16 hi;
} ShopRange;

/* the 34-byte stage records at D_00378680 + 0x1E60 (func_002DD4F0) */
typedef struct {
    u8 pad0[5];
    u8 a[5];        /* 0x05 >= 0xE: fixed value b[i], else a range of D_0038ECA0 */
    u8 b[5];        /* 0x0A */
    u8 c[5];        /* 0x0F 0xFA / 0xFB: random from D_0038EC70 / D_0038EC50 */
    u8 pad14[0x22 - 0x14];
} ShopSt;
/* D_00378680 seen as a struct: `&T->st[i]` adds 0x1E60 after the index (a cast pointer
   `(ShopSt *)(D_00378680 + 0x1E60) + i` folds it into %lo) */
typedef struct {
    u8 pad[0x1E60];
    ShopSt st[1];
} ShopTblSt;

/* the 0x36 item records at D_00378680 + 0x1890 (12 bytes: row of the sale list, level, a
   flag compared with the stage info byte 0x2B; func_002E2980, func_002E35F0 reads f1 as
   b[0x1891]) */
typedef struct {
    u8 f0;          /* row (< 11) */
    u8 f1;          /* level */
    u8 f2;          /* 0 = always, else the Info64 byte 0x2B it needs */
    u8 pad3[9];
} ShopDef;
typedef struct {
    u8 pad[0x1890];
    ShopDef r[0x36];
} ShopTblDef;
#define TDEF ((ShopTblDef *)D_00378680)

/* the 0x2C-byte head shared by a GameChara and the 54 officer records that follow the 26
   characters in D_004DEAB0 (0x17F8 .. 0x2140; types.h's GameState.chara[0x24] spans them):
   +0x28 is the level byte. func_002E2980 reads the characters' through
   `((ShopHead *)&D_004DEAB0.chara[k])->f28` - a direct member, so the unrolled body's IV is not
   shared with the officers' base, and the byte offset stays out of the remainder's %lo */
typedef struct {
    u8 pad0[0x28];
    u8 f28;
    u8 pad29[3];
} ShopHead;
typedef struct {
    u8 pad[0x17F8];
    ShopHead off[54];
} ShopGsOff;
#define SGSO ((ShopGsOff *)&D_004DEAB0)

/* the unit's enum type for loop counters that keep their constant-init guard (guide §6 "Loop
   pragmas as plain C", rule (A)): func_002E2980's main loop */
typedef enum { SH_SP0, SH_SPN = 0x36 } ShopSp;

/* byte 0x2B of a stage info record (types.h Info64 has it in pad9) */
#define SHOP_INFO2B(v) (D_004C7844[0][v].pad9[0x2B - 9])

/* ---- variables ---- */

extern int D_0039C748;          /* .sbss */
extern u8 D_0039C74C;           /* .sbss sub-state (0x2DE4C0's switch) */
extern u8 D_0039C74D;           /* .sbss */
/* D_00378680 (the big .rodata table), D_004E0BF8 (money), D_004E18C5, D_005EC5D8: types.h */
extern u8 D_0038EC50[];         /* .rodata u8[20] */
extern u8 D_0038EC70[];         /* .rodata u8[34] */
extern ShopRange D_0038ECA0[];  /* .rodata */
extern u8 D_004E189E[];         /* bit array (bought list 2) */
extern u8 D_004E18A5[];         /* bit array (bought list 1) */
extern u8 D_004E18BA[];         /* = SGS->l2E0A */
/* D_004E18C2 (= SGS->l2E12): types.h (batch 141) */
extern ShopBits D_004E18C9[];
extern int D_005D3004[];        /* (tu_002ED2E0) */
/* D_005EC594 / 596 / 598 / 59C: types.h (batch 141) */
extern u8 D_005EC7C8[];         /* (SceneMugenSel) */
/* D_004E18C8 (flag byte before D_004E18C9, bit 0: first visit): types.h (batch 73) */
extern u8 D_004E0BF4[];         /* flag bytes before the money D_004E0BF8 (func_002E4DE0) */
extern u8 D_004E0BF5[];
extern char *const D_00389304;  /* .rodata string pointers (func_002E5BD0's help lines) */
extern char *const D_00389308;
extern char *const D_0038930C;
extern char *const D_00389310;
extern char *const D_00389314;
extern char *const D_00389318;
extern char *const D_0038931C;
extern char *const D_00389320;
extern char *const D_00389324;
extern char *const D_00389328;
extern char *const D_0038932C;
extern char *const D_00389130;  /* .rodata string pointers (func_002E3A40's messages) */
extern char *const D_00389140;  /* (func_002E04D0) */
extern char *const D_00389144;
extern char *const D_0038917C;  /* (func_002E2310) */
extern char *const D_0038914C;
extern char *const D_00389154;
extern char *const D_00389168;  /* (func_002E1BE0) */
extern char *const D_00389170;
extern char *const D_00389160;  /* (func_002E3ED0) */
extern u8 D_004E18C6[];         /* .bss: 1 = mark every new item (func_002E2980; 2 in func_002E0BD0) */

/* ---- functions ---- */

/* other units (SceneTitle.c's func_002A6910 .. func_002A6F30: SceneTitle.h; SeManager.c's
   func_00244080 / func_002445C0: SeManager.h; func_0030C0C0 / func_0030C100: types.h;
   func_0031DD50: BriefingCmnParts.h) */
void func_001A2830(ShopRec19 *r);
/* func_002AF330 / 0x2AF3A0 / 0x2AF460 / 0x2AF680: SceneCharaSel.h (batch 73) */
/* the shop's screens func_002ED2E0 .. func_002F3540: tu_002ED2E0.h (batch 171; its record
   types are incomplete tags there, the calls cast ShopItem / ShopEnt / ShopRec) */
/* (batch 71) func_002E3A40's callees: tu_001B5390.c, tu_0030B0B0.c (the list cursor; m is
   u8: with an int parameter the u8 local is masked again at the call) */
void func_001B69A0(int u);

/* this unit, still asm */
static void func_002DEA60(int p);
static void func_002DF380(int p);
static void func_002DF5C0(int p);
static void func_002E04D0(int p);
static void func_002E0BD0(void);
static void func_002E1BE0(int p);
static void func_002E2310(int p);
static void func_002E2980(void);
static void func_002E18F0(void);
static void func_002E3720(void);
static int func_002E3A40(int p);
static int func_002E3ED0(int p);
/* func_002E49C0 / func_002E4DE0: C since batch 69 (defined above their callers) */
/* func_002E60D0: StateShop.h (batch 77) */

/* scratchpad LCG (0x7000015C) */
static inline u32 shop_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* a roll below n (0 when n is 0; MotionManager.c's form; above its first user, func_002DEA60) */
static inline u32 shop_roll(u32 n)
{
    if (n != 0) {
        return shop_rand() % n;
    }
    return 0;
}

/* padn_ok / padn_trig / padn_rep (the pads at 0x43FA00 by index): types.h (batch 60) */

/* 1 when f is one of the two busy states of an E3090 record (func_002E1BE0 / 0x2E3A40;
   branches: `return f == 2 || f == 7;` gives set-on instructions) */
static inline int shop_busy(int f)
{
    if (f == 2 || f == 7) {
        return 1;
    }
    return 0;
}

//@ func_002DD390 0x2DD390
static void func_002DD390(void) {
    D_0039C74C = 0;
    D_0039C74D = 0;
    D_004E2F70[0] = (D_004E2F70[0] & ~3) | 1;
    D_0039C748 = D_004E2FA8[0];
    func_002B6C40();
    D_005EC7C8[0] = 0;
    if (D_0039C894.prev == 0x11) {
        func_002A6CD0();
        func_002A6DE0();
        func_002A6E60();
        func_002A6910();
        func_002AF330();
        func_002AF3A0();
        func_00326E30();
        func_00326EE0();
        D_0039C74C = 6;
        func_0017C170(0x18);
    } else if (D_0039C894.prev == 0x12 || D_004E2F7C[0] == 2) {
        D_005EC7C8[0] = 1;
        func_00326E30();
        func_00326EE0();
        D_0039C74C = 6;
        if (D_004E2F7C[0] == 2) {
            func_001BF590(3, 6, 8);
        }
        func_0017C170(0x18);
        if (D_004E2F7C[0] == 2) {
            func_002E60D0(0);
        }
    } else {
        func_002AF3A0();
        D_0039C74C = 0;
        func_00326E30();
    }
}

//@ func_002DD4F0 0x2DD4F0
static void func_002DD4F0(void) {
    int i;
    ShopSt *st;
    func_00326FC0();
    if (D_0039C894.cur != 1) {
        func_002AF460();
        func_002A6A80();
        func_002A6F30();
        func_002A6D50();
        func_0017C150();
        D_004E2FA8[0] = D_0039C748;
        D_004E2FC4[0] = D_0039C74D;
        D_004E18C5[0] = 1;
        st = &((ShopTblSt *)D_00378680)->st[D_0039C74D];
        for (i = 0; i < 5; i++) {
            if (st->a[i] >= 0xE) {
                GS->f4318[(u32)i] = st->b[i];
            } else {
                int n = D_0038ECA0[st->a[i]].hi - D_0038ECA0[st->a[i]].lo + 1;
                u32 v;
                if (n != 0) {
                    v = shop_rand() % n;
                } else {
                    v = 0;
                }
                { int lo = D_0038ECA0[st->a[i]].lo; GS->f4318[(u32)i] = lo + v; }
            }
            switch (st->c[i]) {
            case 0xFB:
                GS->f432C[(u32)i] = D_0038EC50[shop_rand() % 20];
                break;
            case 0xFA:
                GS->f432C[(u32)i] = D_0038EC70[shop_rand() % 34];
                break;
            default:
                GS->f432C[(u32)i] = st->c[i];
                break;
            }
        }
    }
}

//@ func_002DD710 0x2DD710
static void func_002DD710(void) {
    D_0039C74C = 6;
    func_00326250(4);
    func_0017C170(0x18);
    func_001BF590(1, 6, 8);
}

//@ func_002DD750 0x2DD750
static void func_002DD750(void) {
    func_0017C150();
}

/* ---- func_002DD770: the floor menu (SceneMugenSel) and the character choice (SceneCharaSel)
   of the shop's sub-states D_0039C74C 0-9 (batch 101) ---- */

/* SceneMugenSel's work block D_005EC680 (MsWork) as the shop's floor menu reads it */
typedef struct {
    u8 pad0[0x14E];
    u8 cur;             /* 0x14E cursor in list */
    u8 pad14F[0x188 - 0x14F];
    u8 n;               /* 0x188 entries in list */
} ShopMsW;
extern ShopMsW D_005EC680;
extern u8 D_004E584C[];         /* .bss: 4 = the floor menu (with D_004E584B) */
extern u8 D_004E0FF9[];         /* .bss: 1 = a new highest floor to announce */
extern u8 D_005C1CD5[];         /* .bss (SceneCharaSel's work block) */
extern u8 D_005C1CD6[];
extern u8 D_005C1CDA[];
extern u8 D_005C1CDB[];
extern u8 D_005C1CDC[];
extern u8 D_005C1CF7[];
/* D_00398E00 (floor-group prices): types.h (batch 101) */
extern char *const D_00389708;  /* .rodata string pointers (func_002DD770's messages) */
extern char *const D_0038970C;
extern char *const D_00389710;
extern char *const D_00389714;
extern char *const D_00389718;
/* func_00325920 .. func_00327010: SceneMugenSel.h; func_002AD520 .. func_002AF4B0: SceneCharaSel.h (batch 101) */
#define SH_SND(k, b) func_00244890((k), (b), 0x2CDC, 0x2CDC, 0x1000)
/* types.h's ready_4E5BCE() with the byte read twice: its `u8 x` copy gets an `andi 0xFF` where
   the second test (case 8) reuses the first test's register */
static inline int sh_ready(void) {
    if (D_004E5BCE[0] == 0 || D_004E5BCE[0] == 0xFF) {
        return 0;
    }
    return 1;
}
/* request mode m unless one is pending; advance the mode block (StateBattle.c's mode_req /
   mode_step) */
static inline void sh_mode_req(int m) {
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        D_0039C894.next = m;
    }
}
static inline void sh_mode_step(void) {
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

//@ func_002DD770 0x2dd770
static int func_002DD770(void) {
    u8 b240[0x100];
    u8 b140[0x100];
    u8 b40[0x100];
    int rep;
    int trig;
    ShopMsW *w;

    rep = pad_rep();
    trig = pad_trig();
    w = &D_005EC680;
    if (sh_ready()) {
        return 1;
    }
    if (D_004E5723[0]) {
        return 1;
    }
    if (D_004E584B[0]) {
        if (D_004E584C[0] == 4) {
            if (D_0039C74C == 5) {
                D_0039C748 = func_00325920();
                D_004E2FA8[0] = D_0039C748;
                if (D_0039C748 > 0) {
                    int g = func_00325920() / 10;
                    if (g > 5) {
                        g = 5;
                    }
                    D_004E0BF8[0] = MAX((u64)D_004E0BF8[0], (u64)D_00398E00[g]) - D_00398E00[g];
                }
                D_0039C74C = 6;
                func_00326250(4);
            } else if (D_0039C74C == 6) {
                u32 p;
                D_0039C74C = 9;
                func_00326250(6);
                D_0039C74D = func_00325940();
                p = func_00323850(D_0039C748, D_0039C74D);
                D_004E0BF8[0] = MAX((u64)D_004E0BF8[0], (u64)p) - p;
                if (func_0017C020()) {
                    func_0017C150();
                }
            }
        }
        func_002AF4B0();
        func_00327010();
        return 1;
    }
    switch (D_0039C74C) {
    case 0:
        D_005C1CDA[0] = 3;
        D_005C1CDB[0] = 0;
        D_0039C74C = 1;
        break;
    case 1:
        if (D_005C1CD5[0] == 0) {
            int i;
            D_0039C74C = 3;
            for (i = 0; i < 0x1A; i++) {
                if (GS->chara[i + 1].pad0[2] == 1) {
                    D_0039C74C = 2;
                    GS->chara[i + 1].pad0[2] = 0;
                    D_005C1CF7[0] = i;
                    func_002ADEE0(2);
                    break;
                }
            }
            if (D_0039C74C == 3) {
                func_002ADEE0(6);
            }
        }
        break;
    case 2:
        if (D_005C1CD5[0] == 0 && (trig & 0x40)) {
            D_0039C74C = 1;
            func_002ADEE0(3);
        }
        break;
    case 7:
        if (func_002AF320() == 1) {
            D_0039C890[0] = 1;
            sh_mode_step();
        }
        break;
    case 3:
        if (func_002AF320() >= 9) {
            if (rep & 0x8000) {
                u8 s = D_005C1CDC[D_005C1CD6[0]];
                func_002AD730();
                if (s != D_005C1CDC[D_005C1CD6[0]]) {
                    SH_SND(0, 0);
                }
            } else if (rep & 0x2000) {
                u8 s = D_005C1CDC[D_005C1CD6[0]];
                func_002AD520();
                if (s != D_005C1CDC[D_005C1CD6[0]]) {
                    SH_SND(0, 0);
                }
            } else if (trig & 0x40) {
                int k;
                SH_SND(1, 0);
                SH_SND(D_005C1CDC[D_005C1CD6[0]] + 0x305, 1);
                k = D_005C1CDC[D_005C1CD6[0]];
                D_004E2DF0[0] = k;
                func_002AD940(k);
                D_0039C74C = 4;
                func_002ADEE0(0x13);
                func_002E60D0(0);
            } else if (trig & 0x20) {
                SH_SND(1, 0);
                if (func_002AF320() == 9) {
                    func_002ADEE0(0xA);
                } else {
                    func_002ADEE0(9);
                }
            } else if (trig & 0x10) {
                SH_SND(2, 0);
                D_0039C74C = 7;
                func_002ADEE0(0x14);
                sh_mode_req(1);
            }
        }
        break;
    case 4:
        if (func_002AF320() == 1) {
            D_0039C74C = 5;
            func_00326EE0();
            if (D_004E0FF9[0] == 1) {
                int m = D_004E0FF0[0];
                m = m - m % 10 + 1;
                m = (0x33 > m) ? m : 0x33;
                func_00120820(b240, D_00389710, m);
                SH_SND(1, 0);
                func_001B5390(0, b240, 1);
                func_001B6640(0);
                D_004E0FF9[0] = 0;
            }
        }
        break;
    case 5:
        if (trig & 0x10) {
            if (func_00326E20() != 5) {
                func_002ADEE0(7);
                SH_SND(2, 0);
                D_0039C74C = 3;
            } else {
                func_00326250(3);
            }
        } else if (rep & 0x1000) {
            u8 s = func_00325920();
            func_00325980();
            if (s != func_00325920()) {
                SH_SND(0, 0);
            }
        } else if (rep & 0x4000) {
            u8 s = func_00325920();
            func_00325A70();
            if (s != func_00325920()) {
                SH_SND(0, 0);
            }
        } else if (trig & 0x40) {
            if (func_00325920() > 0) {
                int g = func_00325920() / 10;
                u32 p;
                if (g > 5) {
                    g = 5;
                }
                p = D_00398E00[g];
                if (D_004E0BF8[0] < p) {
                    func_00120820(b140, D_00389130);
                    SH_SND(1, 0);
                    func_001B5390(0, b140, 1);
                    func_001B6640(0);
                } else {
                    func_00120820(b140, D_00389708, p, func_00325920() + 1);
                    SH_SND(1, 0);
                    func_001B5390(1, b140, 1);
                    func_001B6640(1);
                }
            } else {
                func_00120820(b40, D_0038970C);
                SH_SND(1, 0);
                func_001B5390(1, b40, 1);
                func_001B6640(1);
            }
        }
        break;
    case 8:
        if (!sh_ready() && !func_0017C020()) {
            sh_mode_step();
        }
        break;
    case 6:
        if (rep & 0x1000) {
            u8 s = func_00325940();
            func_00325980();
            if (s != func_00325940()) {
                SH_SND(0, 0);
            }
        } else if (rep & 0x4000) {
            u8 s = func_00325940();
            func_00325A70();
            if (s != func_00325940()) {
                SH_SND(0, 0);
            }
        } else if (trig & 0x40) {
            if (w->cur == w->n) {
                SH_SND(1, 0);
                func_001BF590(0, 6, 8);
                if (func_0017C020()) {
                    func_0017C150();
                }
                D_0039C894.next = 0x18;
                D_0039C894.req = D_0039C894.cur;
                D_0039C74C = 8;
            } else if (func_00323850(D_0039C748, func_00325940()) > D_004E0BF8[0]) {
                SH_SND(4, 0);
                func_001B5390(0, (u8 *)D_00389718, 1);
                func_001B6640(0);
            } else {
                SH_SND(1, 0);
                func_001B5390(1, (u8 *)D_00389714, 1);
                func_001B6640(1);
            }
        } else if ((trig & 0x20) && w->cur < w->n) {
            SH_SND(0, 0);
            w->cur = w->n;
        }
        break;
    case 9:
        if (!func_0017C020()) {
            sh_mode_req(0x11);
            sh_mode_step();
        }
        break;
    }
    func_002AF4B0();
    func_00327010();
    return 1;
}

//@ func_002DE4B0 0x2DE4B0
static void func_002DE4B0(void) {
}

//@ func_002DE4C0 0x2DE4C0
static void func_002DE4C0(void) {
    switch (D_0039C74C) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 7:
        func_002AF680();
        break;
    case 5:
    case 6:
    case 8:
    case 9:
        func_003270C0();
        break;
    }
}

/* static (batch 71): func_002DFF40 keeps t0 across the call (and func_002E2980, C since batch
   93, keeps t1..t6 across it) */
//@ func_002DE520 0x2DE520
static int func_002DE520(int c, int *out) {
    u8 *t = D_00378680 + c * 14 + 0x1400;
    int j;
    int n;
    int lim;
    out[0] = 0x54;
    out[1] = 0x54;
    out[2] = 0x54;
    out[3] = 0x54;
    out[4] = 0x54;
    out[5] = 0x54;
    out[6] = 0x54;
    lim = SGS->f2548[c][2];
    for (j = 0, n = 0; n <= lim; j++) {
        if (t[j] < 0x54) {
            *out++ = t[j];
            n++;
        }
    }
    return n;
}

//@ func_002DE5C0 0x2DE5C0
/* static: it never writes v0, so a caller's temp before the call avoids v0 (0x2E49C0;
   batch 69) - the other C callers match either way */
static void func_002DE5C0(int m) {
    D.f774 = D.f76C;
    switch (m) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    case 16:
        D_005D3004[0] = 1;
        break;
    }
    D.f778 = 1;
    D.f770 = m;
}

//@ func_002DE620 0x2DE620
static void func_002DE620(void) {
    func_0030C0C0();
    func_0030C100();
    switch (D.f770) {
    case 0:
        D.f768 = 0;
        D.f7B4 = 0;
        func_002ED2E0(2);
        break;
    case 2:
        if (D.f76C < 2) {
            D.f7AF = 0;
            D.f7B4 = 0;
            func_002ED2E0(3);
        }
        D.f768 = 2;
        if (D.f76C == 0) {
            func_002ED2E0(0x15);
        }
        if ((D_004E2F70[0] & 2) && D.f76C == 0) {
            func_002ED2E0(0x14);
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        D.f768 = 2;
        if (D.f76C != 9) {
            D.f7B4 = 0;
        }
        break;
    case 1:
        D.f768 = 1;
        D.f7B4 = 0;
        D.f7AE = 0xFF;
        func_002ED2E0(5);
        if (D.f76C == 0) {
            func_002ED2E0(0x15);
        }
        if ((D_004E2F70[0] & 2) && D.f76C == 0) {
            func_002ED2E0(0x14);
        }
        break;
    case 4:
        D.f768 = 4;
        if (D.f76C != 0xB && D.f76C != 0xC) {
            D.f7B1 = 0;
        }
        func_002ED2E0(6);
        if (D.f76C == 0) {
            func_002ED2E0(0x15);
        }
        if ((D_004E2F70[0] & 2) && D.f76C == 0) {
            func_002ED2E0(0x14);
        }
        break;
    case 3:
        D.f768 = 3;
        if (D.f76C != 0xE && D.f76C != 0xF) {
            D.f7B2 = 0;
            D.f7B3 = 0;
        }
        func_002ED2E0(4);
        if (D.f76C == 0) {
            func_002ED2E0(0x15);
        }
        if ((D_004E2F70[0] & 2) && D.f76C == 0) {
            func_002ED2E0(0x14);
        }
        break;
    case 14:
        D.f768 = 6;
        D.f7B7 = 0;
        D.f7B4 = 0;
        func_002ED2E0(0xB);
        break;
    case 11:
        D.f768 = 5;
        D.f7B4 = 0;
        func_002ED2E0(0xC);
        break;
    case 15:
        D.f768 = 8;
        D.f7B4 = 0;
        func_002ED2E0(0xD);
        break;
    case 12:
        D.f768 = 7;
        D.f7B4 = 0;
        func_002ED2E0(0xE);
        break;
    case 9:
        D_005EC5D8[0] = D.f780;
        func_002ED2E0(0xF);
        D.f768 = 9;
        D.f7B5 = 0;
        D.f7B6 = 0;
        break;
    case 16:
        if (D_0039C894.req < MODE_NONE && D_0039C894.cur != D_0039C894.req) {
            D_0039C894.prev = D_0039C894.cur;
            D_0039C894.cur = D_0039C894.req;
            D_0039C894.next = MODE_NONE;
        } else {
            D_0039C894.prev = D_0039C894.cur;
            D_0039C894.cur = D_0039C894.next;
            D_0039C894.next = D_0039C894.req;
        }
        D.f7B4 = 0;
        break;
    }
    D.f76C = D.f770;
}

//@ func_002DEA30 0x2DEA30
static void func_002DEA30(ShopItem *a, ShopItem *b) {
    a->id = b->id;
    a->price = b->price;
    a->f8 = b->f8;
    a->fC = b->fC;
}

/* func_002DEA60 (batch 90 -> 184 -> 185): player p's buy grid D.item[p][4][5] - all 0x28, the
   three special items 9 / 0x13 / 0x25 when their flag bit is set and the character's count byte
   fC5[id] is 3, then each item id whose row T8->r[i].f0 < 4 and count < 3 inserted by (count + 1,
   id) (a 25% roll for kinds that do not fit the character, a random slot dropped when the row is
   full); the rows' counts into D.f7A0[p][], the "new" marks. What it took: enum counters for the
   two loops that keep their constant-init guard (ShopId i, ShopRow r; batch 90), the full-row
   branch with `k = cnt[row]` in an else (batch 184), and (batch 185) the item's f8 read into a
   block local for the equality test, `int c = ...f8; if (c == SHOP_CNT(i) + 1 && ...)` - with the
   member in the compare the `bne` operands came out swapped (99.8%; guide §6 "Compare of two
   loaded bytes with swapped `bne` operands"). */
typedef struct { u8 f0; u8 f1; u8 pad2[6]; } ShopDef8;
typedef struct { u8 pad[0x1B9C]; ShopDef8 r[1]; } ShopTbl8;
#define T8 ((ShopTbl8 *)D_00378680)
typedef struct { u8 f0; u8 pad1[0x1F]; } ShopDef32;
typedef struct { u8 pad[0x1550]; ShopDef32 r[1]; } ShopTbl32;
#define T32 ((ShopTbl32 *)D_00378680)
#define SHOP_CNT(k) (u8)(GS->chara[GS->pl[p].chara].fC5[k] & ~0x80)
typedef enum { SH_ID0, SH_IDS = 0x28 } ShopId;
typedef enum { SH_ROW0, SH_ROWS = 4 } ShopRow;

//@ func_002DEA60 0x2DEA60
static void func_002DEA60(int p)
{
    int cnt[4];
    ShopId i;
    int j;
    int k;
    int t;
    int row;
    ShopRow r;

    for (j = 0; j < 4; j++) {
        cnt[j] = 0;
        for (k = 0; k < 5; k++) {
            D.item[p][j][k].id = 0x28;
            D.item[p][j][k].f8 = 0;
        }
    }
    if (D_004E18C8[0].b7 && SHOP_CNT(9) == 3) {
        D.item[p][0][0].id = 9;
        D.item[p][0][0].f8 = 4;
        cnt[0]++;
    }
    if (D_004E18C9[0].b0 && SHOP_CNT(0x13) == 3) {
        D.item[p][1][0].id = 0x13;
        D.item[p][1][0].f8 = 4;
        cnt[1]++;
    }
    if (D_004E18C9[0].b1 && SHOP_CNT(0x25) == 3) {
        D.item[p][3][0].id = 0x25;
        D.item[p][3][0].f8 = 4;
        cnt[3]++;
    }
    t = T32->r[GS->pl[p].chara].f0;
    for (i = 0; i < 0x28; i++) {
        row = T8->r[i].f0;
        if (row < 4 && SHOP_CNT(i) < 3 && T8->r[i].f1 != 3) {
            if ((t == 1 && T8->r[i].f1 == 2) || (t == 2 && T8->r[i].f1 == 1)) {
                if (shop_rand() % 100 >= 25) {
                    continue;
                }
            }
            if (cnt[row] >= 5) {
                k = shop_rand() % 6;
                if (k >= 5) {
                    continue;
                }
                if (D.item[p][row][k].id == 9 || D.item[p][row][k].id == 0x13 || D.item[p][row][k].id == 0x25) {
                    continue;
                }
                for (; k < 4; k++) {
                    func_002DEA30(&D.item[p][row][k], &D.item[p][row][k + 1]);
                }
                D.item[p][row][k].id = 0x28;
                k = 4;
            } else {
                k = cnt[row];
            }
            for (; k > 0; k--) {
                if (SHOP_CNT(i) + 1 > D.item[p][row][k - 1].f8) {
                    break;
                }
                {
                    int c = D.item[p][row][k - 1].f8;
                
                    if (c == SHOP_CNT(i) + 1 && i > D.item[p][row][k - 1].id) {
                        break;
                    }
                }
                func_002DEA30(&D.item[p][row][k], &D.item[p][row][k - 1]);
            }
            D.item[p][row][k].id = i;
            D.item[p][row][k].f8 = SHOP_CNT(i) + 1;
            cnt[row]++;
        }
    }
    D.f7A0[p][0] = 0;
    D.f7A0[p][1] = 0;
    D.f7A0[p][2] = 0;
    D.f7A0[p][3] = 0;
    for (r = 0; r < 4; r++) {
        for (k = 0; k < 5; k++) {
            if (D.item[p][r][k].id >= 0x28) {
                break;
            }
            D.f7A0[p][r]++;
        }
    }
    if (D_004E18C6[0] == 3) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < D.f7A0[p][j]; k++) {
                ShopItem *it = &D.item[p][j][k];

                if ((it->id == 9 && it->f8 == 4) || (it->id == 0x13 && it->f8 == 4) || (it->id == 0x25 && it->f8 == 4)) {
                    it->fC = 0;
                } else {
                    it->fC = 1;
                    D.f7C4 = 1;
                }
            }
        }
        D_004E18C6[0] = 0;
    } else {
        u8 sum = 0;
        u8 sel;
        
        for (j = 0; j < 4; j++) {
            sum += D.f7A0[p][j];
        }
        if (shop_rand() % 100 < 50) {
            sel = shop_roll(sum);
        } else {
            sel = 0xFF;
        }
        for (j = 0, sum = 0; j < 4; j++) {
            for (k = 0; k < D.f7A0[p][j]; k++, sum++) {
                ShopItem *it = &D.item[p][j][k];
        
                if ((it->id == 9 && it->f8 == 4) || (it->id == 0x13 && it->f8 == 4) || (it->id == 0x25 && it->f8 == 4)) {
                    it->fC = 0;
                } else if (sum == sel) {
                    it->fC = 1;
                    D.f7C4 = 1;
                } else {
                    it->fC = 0;
                }
            }
        }
        }
    for (j = 0; j < 4; j++) {
        for (k = 0; k < D.f7A0[p][j]; k++) {
            if (T8->r[D.item[p][j][k].id].f1 == 3) {
                D.f7C8 = 1;
                break;
            }
        }
    }
}

/* sets the price of every item in player p's buy grid (by its level, the character's kind and
   the sale flag) */
//@ func_002DF380 0x2df380
static void func_002DF380(int p) {
    int ca = T32->r[GS->pl[p].chara].f0;
    int i;
    int j;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            if (D.item[p][j][i].id < 0x28) {
                u8 n = D.item[p][j][i].f8;
                int kind = T8->r[D.item[p][j][i].id].f1;
                int v;

                if ((D.item[p][j][i].id == 9 && n == 4) || (D.item[p][j][i].id == 0x13 && n == 4) || (D.item[p][j][i].id == 0x25 && n == 4)) {
                    v = 10000;
                } else if (kind == 3) {
                    v = n * 500;
                } else {
                    v = n * 400;
                }
                if ((ca == 1 && kind == 1) || (ca == 2 && kind == 2)) {
                    v = v * 8 / 10;
                } else if ((ca == 1 && kind == 2) || (ca == 2 && kind == 1)) {
                    v = v * 12 / 10;
                }
                if (D.item[p][j][i].fC == 1) {
                    v = v * 8 / 10;
                }
                D.item[p][j][i].price = v;
            }
        }
    }
}

extern char *const D_00389138;
extern char *D_0037F0E0[];
/* a character's status block (GameChara + 4; tu_001A1EB0.c's T1AChr): the item counts at +0xC1 */
typedef struct {
    u8 pad0[0xC1];
    u8 cnt[0x27];       /* 0xC1 per item id: count in bits 0..6, bit 7 a flag */
} ShopStat;
#define SHOP_STAT(c) ((ShopStat *)&GS->chara[c].f04)

/* the input step of the item grid for player p: buys the item under the cursor once the question
   box is answered, else moves the cursor, asks or leaves */
//@ func_002DF5C0 0x2df5c0
static void func_002DF5C0(int p)
{
    int k;
    int trig;
    int rep;
    int i;
    int j;
    int u = 5;
    int s;
    int id;
    u8 buf[0x100];

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    rep = padn_rep(k);
    switch (D.f76C) {
    case 5:
        j = 0;
        break;
    case 6:
        j = 1;
        break;
    case 7:
        j = 2;
        break;
    case 8:
        j = 3;
        break;
    }
    if (D_004E5723[0]) {
        u = 0;
    } else if (D_004E584B[0]) {
        u = 1;
    }
    s = u == 5 ? 0 : E3090(u).f120;
    if (u == 0) {
        return;
    }
    if (u == 1) {
        if (s == 4) {
            {
                int k0 = D.f7B4;
                ShopId it = D.item[D.f780][j][k0].id;

                SHOP_STAT(GS->pl[D.f780].chara)->cnt[it] = (u8)((u8)(SHOP_STAT(GS->pl[D.f780].chara)->cnt[it] & ~0x80) + 1) | (u8)(SHOP_STAT(GS->pl[D.f780].chara)->cnt[it] & 0x80);
                D_004DEAB0.money = MAX((u64)D_004DEAB0.money, (u64)(u32)D.item[D.f780][j][k0].price) - (u32)D.item[D.f780][j][k0].price;
            }
            D.f7B8++;
            for (i = D.f7B4; i < 4; i++) {
                func_002DEA30(&D.item[D.f780][j][i], &D.item[D.f780][j][i + 1]);
            }
            D.item[D.f780][j][i].id = 0x28;
            D.f7A0[p][j]--;
            if (D.f7A0[p][j] > 0) {
                D.f7B4 = MIN(D.f7A0[p][j] - 1, D.f7B4);
            }
            func_002DF380(D.f780);
        } else if (trig & 0x10) {
            func_001B69A0(1);
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        return;
    }
    if (u != 5 && shop_busy(E3090(u).f11F)) {
        return;
    }
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_005EC594[0] = D_005EC596[0];
        D_005EC598[0] = 1;
        D_005EC59C[0] = 0;
        func_002DE5C0(2);
    } else if (trig & 0x40) {
        if (D.f7A0[p][j] <= 0) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            return;
        }
        id = D.item[D.f780][j][D.f7B4].id;
        if (id == 0x28) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            return;
        }
        if (D_004E0BF8[0] < D.item[D.f780][j][D.f7B4].price) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820(buf, D_00389130);
            func_001B5390(0, buf, 1);
            func_001B6660(0, k);
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820(buf, D_00389138, D_0037F0E0[id]);
            func_001B5390(1, buf, 1);
            func_001B6660(1, k);
        }
    } else if (rep & 0x20) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(9);
    } else {
        u8 *row = (u8 *)D.f7A0 + p * 4;
        u8 *pn = (u8 *)((s32)row + j);

        if (*pn > 1) {
            if (rep & 0x1000) {
                if (*pn > 0) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D.f7B4 = (D.f7B4 + *pn - 1) % *pn;
                }
            } else if (rep & 0x4000) {
                if (*pn > 0) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D.f7B4 = (D.f7B4 + 1) % *pn;
                }
            }
        }
    }
}

//@ func_002DFD20 0x2DFD20
static void func_002DFD20(int p) {
    int c = GS->pl[p].chara;
    int k;
    int j;
    D.cnt[p] = 0;
    for (k = 0; k < 8; k++) {
        D.rec[p][D.cnt[p]].rec = SGS->chara[c].r[k];
        if (D.rec[p][D.cnt[p]].rec.id < 0x7F) {
            D.rec[p][D.cnt[p]].f17 = 0;
            for (j = 0; j < D.rec[p][D.cnt[p]].rec.n; j++) {
                if (D.rec[p][D.cnt[p]].rec.v[j] < 10) {
                    D.rec[p][D.cnt[p]].f17++;
                }
            }
            D.cnt[p]++;
        }
    }
    for (j = 0; j < D.cnt[p]; j++) {
        D.rec[p][j].f18 = 0;
    }
}

//@ func_002DFEB0 0x2DFEB0
static void func_002DFEB0(int p) {
    int i;
    ShopRec *r = D.rec[p];
    for (i = 0; i < D.cnt[p]; i++, r++) {
        if (r->f17 >= r->rec.n) {
            r->price = 0;
        } else {
            r->price = r->f17 * 100 + 300;
        }
    }
}

/* the category of an item index j (0..25; 6 and 12 = 0x18, none). A macro on the caller's t:
   as an inline its own t takes the lower s-register (the loop's t / j swapped). `case 0: t =
   0;` keeps the original's separate case-0 block (`case 0: break;` merges it into the join) */
#define SHOP_CAT(t, j)                                                          \
    t = 0;                                                                      \
    switch (j) {                                                                \
    case 0: t = 0; break;                                                       \
    case 1: t = 1; break;                                                       \
    case 2: t = 2; break;                                                       \
    case 3: t = 3; break;                                                       \
    case 4: t = 4; break;                                                       \
    case 5: t = 5; break;                                                       \
    case 6: t = 0x18; break;                                                    \
    case 7: t = 6; break;                                                       \
    case 8: t = 7; break;                                                       \
    case 9: t = 8; break;                                                       \
    case 10: t = 9; break;                                                      \
    case 11: t = 0xA; break;                                                    \
    case 12: t = 0x18; break;                                                   \
    case 13: t = 0xB; break;                                                    \
    case 14: t = 0xC; break;                                                    \
    case 15: t = 0xD; break;                                                    \
    case 16: t = 0xE; break;                                                    \
    case 17: t = 0xF; break;                                                    \
    case 18: t = 0x10; break;                                                   \
    case 19: t = 0x11; break;                                                   \
    case 20: t = 0x12; break;                                                   \
    case 21: t = 0x13; break;                                                   \
    case 22: t = 0x14; break;                                                   \
    case 23: t = 0x15; break;                                                   \
    case 24: t = 0x16; break;                                                   \
    case 25: t = 0x17; break;                                                   \
    }

/* record r, slot k (a value >= 10 = not yet set): a random digit (at most three of each in
   v[0..9]) into v[k], and a level from the best rank of item id's category (id 12 / 6: of all
   categories) into v[k + 8]. Declaration order best, c, t, j first (24 orders tried: the
   s-registers of best / c / t / j) */
//@ func_002DFF40 0x2DFF40
static void func_002DFF40(ShopRec19 *r, u8 k, int id)
{
    int best;
    int c;
    int t;
    int j;
    u8 cnt[10];
    int i;
    u8 d;
    int lv;
    u8 v;

    if (k < r->n && r->v[k] >= 10) {
        for (i = 0; i < 10; i++) {
            cnt[i] = 0;
        }
        for (i = 0; i < 10; i++) {
            if (r->v[i] < 10) {
                cnt[r->v[i]]++;
            }
        }
        do {
            d = shop_rand() % 10;
        } while (cnt[d] >= 3);
        if (id == 0xC || id == 6) {
            best = 0;
            for (j = 0; j < 0x1A; j++) {
                SHOP_CAT(t, j)
                if (t < 0x18) {
                    int tb[7];
                    int e = func_002DE520(t, tb);
                    c = tb[e - 1];
                    best = MAX(best, func_00183090(t, c));
                }
            }
        } else {
            int tb[7];
            int e;
            SHOP_CAT(t, id)
            e = func_002DE520(t, tb);
            best = func_00183090(t, tb[e - 1]);
        }
        lv = 0.78f * (best + 6);
        lv = lv > 19 ? 19 : lv;
        v = (lv + 4 + shop_roll(lv + 0x13)) / 2;
        v = MIN(v, 0x14);
        r->v[k] = d;
        r->v[k + 8] = v;
    }
}

//@ func_002E03D0 0x2E03D0
static void func_002E03D0(int p, u8 k) {
    int c = GS->pl[p].chara;
    ShopRec19 *r = &SGS->chara[c].r[k];
    ShopRec19 tmp;
    tmp = *r;
    func_001A2830(&tmp);
    *r = tmp;
    func_00311E40((T310Pl *)&D.pl[p], c);
    func_002DFD20(p);
}

/* a whole record copy with both addresses' member offsets added last (MWCC's byte loop) */
static inline void shop_cp(ShopRec19 *d, ShopRec19 *s) {
    *d = *s;
}

/* state 9, the record list of player D.f780 (batch 79). u == 1 / s == 4: a new value rolled
   into record D.rec[f780][f7B4] (func_002DFF40) is copied back into the character's list - the
   destination a DIRECT member of D_004DEAB0 (types.h GameChara.r[]: the store kills nothing,
   f780 / f7B4 are not reloaded for `f18 = 0`; through SGS-> 91.0%), the character id read first
   through a volatile pointer (batch 76's rule: its chain is issued first) - then the price paid
   through `GS->money` (a store through the cast view: f780 is reloaded for the call after it, as
   in the original; `D_004E0BF8[0] =` keeps it in a register, 95.5%). The pads through pad_trig /
   pad_rep and pad1_trig / pad1_rep inside the p arms, declaration order k, trig, rep, u, s */
//@ func_002E04D0 0x2E04D0
static void func_002E04D0(int p)
{
    int k;
    int trig;
    int rep;
    int u = 5;
    int s;
    u8 buf[0x100];

    if (p == 0) {
        k = 0;
        trig = pad_trig();
        rep = pad_rep();
    } else if (p == 1) {
        k = 4;
        trig = pad1_trig();
        rep = pad1_rep();
    }
    if (D_004E5723[0]) {
        u = 0;
    } else if (D_004E584B[0]) {
        u = 1;
    }
    s = u == 5 ? 0 : E3090(u).f120;
    if (u == 0) {
        return;
    }
    if (u == 1) {
        if (s == 4) {
            func_002DFF40(&D.rec[D.f780][D.f7B4].rec, D.rec[D.f780][D.f7B4].f17, GS->pl[D.f780].chara);
            {
                int c = *(volatile int *)&GS->pl[D.f780].chara;
                shop_cp(&D_004DEAB0.chara[c].r[D.f7B4], &D.rec[D.f780][D.f7B4].rec);
            }
            D.rec[D.f780][D.f7B4].f18 = 0;
            GS->money = MAX((u64)D_004E0BF8[0], (u64)(u32)D.rec[D.f780][D.f7B4].price) - (u32)D.rec[D.f780][D.f7B4].price;
            func_002DFD20(D.f780);
            func_002DFEB0(D.f780);
            D.f7AE = D.rec[D.f780][D.f7B4].f17;
            func_002ED2E0(0x16);
        } else if (trig & 0x10) {
            func_001B69A0(1);
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        return;
    }
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(0);
        func_002E03D0(D.f780, D.f7B4);
    } else if (trig & 0x40) {
        if (D.cnt[p] <= 0) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        } else if (D_004E0BF8[0] < D.rec[D.f780][D.f7B4].price) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820(buf, D_00389130);
            func_001B5390(0, buf, 1);
            func_001B6640(0);
            func_001B6660(0, k);
        } else if (D.rec[D.f780][D.f7B4].f17 >= D.rec[D.f780][D.f7B4].rec.n) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820(buf, D_00389144);
            func_001B5390(0, buf, 1);
            func_001B6660(0, k);
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820(buf, D_00389140);
            func_001B5390(1, buf, 1);
            func_001B6660(1, k);
        }
    } else {
        if (D.pl[p].n > 1) {
            if (rep & 0x1000) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_002E03D0(D.f780, D.f7B4);
                D.f7B4 = (D.f7B4 + D.pl[p].n - 1) % D.pl[p].n;
                D.f7AE = 0xFF;
            } else if (rep & 0x4000) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_002E03D0(D.f780, D.f7B4);
                D.f7B4 = (D.f7B4 + 1) % D.pl[p].n;
                D.f7AE = 0xFF;
            }
        }
    }
}
/* func_002E0BD0 (batch 97, from batch 96's fix file): i declared after m (batch 96's register
   numbering rule: the later-declared real variable gets the lower register) and
   `for (k = 0, s2 = 0; ...)` for the last daddu. */
typedef struct { u8 f0; u8 f1; } ShopDef2;
typedef struct { u8 pad[0x1D06]; ShopDef2 r[1]; } ShopTbl2;
#define T2 ((ShopTbl2 *)D_00378680)
#define SHOP_RAND() (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345, (SPR(u32, 0x15C) >> 16) & 0xFFFF)
#define SH_FOUND(id) for (k = 0, found = 0; k < 3; k++) { if (D.a62C[k] == (id)) { found = 1; } }
//@ func_002E0BD0 0x2e0bd0
static void func_002E0BD0(void)
{
    int list[3][2];
    int cnt[3];
    int sum;
    int k;
    int m;
    int n;
    ShopSp i;
    int row;
    int found;
    int lv;
    int s2;
    ShopEnt *e = D.e280;
    ShopDef2 *d;
    for (k = 0; k < 6; k++) {
        for (m = 0; m < 2; m++) {
            list[k][m] = 0x10;
        }
    }
    for (k = 0; k < 3; k++) {
        cnt[k] = 0;
    }
    sum = 0;
    for (k = 0; k < 26; k++) {
        sum += GS->chara[k].f28 + 1;
    }
    D.n7AA = 0;
    for (i = 0; i <= 11; i++) {
        d = &T2->r[i];
        if (sum < (d->f1 + 1) * 24) {
            continue;
        }
        row = d->f0;
        if (row >= 3) {
            continue;
        }
        SH_FOUND(i);
        if (found == 1) {
            continue;
        }
        if (cnt[row] < 2) {
            for (k = 0; k < cnt[row]; k++) {
                if (d->f1 < T2->r[list[row][k]].f1) {
                    break;
                }
            }
            for (m = cnt[row]; m > k; m--) {
                list[row][m] = list[row][m - 1];
            }
            list[row][k] = i;
            cnt[row]++;
        } else {
            k = (u8)(shop_rand() % 3);
            if (k < 2) {
                int *l = list[row];
                lv = d->f1;
                if (T2->r[l[k]].f1 < lv) {
                    for (; k < 1; k++) {
                        if (lv < T2->r[l[k]].f1) {
                            break;
                        }
                        l[k] = l[k + 1];
                    }
                    l[k] = i;
                } else {
                    for (; k > 0; k--) {
                        if (lv > T2->r[l[k - 1]].f1) {
                            break;
                        }
                        l[k] = l[k - 1];
                    }
                    l[k] = i;
                }
            }
        }
    }
    
    for (k = 0, n = 0; k < 3; k++) {
        for (m = 0; m < cnt[k]; m++) {
            e[n++].id = list[k][m];
        }
    }
    for (k = 0, s2 = 0; k < 3; k++) {
            u8 v = D_004DEAB0.l2E12[k] & ~0xC0;
            if (v < 0x10) {
                s2 += T2->r[v].f1;
            }
        }
        if (s2 >= 6) {
        SH_FOUND(12);
        if (!found) {
            e[n++].id = 12;
        }
    }
    if (D_004E18C8[0].b1) {
        SH_FOUND(13);
        if (!found) {
            e[n++].id = 13;
        }
    }
    if (D_004E18C8[0].b2) {
        SH_FOUND(15);
        if (!found) {
            if (n >= 8) {
                for (k = SHOP_RAND() % 3 * 2; k < 7; k++) {
                    e[k].id = e[k + 1].id;
                }
                n--;
            }
            e[n++].id = 15;
        }
    }
    D.n7AA = n;
    if (D_004E18C6[0] == 2) {
        for (k = 0; k < D.n7AA; k++) {
            if (e[k].id == 15 || e[k].id == 12 || e[k].id == 13) {
                e[k].f8 = 0;
            } else {
                e[k].f8 = 1;
                D.f7C4 = 1;
            }
        }
        D_004E18C6[0] = 0;
    } else {
        u8 sel;
        if (shop_rand() % 100 < 50) {
            sel = shop_roll(D.n7AA);
        } else {
            sel = 0xFF;
        }
        for (k = 0; k < D.n7AA; k++) {
            if (e[k].id == 15 || e[k].id == 12 || e[k].id == 13) {
                e[k].f8 = 0;
            } else {
                e[k].f8 = k == sel;
                if (e[k].f8) {
                    D.f7C4 = 1;
                }
            }
        }
    }
    for (k = 0; k < D.n7AA; k++) {
        if (T2->r[e[k].id].f1 >= 4) {
            D.f7C8 = 1;
            break;
        }
    }
}

//@ func_002E1830 0x2E1830
static void func_002E1830(void) {
    int i;
    ShopEnt *e = D.e280;
    for (i = 0; i < D.n7AA; i++, e++) {
        u8 *b = D_00378680 + e->id * 2;
        int x = b[0x1D07] + 2;
        int v = x * x * 200;
        if (e->f8 == 1) {
            v = v * 8 / 10;
        }
        e->price = v;
    }
}

//@ func_002E18D0 0x2E18D0
static void func_002E18D0(ShopEnt *a, ShopEnt *b) {
    a->id = b->id;
    a->price = b->price;
    a->f8 = b->f8;
}

typedef struct {
    u8 pad[0x1890];
    ShopDef r[0x36];            /* 0x1890 (TDEF's records) */
    u8 pad1B18[0x1D06 - 0x1B18];
    ShopDef2 r2[0x10];          /* 0x1D06 (T2's records) */
} ShopTblC;
extern const ShopTblC D_00378680_CT; /* = D_00378680 (config/symbol_addrs.txt, ld:) */
#define SHOP_CT D_00378680_CT
static inline void shop_bset(u8 *p, u8 m) {
    if (!(*p & m)) {
        *p |= m;
    }
}
extern u8 D_005C5A60[];
extern u8 D_005C5A61[];

/* buys the item under the cursor of the first sale list (money, "bought" bit, the list closed
   up) and puts its id into the sorted list l2E12 */
//@ func_002E18F0 0x2e18f0
static void func_002E18F0(void) {
    ShopEnt *list = D.e280;
    ShopEnt *e;
    int id;
    u8 *b;
    int k;
    s32 off;

    off = D.f7B1 * 12;
    e = (ShopEnt *)(off + (s32)list);
    id = e->id;
    D_004E0BF8[0] = MAX((u64)D_004E0BF8[0], (u64)e->price) - e->price;
    shop_bset(&D_004E18A5[id >> 3], 1 << (id % 8));
    b = D_00378680 + id * 2;
    if (b[0x1D07] >= 4) {
        D.f7CC = 1;
    }
    D.f7B8++;
    for (k = D.f7B1; k < 7; k++) {
        func_002E18D0(&list[k], &list[k] + 1);
    }
    list[k].id = 0x10;
    D.n7AA--;
    if (D.n7AA > 0) {
        D.f7B1 = MIN(D.n7AA - 1, D.f7B1);
    }
    for (k = D.n62F; k > 0; k--) {
        int e2 = D.a62C[k - 1];
        if (SHOP_CT.r2[id].f0 > SHOP_CT.r2[e2].f0) {
            break;
        }
        if (SHOP_CT.r2[id].f0 == SHOP_CT.r2[e2].f0) {
            int lv = SHOP_CT.r2[id].f1;
            if (lv > SHOP_CT.r2[e2].f1) {
                break;
            }
            if (lv == SHOP_CT.r2[e2].f1 && (int)id > e2) {
                break;
            }
        }
        {
            int v = (u8)e2;
            v = v | (u8)(D_004DEAB0.l2E12[k] & 0xC0);
            D_004DEAB0.l2E12[k] = v;
        }
        if (D_005C5A60[0] == k - 1) {
            D_004DEAB0.l2E12[D_005C5A60[0]] &= 0x7F;
            D_004DEAB0.l2E12[k] |= 0x80;
        } else if (D_005C5A61[0] == k - 1) {
            D_004DEAB0.l2E12[D_005C5A61[0]] &= 0xBF;
            D_004DEAB0.l2E12[k] |= 0x40;
        }
    }
    {
        int v = (u8)id;
        v = v | (u8)(D_004E18C2[k] & 0xC0);
        D_004E18C2[k] = v;
    }
    func_00311F70(D.a62C);
}

/* the buy list (state 4), func_002E3A40's sibling on e280: pad 0x10 back, 0x40 buy the entry
   under the cursor, 0x20 to state 0xC, rep 0x1000 / 0x4000 move the cursor. The id 0x10 test
   reads through `ShopEnt *const e` (a2, set at entry; declared after u), the rest through D */
//@ func_002E1BE0 0x2E1BE0
static void func_002E1BE0(int p)
{
    int u = 5;
    ShopEnt *const e = D.e280;
    int k;
    int trig;
    int rep;
    int s;
    u8 buf[0x100];

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    rep = padn_rep(k);
    if (D_004E5723[0]) {
        u = 0;
    } else if (D_004E584B[0]) {
        u = 1;
    }
    s = u == 5 ? 0 : E3090(u).f120;
    if (u == 0) {
        return;
    }
    if (u == 1) {
        if (s == 4) {
            if (D.n62F >= 3) {
                func_002DE5C0(0xB);
            } else {
                func_002E18F0();
            }
        } else if (trig & 0x10) {
            func_001B69A0(1);
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        return;
    }
    if (u != 5 && shop_busy(E3090(u).f11F)) {
        return;
    }
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(0);
    } else if (trig & 0x40) {
        if (D.n7AA <= 0) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        } else if (e[D.f7B1].id == 0x10) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        } else {
            int id = D.e280[D.f7B1].id;
            if (D_004E0BF8[0] < D.e280[D.f7B1].price) {
                func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_00120820(buf, D_00389130);
                func_001B5390(0, buf, 1);
                func_001B6660(0, k);
            } else if (D.n62F >= 3) {
                func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_00120820(buf, D_00389170);
                func_001B5390(1, buf, 1);
                func_001B6660(1, k);
            } else {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_00120820(buf, D_00389168, D_0037FAE0[id]);
                func_001B5390(1, buf, 1);
                func_001B6660(1, k);
            }
        }
    } else if (trig & 0x20) {
        if (D.n62F > 0) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_002DE5C0(0xC);
        }
    } else if (D.n7AA > 1) {
        if (rep & 0x1000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D.f7B1 = (D.f7B1 + D.n7AA - 1) % D.n7AA;
        } else if (rep & 0x4000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D.f7B1 = (D.f7B1 + 1) % D.n7AA;
        }
    }
}

//@ func_002E2110 0x2E2110
static void func_002E2110(int p) {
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
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(4);
        return;
    }
    if (trig & 0x20) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(4);
    } else if (D.n62F > 1) {
        if (rep & 0x1000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D.f7B4 = (D.f7B4 + D.n62F - 1) % D.n62F;
        } else if (rep & 0x4000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D.f7B4 = (D.f7B4 + 1) % D.n62F;
        }
    }
}

/* state 15, the second sell list (a62C / n62F with the marks f7F0[3] and their count f7B7;
   func_002E3ED0's sibling; batch 79). u == 1 / s == 4 removes the entry under the cursor (moves
   the mark bits 6 / 7 of the game list D_004E18C2 down, shifts list and marks, 0x10 at the end),
   s == 5 / pad 0x10 clear the marks; otherwise 0x40 toggles the mark (message D_0038917C with the
   item name), 0x20 back, rep 0x1000 / 0x4000 the cursor. The mark bytes through a plain
   `u8 *l = D_004E18C2;` and block-local pointers `&l[f]` / `&l[f - 1]` (the -1 not folded); the
   shift loop's or with a TWO-DEFINITION local `v` (batch 76's rule: v first takes a62C[i + 1],
   then the or - the original's operand order and registers; every single-definition spelling
   gives a62C's register to the result, 98.3%) */
//@ func_002E2310 0x2E2310
static void func_002E2310(int p)
{
    int u = 5;
    int k;
    int trig;
    int rep;
    int s;
    int n;
    int i;
    u8 buf[0x100];

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    rep = padn_rep(k);
    if (D_004E5723[0]) {
        u = 0;
    } else if (D_004E584B[0]) {
        u = 1;
    }
    s = u == 5 ? 0 : E3090(u).f120;
    if (u == 0) {
        return;
    }
    if (u == 1) {
        if (s == 4) {
            u8 *l = D_004E18C2;
            i = D.f7B4;
            if (l[i] & 0x80) {
                l[i] &= 0x7F;
            } else if (l[i] & 0x40) {
                l[i] &= 0xBF;
            } else {
                if (i < D.f630 && D.f630 < 3) {
                    u8 *a = &l[D.f630];
                    u8 *b = &l[D.f630 - 1];
                    *a &= 0x7F;
                    *b |= 0x80;
                }
                if (i < D.f631 && D.f631 < 3) {
                    u8 *a = &D_004E18C2[D.f631];
                    u8 *b = &D_004E18C2[D.f631 - 1];
                    *a &= 0xBF;
                    *b |= 0x40;
                }
            }
            for (; i < D.n62F - 1; i++) {
                {
                    int v = D.a62C[i + 1];

                    v = v | (u8)(SGS->l2E12[i] & 0xC0);
                    SGS->l2E12[i] = v;
                }
                D.f7F0[i] = D.f7F0[i + 1];
            }
            D_004E18C2[i] = 0x10;
            func_00311F70(D.a62C);
            func_002E18F0();
            func_002DE5C0(4);
            D.f7B4 = MIN(D.n62F - D.f7B7, D.f7B4);
        } else if (s == 5) {
            D.f7B7 = 0;
            D.f7F0[0] = 0;
            D.f7F0[1] = 0;
            D.f7F0[2] = 0;
        } else if (trig & 0x10) {
            func_001B69A0(1);
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D.f7B7 = 0;
            D.f7F0[0] = 0;
            D.f7F0[1] = 0;
            D.f7F0[2] = 0;
        }
        return;
    }
    if (u != 5 && shop_busy(E3090(u).f11F)) {
        return;
    }
    n = D.n62F;
    if (n <= 0) {
        func_002DE5C0(4);
        return;
    }
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(0);
    } else if (trig & 0x40) {
        if (n <= 0) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        } else {
            D.f7F0[D.f7B4] = D.f7F0[D.f7B4] != 1;
            if (D.f7F0[D.f7B4] == 1) {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D.f7B7++;
                func_00120820(buf, D_0038917C, D_0037FAE0[D.a62C[D.f7B4]]);
                func_001B5390(1, buf, 1);
                func_001B6660(1, k);
            } else {
                D.f7B7--;
            }
        }
    } else if (trig & 0x20) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(4);
    } else if (n > 1) {
        if (rep & 0x1000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D.f7B4 = (D.f7B4 + D.n62F - 1) % D.n62F;
        } else if (rep & 0x4000) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D.f7B4 = (D.f7B4 + 1) % D.n62F;
        }
    }
}

/* func_002E2980 (batch 93): builds the second sale list D.e2E0[] / D.n7AB from the 0x36 records
   TDEF->r[i] whose level is below 5 and at most (sum of the 26 characters' levels + 4 * the 54
   officers' levels) / 40, that are not in D.a620[0..7] and - when f2 is set and the character
   D_004E2DF0 is not 12 / 6 - whose f2 is the 0x2B byte of one of the stages func_002DE520 lists
   for that character; up to 3 per row in list[row][] sorted by level (a random slot replaced
   when the row is full); then the specials 0x34 / 0x35 (flag bits of D_004E18C9 / D_004E18C8),
   the rows in order, the "new" marks f8 and D.f7C4 / D.f7C0.
   What it needed (guide §6 "StateShop (batch 93)"): the arrays declared cnt, list, buf (stack
   order buf, list, cnt); the character sum through `((ShopHead *)&D_004DEAB0.chara[k])->f28`;
   the stage-id loop on the reused k; dedicated block locals (f, q) for each of the three D.a620
   searches, `f = 0;` before `for (q = 0; ...)`; `a = 0;` before the switch and `case 0: a = 0;`;
   `list[row][cnt[row]] = id; cnt[row]++;` for the specials. */
//@ func_002E2980 0x2e2980
static void func_002E2980(void)
{
    int cnt[11];
    int list[11][7];
    int buf[7];
    int sum;
    int lim;
    ShopSp i;
    int k;
    int m;
    int n;
    int row;
    int found;
    int lv;
    int a;
    u8 fl;
    int ch = D_004E2DF0[0];
    ShopEnt *e = D.e2E0;
    ShopDef *d;
    for (k = 0; k < 11; k++) {
        for (m = 0; m < 3; m++) {
            list[k][m] = 0x36;
        }
    }
    for (k = 0; k < 11; k++) {
        cnt[k] = 0;
    }
    D.n7AB = 0;
    sum = 0;
    for (k = 0; k < 26; k++) {
        sum += ((ShopHead *)&D_004DEAB0.chara[k])->f28;
    }
    for (k = 0; k < 54; k++) {
        sum += SGSO->off[k].f28 * 4;
    }
    lim = sum / 40;
    for (i = 0; i < 0x36; i++) {
        d = &TDEF->r[i];
        row = d->f0;
        fl = d->f2;
        if (d->f1 >= 5 || d->f1 > lim) {
            continue;
        }
        if (fl != 0 && ch != 12 && ch != 6) {
            a = 0;
            switch (ch) {
            case 0: a = 0; break;
            case 1: a = 1; break;
            case 2: a = 2; break;
            case 3: a = 3; break;
            case 4: a = 4; break;
            case 5: a = 5; break;
            case 6: a = 0x18; break;
            case 7: a = 6; break;
            case 8: a = 7; break;
            case 9: a = 8; break;
            case 10: a = 9; break;
            case 11: a = 10; break;
            case 12: a = 0x18; break;
            case 13: a = 11; break;
            case 14: a = 12; break;
            case 15: a = 13; break;
            case 16: a = 14; break;
            case 17: a = 15; break;
            case 18: a = 16; break;
            case 19: a = 17; break;
            case 20: a = 18; break;
            case 21: a = 19; break;
            case 22: a = 20; break;
            case 23: a = 21; break;
            case 24: a = 22; break;
            case 25: a = 23; break;
            }
            n = func_002DE520(a, buf);
            found = 0;
            for (k = 0; k < n; k++) {
                if (buf[k] < 0x54 && fl == SHOP_INFO2B(buf[k])) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                continue;
            }
        }
        {
            int q;
            int f;
            f = 0;
            for (q = 0; q < 8; q++) {
                if (D.a620[q] == i) {
                    f = 1;
                    break;
                }
            }
            if (f) {
                continue;
            }
        }
        if (cnt[row] < 3) {
            for (k = 0; k < cnt[row]; k++) {
                if (d->f1 < TDEF->r[list[row][k]].f1) {
                    break;
                }
            }
            for (m = cnt[row]; m > k; m--) {
                list[row][m] = list[row][m - 1];
            }
            list[row][k] = i;
            cnt[row]++;
        } else {
            k = shop_rand() % 3;
            if (k < 3) {
                int *l = list[row];
                lv = d->f1;
                if (TDEF->r[l[k]].f1 < lv) {
                    for (; k < 2; k++) {
                        if (lv < TDEF->r[l[k]].f1) {
                            break;
                        }
                        l[k] = l[k + 1];
                    }
                    l[k] = i;
                } else {
                    for (; k > 0; k--) {
                        if (lv > TDEF->r[l[k - 1]].f1) {
                            break;
                        }
                        l[k] = l[k - 1];
                    }
                    l[k] = i;
                }
            }
        }
    }
    if (D_004E18C9[0].b4 || D_004E18C8[0].b5) {
        int q;
        int f;
        f = 0;
        for (q = 0; q < 8; q++) {
            if (D.a620[q] == 0x34) {
                f = 1;
                break;
            }
        }
        if (!f) {
            row = TDEF->r[0x34].f0;
            list[row][cnt[row]] = 0x34;
            cnt[row]++;
        }
    }
    if (D_004E18C9[0].b5 || D_004E18C8[0].b6) {
        int q;
        int f;
        f = 0;
        for (q = 0; q < 8; q++) {
            if (D.a620[q] == 0x35) {
                f = 1;
                break;
            }
        }
        if (!f) {
            row = TDEF->r[0x35].f0;
            list[row][cnt[row]] = 0x35;
            cnt[row]++;
        }
    }
    for (k = 0; k < 11; k++) {
        D.n7AB += cnt[k];
        for (m = 0; m < cnt[k]; m++) {
            e->id = list[k][m];
            e++;
        }
    }
    if (D_004E18C6[0] == 1) {
        for (k = 0; k < D.n7AB; k++) {
            if (D.e2E0[k].id == 0x34 || D.e2E0[k].id == 0x35) {
                D.e2E0[k].f8 = 0;
            } else {
                D.e2E0[k].f8 = 1;
                D.f7C4 = 1;
            }
        }
        D_004E18C6[0] = 0;
    } else {
        u8 sel;
        if (shop_rand() % 100 < 50) {
            sel = shop_roll(D.n7AB);
        } else {
            sel = 0xFF;
        }
        for (k = 0; k < D.n7AB; k++) {
            if (D.e2E0[k].id == 0x34 || D.e2E0[k].id == 0x35) {
                D.e2E0[k].f8 = 0;
            } else {
                D.e2E0[k].f8 = k == sel;
                if (D.e2E0[k].f8) {
                    D.f7C4 = 1;
                }
            }
        }
    }
    for (k = 0; k < D.n7AB; k++) {
        if (TDEF->r[D.e2E0[k].id].f1 >= 5) {
            D.f7C0 = 1;
        }
    }
}

//@ func_002E35F0 0x2E35F0
static void func_002E35F0(void) {
    int i;
    ShopEnt *e = D.e2E0;
    for (i = 0; i < D.n7AB; i++, e++) {
        int v;
        if (e->id == 0x34 && ((ShopBits *)D_004E18C9)->b4) {
            v = 0;
        } else if (e->id == 0x35 && ((ShopBits *)D_004E18C9)->b5) {
            v = 0;
        } else {
            u8 *b = D_00378680 + e->id * 12;
            int x = b[0x1891] + 3;
            v = x * x * 100;
            if (e->f8 == 1) {
                v = v * 8 / 10;
            }
        }
        e->price = v;
    }
}

//@ func_002E3700 0x2E3700
static void func_002E3700(ShopEnt *a, ShopEnt *b) {
    a->id = b->id;
    a->price = b->price;
    a->f8 = b->f8;
}

/* buys the item under the cursor of the second sale list (money, "bought" bit, the list closed
   up) and puts its id into the sorted list l2E0A */
//@ func_002E3720 0x2e3720
static void func_002E3720(void) {
    u32 id;
    u8 *b;
    u32 v; /* the price, then the id of a list entry */
    int k;

    id = D.e2E0[D.f7B3].id;
    v = D.e2E0[D.f7B3].price;
    D_004E0BF8[0] = MAX((u64)D_004E0BF8[0], (u64)v) - v;
    shop_bset(&D_004E189E[(int)id >> 3], 1 << ((int)id % 8));
    b = D_00378680 + id * 12;
    if (b[0x1891] >= 5) {
        D.f7CC = 1;
    }
    D.f7B8++;
    for (k = D.f7B3; k < D.n7AB - 1; k++) {
        func_002E3700(&D.e2E0[k], &D.e2E0[k + 1]);
    }
    D.e2E0[D.n7AB].id = 0x36;
    D.n7AB--;
    if (D.n7AB < 8) {
        D.f7B3 = MIN(D.n7AB - 1, D.f7B3);
        D.f7B2 = D.f7B3;
    } else if (D.n7AB - 8 < D.f7B3 - D.f7B2) {
        D.f7B3 = D.f7B3 - 1;
    }
    for (k = D.n628; k > 0; k--) {
        v = D.a620[k - 1];
        if (SHOP_CT.r[id].f0 > SHOP_CT.r[v].f0) {
            break;
        }
        if (SHOP_CT.r[id].f0 == SHOP_CT.r[v].f0) {
            if (SHOP_CT.r[id].f1 > SHOP_CT.r[v].f1) {
                break;
            }
            /* the game compares f0 again here (func_002E18F0 compares f1) */
            if (SHOP_CT.r[id].f0 == SHOP_CT.r[v].f0 && (int)id > (int)v) {
                break;
            }
            v = D.a620[k - 1];
        }
        SGS->l2E0A[k] = v;
    }
    D_004E18BA[k] = id;
    D.n628++;
    func_00311EE0(D.a620);
}

/* the sale list (state 3): u = 0 / 1 / 5 from the two flag bytes, s = E3090(u).f120; pad 0x10
   back, 0x40 buy the entry under the cursor (price, full list, else the name message), 0x20 to
   the list of state 0xF, then the cursor (func_0030B810). The u == 1 block ends in one shared
   `return 0;` (the n628 arm falls into it, the `return 1;` goes to the epilogue). m = the
   visible rows, declared last and passed as u8 */
//@ func_002E3A40 0x2E3A40
static int func_002E3A40(int p)
{
    int n = D.n7AB;
    int u = 5;
    int id;
    int k;
    int trig;
    int s;
    u8 m = MIN(n, 8);
    u8 buf[0x100];
    u8 nm[0x80];

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    if (D_004E5723[0]) {
        u = 0;
    } else if (D_004E584B[0]) {
        u = 1;
    }
    s = u == 5 ? 0 : E3090(u).f120;
    if (u == 0) {
        return 0;
    }
    if (u == 1) {
        if (s == 4) {
            if (D.n628 >= 8) {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_002DE5C0(0xE);
            } else {
                func_002E3720();
                return 1;
            }
        } else if (trig & 0x10) {
            func_001B69A0(1);
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        return 0;
    }
    if (u != 5 && shop_busy(E3090(u).f11F)) {
        return 0;
    }
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(0);
    } else if (trig & 0x40) {
        if (n <= 0) {
            return 0;
        }
        id = D.e2E0[D.f7B3].id;
        if (id == 0x36) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            return 0;
        }
        if (D_004E0BF8[0] < D.e2E0[D.f7B3].price) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820(buf, D_00389130);
            func_001B5390(0, buf, 1);
            func_001B6660(0, k);
        } else if (D.n628 >= 8) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820(buf, D_00389154);
            func_001B5390(1, buf, 1);
            func_001B6660(1, k);
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820(buf, D_0038914C, func_0019D260(nm, id));
            func_001B5390(1, buf, 1);
            func_001B6660(1, k);
        }
    } else if (trig & 0x20) {
        if (D.n628 > 0) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_002DE5C0(0xF);
        }
    } else if (n < 2) {
        return 0;
    }
    return func_0030B810(k, &D.f7B2, &D.f7B3, m, D.n7AB);
}

/* the sell list (state 14) on a620 / n628 with the marks f7D0[] and their count f7B7: with u
   == 1 and s == 4 the entry under the cursor is sold (removed from the list and the game's
   item list), s == 5 / pad 0x10 clear the marks; otherwise 0x40 toggles the mark, 0x20 back,
   rep 0x1000 / 0x4000 move the cursor (return 1). The 0x10 arm has no own `return 0;`: as the
   first arm into the final return block it takes that block's delay-slot fill, and the later
   `b` stay unfilled, as in the original (with its own return the 0x40 arm took the fill) */
//@ func_002E3ED0 0x2E3ED0
static int func_002E3ED0(int p)
{
    int u = 5;
    int k;
    int trig;
    int rep;
    int s;
    int n;
    int i;
    u8 buf[0x100];
    u8 nm[0x80];

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    rep = padn_rep(k);
    if (D_004E5723[0]) {
        u = 0;
    } else if (D_004E584B[0]) {
        u = 1;
    }
    s = u == 5 ? 0 : E3090(u).f120;
    if (u == 0) {
        return 0;
    }
    if (u == 1) {
        if (s == 4) {
            int v = D.a620[D.f7B4];
            if (v == D_004E2E80[0]) {
                func_001A4910(0);
            } else if (v == D_004E2E88[0]) {
                func_001A4910(1);
            }
            /* the original shifts the OTHER list's marks f7F0[] here (see ShopWork) */
            for (i = D.f7B4; i < D.n628 - 1; i++) {
                SGS->l2E0A[i] = D.a620[i + 1];
                D.f7F0[i] = D.f7F0[i + 1];
            }
            D_004E18BA[i] = 0x36;
            func_00311EE0(D.a620);
            func_002E3720();
            func_00311EE0(D.a620);
            D.f7B4 = MIN(D.n628 - D.f7B7, D.f7B4);
            func_002DE5C0(3);
        } else if (s == 5) {
            D.f7B7 = 0;
            D.f7D0[0] = 0;
            D.f7D0[1] = 0;
            D.f7D0[2] = 0;
            D.f7D0[3] = 0;
            D.f7D0[4] = 0;
            D.f7D0[5] = 0;
            D.f7D0[6] = 0;
            D.f7D0[7] = 0;
        } else if (trig & 0x10) {
            func_001B69A0(1);
            D.f7B7 = 0;
            D.f7D0[0] = 0;
            D.f7D0[1] = 0;
            D.f7D0[2] = 0;
            D.f7D0[3] = 0;
            D.f7D0[4] = 0;
            D.f7D0[5] = 0;
            D.f7D0[6] = 0;
            D.f7D0[7] = 0;
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        return 0;
    }
    if (u != 5 && shop_busy(E3090(u).f11F)) {
        return 0;
    }
    n = D.n628;
    if (n <= 0) {
        func_002DE5C0(3);
        return 0;
    }
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(3);
    } else if (trig & 0x40) {
        if (n != 0) {
            D.f7D0[D.f7B4] = D.f7D0[D.f7B4] != 1;
            if (D.f7D0[D.f7B4] == 1) {
                D.f7B7++;
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_00120820(buf, D_00389160, func_0019D260(nm, D.a620[D.f7B4]));
                func_001B5390(1, buf, 1);
                func_001B6660(1, k);
            } else {
                D.f7B7--;
            }
        }
    } else if (trig & 0x20) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(3);
    } else if (n < 2) {
        return 0;
    } else if (rep & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D.f7B4 = (D.f7B4 + D.n628 - 1) % D.n628;
        return 1;
    } else if (rep & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D.f7B4 = (D.f7B4 + 1) % D.n628;
        return 1;
    }
    return 0;
}

//@ func_002E4510 0x2E4510
static void func_002E4510(int p) {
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
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(3);
        return;
    }
    if (trig & 0x20) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(3);
    } else if (rep & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D.f7B4 = (D.f7B4 + D.n628 - 1) % D.n628;
    } else if (rep & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D.f7B4 = (D.f7B4 + 1) % D.n628;
    }
}

//@ func_002E4700 0x2E4700
static void func_002E4700(int p) {
    int trig;
    int rep;
    if (p == 0) {
        trig = pad_trig();
        rep = pad_rep();
    } else if (p == 1) {
        trig = pad1_trig();
        rep = pad1_rep();
    }
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(0);
        return;
    }
    if (trig & 0x40) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        D.f76C = D.f7AF + 5;
        D.f7B4 = 0;
        D_005EC594[0] = D_005EC596[0];
        D_005EC598[0] = 0;
        D_005EC59C[0] = 1;
    } else if (trig & 0x20) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(9);
    } else if (rep & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D.f7AF = (D.f7AF + 3) % 4;
        func_002ED2E0(0x10);
    } else if (rep & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D.f7AF = (D.f7AF + 1) % 4;
        func_002ED2E0(0x10);
    }
}

//@ func_002E49C0 0x2E49C0
static void func_002E49C0(int p) {
    int trig;
    int rep;
    if (p == 0) {
        trig = pad_trig();
        rep = pad_rep();
    } else if (p == 1) {
        trig = pad1_trig();
        rep = pad1_rep();
    }
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(D.f774);
        return;
    }
    if (trig & 0x20) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0(D.f774);
    } else if (rep & 0x4000) {
        if (D.f7B5 == 0xFF) {
            D.f7B5 = D.f7B6 * 10;
            func_002ED2E0(0x11);
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        } else if (D.f7B5 % 10 < 9) {
            D.f7B5 = D.f7B5 + 1;
            func_002ED2E0(0x11);
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    } else if (rep & 0x1000) {
        if (D.f7B5 % 10 == 0) {
            D.f7B6 = D.f7B5 / 10;
            D.f7B5 = 0xFF;
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_002ED2E0(0x11);
        } else if (D.f7B5 != 0xFF) {
            D.f7B5 = (D.f7B5 + 9) % 10 + D.f7B5 / 10 * 10;
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_002ED2E0(0x11);
        }
    } else if (rep & 0x2000) {
        if (D.f7B5 != 0xFF && D.f7B5 < 0x1E) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D.f7B5 = D.f7B5 + 10;
            func_002ED2E0(0x11);
        }
    } else if (rep & 0x8000) {
        if (D.f7B5 != 0xFF && D.f7B5 >= 10) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D.f7B5 = D.f7B5 - 10;
            func_002ED2E0(0x11);
        }
    }
}

//@ func_002E4DE0 0x2E4DE0
static int func_002E4DE0(int p) {
    int trig;
    int rep;
    if (p == 0) {
        trig = pad_trig();
        rep = pad_rep();
    } else if (p == 1) {
        trig = pad1_trig();
        rep = pad1_rep();
    }
    if (trig & 0x10) {
        if (D.f7B8 >= 3) {
            if (!(D_004E0BF4[0] & 0x40) && shop_rand() % 100 < 25) {
                D.f784 = 0xB8;
                D.f788 = 0x28;
            } else if (!(D_004E0BF5[0] & 0x10) && shop_rand() % 100 < 25) {
                D.f784 = 0xBA;
                D.f788 = 0x29;
            } else {
                D.f784 = 0xB6;
                D.f788 = 0x26;
            }
        } else if (D.f7CC == 1 && shop_rand() % 100 < 50) {
            D.f784 = 0xB7;
            D.f788 = 0x27;
        } else {
            D.f784 = 0xB5;
            D.f788 = 0x25;
        }
        if (func_00244080()) {
            func_002445C0();
        }
        func_002440B0(D.f788);
        func_002DE5C0(0x10);
        return 1;
    }
    if (trig & 0x40) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_002DE5C0((&D.f7AC)[p] + 1);
        D.f780 = p;
        return 1;
    }
    if (rep & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        (&D.f7AC)[p] = ((&D.f7AC)[p] + 3) % 4;
        return 0;
    }
    if (rep & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        (&D.f7AC)[p] = ((&D.f7AC)[p] + 1) % 4;
        return 0;
    }
    return 0;
}

//@ func_002E5200 0x2e5200
static void func_002E5200(void) {
    D.f77C = D_0039C894.prev;
    D.f780 = 0;
    D.f78C = func_001026A0(1, 0x2F, 0, 1, 0, 0, "StateShop.c", 0xB3A);
    D.f790 = func_001026A0(1, 0x29, 0, 1, 0, 0, "StateShop.c", 0xB3B);
    D.f794 = func_001026A0(1, 0x2E, 0, 1, 0, 0, "StateShop.c", 0xB3C);
    D.f798 = func_001026A0(1, 0x2B, 0, 1, 0, 0, "StateShop.c", 0xB3D);
    D.f79C = func_001026A0(1, 0x3C, 0, 1, 0, 0, "StateShop.c", 0xB3E);
    func_0031DD00();
    func_00102930(1);
    D_004E5BCE[0] = 0;
    D.f768 = 0;
    D.f76C = 0;
    D.f770 = 0;
    D.f778 = 3;
    D.f7B4 = 0;
    D.f7AF = 0;
    D.f7AD = 0;
    D.f7AC = 0;
    D.f7B8 = 0;
    D.f7BC = 0;
    D.f7C0 = 0;
    D.f7CC = 0;
    func_00311EE0(D.a620);
    func_00311F70(D.a62C);
    func_00311E40((T310Pl *)&D.pl[0], GS->pl[0].chara);
    if (D_004E2F70[0] & 2) {
        func_00311E40((T310Pl *)&D.pl[1], GS->pl[1].chara);
    }
    func_002DFD20(0);
    func_002DFEB0(0);
    if (D_004E2F70[0] & 2) {
        func_002DFD20(1);
        func_002DFEB0(1);
    }
    if (!D_004E18C8[0].b0) {
        D.f784 = 0xB2;
        D.f788 = 0x22;
        D_004E18C8[0].b0 = 1;
    } else if ((D.f7C0 == 1 || D.f7C8 == 1) && shop_rand() % 100 < 25) {
        D.f784 = 0xB4;
        D.f788 = 0x24;
    } else if ((D.f7BC == 1 || D.f7C4 == 1) && shop_rand() % 100 < 25) {
        D.f784 = 0xB3;
        D.f788 = 0x23;
    } else if (shop_rand() % 100 < 50) {
        D.f784 = 0xB0;
        D.f788 = 0x20;
    } else {
        D.f784 = 0xB1;
        D.f788 = 0x21;
    }
    func_002440B0(D.f788);
    func_0030C0C0();
    func_0030C100();
    func_001B2840(D.f78C, 5);
    func_002ED2E0(0);
    D_005D3004[0] = 0;
    func_0017C170(0x24);
    func_001BF590(1, 6, 8);
}

//@ func_002E5620 0x2E5620
static void func_002E5620(void) {
    if (func_00244080()) {
        func_002445C0();
    }
    func_0031DD50();
    func_00102E90(D.f79C);
    func_00102E90(D.f798);
    func_00102E90(D.f794);
    func_00102E90(D.f790);
    func_00102E90(D.f78C);
}

//@ func_002E5690 0x2E5690
static void func_002E5690(void) {
    u8 i;
    switch (D.f77C) {
    case 3:
    case 4:
        func_002B6C40();
        func_002AF460();
        func_002A6A80();
        func_002A6F30();
        func_002A6D50();
        break;
    case 5:
        func_00326FC0();
        func_002AF460();
        func_002A6A80();
        func_002A6F30();
        func_002A6D50();
        break;
    }
    for (i = 0; i < D.pl[0].n; i++) {
        func_002E03D0(0, i);
    }
    if (D_004E2F70[0] & 2) {
        for (i = 0; i < D.pl[1].n; i++) {
            func_002E03D0(1, i);
        }
    }
}

//@ func_002E57C0 0x2e57c0
static int func_002E57C0(void) {
    int t0 = pad_trig();
    int t1 = pad1_trig();
    if (func_00102930(0) == 0) {
        return 1;
    }
    switch (D.f778) {
    case 0:
        D.f778 = 3;
        return 1;
    case 1:
        if (D.f770 == 0x10) {
            if (!func_00244080()) {
                if (func_0017C020()) {
                    func_0017C150();
                }
                func_001BF590(0, 6, 8);
                D.f778 = 2;
            }
            if (t0 & 0x10) {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                if (func_0017C020()) {
                    func_0017C150();
                }
                func_002445C0();
                func_002ED2E0(1);
                D.f778 = 2;
                func_001BF590(0, 6, 8);
            }
            if ((t1 & 0x10) && (D_004E2F70[0] & 2)) {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                if (func_0017C020()) {
                    func_0017C150();
                }
                func_002445C0();
                func_002ED2E0(1);
                D.f778 = 2;
                func_001BF590(0, 6, 8);
            }
        } else {
            func_002DE620();
            D.f778 = 0;
        }
        return 1;
    case 2:
        if (!func_0017C020() && !ready_4E5BCE()) {
            func_002DE620();
        }
        return 1;
    case 3:
    default:
        switch (D.f76C) {
        case 0:
            if (!func_002E4DE0(0) && (D_004E2F70[0] & 2)) {
                func_002E4DE0(1);
            }
            break;
        case 2:
            func_002E4700(D.f780);
            break;
        case 5:
        case 6:
        case 7:
        case 8:
            func_002DF5C0(D.f780);
            break;
        case 9:
            func_002E49C0(D.f780);
            break;
        case 1:
            func_002E04D0(D.f780);
            break;
        case 4:
            func_002E1BE0(D.f780);
            break;
        case 3:
            func_002E3A40(D.f780);
            break;
        case 11:
            func_002E2310(D.f780);
            break;
        case 14:
            func_002E3ED0(D.f780);
            break;
        case 12:
            func_002E2110(D.f780);
            break;
        case 15:
            func_002E4510(D.f780);
            break;
        case 10:
        case 13:
        case 16:
            break;
        }
        break;
    }
    return 1;
}

//@ func_002E5BC0 0x2E5BC0
static void func_002E5BC0(void) {
}

//@ func_002E5BD0 0x2e5bd0
static void func_002E5BD0(void) {
    u64 *pk;
    func_002EED40(D.f78C, 0);
    pk = func_00106170();
    func_00106210(pk, 0);
    func_001062E0(pk);
    switch (D.f768) {
    case 0:
        func_002F1470(D.f78C, &D.f7AC, D.f784);
        break;
    case 2:
        func_002F1920(D.f78C, D.f790, D.f76C, (struct T2EDItem *)D.item[D.f780][D.f7AF], D.f7A0[D.f780], D.f7AF, D.f7B4);
        break;
    case 1:
        func_002F1E40(D.f78C, D.f794, D.f790, (struct T2EDRec *)D.rec[D.f780], D.cnt[D.f780], D.f7B4, D.f7AE, D.f780);
        break;
    case 4:
        func_002F2240(D.f78C, D.f798, D.f790, (struct T2EDEnt *)D.e280, D.n7AA, D.f7B1);
        break;
    case 3:
        func_002F2AC0(D.f78C, D.f79C, D.f790, (struct T2EDEnt *)D.e2E0, D.n7AB, D.f7B2, D.f7B3);
        break;
    case 6:
        func_002F32D0(D.f78C, D.f790, D.f79C, D.f7B4, D.a620, D.f780);
        break;
    case 5:
        func_002F26A0(D.f78C, D.f790, D.f798, D.f7B4, D.a62C, D.f780);
        break;
    case 7:
        func_002F28E0(D.f78C, D.f790, D.f798, D.f7B4, D.a62C, D.f780);
        break;
    case 8:
        func_002F3540(D.f78C, D.f790, D.f79C, D.f7B4, D.a620, D.f780);
        break;
    case 9:
        func_002DA280(GS->pl[D.f780].chara, D.f7B5);
        break;
    }
    switch (D.f768) {
    case 0:
        func_001AD6D0(D_00389304, 0x80, 1);
        break;
    case 2:
        if (D.f76C >= 5) {
            func_001AD6D0(D_0038930C, 0x80, 1);
        } else {
            func_001AD6D0(D_00389308, 0x80, 1);
        }
        break;
    case 1:
        func_001AD6D0(D_00389314, 0x80, 1);
        break;
    case 4:
        if (D.n62F <= 0) {
            func_001AD6D0(D_0038931C, 0x80, 1);
        } else {
            func_001AD6D0(D_00389318, 0x80, 1);
        }
        break;
    case 3:
        if (D.n628 <= 0) {
            func_001AD6D0(D_00389328, 0x80, 1);
        } else {
            func_001AD6D0(D_00389324, 0x80, 1);
        }
        break;
    case 6:
        func_001AD6D0(D_0038932C, 0x80, 1);
        break;
    case 5:
        func_001AD6D0(D_00389320, 0x80, 1);
        break;
    case 7:
        func_001AD6D0(D_00389310, 0x80, 1);
        break;
    case 8:
        func_001AD6D0(D_00389310, 0x80, 1);
        break;
    case 9:
        func_001AD6D0(D_00389310, 0x80, 1);
        break;
    }
    func_002EEE00(D.f78C, D.f768, D.f780);
}

//@ func_002E60D0 0x2E60D0
void func_002E60D0(int p) {
    D.f7C4 = 0;
    D.f7C8 = 0;
    func_00311EE0(D.a620);
    func_00311F70(D.a62C);
    func_00311E40((T310Pl *)&D.pl[p], GS->pl[p].chara);
    func_002DEA60(p);
    func_002DF380(p);
    if (p == 0) {
        func_002E0BD0();
        func_002E1830();
        func_002E2980();
        func_002E35F0();
    }
}
