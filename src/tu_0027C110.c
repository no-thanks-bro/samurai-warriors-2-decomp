/* tu_0027C110: 0x27C110-0x2889A0 (97 functions).
   Group A (the run of 60 accessors 0x2876C0-0x288170 and 12 small functions) was written in
   staging/tu_0027C110.c (batch 140, docs/notes/batch140.md) and merged here in batch 139
   (with func_00287BF0, C since an early batch, on the flag struct T27Turn); eight event steps
   followed in batch 139 (80 of 97 C).
   Batch 241: func_00286110 (the end of the game) C (83 of 97); func_00288190 (99.6%) and
   func_00283830 (99.3%) parked. Batch 269 Part C: func_00283830 C (study 292 Part B's fix:
   D_005C1287's bit-field stores as a byte offset of the board block D_005BE140 + 0x3147).
   Batch 295 Part D: func_0027C110 and func_0027EBA0 C (study 306's fixes). Batch 297 Part B:
   func_0027DF30 C; Part C: func_0027CBB0 C. Batch 299 Part B: func_00287030 C; Part C:
   func_00281420 C. Batch 301 Part A: func_00281FD0 C; Part C: func_00280520 and
   func_00280960 C; Part D: func_00284FB0 and func_00285670 C (func_00288190 the last one
   parked). Batch 307 Part E: func_00288190 C (study 318 Part F) - all 97 functions are C.

   The board-game (sugoroku) square events: func_00286D40 runs the event state machine,
   its steps return the next state; func_00285EF0 dispatches on the square kind
   (D_005BE12E) to the per-kind events (0x280FB0, 0x281420, 0x281E80 ...), each a small
   state machine on the step byte D_005BE130 that returns 7 (running) or 8 (done). The
   accessors at the end read / write three sets of flag bits (9 + 8 + 8) of the turn block
   D_005C127A through the .data tables D_0036CA30 .. D_0036CAF0 (getters / setters by index),
   and look up message pointers (D_00396420) through two .rodata tables.

   Data of this unit (extern but the first):
     .data   0x36C9B0..0x36CA30  the templates of func_0027C110's / func_0027DF30's local tables
     .bss    0x5BE120..0x5BE13F  the event state bytes D_005BE120 .. D_005BE13C (lui-addressed:
                                 incomplete arrays; D_005BE128 / 12C / 131 ... are read by
                                 tu_00329680 / tu_00337D30 / tu_0033BE60 too)
     .bss    0x5C127A            the turn block (PartsSugo6.c's SgTurn, ModelSugo6.c's u8[]
                                 labels), here T27Turn with the flag bits at 0x5C1284..0x5C1287
     .data   0x36CA30..0x36CB10  the getter / setter tables (function addresses of this unit)
     .rodata 0x38C320            jtbl of func_00281420; 0x38C340 the one of func_00281FD0
     .rodata 0x38C3A0 / 0x38C3D0 / 0x38C3F0 jtbls of func_00285EF0 / func_00286110 /
                                 func_00286D40 (all from C since batch 241)
     .rodata 0x38C430 / 0x38C980 the message index tables (u16 pairs) */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* D_0039C894, D_004E5BCE + ready_4E5BCE, D_0043FA00 + padn_trig, func_001BF220, func_001BF590 */
#include "tu_0027C110.h"  /* batch 257 */
#include "sugoroku.h"       /* D_005BE140, SgBits */
#include "saveload.h"       /* func_00323100 */
#include "SeManager.h"      /* func_00244890, func_00244500 */
#include "tu_0017BFE0.h"    /* func_0017C170 */
#include "ModelSugo6.h"     /* func_002E72F0, func_002E7A60, func_002E87B0, func_002E8A80, func_002E8CA0 */
#include "tu_00289490.h"    /* func_002898A0 */
#include "PartsSugo6.h"     /* func_0029C000, func_0029BC70, func_0029BCF0, func_00296290, func_002962C0 */
#include "linkdata.h"       /* func_00102930 */
#include "tu_001A1EB0.h"    /* func_001A60E0 */
#include "vu0.h"            /* vu0CopyVector (func_0027FCE0) */

/* ---- types ---- */

/* the turn block at .bss 0x5C127A (PartsSugo6.c's SgTurn; ModelSugo6.c reads ord / turn /
   size as the labels D_005C127A / 7E / 7F). Over 8 bytes: lui-addressed. The flag bits are
   read and written one at a time by the accessors 0x2876C0-0x288000 (sets a, b, c) */
typedef struct {
    u8 ord[4];          /* 0x00 D_005C127A: player of turn slot k */
    u8 turn;            /* 0x04 D_005C127E: current turn slot */
    u8 size;            /* 0x05 D_005C127F: 1 = big board */
    u8 f06;             /* 0x06 D_005C1280: the game length (0 .. 3; func_00286110's prize divisor) */
    u8 f07;             /* 0x07 D_005C1281: message step of the special event (func_00284BE0) */
    u8 f08;             /* 0x08 D_005C1282: its kind, 8 = none */
    u8 f09;             /* 0x09 D_005C1283 (func_002879C0) */
    u8 fa0 : 1, fa1 : 1, fa2 : 1, fa3 : 1, fa4 : 1, fa5 : 1, fa6 : 1, fa7 : 1;  /* 0x0A D_005C1284 */
    u8 fa8 : 1, fb0 : 1, fb1 : 1, fb2 : 1, fb3 : 1, fb4 : 1, fb5 : 1, fb6 : 1;  /* 0x0B D_005C1285 */
    u8 fb7 : 1, fc0 : 1, fc1 : 1, fc2 : 1, fc3 : 1, fc4 : 1, fc5 : 1, fc6 : 1;  /* 0x0C D_005C1286 */
    u8 fc7 : 1, fd1 : 1, fd2 : 1, fd3 : 1, fd4 : 1, fd5 : 1, fd6 : 1, fd7 : 1;  /* 0x0D D_005C1287 (PartsSugo6.c: b1..b3) */
    u8 f0E;             /* 0x0E D_005C1288 */
    u8 f0F;             /* 0x0F D_005C1289 */
    u8 pad10[6];
} T27Turn;
extern T27Turn D_005C127A;
extern u8 D_005C1281[];             /* = D_005C127A.f07 as its own label (func_00284BE0) */
extern u8 D_005C1282[];             /* = D_005C127A.f08 */
extern SgBits D_005C1287[];         /* = the flag byte 0x0D (b1..b6 = fd1..fd6; func_00283830) */
extern u8 D_005C1289[];             /* = D_005C127A.f0F (func_00283830) */
#define T27_CUR (D_005C127A.ord[D_005C127A.turn])

/* a player record of the board-game block seen from 0x2E48 (sugoroku.h's SgPl starts at
   0x2E50; PartsSugo6.c's SgKey is this view) */
typedef struct {
    u32 f00;            /* 0x2E48 + 0x30 * j: money (compared unsigned with a square's price) */
    u8 f04;             /* 0x2E4C: pad index */
    u8 pad05[0x15 - 0x05];
    u8 f15;             /* 0x2E5D: = SgPl.fD, row of D_0038C430 */
    u8 f16;
    u8 f17;             /* 0x2E5F: = SgPl.fF, board square */
    u8 f18;             /* 0x2E60: 0x50 (func_00280FB0) */
    u8 pad19[0x2C - 0x19];
    SgBits f2C;         /* 0x2E74: = SgPl.f24; b1 = human player (pad input) */
    u8 pad2D[3];
} T27Pl;

/* a board square, 6 bytes at 0x2F08 */
typedef struct {
    s16 f0;             /* 0x2F08 + 6 * i: price */
    u8 f2;              /* 0x2F0A: owner */
    u8 f3;
    SgBits f4;          /* 0x2F0C: b0 = marked by the path search */
    u8 f5;
} T27Sq;

typedef struct {
    u8 pad[0x2E48];
    T27Pl pl[4];        /* 0x2E48 */
    T27Sq sq[1];        /* 0x2F08 */
} T27Game;
#define T27_GAME ((T27Game *)D_005BE140)

/* the message index tables: a u16 pair per entry (first message, count) */
typedef struct {
    u16 f0;
    u16 f2;
} T27Msg;

/* ModelSugo6.c's object block D_005C5C30 (SgBlk): the pointers to the dice, the pieces and the squares */
typedef struct {
    u8 pad00[0x170];
    QVec f170;          /* 0x170 */
    QVec f180;          /* 0x180 */
    QVec f190;          /* 0x190 */
    u8 pad1A0[0x10];
    QVec pos;           /* 0x1B0 */
    QVec f1C0;          /* 0x1C0 */
    int f1D0;           /* 0x1D0 */
    int f1D4;           /* 0x1D4: nonzero = drawn */
} T27ObjA;
/* a player's piece (SgObjB) and the marker of a board square (SgObjC) */
typedef struct {
    u8 pad[0x290];
    int f290;           /* 0x290: nonzero = shown */
} T27ObjB;
typedef struct {
    u8 pad[0x2E0];
    QVec pos;           /* 0x2E0 */
} T27ObjC;
typedef struct {
    T27ObjA *a[2];      /* 0x000 */
    T27ObjB *b[4];      /* 0x008 */
    T27ObjC *c[80];     /* 0x018 */
    u8 pad158[0x1F0 - 0x158];
} T27Blk;

typedef int (*T27Get)(void);
typedef void (*T27Set)(int on);

/* ---- data (all extern) ---- */

extern u8 D_005BE120[];             /* .bss event bytes (lui-addressed) */
extern u8 D_005BE121[];             /* the state the last step ran in (func_00286D40) */
extern u8 D_005BE122[];
extern u8 D_005BE123[];             /* step of the battle set-up (func_00286890 / 0x286AE0) */
extern u8 D_005BE124[];
extern u8 D_005BE125[];             /* step of the special events (func_00284BE0) */
extern u16 D_005BE126[];            /* message timer (func_00284800 / 0x284BE0) */
extern u8 D_005BE128[];             /* timer */
extern u8 D_005BE12A[0x16];         /* the squares left to walk; sized (as is D_005C181B): the store
                                       to a model's f1D4 makes func_0027DF30 load it again */
extern u8 D_005BE12B[];
extern u8 D_005BE12C[];             /* state */
extern u8 D_005BE12D[];
extern u8 D_005BE12E[];             /* square kind of the current event */
extern u8 D_005BE12F[];
extern u8 D_005BE130[];             /* event step */
extern u8 D_005BE131[];
extern u8 D_005BE132[];
extern u8 D_005BE133[];
extern u8 D_005BE134[];
extern int D_005C1570[];            /* .bss PsWork word (PartsSugo6.c D_005C1290.s.f260) */
extern T27Blk D_005C5C30;
extern T27Get D_0036CA30[];         /* .data getters of set a */
extern T27Set D_0036CA60[];         /* .data setters of set a */
extern T27Get D_0036CA90[];         /* set b */
extern T27Set D_0036CAB0[];
extern T27Get D_0036CAD0[];         /* set c */
extern T27Set D_0036CAF0[];
extern T27Msg D_0038C430[][13];     /* .rodata, a row per player kind (SgPl.fD) */
extern T27Msg D_0038C980[];         /* .rodata */
extern char *D_00396420[];          /* .rodata message pointers (another unit's) */
/* the battle set-up words of the game state (D_004DEAB0 + 0x4382 / 0x4384 / 0x4526) */
extern u8 D_004E2E32[];             /* = pl[0].f42, the pad index */
extern SgBits D_004E2E34[];         /* b1: player 0 is the computer */
extern s16 D_004E2FD6[];            /* the price of the square the battle is on */
extern u8 D_004E584B[];             /* .bss (StateShop.c) */
extern u8 D_004E584C[];             /* .bss: 4 = the floor menu (StateShop.c) */
extern char D_005C1610[];           /* .bss message buffer in PartsSugo6.c's work block (+ 0x380) */
extern s16 D_005C1810[];            /* .bss, the work block + 0x580 (func_00280FB0) */
extern s16 D_005C1812[];            /* .bss, the work block + 0x582 */
extern u8 D_005C1814[];             /* .bss, the work block + 0x584: piece colour of the message */
extern SgBits D_005C1815[];         /* .bss, the work block + 0x585 */
extern SgBits D_005C1816[];         /* .bss, the work block + 0x586 */
extern u8 D_005C1817[];             /* .bss the board UI mode (PartsSugo6.c PsWork.s.f507) */
extern u8 D_005C1818[];             /* .bss the mode before */
extern u8 D_005C1819[];             /* .bss PartsSugo6.c's PsWork.f589 */
extern u8 *D_00396498[];            /* .rodata message pointer (= D_00396420[30]) */
extern char *D_003964B0[];          /* .rodata message pointer (= D_00396420[36]; func_0027F780) */
extern char *D_0039649C[];          /* .rodata message pointers (= D_00396420[31] .. [33]; func_00286110) */
extern char *D_003964A0[];
extern char *D_003964A8[];          /* .rodata message pointers of func_00281420 */
extern char *D_003964AC[];
extern char *D_003964B4[];          /* .rodata message pointers of func_00281FD0 */
extern char *D_00396BC4[];          /* .rodata message pointer of func_00284FB0 */
extern char *D_00396BC8[];
extern char *D_00396BCC[];
extern u8 D_005C1305[];             /* .bss PartsSugo6.c's PsWork.f75 .. f77: the rolling strip */
extern u8 D_005C1306[];
extern u8 D_005C1307[];
extern char *D_00396554[];          /* .rodata message pointers of func_00283830 */
extern char *D_00396568[];
extern char *D_00396574[];
extern char *D_00396578[];
extern char *D_0039657C[];
extern char *D_00396594[];
extern char *D_00396598[];
extern char *D_0039659C[];
extern char *D_003965C0[];
extern char *D_003965C4[];
extern char *D_003965C8[];
extern u8 *D_003964A4[];
extern QVec D_005C1550;             /* .bss the camera target (tu_00329680.c; func_0027FCE0) */
extern QVec D_005C1560;             /* .bss the vector after it (func_00287030) */
extern f32 D_0038D300[];            /* .rodata the eye's offset from the camera target (PartsSugo6.c) */
extern char *D_0039648C[];          /* .rodata message pointer (= D_00396420[27]; func_0027FCE0) */
extern u8 D_004E0BF4[];             /* GameState flags[0] (StateShop.c, saveload.c) */
extern u8 D_004E5724[];             /* .bss, next to D_004E5723 (SceneStageSel.c's flag byte) */

/* ---- functions ---- */

int func_0027CBB0(int sq, int k);
static int func_0027EBA0(int j);
static int func_0027F780(int sq, int j, int a2);
static int func_00280FB0(int sq, int j);
static int func_00281420(int sq, int j, int a2);
static int func_00281FD0(int sq, int j, int a2);
static int func_00283830(int sq, int j);
static int func_002845C0(int sq, int j);
static int func_00284800(void);
static int func_00284BE0(void);
static int func_00284FB0(void);
static int func_00285670(void);
static int func_00285940(void);
static int func_00286110(void);
static int func_00287990(int k);
void func_002879C0(int k, int on, int x);
static char *func_00287A10(int k, int j);
static char *func_00287AA0(int k, int j);
static int func_00288030(int k);
void func_00288060(int k, int on);
static int func_002880A0(int k);
static void func_002880D0(int k, int on);
static char *func_00288110(int k, int i);
static int func_00288170(int k);
void func_0028C210(void);                   /* tu_0028AFD0, asm (StateBattle.c) */
void func_0029C750(void);                   /* PartsSugo6.c */
void func_001D8860(void);                   /* StateBattle.c */
int func_00244530(int id);                  /* SeManager.c */
void func_00244580(int id);                 /* SeManager.c */
void func_00299BF0(u8 mode);                /* PartsSugo6.c */
void func_0033BE60(void);                   /* tu_0033BE60.c */
int func_002E6F10(int i);                   /* ModelSugo6.c */
void func_002E8770(void);                   /* ModelSugo6.c */
void func_002E9350(void);                   /* ModelSugo6.c */
int func_00332030(int sq, int j);           /* tu_00329680, asm */
int func_0033EB00(void);                    /* tu_0033BE60, asm */
void func_0029C020(void);                   /* PartsSugo6.c, asm */
void func_002E7B50(int i, int id, QVec *ofs);   /* ModelSugo6.c */
void func_002E8010(int j, int id, QVec *ofs);   /* ModelSugo6.c */
int func_0028A960(int j);                   /* tu_00289F90: the special events' chance tests */
int func_0028AAB0(int j);
int func_0028AC00(int j);
void func_0027C110(int a0);
void func_0019F230(int c, int n, int x);    /* tu_0019E2E0.c: int, a u8 level there */
int func_0033CF50(int j, int sq);           /* tu_0033BE60, asm */
int func_0033D4B0(int j);                   /* tu_0033BE60, asm */
int func_0033D100(int j, int sq, int k);    /* tu_0033BE60.c */

/* the flag accessors (0x2876C0-0x288000): a getter (0x20) and a setter (0x30) per bit */
#define T27_GET(fn, f) int fn(void) { return D_005C127A.f != 0; }
#define T27_SET(fn, f) void fn(int on) { D_005C127A.f = on ? 1 : 0; }

/* the pad buttons of player j: 0 for a computer player (func_00285C70). The u8 parameter
   and the int square getter below keep the player index in its first register and make the
   caller compute the player record's address a second time, as the original does */
static inline int t27_trig(u8 j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return padn_trig(T27_GAME->pl[j].f04);
}

/* the auto-repeat buttons of player j, the same way (func_00285940; the int parameter
   against t27_trig's u8 one makes the caller compute the record address again) */
static inline int t27_rep(int j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return padn_rep(T27_GAME->pl[j].f04);
}

/* t27_trig with a u32 player index (func_00280FB0: j is an int parameter tested first by the
   caller; the int form adds an `andi 0xFF` after the shared bit test, the u8 one masks j and
   computes the record address again) */
static inline int t27_trigw(u32 j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return padn_trig(T27_GAME->pl[j].f04);
}

/* the two flag bits b4 / b3 of D_005C1815 set together (func_0027F780: the bit-field inserts
   share one `andi v1, v0, 1` of the constant, which a plain `b4 = 1; b3 = 1;` folds) */
static inline void t27_b43(int on) {
    D_005C1815[0].b4 = on;
    D_005C1815[0].b3 = on;
}

/* a square of the board tables in D_0038C9F0: 14 bytes, the big board's from 0, the small
   board's from 0x460 (func_00280D60 reads kind, func_00285670 x / z) */
typedef struct {
    s16 x;              /* 0x0 */
    s16 z;              /* 0x2 */
    u8 pad4[2];
    u8 kind;            /* 0x6 */
    u8 link[3];         /* 0x7 the next squares (0xFF = none; func_00288190) */
    u8 fA;              /* 0xA one more link (0xFF = none) */
    u8 padB[3];
} T27Cell;

static inline T27Cell *t27_cell(int sq) {
    if (D_005C127A.size == 1) {
        return (T27Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T27Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}

/* the same with the board size as a parameter, int and u32 square (tu_00329680.c's t329_cells /
   t329_cellsu; func_0027FCE0) */
static inline T27Cell *t27_cells(int s, int sq) {
    if (s == 1) {
        return (T27Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T27Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
static inline T27Cell *t27_cellsu(int s, u32 sq) {
    if (s == 1) {
        return (T27Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T27Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}

/* a board square seen from the game block's base: s * 6 stays in the register, 0x2F08 in the
   displacement (func_0027FCE0) */
typedef struct {
    u8 pad[0x2F08];
    s16 f0;             /* 0x2F08 price */
    u8 f2;              /* 0x2F0A owner */
    u8 f3;              /* 0x2F0B level */
} T27SqAt;

/* the game's MIN / MAX (guide §6: MIN is `a > b ? b : a`) */
#define T27_MIN(a, b) ((a) > (b) ? (b) : (a))
#define T27_MAX(a, b) ((a) > (b) ? (a) : (b))
#define T27_CLAMP(v) T27_MAX(T27_MIN((v), 99999), -99999)
#define T27_MONEY(k) ((int)T27_GAME->pl[k].f00)

/* scratchpad LCG (0x7000015C) and a roll below n (tu_00289490.c's t289_rand / t289_roll) */
static inline u32 t27_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}
static inline u32 t27_roll(u32 n) {
    if (n != 0) {
        return t27_rand() % n;
    }
    return 0;
}

/* the home squares in D_0038C9F0 (another unit's square tables): 3 bytes per player kind at
   0x77E, the square on the big board and on the small one. Through this cast view the 0x77E
   stays in the load's displacement, as in the original (func_002845C0; the plain index
   `D_0038C9F0[k * 3 + 0x77E]` folds it into the address) */
typedef struct {
    u8 big;
    u8 small;
    u8 f2;
} T27Home;
typedef struct {
    u8 pad[0x77E];
    T27Home h[1];       /* 0x77E */
} T27HomeTbl;
#define T27_HT ((T27HomeTbl *)D_0038C9F0)

/* request mode m unless one is pending (StateBattle.c's mode_req) */
static inline void t27_mode_req(int m) {
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        D_0039C894.next = m;
    }
}

/* advance the mode block (StateBattle.c's mode_step) */
static inline void t27_mode_step(void) {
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

/* the board square of player j (func_00285C70) */
static inline int t27_square(int j) {
    return SG_GAME->pl[j].fF;
}

/* the camera work block of PartsSugo6.c (PsSub at D_005C1310 = PsWork + 0x80): its f260 is
   D_005C1570, the square the camera follows */
typedef struct {
    u8 pad[0x1C0];
    QVec f1C0;          /* 0x1C0: PsSub.eye */
    QVec eye;           /* 0x1D0: PsSub.at */
    u8 pad1E0[0x240 - 0x1E0];
    QVec at;            /* 0x240 = D_005C1550 */
    u8 pad250[0x10];
    int f260;           /* 0x260 = D_005C1570 */
} T27Ps;
extern T27Ps D_005C1310;
extern u8 D_005BE129[];             /* the turn slot the cursor shows */
extern u8 D_005C127E[];             /* = D_005C127A.turn as its own label */
int func_00299650(void);                                    /* PartsSugo6 */
static void func_00288190(int sq, int *out, int prev, int more);
void func_0029A280(QVec *pos, int *d);                      /* PartsSugo6.c */
typedef enum { T27_E0 } T27E;

/* the pad values of player j (trig / auto-repeat / held) with an enum index: from T27_CUR each
   call computes the player record again */
static inline int t27_trige(T27E j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return padn_trig(T27_GAME->pl[j].f04);
}
static inline int t27_repe(T27E j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return padn_rep(T27_GAME->pl[j].f04);
}
static inline u16 t27_padbtn(int k) {
    if (padn_ok(k)) {
        return D_0043FA00[k].btn;
    }
    return 0;
}
static inline int t27_btne(T27E j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return t27_padbtn(T27_GAME->pl[j].f04);
}
/* t27_cells / t27_cellsu with the step to the big board's table (80 cells) added to the pointer:
   one value less in the caller's colouring; x is read with the int square, z with the u32 one */
static inline T27Cell *t27_cellp(int s, int sq) {
    T27Cell *c;
    if (s == 1) {
        c = (T27Cell *)(D_0038C9F0 + sq * 14);
    } else {
        c = (T27Cell *)(D_0038C9F0 + sq * 14);
        c += 80;
    }
    return c;
}
static inline T27Cell *t27_cellpu(int s, u32 sq) {
    T27Cell *c;
    if (s == 1) {
        c = (T27Cell *)(D_0038C9F0 + sq * 14);
    } else {
        c = (T27Cell *)(D_0038C9F0 + sq * 14);
        c += 80;
    }
    return c;
}
/* the square of player j and the one before it */
static inline int t27_f17(int j) {
    return T27_GAME->pl[j].f17;
}
static inline int t27_f18(int j) {
    return T27_GAME->pl[j].f18;
}
/* the position of board square sq */
static inline void t27_cellpos(QVec *v, int sq) {
    v->x = 330.0f * t27_cellp(D_005C127A.size, sq)->x;
    v->y = 0.0f;
    v->z = 330.0f * t27_cellpu(D_005C127A.size, sq)->z;
    v->w = 1.0f;
}
/* move the camera target to square sq */
static inline void t27_look(int sq) {
    QVec v;
    v.x = 330.0f * t27_cellp(D_005C127A.size, sq)->x;
    v.y = 0.0f;
    v.z = 330.0f * t27_cellpu(D_005C127A.size, sq)->z;
    v.w = 1.0f;
    vu0CopyVector(&D_005C1550, &v);
}
/* moves the board game's square cursor of the current player by his pad and keeps the camera
   target on it */
//@ func_0027C110 0x27c110
void func_0027C110(int a0) {
    int trig = t27_trige(T27_CUR);
    int rep = t27_repe(T27_CUR);
    int btn = t27_btne(T27_CUR);
    int list[8];
    int out[8];
    QVec q;
    T27Ps *ps = &D_005C1310;
    int tbl[8][2] = {
        {0x1000, 0x1000}, {0x2000, 0x1000}, {0x2000, 0x2000}, {0x2000, 0x4000},
        {0x4000, 0x4000}, {0x8000, 0x4000}, {0x8000, 0x8000}, {0x8000, 0x1000},
    };
    int sq;
    int i;
    if (SG_GAME->pl[(int)T27_CUR].f24.b1 && !func_00299650()) {
        if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE129[0] = D_005C127A.turn;
            sq = T27_GAME->pl[T27_CUR].f17;
            if (sq < 0x50) {
                D_005C1570[0] = sq;
            }
            t27_look(T27_GAME->pl[D_005C127A.ord[D_005C127E[0]]].f17);
        } else if (rep & 8) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE129[0] = (D_005BE129[0] + 1) % 4;
            sq = T27_GAME->pl[D_005C127A.ord[D_005BE129[0]]].f17;
            if (sq < 0x50) {
                D_005C1570[0] = sq;
            }
            t27_look(ps->f260);
        } else if (rep & 4) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE129[0] = (D_005BE129[0] + 3) % 4;
            sq = T27_GAME->pl[D_005BE129[0]].f17;
            if (sq < 0x50) {
                D_005C1570[0] = sq;
            }
            t27_look(ps->f260);
        }
        func_00288190(ps->f260, list, 0x50, 1);
        for (i = 0; i < 8; i++) {
            if (list[i] == t27_f18(T27_CUR)) {
                out[i] = 0x50;
            } else {
                out[i] = list[i];
            }
        }
        if (a0 != 0 && (sq = ps->f260) == t27_f17(T27_CUR)) {
            t27_cellpos(&q, sq);
            func_0029A280(&q, out);
        } else {
            func_002E8770();
        }
        if (rep & 0xF000) {
            for (i = 0; i < 8; i++) {
                if ((rep & tbl[i][0]) && (btn & tbl[i][1]) && list[i] != 0x50) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    sq = list[i];
                    if (sq < 0x50) {
                        D_005C1570[0] = sq;
                    }
                    break;
                }
            }
        }
        t27_look(ps->f260);
    }
}

extern u8 D_005C181A[];             /* .bss, the work block + 0x58A: the first die's steps */
extern u8 D_005C181B[0x10];         /* .bss, the work block + 0x58B: the second die's steps */
void func_002E7280(int i, int id, QVec *ofs);   /* ModelSugo6.c */
/* the pads, read through a pointer: each test loads the address again (PartsSugo6.c's psp_ok).
   Four inlines deep the compiler stops expanding, so func_0027CBB0 tests the player itself */
#define T27_PAD ((Pad68 *)(u8 *)D_0043FA00)
static inline int t27_on(int k) {
    if (!(T27_PAD[k].f64 & 1)) {
        return 0;
    }
    return 1;
}
static inline int t27_ok(int k) {
    if (!t27_on(k)) {
        return 0;
    }
    if ((T27_PAD[k].f65 & 1) == 1) {
        return 1;
    }
    return 0;
}
static inline u16 t27_oktrig(int k) {
    if (!t27_ok(k)) {
        return 0;
    }
    return D_0043FA00[k].trig;
}
/* player j is a human player, as an int 0 / 1 (PartsSugo6.c's ps_human) */
static inline int t27_human(int j) {
    return SG_GAME->pl[j].f24.b1 == 0 ? 0 : 1;
}
/* a die is put at pos (its velocity cleared) / turned to ang (its spin cleared), and stands still */
#define T27_DIE_STOP(o) \
    (o)->f180.x = 0.0f; \
    (o)->f180.y = 0.0f; \
    (o)->f180.z = 0.0f; \
    (o)->f180.w = 0.0f; \
    (o)->f1D0 = 0
#define T27_DIE_NOSPIN(o) \
    (o)->f190.x = 0.0f; \
    (o)->f190.y = 0.0f; \
    (o)->f190.z = 0.0f; \
    (o)->f190.w = 0.0f; \
    (o)->f1D0 = 0
/* the throw of the two dice on square sq: they circle over it until the player's button (k = 1, a
   computer player: a timer), fly off, and the numbers are read when both lie still; 1 = done */
//@ func_0027CBB0 0x27cbb0
int func_0027CBB0(int sq, int k) {
    QVec p;
    QVec d0;
    QVec d1;
    QVec ang;
    QVec v;
    QVec diff;
    QVec p0;
    QVec p1;
    T27ObjA *o;
    f32 a;
    f32 b;
    int near;
    int trig;
    int j = T27_CUR;
    if (!t27_human(j)) {
        trig = 0;
    } else {
        trig = t27_oktrig(T27_GAME->pl[j].f04);
    }
    switch (D_005BE12C[0]) {
    case 0:
        if (sq < 0x50) {
            D_005C1570[0] = sq;
        }
        t27_cellpos(&v, sq);
        vu0CopyVector(&D_005C1550, &v);
        t27_cellpos(&p, sq);
        o = D_005C5C30.a[0];
        vu0CopyVector(&o->f170, &p);
        T27_DIE_STOP(o);
        o = D_005C5C30.a[1];
        vu0CopyVector(&o->f170, &p);
        T27_DIE_STOP(o);
        o = D_005C5C30.a[0];
        vu0CopyVector(&o->pos, &p);
        T27_DIE_STOP(o);
        o = D_005C5C30.a[1];
        vu0CopyVector(&o->pos, &p);
        T27_DIE_STOP(o);
        D_005C181A[0] = 0;
        D_005C181B[0] = 0;
        D_005BE12C[0]++;
        if (k) {
            D_005BE128[0] = t27_roll(30) + 40;
        }
        break;
    case 1:
        a = 3.1415927f - 6.2831855f * (f32)((u32)func_00102090() % 60) / 60.0f;
        b = 3.1415927f - 6.2831855f * (f32)((u32)(func_00102090() + 30) % 60) / 60.0f;
        t27_cellpos(&p, sq);
        d0.x = vu0Micro10(a);
        d0.y = 0.0f;
        d0.z = vu0Micro00(a);
        d0.w = 0.0f;
        p.x += 100.0f * d0.z;
        p.y = -50.0f;
        p.z += 100.0f * d0.x;
        p.w = 1.0f;
        o = D_005C5C30.a[0];
        vu0CopyVector(&o->pos, &p);
        T27_DIE_STOP(o);
        t27_cellpos(&p, sq);
        d1.x = vu0Micro00(a);
        d1.y = 0.0f;
        d1.z = vu0Micro10(a);
        d1.w = 0.0f;
        p.x += 100.0f * d1.z;
        p.y = -50.0f;
        p.z += 100.0f * d1.x;
        p.w = 1.0f;
        o = D_005C5C30.a[1];
        vu0CopyVector(&o->pos, &p);
        T27_DIE_STOP(o);
        ang.x = a;
        ang.y = 0.0f;
        ang.z = b;
        ang.w = 0.0f;
        o = D_005C5C30.a[0];
        vu0CopyVector(&o->f1C0, &ang);
        T27_DIE_NOSPIN(o);
        o = D_005C5C30.a[1];
        vu0CopyVector(&o->f1C0, &ang);
        T27_DIE_NOSPIN(o);
        if ((func_00102090() & 3) == 0) {
            func_00244890(3, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        {
            T27Ps *ps = &D_005C1310;
            QVec *eye = &ps->eye;
            QVec *at = &ps->at;
            QVec *pd = &diff;
            vu0SubVector(pd, at, eye);
        }
        if (!(3600.0f < vu0Distance2(&diff, (void *)0x700000C0))) {
            near = 1;
        } else {
            near = 0;
        }
        if (near) {
            if (k) {
                trig = 0;
                if (D_005BE128[0] > 0) {
                    D_005BE128[0]--;
                    if (D_005BE128[0] == 0) {
                        trig |= 0x40;
                    }
                }
            }
            if (trig & 0x40) {
                func_002E7280(0, 0x54, NULL);
                if (D_005C5C30.a[1]->f1D4) {
                    func_002E7280(1, 0x54, NULL);
                }
                func_00244890(0x203, 0, 0x2CDC, 0x2CDC, 0x1000);
                d0.x *= -80.0f;
                d0.y = -50.0f - (f32)t27_roll(30);
                d0.z *= 80.0f;
                o = D_005C5C30.a[0];
                vu0AddVector(&o->f180, &o->f180, &d0);
                o->f1D0 = 1;
                d1.x *= -80.0f;
                d1.y = -50.0f - (f32)t27_roll(30);
                d1.z *= 80.0f;
                o = D_005C5C30.a[1];
                vu0AddVector(&o->f180, &o->f180, &d1);
                o->f1D0 = 1;
                d0.x = 0.1f * (f32)t27_roll(10);
                d0.y = 0.1f * (f32)t27_roll(10);
                d0.z = 0.1f * (f32)t27_roll(10);
                o = D_005C5C30.a[0];
                vu0AddVector(&o->f190, &o->f190, &d0);
                d1.x = 0.1f * (f32)t27_roll(10);
                d1.y = 0.1f * (f32)t27_roll(10);
                d1.z = 0.1f * (f32)t27_roll(10);
                o = D_005C5C30.a[1];
                vu0AddVector(&o->f190, &o->f190, &d1);
                D_005BE12C[0]++;
            }
        }
        break;
    case 2:
        if (D_005C5C30.a[0]->f1D0 == 0 && D_005C5C30.a[1]->f1D0 == 0) {
            t27_look(sq);
            t27_cellpos(&p0, sq);
            p0.x += 100.0f;
            p0.y -= 100.0f;
            o = D_005C5C30.a[0];
            vu0CopyVector(&o->pos, &p0);
            T27_DIE_STOP(o);
            t27_look(sq);
            t27_cellpos(&p1, sq);
            p1.x -= 100.0f;
            p1.y -= 100.0f;
            o = D_005C5C30.a[1];
            vu0CopyVector(&o->pos, &p1);
            T27_DIE_STOP(o);
            D_005C181A[0] = func_002E6F10(0);
            D_005C181B[0] = func_002E6F10(1);
            D_005BE12C[0]++;
        }
        break;
    }
    if (D_005BE12C[0] >= 3) {
        D_005BE12C[0] = 0;
        return 1;
    }
    return 0;
}

/* a player record seen from 0x2E48 with the squares it walked (SgPl.pad16, 0x2E66 + 0x30 * j):
   twelve squares, 0x50 = empty */
typedef struct {
    u8 pad[0x1E];
    u8 path[12];        /* 0x1E */
    u8 pad2A[6];
} T27Walk;
typedef struct {
    u8 pad[0x2E48];
    T27Walk pl[4];      /* 0x2E48 */
} T27WGame;
#define T27_WG ((T27WGame *)D_005BE140)
extern char *D_00396488[];          /* .rodata message pointer (= D_00396420[26]) */
void func_002E7080(int i, int n);           /* ModelSugo6.c */

/* the pad trig of player j with an int index (t27_trig has a u8 one) */
static inline int t27_trigi(int j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return padn_trig(T27_GAME->pl[j].f04);
}
/* the game block offset by player j: his record is pl[0] of it */
static inline u8 *t27_gb(int j) {
    return D_005BE140 + (u32)j * 0x30;
}
/* the auto-repeat buttons of player j read through t27_gb */
static inline int t27_repg(T27Game *g, int j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return padn_rep(g->pl[0].f04);
}
/* square i of player j's path, 0xA0 past its end; the clear of one (step 2's loops) */
static inline int t27_pathd(int j, u32 i) {
    if (i < 12) {
        return T27_WG->pl[j].path[i];
    }
    return 0xA0;
}
static inline void t27_pathclr(T27E j, u32 i) {
    T27_WG->pl[j].path[i] = 0x50;
}
/* the same through the record as a pointer (step 1): read and write of square n */
static inline T27Walk *t27_walke(T27E j) {
    return &T27_WG->pl[j];
}
static inline int t27_pg(int j, int n) {
    return (u32)n < 12 ? t27_walke(j)->path[n] : 0xA0;
}
static inline void t27_ps(int j, int n, int v) {
    t27_walke(j)->path[n] = v;
}
/* the human-player bit of a flag byte, and player j's pad buttons through it (func_0027DF30):
   the record goes through t27_gb, the held buttons' pad index through the plain member view */
static inline u8 t27_hum(SgBits *f) {
    return f->b1;
}
static inline int t27_trigh(int j) {
    if (!t27_hum(&((T27Game *)t27_gb(j))->pl[0].f2C)) {
        return 0;
    }
    return padn_trig(((T27Game *)t27_gb(j))->pl[0].f04);
}
static inline int t27_btnh(int j) {
    if (!t27_hum(&((T27Game *)t27_gb(j))->pl[0].f2C)) {
        return 0;
    }
    return t27_padbtn(T27_GAME->pl[j].f04);
}
/* the square the camera follows, read once (an inline's local is numbered after the caller's) */
static inline int t27_camsq(T27Ps *ps) {
    int sq = ps->f260;
    return sq;
}
static inline int t27_int(int x) {
    return x;
}
/* one step of the player's walk: the pad picks the next square of the path (or takes the last one
   back), then the camera and the two step counters are put at the square; 1 = the walk is over */
//@ func_0027DF30 0x27df30
static int func_0027DF30(int j) {
    int trig = t27_trigh(j);
    int btn = t27_btnh(j);
    int list[8];
    QVec q;
    int tbl[8][2] = {
        {0x1000, 0x1000}, {0x2000, 0x1000}, {0x2000, 0x2000}, {0x2000, 0x4000},
        {0x4000, 0x4000}, {0x8000, 0x4000}, {0x8000, 0x8000}, {0x8000, 0x1000},
    };
    QVec c;
    QVec p0;
    QVec p1;
    T27ObjA *o;
    int sq;
    int i;
    int k;
    int n;
    if (D_005BE128[0] > 0) {
        D_005BE128[0]--;
        if (D_005BE128[0] == 0) {
            t27_cellpos(&c, T27_GAME->pl[j].f17);
            vu0CopyVector(&D_005C1550, &c);
        }
        return 0;
    }
    if (D_005BE12A[0] == 0) {
        D_005C1815[0].b4 = 1;
        D_005C1815[0].b3 = 1;
        func_00120C98(D_005C1610, D_00396488[0]);
        return 1;
    }
    sq = t27_camsq(&D_005C1310);
    if (sq == (D_005C127A.size == 1 ? (int)T27_HT->h[T27_GAME->pl[j].f15].big
                                    : (int)T27_HT->h[T27_GAME->pl[j].f15].small)
        && (((T27Game *)t27_gb(j))->pl[0].f2C.b4 ? 1 : 0)
        && (((T27Game *)t27_gb(j))->pl[0].f2C.b5 ? 1 : 0)
        && (((T27Game *)t27_gb(j))->pl[0].f2C.b6 ? 1 : 0)) {
        D_005C1815[0].b4 = 1;
        D_005C1815[0].b3 = 1;
        func_00120C98(D_005C1610, D_00396488[0]);
        return 1;
    }
    func_00288190(sq, list, 0x50, 1);
    k = ((T27Game *)t27_gb(j))->pl[0].f18;
    for (i = 0; i < 8; i++) {
        if (list[i] == t27_int(k) && D_005BE12B[0] == D_005BE12A[0]) {
            list[i] = 0x50;
        }
    }
    if (func_00299650()) {
        return 0;
    }
    t27_cellpos(&q, sq);
    func_0029A280(&q, list);
    for (i = 0; i < 8; i++) {
        if ((trig & tbl[i][0]) && (btn & tbl[i][1]) && list[i] != 0x50) {
            if (list[i] != t27_pg(j, D_005BE12A[0])) {
                func_00244890(3, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE12A[0]--;
                t27_ps(j, D_005BE12A[0], sq);
            } else {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                t27_ps(j, D_005BE12A[0], 0x50);
                D_005BE12A[0]++;
            }
            if (list[i] < 0x50) {
                D_005C1570[0] = list[i];
            }
            break;
        }
    }
    k = D_005C1570[0];
    t27_look(k);
    t27_cellpos(&p0, k);
    p0.x += 100.0f;
    p0.y -= 100.0f;
    o = D_005C5C30.a[0];
    vu0CopyVector(&o->pos, &p0);
    o->f180.x = 0.0f;
    o->f180.y = 0.0f;
    o->f180.z = 0.0f;
    o->f180.w = 0.0f;
    o->f1D0 = 0;
    k = D_005C1570[0];
    t27_look(k);
    t27_cellpos(&p1, k);
    p1.x -= 100.0f;
    p1.y -= 100.0f;
    o = D_005C5C30.a[1];
    vu0CopyVector(&o->pos, &p1);
    o->f180.x = 0.0f;
    o->f180.y = 0.0f;
    o->f180.z = 0.0f;
    o->f180.w = 0.0f;
    o->f1D0 = 0;
    if (D_005C181B[0] == 0) {
        if (D_005BE12A[0] == 0) {
            D_005C5C30.a[0]->f1D4 = 0;
        } else {
            D_005C5C30.a[0]->f1D4 = 1;
            func_002E7080(0, D_005BE12A[0]);
        }
    } else if (D_005BE12A[0] == 0) {
        D_005C5C30.a[0]->f1D4 = 0;
        D_005C5C30.a[1]->f1D4 = 0;
    } else if (D_005BE12A[0] <= D_005C181B[0]) {
        D_005C5C30.a[0]->f1D4 = 0;
        D_005C5C30.a[1]->f1D4 = 1;
        func_002E7080(1, D_005BE12A[0]);
    } else {
        D_005C5C30.a[0]->f1D4 = 1;
        D_005C5C30.a[1]->f1D4 = 1;
        n = D_005BE12A[0] - D_005C181B[0];
        func_002E7080(0, n <= 0 ? 1 : n);
        func_002E7080(1, D_005C181B[0]);
    }
    return 0;
}

/* the "go back" box of the board game - waits for the player's move, asks yes / no, and takes
   back the last square of the walked path or ends the move on it */
//@ func_0027EBA0 0x27eba0
static int func_0027EBA0(int j) {
    QVec b1;
    QVec b2;
    QVec c;
    QVec a1;
    QVec a2;
    int i;
    int k;
    int trig = t27_trigi(j);
    int rep = t27_repg((T27Game *)t27_gb(j), j);
    switch (D_005BE12C[0]) {
    case 0:
        if (func_0027DF30(j)) {
            func_002E8770();
            D_005BE12C[0]++;
        }
        break;
    case 1:
        if (trig & 0x40) {
            D_005C1815[0].b3 = 0;
            if (!D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                {
                    T27ObjA *o;
                    k = t27_pg(j, D_005BE12A[0]);
                    if (k < 0x50) {
                        D_005C1570[0] = k;
                    }
                    t27_ps(j, D_005BE12A[0], 0x50);
                    D_005BE12A[0]++;
                    k = D_005C1570[0];
                    a1.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
                    a1.y = 0.0f;
                    a1.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
                    a1.w = 1.0f;
                    vu0CopyVector(&D_005C1550, &a1);
                    b1.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
                    b1.y = 0.0f;
                    b1.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
                    b1.w = 1.0f;
                    b1.x += 100.0f;
                    b1.y -= 100.0f;
                    o = D_005C5C30.a[0];
                    vu0CopyVector(&o->pos, &b1);
                    o->f180.x = 0.0f;
                    o->f180.y = 0.0f;
                    o->f180.z = 0.0f;
                    o->f180.w = 0.0f;
                    o->f1D0 = 0;
                    D_005BE12C[0] = 0;
                }
            } else {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE128[0] = 6;
                D_005BE12C[0]++;
            }
        } else if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005C1815[0].b3 = 0;
            {
                T27ObjA *o;
                k = t27_pg(j, D_005BE12A[0]);
                if (k < 0x50) {
                    D_005C1570[0] = k;
                }
                t27_ps(j, D_005BE12A[0], 0x50);
                D_005BE12A[0]++;
                k = D_005C1570[0];
                a2.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
                a2.y = 0.0f;
                a2.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
                a2.w = 1.0f;
                vu0CopyVector(&D_005C1550, &a2);
                b2.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
                b2.y = 0.0f;
                b2.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
                b2.w = 1.0f;
                b2.x += 100.0f;
                b2.y -= 100.0f;
                o = D_005C5C30.a[0];
                vu0CopyVector(&o->pos, &b2);
                o->f180.x = 0.0f;
                o->f180.y = 0.0f;
                o->f180.z = 0.0f;
                o->f180.w = 0.0f;
                o->f1D0 = 0;
                D_005BE12C[0] = 0;
            }
        } else if (trig & 0x8000) {
            if (!D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 1;
        } else if (trig & 0x2000) {
            if (D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 0;
        }
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                for (i = 11; i >= 0; i--) {
                    if (t27_pathd(j, i) != 0x50) {
                        break;
                    }
                }
                if (i < 0 && D_005C1570[0] == T27_GAME->pl[j].f17) {
                    D_005BE12C[0] = 10;
                }
            }
        } else {
            for (i = 11; i >= 0; i--) {
                k = t27_pathd(j, i);
                if (k != 0x50) {
                    t27_pathclr(j, i);
                    break;
                }
            }
            if (k == 0x50) {
                k = D_005C1570[0];
            }
            func_00244890(3, 0, 0x2CDC, 0x2CDC, 0x1000);
            ((T27Game *)t27_gb(j))->pl[0].f18 = ((T27Game *)t27_gb(j))->pl[0].f17;
            ((T27Game *)t27_gb(j))->pl[0].f17 = k;
            {
                int z = *(u8 *)(D_005BE140 + 0x313F);   /* D_005C127A.size */
                int m = ((T27Game *)t27_gb(j))->pl[0].f17;
                c.x = 330.0f * t27_cells(z, m)->x;
                c.y = 0.0f;
                c.z = 330.0f * t27_cellsu(z, m)->z;
            }
            c.w = 1.0f;
            vu0CopyVector(&D_005C1550, &c);
            D_005BE128[0] = 6;
            if (func_002890D0(k, j, 1)) {
                if (SG_GAME->pl[(T27E)j].f24.b4 && SG_GAME->pl[(T27E)j].f24.b5 && SG_GAME->pl[(T27E)j].f24.b6) {
                    if (k != (D_005C127A.size == 1 ? (int)T27_HT->h[T27_GAME->pl[(T27E)j].f15].big
                                                   : (int)T27_HT->h[T27_GAME->pl[(T27E)j].f15].small)) {
                        func_002879C0(3, 1, j);
                    }
                }
            }
        }
        break;
    }
    if (D_005BE12C[0] >= 10) {
        D_005C5C30.a[0]->f1D4 = 0;
        D_005C5C30.a[1]->f1D4 = 0;
        D_005BE12C[0] = 0;
        return 1;
    }
    return 0;
}

//@ func_0027F780 0x27f780
static int func_0027F780(int sq, int j, int a2) {
    char fmt[0x100];
    u8 buf[0x100];
    int trig = t27_trig(T27_CUR);
    switch (D_005BE12C[0]) {
    case 0:
        t27_b43(1);
        func_00120C98(fmt, D_003964B0[0]);
        func_00120820(buf, fmt, T27_GAME->sq[sq].f0);
        func_00120C98(D_005C1610, buf);
        D_005BE12C[0]++;
        D_005BE128[0] = 0x78;
        break;
    case 1:
        if (a2) {
            trig = 0;
            if (D_005BE128[0] > 0) {
                D_005BE128[0]--;
                if (D_005BE128[0] == 60 && !func_0033CF50(j, sq)) {
                    D_005C1815[0].b4 = 0;
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
                if (D_005BE128[0] == 0) {
                    trig |= 0x40;
                }
            }
        }
        if (trig & 0x8000) {
            if (!D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 1;
        } else if (trig & 0x2000) {
            if (D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 0;
        } else if (trig & 0x40) {
            if (!D_005C1815[0].b4) {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE12C[0] = 3;
            } else {
                int m;
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_00289350(sq, j, 1);
                m = T27_GAME->pl[j].f00 - T27_GAME->sq[sq].f0;
                T27_GAME->pl[j].f00 = T27_MAX(T27_MIN(m, 99999), -99999);
                D_005BE128[0] = 60;
                D_005BE12C[0]++;
            }
            D_005C1815[0].b3 = 0;
        } else if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE12C[0] = 3;
            D_005C1815[0].b3 = 0;
        }
        break;
    case 2:
        {
            u8 n = D_005BE128[0] > 1 ? 1 : D_005BE128[0];
            D_005BE128[0] -= n;
        }
        if (D_005BE128[0] == 0) {
            D_005BE12C[0]++;
        }
        break;
    }
    if (D_005BE12C[0] >= 3) {
        D_005BE12C[0] = 0;
        return 1;
    }
    return 0;
}


/* buying a square: step 0 moves the camera to the square func_0033D4B0(j) picks and offers it
   if j owns it and it is not j's home (kinds 1 and 2), else plays the "no" sound; step 1 is the
   yes / no box (b4); yes adds the price to j's money (clamped), lowers the price by 0.8 per level
   (f3) and leaves the square in *out. Batch 245 (11 runs): t27_cells / t27_cellsu as in
   tu_00329680.c, the square through the cast view T27SqAt (s * 6 in the register, 0x2F08 in the
   displacement, kept over the store to the player record), the int counter against a u32 bound
   (the loop stays rolled, guide: signedness conversion) and the price written through a pointer
   local */
//@ func_0027FCE0 0x27fce0
int func_0027FCE0(int j, int *out, int a2)
{
    int trig = t27_trig(T27_CUR);
    switch (D_005BE12C[0]) {
    case 0:
        if (a2) {
            QVec v;
            int k;
            trig = 0;
            k = func_0033D4B0(j);
            if (k < 0x50) {
                D_005C1570[0] = k;
            }
            k = D_005C1570[0];
            v.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
            v.y = 0.0f;
            v.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
            v.w = 1.0f;
            vu0CopyVector(&D_005C1550, &v);
            trig |= 0x40;
            D_005BE128[0] = 0xB4;
        }
        if (trig & 0x40) {
            if (j == T27_GAME->sq[D_005C1570[0]].f2) {
                if (D_005C1570[0] != (D_005C127A.size == 1 ? (int)T27_HT->h[T27_GAME->pl[j].f15].big
                                                          : (int)T27_HT->h[T27_GAME->pl[j].f15].small)
                    && (t27_cells(D_005C127A.size, D_005C1570[0])->kind == 1 || t27_cellsu(D_005C127A.size, D_005C1570[0])->kind == 2)) {
                    func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_005C1815[0].b4 = 1;
                    D_005C1815[0].b3 = 1;
                    func_00120C98(D_005C1610, D_0039648C[0]);
                    func_002E8770();
                    D_005BE12C[0]++;
                } else {
                    func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            } else {
                func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else {
            func_0027C110(0);
        }
        break;
    case 1:
        if (a2) {
            trig = 0;
            if (D_005BE128[0] > 0) {
                D_005BE128[0]--;
                if (D_005BE128[0] == 0) {
                    trig |= 0x40;
                }
            }
        }
        if (trig & 0x8000) {
            if (!D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 1;
        } else if (trig & 0x2000) {
            if (D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 0;
        } else if (trig & 0x40) {
            if (!D_005C1815[0].b4) {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE12C[0]--;
                D_005C1815[0].b3 = 0;
            } else {
                int s;
                int m;
                f32 f;
                int i;
                T27Pl *pl;
                T27SqAt *q2;
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                s = D_005C1570[0];
                q2 = (T27SqAt *)((T27Sq *)D_005BE140 + s);
                pl = &T27_GAME->pl[j];
                m = q2->f0 + pl->f00;
                pl->f00 = T27_MAX(T27_MIN(m, 99999), -99999);
                f = 1.0f;
                for (i = 0; i < (u32)q2->f3; i++) {
                    f *= 0.8f;
                }
                {
                    s16 *pv = &q2->f0;      /* (through a pointer: the store's address in a register) */
                    *pv = (u32)(f * (u32)*pv);
                }
                func_00289350(s, 4, 0);
                D_005C1815[0].b3 = 0;
                if (out != NULL) {
                    *out = s;
                }
                D_005BE12C[0]++;
            }
        } else if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE12C[0]--;
            D_005C1815[0].b3 = 0;
        }
        break;
    }
    if (D_005BE12C[0] >= 2) {
        D_005BE12C[0] = 0;
        return 1;
    }
    return 0;
}

/* the squares marked by the path search go up one after the other: step 0 checks the owner (skipped
   with a3) and marks the squares (func_00288B30, 0 = none), step 1 takes the next marked square of
   the list at 0x30EA (0x50 ends it), clears its mark, moves the camera there and raises its level
   (func_00288DB0; with a3 only its price, by 1.2), step 2 waits. Returns 1 at the end, the number of
   steps in *out. The board size is read through the board block, so that it stays below the store
   of the mark */
//@ func_00280520 0x280520
int func_00280520(int sq, int j, int *out, int a3) {
    QVec v;
    u32 i;
    int r;
    u32 n = D_005C127A.size == 1 ? 0x50 : 0x39;
    switch (D_005BE12C[0]) {
    case 0:
        if (a3 == 0 && j != T27_GAME->sq[sq].f2) {
            D_005BE12C[0] = 3;
            break;
        }
        func_00288B80();
        if (!(r = func_00288B30(j, sq))) {
            D_005BE12C[0] = 3;
            break;
        }
        func_00288060(7, 1);
        if (r >= 4) {
            func_002879C0(5, 1, j);
        }
        D_005BE12C[0]++;
        break;
    case 1:
        for (i = 0; i < n; i++) {
            int k = ((u8 *)T27_GAME)[i + 0x30EA];
            SgBits *f;
            int z;
            if (k == 0x50) {
                D_005BE12C[0] = 3;
                break;
            }
            f = &T27_GAME->sq[k].f4;
            if (f->b0) {
                f->b0 = 0;
                z = *(u8 *)(D_005BE140 + 0x313F);   /* D_005C127A.size */
                v.x = 330.0f * t27_cells(z, k)->x;
                v.y = 0.0f;
                v.z = 330.0f * t27_cellsu(z, k)->z;
                v.w = 1.0f;
                vu0CopyVector(&D_005C1550, &v);
                if (a3) {
                    s16 *pp = &T27_GAME->sq[k].f0;
                    *pp = (u32)(1.2f * (u32)*pp);
                    func_002E7B50(k, 0xAA, 0);
                    func_00244890(6, 0, 0x2CDC, 0x2CDC, 0x1000);
                } else {
                    func_00288DB0(k, j);
                }
                D_005BE128[0] = 60;
                D_005BE12C[0]++;
                break;
            }
        }
        if (n <= i) {
            D_005BE12C[0] = 3;
        }
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005BE12C[0] = 1;
            }
        }
        break;
    }
    if (D_005BE12C[0] >= 3) {
        D_005BE12C[0] = 0;
        if (out) {
            *out = r;
        }
        return 1;
    }
    return 0;
}

/* func_00280520 the other way: the marked squares go down (func_00288F40; with a2 only the price, by
   0.8) */
//@ func_00280960 0x280960
int func_00280960(int sq, int j, int a2) {
    QVec v;
    u32 i;
    u32 n = D_005C127A.size == 1 ? 0x50 : 0x39;
    switch (D_005BE12C[0]) {
    case 0:
        if (a2 == 0 && j == T27_GAME->sq[sq].f2) {
            D_005BE12C[0] = 3;
            break;
        }
        func_00288B80();
        if (!func_00288B30(j, sq)) {
            D_005BE12C[0] = 3;
            break;
        }
        D_005BE12C[0]++;
        break;
    case 1:
        for (i = 0; i < n; i++) {
            int k = ((u8 *)T27_GAME)[i + 0x30EA];
            SgBits *f;
            int z;
            if (k == 0x50) {
                D_005BE12C[0] = 3;
                break;
            }
            f = &T27_GAME->sq[k].f4;
            if (f->b0) {
                f->b0 = 0;
                z = *(u8 *)(D_005BE140 + 0x313F);   /* D_005C127A.size */
                v.x = 330.0f * t27_cells(z, k)->x;
                v.y = 0.0f;
                v.z = 330.0f * t27_cellsu(z, k)->z;
                v.w = 1.0f;
                vu0CopyVector(&D_005C1550, &v);
                if (a2) {
                    s16 *pp = &T27_GAME->sq[k].f0;
                    *pp = (u32)(0.8f * (u32)*pp);
                    func_002E7B50(k, 0xB9, 0);
                    func_00244890(0x231, 0, 0x2CDC, 0x2CDC, 0x1000);
                } else {
                    func_00288F40(k, j);
                }
                D_005BE128[0] = 60;
                D_005BE12C[0]++;
                break;
            }
        }
        if (n <= i) {
            D_005BE12C[0] = 3;
        }
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005BE12C[0] = 1;
            }
        }
        break;
    }
    if (D_005BE12C[0] >= 3) {
        D_005BE12C[0] = 0;
        return 1;
    }
    return 0;
}

/* Matched with an optimizer pragma (batch 139, tools/pragma_variants.py): without it the
   else arm of the home-square load ends without the original's `nop` (97.9%; ModelSugo6.c's
   sibling func_002E72F0 is under the same pragma). It may stand for a source spelling
   nobody has found. */
#pragma push
#pragma opt_rebuildconditionals off
//@ func_00280D60 0x280d60
u8 func_00280D60(int sq, int j) {
    int f = D_005C127A.size;
    int k;
    int h;
    const u8 *e;
    u8 o;
    u8 r;
    for (k = 0; k < 4; k++) {
        if (f == 1) {
            h = D_0038C9F0[SG_GAME->pl[k].fD * 3 + 0x77E];
        } else {
            h = D_0038C9F0[SG_GAME->pl[k].fD * 3 + 0x77F];
        }
        if (sq == h) {
            if (k == j) {
                if (SG_GAME->pl[j].f24.b4 && SG_GAME->pl[j].f24.b5 && SG_GAME->pl[j].f24.b6) {
                    return 0;
                }
                return 8;
            }
            if (SG_GAME->pl[k].f14 == 1) {
                return 9;
            }
            D_005BE12F[0] = k;
            return 1;
        }
    }
    r = 9;
    if (f == 1) {
        e = D_0038C9F0 + sq * 14;
    } else {
        e = D_0038C9F0 + sq * 14 + 0x460;
    }
    switch (e[6]) {
    case 0:
        break;
    case 1:
        o = T27_GAME->sq[sq].f2;
        if (o == 4) {
            r = 2;
        } else if (j != o) {
            D_005BE12F[0] = o;
            r = 3;
        } else {
            r = 8;
        }
        break;
    case 2:
        o = T27_GAME->sq[sq].f2;
        if (o == 4) {
            r = 4;
        } else if (j != o) {
            D_005BE12F[0] = o;
            r = 5;
        } else {
            r = 8;
        }
        break;
    case 3:
        r = 6;
        break;
    case 4:
        r = 7;
        break;
    }
    return r;
}
#pragma pop

//@ func_00280FB0 0x280fb0
static int func_00280FB0(int sq, int j) {
    switch (D_005BE130[0]) {
    case 0: {
        u8 *p = &T27_GAME->pl[j].f16;
        int n = *p + 1;
        int a;
        if (n > 0x31) {
            n = 0x31;
        }
        *p = n;
        a = func_00289780(j);
        D_005C1810[0] = func_002896A0(j);
        D_005C1812[0] = a;
        D_005C1815[0].b1 = 1;
        D_005BE130[0]++;
        D_005BE128[0] = 0xB4;
        break;
    }
    case 1:
        if (SG_GAME->pl[j].f24.b1) {
            if (t27_trigw(j) & 0x40) {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005C1815[0].b1 = 0;
                D_005BE130[0]++;
            }
        } else if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b1 = 0;
                D_005BE130[0]++;
            }
        }
        break;
    case 2: {
        int m = func_002896A0(j);
        m += func_00289780(j);
        m += T27_GAME->pl[j].f00;
        T27_GAME->pl[j].f00 = T27_MAX(T27_MIN(m, 99999), -99999);
        func_00289270(j);
        D_005BE130[0]++;
        break;
    }
    case 3: {
        int c = T27_GAME->pl[j].f15;
        u8 n = (*(GameState *)&D_004DEAB0).chara[c].f28 + 1;   /* cast view: 0x28 stays in the displacement */
        if (n < 0x31) {
            func_0019F230(c, n, 0);
            func_002E7B50(sq, 0x25, 0);
            func_00244890(7, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        func_002879C0(2, 1, j);
        D_005BE130[0]++;
        break;
    }
    case 4: {
        int i;
        T27_GAME->pl[j].f18 = 0x50;
        T27_GAME->pl[j].f17 = sq;
        for (i = 0; i < 3; i++) {
            func_00289490(j, i);
        }
        D_005BE130[0]++;
        break;
    }
    }
    if (D_005BE130[0] >= 5) {
        return 8;
    }
    return 7;
}


/* the message box on / off (bit b5 of D_005C1815) */
static inline void t27_b5(int on) {
    D_005C1815[0].b5 = on;
}
/* half the price of square s; player j pays it to player o */
#define T27_HALF(s) ((u32)T27_GAME->sq[s].f0 >> 1)
#define T27_PAY(j, o, s)                                                    \
    T27_GAME->pl[j].f00 = T27_CLAMP(T27_MONEY(j) - (int)T27_HALF(s));       \
    T27_GAME->pl[o].f00 = T27_CLAMP((int)T27_HALF(s) + T27_MONEY(o))

/* player j stands on the square sq of player a2: he pays half its price (steps 1 and 2); with
   money below 0 he sells a square (steps 4 to 7) and is checked again, or is out of the game when
   he has none left. Returns the state D_005BE122 when it is below 13, else 8 = done, 7 = running */
//@ func_00281420 0x281420
static int func_00281420(int sq, int j, int a2) {
    int out;
    int x;
    int y;
    char fmt[0x100];
    u8 buf[0x100];
    char name[0x80];
    u32 half;
    u8 st;
    switch (D_005BE130[0]) {
    case 0:
        func_00288060(3, 1);
        D_005BE130[0]++;
        break;
    case 1:
        func_00120C98(fmt, D_003964A8[0]);
        half = T27_HALF(sq);
        func_00120820(buf, fmt, half, func_0019D0B0(name, T27_GAME->pl[a2].f15));
        func_00120C98(D_005C1610, buf);
        t27_b5(1);
        D_005BE128[0] = 0xB4;
        D_005BE130[0]++;
        break;
    case 2:
        if (T27_GAME->pl[j].f2C.b1) {
            if (t27_trigw(j) & 0x40) {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE128[0] = 0;
                t27_b5(0);
                T27_PAY(j, a2, sq);
                D_005BE130[0]++;
            }
        } else if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                t27_b5(0);
                T27_PAY(j, a2, sq);
                D_005BE130[0]++;
            }
        }
        break;
    case 3:
        if (T27_MONEY(j) >= 0) {
            QVec v;
            v.x = 0.0f;
            v.y = -150.0f;
            v.z = 0.0f;
            v.w = 0.0f;
            func_002E8010(j, 0xED, &v);
            func_00244890(0xD, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE130[0] = 10;
        } else if (func_002898A0(j) > 0) {
            func_00120C98(fmt, D_003964AC[0]);
            func_00120820(buf, fmt, -T27_MONEY(j));
            func_00120C98(D_005C1610, buf);
            t27_b5(1);
            D_005BE128[0] = 0xB4;
            D_005BE130[0]++;
        } else {
            int s;
            SG_GAME->pl[j].f14 = 1;
            D_005C5C30.b[SG_GAME->pl[j].f22]->f290 = 0;
            s = D_005C127A.size == 1 ? (int)T27_HT->h[T27_GAME->pl[j].f15].big
                                     : (int)T27_HT->h[T27_GAME->pl[j].f15].small;
            func_002E72F0(s, &x, &y);
            func_002E7A60(s, x, y);
            D_005BE122[0] = 10;
            D_005BE130[0] = 10;
        }
        break;
    case 4:
        if (T27_GAME->pl[j].f2C.b1) {
            if (t27_trigw(j) & 0x40) {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE128[0] = 0;
                t27_b5(0);
                D_005BE130[0]++;
            }
        } else if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                t27_b5(0);
                D_005BE130[0]++;
            }
        }
        break;
    case 5:
        if (func_0027FCE0(j, &out, !T27_GAME->pl[j].f2C.b1)) {
            D_005BE128[0] = 60;
            D_005BE12D[0] = out;
            D_005BE130[0]++;
        }
        break;
    case 6:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005BE130[0]++;
            }
        }
        break;
    case 7:
        if (func_00280960(D_005BE12D[0], j, 0)) {
            if (T27_GAME->pl[j].f17 < 0x50) {
                D_005C1570[0] = T27_GAME->pl[j].f17;
            }
            t27_look(T27_GAME->pl[(T27E)j].f17);    /* enum index: the record's address again */
            D_005BE130[0] = 3;
        }
        break;
    }
    st = D_005BE122[0];
    if (st < 13) {
        D_005BE130[0] = 0;
        D_005BE122[0] = 13;
        return st;
    }
    if (D_005BE130[0] >= 10) {
        return 8;
    }
    return 7;
}

//@ func_00281E80 0x281e80
static int func_00281E80(int sq, int j) {
    int t;
    switch (D_005BE130[0]) {
    case 0:
        if (T27_GAME->pl[j].f00 >= T27_GAME->sq[sq].f0) {
            func_00288060(1, 1);
            D_005BE130[0]++;
        } else {
            D_005BE130[0] = 10;
        }
        break;
    case 1:
        if (func_0027F780(sq, j, !T27_GAME->pl[j].f2C.b1)) {
            D_005BE130[0]++;
        }
        break;
    case 2:
        if (func_00280520(sq, j, &t, 0)) {
            D_005BE130[0]++;
        }
        break;
    }
    if (D_005BE130[0] >= 3) {
        return 8;
    }
    return 7;
}

#define T27_MODE(k) D_005C1818[0] = D_005C1817[0]; D_005C1817[0] = k; func_00299BF0(k)
/* bit b0 of D_005C1815 (as t27_b43: the insert keeps the `andi` of the constant) */
static inline void t27_b0(int on) {
    D_005C1815[0].b0 = on;
}
/* the other bits of the message box (as t27_b5): b3 = the question is up, b4 = its answer is yes,
   b6 = the strip rolls; b1 of D_005C1816 = the second message */
static inline void t27_b3(int on) {
    D_005C1815[0].b3 = on;
}
static inline void t27_b4(int on) {
    D_005C1815[0].b4 = on;
}
static inline void t27_b6(int on) {
    D_005C1815[0].b6 = on;
}
static inline void t27_msg1(int on) {
    D_005C1816[0].b1 = on;
}
/* the strip of PartsSugo6.c has stopped */
static inline int t27_stopped(void) {
    if (D_005C1307[0] == 0 && D_005C1306[0] == 0) {
        return 1;
    }
    return 0;
}
#define T27_SND(id) func_00244890(id, 0, 0x2CDC, 0x2CDC, 0x1000)
/* a third of the price of square s; *money (player j's) pays it to player o */
#define T27_THIRD(s) ((u32)T27_GAME->sq[s].f0 / 3)
#define T27_PAY3(money, o, s)                                               \
    *(money) = T27_CLAMP(*(money) - (int)T27_THIRD(s));                     \
    T27_GAME->pl[o].f00 = T27_CLAMP((int)T27_THIRD(s) + T27_MONEY(o))

/* player j stands on the square sq of player a2: he pays a third of its price (steps 1 and 2); with
   money below 0 he sells squares or is out of the game (steps 3 to 7, as func_00281420). Then with
   an icon left he is asked if he fights for the square (steps 8 and 9; yes: he pays its price), the
   strip of battles rolls (10 to 12) and the battle is set up (13 and 14, two computer players: 15);
   with none left he may buy new icons for 500 each (steps 20 to 22). Returns as func_00281420 */
//@ func_00281FD0 0x281fd0
static int func_00281FD0(int sq, int j, int a2) {
    int out;
    int x;
    int y;
    char fmt[0x100];
    u8 buf[0x100];
    char name[0x80];
    u32 half;
    u8 st;
    int n;
    int btn = t27_trigw(T27_CUR);
    int *money = (int *)&T27_GAME->pl[j].f00;
    int cpu = !t27_human(j);
    switch (D_005BE130[0]) {
    case 0:
        func_00288060(4, 1);
        D_005BE130[0]++;
        break;
    case 1:
        func_00120C98(fmt, D_003964A8[0]);
        half = T27_THIRD(sq);
        func_00120820(buf, fmt, half, func_0019D0B0(name, T27_GAME->pl[a2].f15));
        func_00120C98(D_005C1610, buf);
        t27_b5(1);
        D_005BE128[0] = 0xB4;
        D_005BE130[0]++;
        break;
    case 2:
        if (T27_GAME->pl[j].f2C.b1) {
            if (t27_trigi(j) & 0x40) {
                T27_SND(1);
                D_005BE128[0] = 0;
                t27_b5(0);
                D_005BE130[0]++;
                T27_PAY3(money, a2, sq);
            }
        } else if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                t27_b5(0);
                D_005BE130[0]++;
                T27_PAY3(money, a2, sq);
            }
        }
        break;
    case 3:
        if (*money >= 0) {
            QVec v;
            if (*money / 2 <= T27_THIRD(sq)) {
                func_002879C0(4, 1, j);
            }
            D_005BE130[0] = 8;
            v.x = 0.0f;
            v.y = -150.0f;
            v.z = 0.0f;
            v.w = 0.0f;
            func_002E8010(j, 0xED, &v);
            T27_SND(0xD);
        } else if (func_002898A0(j) > 0) {
            func_00120C98(fmt, D_003964AC[0]);
            func_00120820(buf, fmt, -*money);
            func_00120C98(D_005C1610, buf);
            t27_b5(1);
            D_005BE128[0] = 0xB4;
            D_005BE130[0]++;
        } else {
            int s;
            SG_GAME->pl[j].f14 = 1;
            D_005C5C30.b[SG_GAME->pl[j].f22]->f290 = 0;
            s = D_005C127A.size == 1 ? (int)T27_HT->h[T27_GAME->pl[j].f15].big
                                     : (int)T27_HT->h[T27_GAME->pl[j].f15].small;
            func_002E72F0(s, &x, &y);
            func_002E7A60(s, x, y);
            D_005BE122[0] = 10;
            D_005BE130[0] = 0x1E;
        }
        break;
    case 4:
        if (T27_GAME->pl[j].f2C.b1) {
            if (t27_trigi(j) & 0x40) {
                T27_SND(1);
                D_005BE128[0] = 0;
                t27_b5(0);
                D_005BE130[0]++;
            }
        } else if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                t27_b5(0);
                D_005BE130[0]++;
            }
        }
        break;
    case 5:
        if (func_0027FCE0(j, &out, cpu)) {
            D_005BE12D[0] = out;
            D_005BE128[0] = 60;
            D_005BE130[0]++;
        }
        break;
    case 6:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005BE130[0]++;
            }
        }
        break;
    case 7:
        if (func_00280960(D_005BE12D[0], j, 0)) {
            {
                int s = T27_GAME->pl[(T27E)j].f17;
                if (s < 0x50) {
                    D_005C1570[0] = s;
                }
                t27_look((u32)s);
            }
            D_005BE130[0] = 3;
        }
        break;
    case 8:
        if (SG_GAME->pl[j].f15 == 0) {
            D_005BE130[0] = 0x14;
        } else if (T27_GAME->sq[sq].f0 >= (u32)*money) {
            D_005BE130[0] = 0x1E;
        } else {
            ((SgBits *)((u8 *)&D_005C1310 + 0x505))->b4 = 1; /* = D_005C1815, from the work block: stays apart */
            t27_b3(1);
            t27_b4(1);
            if (cpu) {
                D_005BE128[0] = 0x78;
            }
            func_00120C98(D_005C1610, D_003964B4[0]);
            D_005BE130[0]++;
        }
        break;
    case 9:
        if (cpu) {
            btn = 0;
            if (D_005BE128[0] > 0) {
                D_005BE128[0]--;
                if (D_005BE128[0] == 60 && !func_0033D100(j, sq, a2)) {
                    t27_b4(0);
                    T27_SND(0);
                }
                if (D_005BE128[0] == 0) {
                    btn |= 0x40;
                }
            }
        }
        if (btn & 0x8000) {
            if (!D_005C1815[0].b4) {
                T27_SND(0);
            }
            t27_b4(1);
        } else if (btn & 0x2000) {
            if (D_005C1815[0].b4) {
                T27_SND(0);
            }
            t27_b4(0);
        } else if (btn & 0x40) {
            if (!D_005C1815[0].b4) {
                T27_SND(2);
                D_005BE130[0] = 0x1E;
                t27_b3(0);
            } else {
                T27_SND(1);
                func_002E8010(j, 0xF, NULL);
                T27_SND(0x220);
                func_002879C0(6, 1, j);
                n = -T27_GAME->sq[sq].f0;
                *money = T27_CLAMP(n + *money);
                T27_GAME->pl[a2].f00 = T27_CLAMP(T27_GAME->sq[sq].f0 + T27_MONEY(a2));
                SG_GAME->pl[j].f15 = T27_MAX(SG_GAME->pl[j].f15, 1) - 1;
                t27_b3(0);
                if (!T27_GAME->pl[j].f2C.b1 && !T27_GAME->pl[a2].f2C.b1) {
                    D_005BE130[0] = 0xF;
                } else {
                    D_005BE130[0]++;
                    if (cpu) {
                        D_005BE128[0] = 0xB4;
                    }
                }
            }
        }
        break;
    case 10:
        t27_b6(1);
        func_00296290();
        if (cpu) {
            btn = 0;
            if (D_005BE128[0] > 0) {
                D_005BE128[0]--;
                if (D_005BE128[0] == 0) {
                    btn |= 0x40;
                }
            }
        }
        if (btn & 0x40) {
            T27_SND(0xC);
            func_002962C0();
            D_005BE130[0]++;
        }
        break;
    case 11:
        if (t27_stopped()) {
            D_004E2DC8[0] = D_005C1305[0];
            D_005BE128[0] = 0xB4;
            D_005BE130[0]++;
        }
        break;
    case 12:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005BE133[0] = 0;
                t27_b6(0);
                t27_b0(0);
                D_005BE130[0]++;
            }
        }
        break;
    case 13:
        if (func_00337ED0(j, a2)) {
            D_005BE133[0] = 0;
            D_005BE130[0]++;
            t27_mode_req(9);
            t27_mode_step();
            func_001BF590(1, 6, 8);
        }
        break;
    case 14:
        if (func_00338910(j, a2)) {
            D_005BE133[0] = 0;
            D_005BE130[0] = 0x1E;
            t27_b0(1);
            T27_MODE(5);
        }
        break;
    case 15:
        if (func_00339300(j, a2)) {
            D_005BE133[0] = 0;
            D_005BE130[0] = 0x1E;
        }
        break;
    case 20:
        if (!func_0028A820(j, sq)) {
            D_005BE130[0] = 0x1E;
        } else {
            func_00120C98(fmt, D_00396BC8[0]);
            func_00120820(buf, fmt, func_0019D0B0(name, T27_GAME->pl[j].f15));
            func_00120C98(D_005C1610, buf);
            t27_msg1(1);
            D_005BE130[0]++;
        }
        break;
    case 21:
        if (btn & 0x40) {
            t27_msg1(0);
            func_00120C98(fmt, D_00396BCC[0]);
            func_00120820(buf, fmt, func_002892D0(j) * 500);
            func_00120C98(D_005C1610, buf);
            t27_b4(1);
            t27_b3(1);
            D_005BE130[0]++;
        }
        break;
    case 22:
        if (btn & 0x8000) {
            if (!D_005C1815[0].b4) {
                T27_SND(0);
            }
            t27_b4(1);
        } else if (btn & 0x2000) {
            if (D_005C1815[0].b4) {
                T27_SND(0);
            }
            t27_b4(0);
        } else if (btn & 0x40) {
            if (!D_005C1815[0].b4) {
                T27_SND(2);
                D_005BE130[0] = 0x1E;
                t27_b3(0);
            } else {
                n = -500 * func_002892D0(j);
                *money = T27_CLAMP(n + *money);
                func_00289270(j);
                T27_SND(1);
                t27_b3(0);
                D_005BE130[0] = 8;
            }
        }
        break;
    }
    st = D_005BE122[0];
    if (st < 13) {
        D_005BE130[0] = 0;
        D_005BE122[0] = 13;
        return st;
    }
    if (D_005BE130[0] >= 0x1E) {
        return 8;
    }
    return 7;
}

//@ func_002836D0 0x2836d0
static int func_002836D0(int sq, int j) {
    u8 n;
    switch (D_005BE130[0]) {
    case 0:
        func_00288060(2, 1);
        func_00289350(sq, j, 1);
        D_005BE128[0] = 60;
        D_005BE130[0]++;
        break;
    case 1:
        n = D_005BE128[0] > 1 ? 1 : D_005BE128[0];
        D_005BE128[0] -= n;
        if (D_005BE128[0] == 0) {
            D_005BE130[0]++;
        }
        break;
    case 2:
        if (func_00280520(sq, j, 0, 0)) {
            D_005BE130[0]++;
        }
        break;
    }
    if (D_005BE130[0] >= 3) {
        return 8;
    }
    return 7;
}

//@ func_00283810 0x283810
static int func_00283810(int sq, int j, int a2) {
    return func_00281FD0(sq, j, a2);
}

/* func_00283830 (batch 292 Part B, applied in batch 269 Part C): the b1 / b3 bit of D_005C1287
   cleared at the head of steps 3 and 0x18 is written as a byte offset of the board block it
   lies in, ((SgBits *)(D_005BE140 + 0x3147))->b1 = 0; (D_005C1287 = D_005BE140 + 0x3147) - the
   store and the money load T27_GAME->pl[j].f00 are then one object, so MWCC keeps the store
   above the load (idioms.md "A store (or load) of a separate label inside a big block"). */

/* a message step: the piece colour, message m, 3 s, the message box on */
#define T27_MSG1(m)                                                         \
    if (j >= 4) {                                                           \
        c = 4;                                                              \
    } else {                                                                \
        c = SG_GAME->pl[j].f23;                                             \
    }                                                                       \
    D_005C1814[0] = c;                                                      \
    func_00120C98(D_005C1610, (m)[0]);                                      \
    D_005C1815[0].b2 = 1;                                                   \
        D_005BE128[0] = 0xB4;                                                   \
        D_005BE130[0]++;
/* the next message after the timer */
#define T27_MSG2(m)                                                         \
    if (D_005BE128[0] > 0) {                                                \
        D_005BE128[0]--;                                                    \
        if (D_005BE128[0] == 0) {                                           \
            func_00120C98(D_005C1610, (m)[0]);                              \
            D_005BE128[0] = 0xB4;                                           \
            D_005BE130[0]++;                                                \
        }                                                                   \
    }
/* the end after the timer */
#define T27_MSGE()                                                          \
    if (D_005BE128[0] > 0) {                                                \
        D_005BE128[0]--;                                                    \
        if (D_005BE128[0] == 0) {                                           \
            D_005C1815[0].b5 = 0;                                           \
                        D_005BE130[0] = 0x1E;                                                           \
        }                                                                   \
    }
#define T27_EV(a, b) D_005C1287[0].a = 1; D_005C1289[0] = j; D_005C1287[0].b = 1;

//@ func_00283830 0x283830
static int func_00283830(int sq, int j) {
    char fmt[0x100];
        u8 buf[0x100];
        char name[0x40];
    int c;
    int s;
    switch (D_005BE130[0]) {
    case 0:
        T27_GAME->pl[j].f18 = 0x50;
        T27_GAME->pl[j].f17 = sq;
        if (func_0028A960(j)) {
            T27_EV(b4, b1)
            func_00244890(0x219, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE130[0] = 1;
        } else if (func_0028AAB0(j)) {
            T27_EV(b5, b2)
            func_00244890(0x219, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE130[0] = 0xB;
        } else if (func_0028AC00(j)) {
            T27_EV(b6, b3)
            func_00244890(0x219, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE130[0] = 0x15;
        } else {
            D_005BE130[0] = 0x1E;
        }
        break;
    case 1:
        T27_MSG1(D_00396578)
        break;
    case 2:
        T27_MSG2(D_0039657C)
        break;
    case 3:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                
                D_005C1815[0].b2 = 0;
                D_005C1289[0] = 4;
                ((SgBits *)(D_005BE140 + 0x3147))->b1 = 0;
                s = T27_MONEY(j) * 20 / 100;
                T27_GAME->pl[j].f00 = T27_CLAMP(T27_MONEY(j) - s);
                func_00120C98(fmt, D_00396568[0]);
                func_00120820(buf, fmt, s);
                func_00120C98(D_005C1610, buf);
                D_005C1815[0].b5 = 1;
                D_005BE128[0] = 0xB4;
                func_002E8010(j, 0xED, NULL);
                func_00244890(0xD, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE130[0]++;
            }
        }
        break;
    case 4:
        T27_MSGE()
        break;
    case 0xB:
        T27_MSG1(D_00396594)
        break;
    case 0xC:
        T27_MSG2(D_00396598)
        break;
    case 0xD:
        T27_MSG2(D_0039659C)
        break;
    case 0xE:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b2 = 0;
                D_005C1289[0] = 4;
                D_005C1287[0].b2 = 0;
                {
                    int o = (j + t27_roll(3) + 1) & 3;
                    int t = T27_MONEY(o) * 20 / 100;
                    T27_GAME->pl[j].f00 = T27_CLAMP(t + T27_MONEY(j));
                    T27_GAME->pl[o].f00 = T27_CLAMP(T27_MONEY(o) - t);
                    func_00120C98(fmt, D_00396574[0]);
                    func_00120820(buf, fmt, func_0019D0B0(name, T27_GAME->pl[o].f15), t);
                }
                func_00120C98(D_005C1610, buf);
                D_005C1815[0].b5 = 1;
                D_005BE128[0] = 0xB4;
                func_00244890(9, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE130[0]++;
            }
        }
        break;
    case 0xF:
        T27_MSGE()
        break;
    case 0x15:
        T27_MSG1(D_003965C0)
        break;
    case 0x16:
        T27_MSG2(D_003965C4)
        break;
    case 0x17:
        T27_MSG2(D_003965C8)
        break;
    case 0x18:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                
                D_005C1815[0].b2 = 0;
                D_005C1289[0] = 4;
                ((SgBits *)(D_005BE140 + 0x3147))->b3 = 0;
                s = T27_MONEY(j) * 20 / 100;
                T27_GAME->pl[j].f00 = T27_CLAMP(s + T27_MONEY(j));
                func_00120C98(fmt, D_00396554[0]);
                func_00120820(buf, fmt, s);
                func_00120C98(D_005C1610, buf);
                D_005C1815[0].b5 = 1;
                D_005BE128[0] = 0xB4;
                func_00244890(9, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE130[0]++;
            }
        }
        break;
    case 0x19:
        T27_MSGE()
        break;
    }
    return D_005BE130[0] >= 0x1E ? 8 : 7;
}

//@ func_002845C0 0x2845c0
static int func_002845C0(int sq, int j) {
    u32 add;
    int m;
    switch (D_005BE130[0]) {
    case 0:
        if (sq == (D_005C127A.size == 1 ? (int)T27_HT->h[T27_GAME->pl[j].f15].big
                                         : (int)T27_HT->h[T27_GAME->pl[j].f15].small)) {
            add = (u32)T27_GAME->sq[sq].f0 / 5;
        } else {
            add = (u32)T27_GAME->sq[sq].f0 / 10;
        }
        m = add + T27_GAME->pl[j].f00;
        T27_GAME->pl[j].f00 = T27_MAX(T27_MIN(m, 99999), -99999);
        func_002E7B50(sq, 0xC9, 0);
        func_00244890(0xD, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_005BE128[0] = 60;
        D_005BE130[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005BE130[0]++;
            }
        }
        break;
    }
    if (D_005BE130[0] >= 2) {
        return 8;
    }
    return 7;
}

/* types.h's padn_ok / padn_trig with a (u32) index: the loops over the five pads recompute
   k * 0x68 per iteration as the original does (a plain index walks a pointer IV) */
static inline int t27_padok(int k) {
    Pad68 *pd = &D_0043FA00[(u32)k];
    if (pd->f64 & 1) {
        return (pd->f65 & 1) == 1;
    }
    return 0;
}
static inline u16 t27_padtrig(int k) {
    if (t27_padok(k)) {
        return D_0043FA00[(u32)k].trig;
    }
    return 0;
}

//@ func_00284800 0x284800
static int func_00284800(void) {
    int i;
    int c;
    int trig;
    int k;
    switch (D_005BE124[0]) {
    case 0:
        D_005BE124[0] = 10;
        for (i = 0; i <= 8; i++) {
            if (func_00287990(i)) {
                func_00120C98(D_005C1610, func_00287A10(i, D_005C127A.f09));
                if (D_005C127A.f09 >= 4) {
                    c = 4;
                } else {
                    c = SG_GAME->pl[D_005C127A.f09].f23;
                }
                D_005C1814[0] = c;
                D_005BE124[0] = 1;
                break;
            }
        }
        break;
    case 1:
        if (func_00102930(0)) {
            for (i = 0; i <= 8; i++) {
                if (func_00287990(i)) {
                    break;
                }
            }
            func_00287AA0(i, D_005C127A.f09);
            D_005C1815[0].b2 = 1;
            D_005BE126[0] = 0x168;
            func_002879C0(i, 0, 4);
            D_005BE124[0]++;
        }
        break;
    case 2:
        D_005BE126[0] -= (u16)T27_MIN(1, D_005BE126[0]);
        if (SG_GAME->pl[T27_CUR].f24.b1) {
            trig = t27_trig(T27_CUR);
        } else {
            trig = 0;
            for (k = 0; k < 5; k++) {
                trig |= t27_padtrig(k);
            }
        }
        if ((D_005BE126[0] == 0 && !func_00244500()) || (trig & 0x40)) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005C1815[0].b2 = 0;
            D_005BE124[0]++;
        }
        break;
    case 3:
        D_005BE124[0] = 10;
        break;
    }
    if (D_005BE124[0] >= 10) {
        D_005BE124[0] = 0;
        return 0;
    }
    return 1;
}

//@ func_00284BE0 0x284be0
static int func_00284BE0(void) {
    int trig = 0;
    int k;
    int i;
    for (k = 0; k < 5; k++) {
        trig |= t27_padtrig(k);
    }
    switch (D_005BE125[0]) {
    case 0:
        D_005BE125[0] = 10;
        for (i = 0; i < 8; i++) {
            if (func_00288030(i) && !func_002880A0(i)) {
                func_00120C98(D_005C1610, func_00288110(i, 0));
                D_005C1816[0].b1 = 1;
                D_005BE125[0] = 1;
                D_005BE126[0] = 0x168;
                D_005C127A.f08 = i;
                break;
            }
        }
        break;
    case 1:
        D_005BE126[0] -= (u16)T27_MIN(1, D_005BE126[0]);
        if (D_005BE126[0] == 0 || (trig & 0x40)) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005C127A.f07++;
            if (D_005C127A.f07 < func_00288170(D_005C127A.f08)) {
                /* the two bytes through their own labels: the original reads f07 again after
                   func_00288170 (through the struct, MWCC keeps the compare's s0) */
                func_00120C98(D_005C1610, func_00288110(D_005C1282[0], D_005C1281[0]));
                D_005BE126[0] = 0x168;
            } else {
                func_00288060(D_005C127A.f08, 0);
                func_002880D0(D_005C127A.f08, 1);
                D_005C127A.f08 = 8;
                D_005C127A.f07 = 0;
                D_005C1816[0].b1 = 0;
                D_005BE125[0]++;
            }
        }
        break;
    case 2:
        D_005BE125[0] = 10;
        break;
    }
    if (D_005BE125[0] >= 10) {
        D_005BE125[0] = 0;
        return 0;
    }
    return 1;
}

//@ func_00284ED0 0x284ed0
static int func_00284ED0(void) {
    switch (D_005BE12C[0]) {
    case 0:
        func_0017C170(0x1D);
        func_001BF590(1, 6, 8);
        D_005BE12C[0]++;
        break;
    case 1:
        if (!ready_4E5BCE()) {
            func_00288060(0, 1);
            D_005BE12C[0]++;
        }
        break;
    }
    if (D_005BE12C[0] >= 2) {
        D_005BE12C[0] = 0;
        return 1;
    }
    return 0;
}

/* the first die's model marks a square: it is put at pos and shown, the second one is hidden */
#define T27_CURSOR(at) do { \
    T27ObjA *o = D_005C5C30.a[0]; \
    f32 z; \
    vu0CopyVector(&o->f170, at); \
    T27_DIE_STOP(o); \
    o = D_005C5C30.a[0]; \
    vu0CopyVector(&o->pos, at); \
    z = 0.0f; \
    o->f180.x = z; \
    o->f180.y = z; \
    o->f180.z = z; \
    o->f180.w = z; \
    o->f1D0 = 0; \
    D_005C5C30.a[0]->f1D4 = 1; \
    D_005C5C30.a[1]->f1D4 = 0; \
} while (0)
/* the piece colour of player j; 4 for a slot past the players */
static inline int t27_col(int j) {
    if (j >= 4) {
        return 4;
    }
    return SG_GAME->pl[j].f23;
}
/* the board event of a message square: it colours the piece, puts the camera on the player's square and
   shows the message (step 1: until its time is up or the button). When it ends it sets
   the player's b0 and flag 0 of set a, or, b0 being set, flag 1 when his square and his money are equal
   modulo 4. The next state: 8 after a message, 2 for a computer player (the cursor on his square), 3 for
   a human one */
//@ func_00284FB0 0x284fb0
static int func_00284FB0(void) {
    u8 buf[0x100];
    char name[0x40];
    QVec w;
    QVec v;
    int done = 0;
    int j = T27_CUR;
    switch (D_005BE12C[0]) {
    case 0:
        func_002E8A80(t27_col(j));
        func_002E87B0(t27_col(j));
        t27_cellpos(&v, T27_GAME->pl[j].f17);
        vu0CopyVector(&D_005C1550, &v);
        if (T27_GAME->pl[j].f17 < 0x50) {
            D_005C1570[0] = T27_GAME->pl[j].f17;
        }
        D_005BE129[0] = D_005C127A.turn;
        func_00244890(0xB, 0, 0x2CDC, 0x2CDC, 0x1000);
        if (SG_GAME->pl[(u32)j].f14 == 2) {
            char *fmt = D_00396BC4[0];
            func_00120820(buf, fmt, func_0019D0B0(name, SG_GAME->pl[(u32)j].fD));
            func_00120C98(D_005C1610, buf);
            D_005C1816[0].b1 = 1;
            D_005BE128[0] = 0xB4;
            D_005BE12C[0]++;
        } else {
            D_005BE12C[0] = 10;
        }
        break;
    case 1:
        D_005BE128[0] -= (u8)T27_MIN(1, D_005BE128[0]);
        if (D_005BE128[0] == 0 || (t27_trigw(j) & 0x40)) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005C1816[0].b1 = 0;
            SG_GAME->pl[j].f14 = 0;
            done = 1;
            D_005BE12C[0] = 10;
        }
        break;
    }
    if (D_005BE12C[0] >= 10) {
        T27Pl *p;
        D_005BE12C[0] = 0;
        p = &T27_GAME->pl[j];
        if (!SG_GAME->pl[j].f24.b0) {
            func_002879C0(0, 1, j);
            SG_GAME->pl[j].f24.b0 = 1;
        } else {
            int m = p->f00;     /* read before the square */
            if (T27_GAME->pl[j].f17 % 4 == m % 4) {
                func_002879C0(1, 1, j);
            }
        }
        if (done) {
            return 8;
        }
        if (!SG_GAME->pl[j].f24.b1) {
            D_005BE134[0] = 0;
            t27_cellpos(&w, T27_GAME->pl[T27_CUR].f17);
            T27_CURSOR(&w);
            return 2;
        }
        return 3;
    }
    return 1;
}

/* state 3, a human player's turn: button 0x40 puts the cursor on his square (state 5), 0x800 sets b7 of
   D_005C1815 (state 4) */
//@ func_00285670 0x285670
static int func_00285670(void) {
    QVec v;
    int trig = t27_trig(T27_CUR);
    if (trig & 0x40) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        t27_cellpos(&v, T27_GAME->pl[T27_CUR].f17);
        T27_CURSOR(&v);
        func_002E8770();
        return 5;
    }
    if (trig & 0x800) {
        D_005C1815[0].b7 = 1;
        func_00244890(5, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 4;
    }
    func_0027C110(1);
    return 3;
}

//@ func_00285940 0x285940
static int func_00285940(void) {
    int j = T27_CUR;
    int trig = t27_trig(j);
    int rep = t27_rep(j);
    if (D_004E584C[0] == 4) {
        func_001BF590(0, 6, 8);
        return 12;
    }
    if (D_004E584B[0]) {
        return 4;
    }
    if (trig & 0x810) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_005C1815[0].b7 = 0;
        return 3;
    }
    if (trig & 0x40) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        if (D_005C1819[0] == 0) {
            func_001B5390(1, D_00396498[0], 1);
            func_001B6660(1, T27_GAME->pl[T27_CUR].f04);
            return 4;
        }
        if (D_005C1819[0] == 1) {
            D_005C1815[0].b7 = 0;
            return 3;
        }
    } else if (rep & 0x1000) {
        func_0029BC70();
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
    } else if (rep & 0x4000) {
        func_0029BCF0();
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
    }
    return 4;
}

//@ func_00285C70 0x285c70
static int func_00285C70(void) {
    int trig;
    int j = T27_CUR;
    trig = t27_trig(j);
    if (func_0027CBB0(t27_square(j), 0)) {
        D_005BE12A[0] = func_002E6F10(0);
        if (D_005C5C30.a[1]->f1D4) {
            D_005BE12A[0] += (u8)func_002E6F10(1);
        }
        D_005BE12B[0] = D_005BE12A[0];
        D_005BE128[0] = 30;
        return 6;
    }
    if ((trig & 0x10) && D_005BE12C[0] < 2) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_005C5C30.a[0]->f1D4 = 0;
        D_005C5C30.a[1]->f1D4 = 0;
        func_002E8770();
        D_005BE12C[0] = 0;
        return 3;
    }
    return 5;
}

//@ func_00285E50 0x285e50
static u8 func_00285E50(void) {
    if (func_0027EBA0(T27_CUR)) {
        D_005BE12E[0] = func_00280D60(D_005C1570[0], T27_CUR);
        D_005BE130[0] = 0;
        return D_005BE12E[0] == 9 ? 8 : 7;
    }
    return 6;
}

//@ func_00285EF0 0x285ef0
static u8 func_00285EF0(void) {
    u8 j = T27_CUR;
    int sq = T27_GAME->pl[j].f17;
    switch (D_005BE12E[0]) {
    case 0:
        return func_00280FB0(sq, j);
    case 1:
        return func_00281420(sq, j, D_005BE12F[0]);
    case 2:
        return func_00281E80(sq, j);
    case 3:
        return func_00281FD0(sq, j, D_005BE12F[0]);
    case 4:
        return func_002836D0(sq, j);
    case 5:
        return func_00283810(sq, j, D_005BE12F[0]);
    case 6:
        return func_00283830(sq, j);
    case 7:
        return func_00332030(sq, j);
    case 8:
        return func_002845C0(sq, j);
    }
}

//@ func_00286000 0x286000
static int func_00286000(void) {
    switch (D_005BE12C[0]) {
    case 0:
        D_005BE124[0] = 0;
        D_005BE125[0] = 0;
        D_005BE12C[0] = 0;
        D_005BE130[0] = 0;
        D_005BE131[0] = 0;
        D_005BE128[0] = 60;
        D_005BE122[0] = 13;
        D_005BE12C[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                func_0028AE70();
                D_005BE12C[0] = 10;
            }
        }
        break;
    }
    if (D_005BE12C[0] >= 10) {
        D_005BE12C[0] = 0;
        return func_0028ADB0() ? 11 : 1;
    }
    return 8;
}

/* the end of the game (state D_005BE12C): 0 the first human player in rank order gets
   message 9 + place; 1 after the timer, button 0x40: unless flag 0x40 of D_004E0BF4, a single
   human player who won unlocks character 6 (message D_003964A4); 3 the prize: the human
   players' money by place (100 / 75 / 50 / 25 %) divided by the game length, at least 1, added
   to the money (at most 9999999); 5 the next message; 6 / 7 the save. Batch 241 (4 runs):
   `!= 0` on the b1 test of the rank loop (a plain test gives `sltu / xori / bnez`), the pad
   loop with its own counter k declared before trig (trig takes the lower register) */
//@ func_00286110 0x286110
static int func_00286110(void) {
    int rank[4];
    u8 buf[0x200];
    int i;
    int s;
    int k;
    int trig;
    int j;
    int ok;
    switch (D_005BE12C[0]) {
    case 0:
        D_005BE128[0] -= (u8)T27_MIN(1, D_005BE128[0]);
        if (func_00102930(0)) {
            func_00289970(4, rank);
            for (i = 0; i < 4; i++) {
                if (T27_GAME->pl[rank[i]].f2C.b1 != 0) {
                    func_00287AA0(i + 9, rank[i]);
                    D_005BE12C[0]++;
                    break;
                }
            }
        }
        break;
    case 1:
        D_005BE128[0] -= (u8)T27_MIN(1, D_005BE128[0]);
        if (D_005BE128[0] == 0) {
            trig = 0;
            for (k = 0; k < 5; k++) {
                trig |= t27_padtrig(k);
            }            if (trig & 0x40) {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_00103810(0);
                func_0028C210();
                if (D_004E0BF4[0] & 0x40) {
                    D_005BE12C[0] = 3;
                    break;
                }
                j = 4;
                ok = 1;
                for (i = 0; i < 4; i++) {
                    if (T27_GAME->pl[i].f2C.b1) {
                        if (j != 4) {
                            ok = 0;
                            break;
                        }
                        j = i;
                    }
                }
                if (!ok || j == 4) {
                    D_005BE12C[0] = 3;
                    break;
                }
                if (func_00289970(j, rank)) {
                    D_005BE12C[0] = 3;
                    break;
                }
                func_001A60E0(6);
                func_001B5390(0, D_003964A4[0], 1);
                func_001B6640(0);
                D_005BE12C[0]++;
            }
        }
        break;
    case 2:
        if (D_004E5724[0] == 1 || D_004E5724[0] == 2) {
            D_005BE12C[0]++;
        }
        break;
    case 3:
        if (D_004E5723[0] == 0) {
            s = 0;
            func_00289970(4, rank);
            if (T27_GAME->pl[rank[0]].f2C.b1) {
                s += T27_MAX(0, (int)T27_GAME->pl[rank[0]].f00);
            }
            if (T27_GAME->pl[rank[1]].f2C.b1) {
                s += T27_MAX(0, (int)T27_GAME->pl[rank[1]].f00) * 75 / 100;
            }
            if (T27_GAME->pl[rank[2]].f2C.b1) {
                s += T27_MAX(0, (int)T27_GAME->pl[rank[2]].f00) * 50 / 100;
            }
            if (T27_GAME->pl[rank[3]].f2C.b1) {
                s += T27_MAX(0, (int)T27_GAME->pl[rank[3]].f00) * 25 / 100;
            }
            switch (D_005C127A.f06) {
            case 0:
                s /= 8;
                break;
            case 1:
                s /= 12;
                break;
            case 2:
                s /= 16;
                break;
            case 3:
                s /= 20;
                break;
            }
            if (s <= 0) {
                s = 1;
            }
            {
                u64 m = D_004E0BF8[0] + (u64)(u32)s;
                if (m > 9999999) {
                    m = 9999999;
                }
                D_004E0BF8[0] = m;
            }
            func_00120820(buf, D_0039649C[0], s);
            func_001B5390(0, buf, 1);
            func_001B6640(0);
            D_005BE12C[0]++;
        }
        break;
    case 4:
        if (D_004E5724[0] == 1 || D_004E5724[0] == 2) {
            D_005BE12C[0]++;
        }
        break;
    case 5:
        if (D_004E5723[0] == 0) {
            func_00120820(buf, D_003964A0[0]);
            func_001B5390(1, buf, 1);
            func_001B6640(1);
            D_005BE12C[0]++;
        }
        break;
    case 6:
        if (D_004E584C[0] == 4) {
            func_0031FD10();
            D_005BE12C[0]++;
        } else if (D_004E584C[0] == 5) {
            D_005BE12C[0] = 10;
        }
        break;
    case 7:
        switch (func_00322ED0()) {
        case 0:
            break;
        case 1:
            func_0031FDF0();
            D_005BE12C[0] = 10;
            break;
        case 2:
            func_0031FDF0();
            D_005BE12C[0] = 5;
            break;
        }
        break;
    }
    if (D_005BE12C[0] >= 10) {
        func_001BF590(0, 6, 8);
        D_005BE12C[0] = 0;
        return 12;
    }
    return 9;
}

//@ func_00286890 0x286890
static int func_00286890(void) {
    int j = T27_CUR;
    switch (D_005BE123[0]) {
    case 0:
        D_004E2DC8[0] = 6;
        D_004E2DF0[0] = T27_GAME->pl[j].f15;
        D_004E2E38[0] = 0x1A;
        D_004E2E34[0].b1 = (T27_GAME->pl[j].f2C.b1 == 0);
        D_004E2E32[0] = T27_GAME->pl[j].f04;
        func_0019DA50(0, 0);
        D_004E2FD6[0] = T27_GAME->sq[T27_GAME->pl[j].f17].f0;
        t27_mode_req(9);
        func_001BF590(0, 6, 8);
        func_0017C150();
        D_005BE123[0]++;
        break;
    case 1:
        if (!ready_4E5BCE() && !func_0017C020()) {
            t27_mode_step();
            D_005BE123[0]++;
        }
        break;
    }
    if (D_005BE123[0] >= 2) {
        D_005BE123[0] = 0;
        return 8;
    }
    return 10;
}

//@ func_00286AE0 0x286ae0
static int func_00286AE0(void) {
    int rank[4];
    switch (D_005BE123[0]) {
    case 0:
        D_004E2DC8[0] = 7;
        func_00289970(4, rank);
        D_004E2DF0[0] = T27_GAME->pl[rank[0]].f15;
        D_004E2E38[0] = 0x1A;
        D_004E2E34[0].b1 = (T27_GAME->pl[rank[0]].f2C.b1 == 0);
        D_004E2E32[0] = T27_GAME->pl[rank[0]].f04;
        func_0019DA50(0, 0);
        D_004E2FD6[0] = T27_GAME->sq[T27_GAME->pl[rank[0]].f17].f0;
        t27_mode_req(9);
        func_001BF590(0, 6, 8);
        func_0017C150();
        D_005BE123[0]++;
        break;
    case 1:
        if (!ready_4E5BCE() && !func_0017C020()) {
            t27_mode_step();
            D_005BE123[0]++;
        }
        break;
    }
    if (D_005BE123[0] >= 2) {
        D_005BE123[0] = 0;
        D_005BE128[0] = 180;
        return 9;
    }
    return 11;
}

//@ func_00286D40 0x286d40
static int func_00286D40(void) {
    if (func_00284BE0()) {
        func_0029C020();
        return 1;
    }
    if (func_00284800()) {
        func_0029C020();
        return 1;
    }
    switch (D_005BE120[0]) {
    case 0:
        D_005BE121[0] = D_005BE120[0];
        D_005BE120[0] = func_00284ED0();
        break;
    case 1:
        D_005BE121[0] = D_005BE120[0];
        D_005BE120[0] = func_00284FB0();
        break;
    case 2:
        D_005BE121[0] = D_005BE120[0];
        D_005BE120[0] = func_0033EB00();
        break;
    case 3:
        D_005BE121[0] = D_005BE120[0];
        D_005BE120[0] = func_00285670();
        break;
    case 4:
        D_005BE121[0] = D_005BE120[0];
        D_005BE120[0] = func_00285940();
        break;
    case 5:
        D_005BE121[0] = D_005BE120[0];
        D_005BE120[0] = func_00285C70();
        break;
    case 6:
        D_005BE121[0] = D_005BE120[0];
        D_005BE120[0] = func_00285E50();
        break;
    case 7:
        D_005BE121[0] = D_005BE120[0];
        D_005BE120[0] = func_00285EF0();
        break;
    case 8:
        D_005BE121[0] = D_005BE120[0];
        D_005BE120[0] = func_00286000();
        break;
    case 9:
        D_005BE121[0] = D_005BE120[0];
        D_005BE120[0] = func_00286110();
        break;
    case 10:
        D_005BE121[0] = D_005BE120[0];
        D_005BE120[0] = func_00286890();
        break;
    case 11:
        D_005BE121[0] = D_005BE120[0];
        D_005BE120[0] = func_00286AE0();
        break;
    case 12:
        if (!ready_4E5BCE()) {
            func_00103810(1);
            t27_mode_req(0x17);
            t27_mode_step();
        }
        break;
    }
    func_0029C020();
    return 1;
}

//@ func_00286FD0 0x286fd0
static void func_00286FD0(void) {
    func_0029C750();
}

//@ func_00286FF0 0x286ff0
static void func_00286FF0(void) {
    func_0029C7A0();
    if (D_005BE120[0] == 9) {
        func_00323100();
    }
}

/* the board's square count (size 1: 80 squares). The enum-typed local keeps the select as
   branches (ModelSugo6.c's sg_sq_count) */
typedef enum { T27_SQ_LARGE = 57, T27_SQ_SMALL = 80 } T27SqCount;
static inline int t27_sq_count(void) {
    T27SqCount n;
    if (D_005C127A.size == 1) {
        n = T27_SQ_SMALL;
    } else {
        n = T27_SQ_LARGE;
    }
    return n;
}
/* t27_cellpos with one square type for x and z: the compiler shares the cell's address */
static inline void t27_cellposi(QVec *v, int sq) {
    v->x = 330.0f * t27_cells(D_005C127A.size, sq)->x;
    v->y = 0.0f;
    v->z = 330.0f * t27_cells(D_005C127A.size, sq)->z;
    v->w = 1.0f;
}
/* moves the camera's target to p, the eye with it (PartsSugo6.c's psp_look) */
static inline void t27_camera(QVec *p) {
    T27Ps *c = &D_005C1310;
    vu0CopyVector(&c->at, p);
    vu0CopyVector(&c->eye, &c->at);
    vu0AddVector(&c->f1C0, &c->eye, D_0038D300);
}
/* enters the board game: back from a battle (mode 0xD) it shows the pieces and squares again and
   goes on with the event state; else it clears the event bytes and puts the camera on the square
   of the player whose turn it is */
//@ func_00287030 0x287030
void func_00287030(void) {
    QVec v;
    int rank[4];
    QVec q;
    int i;
    int sq;
    if (D_0039C894.prev == 0xD) {
        func_002E9140(1);
        D_005C5C30.a[0]->f1D4 = 0;
        D_005C5C30.a[1]->f1D4 = 0;
        for (i = 0; i < 4; i++) {
            if (SG_GAME->pl[i].f14 == 1) {
                D_005C5C30.b[SG_GAME->pl[i].f22]->f290 = 0;
            } else {
                D_005C5C30.b[SG_GAME->pl[i].f22]->f290 = 1;
            }
        }
        for (i = 0; t27_sq_count() > i; i++) {
            t27_cellposi(&v, i);
            vu0CopyVector(&D_005C5C30.c[i]->pos, &v);
        }
        T27_MODE(5);
        if (D_005BE120[0] == 9) {
            D_005BE128[0] = 180;
            t27_b0(0);
            T27_MODE(13);
            func_00289970(4, rank);
            for (i = 0; i < 4; i++) {
                if (T27_GAME->pl[rank[i]].f2C.b1 != 0) {
                    func_00287A10(i + 9, rank[i]);
                    break;
                }
            }
        }
        func_0017C170(0x1D);
        func_001BF590(1, 6, 8);
        return;
    }
    D_005BE120[0] = 0;
    D_005BE121[0] = 0;
    D_005BE122[0] = 13;
    D_005BE123[0] = 0;
    D_005BE124[0] = 0;
    D_005BE126[0] = 0;
    D_005BE125[0] = 0;
    D_005BE129[0] = 0;
    D_005BE128[0] = 0;
    D_005BE12A[0] = 0;
    D_005BE12B[0] = 0;
    D_005BE12C[0] = 0;
    D_005BE12D[0] = 80;
    D_005BE12E[0] = 9;
    D_005BE12F[0] = 4;
    D_005BE130[0] = 0;
    D_005BE131[0] = 0;
    D_005BE132[0] = 0x24;
    D_005BE133[0] = 0;
    D_005BE134[0] = 0;
    func_0033BE60();
    t27_b0(1);
    sq = T27_GAME->pl[D_005C127A.ord[D_005C127E[0]]].f17;
    if (sq < 0x50) {
        D_005C1570[0] = sq;
    }
    t27_cellpos(&q, D_005C1570[0]);
    t27_camera(&q);
    func_002E8A80(0);
    {
        QVec *p = &D_005C1560;   /* a pointer: the stores through it make the size load again */
        t27_cellposi(p, D_005C1570[0]);
    }
}

//@ func_00287610 0x287610
static void func_00287610(void) {
    if (D_0039C894.cur != 0x1B) {
        func_001BF220();
        if (D_0039C894.cur == 9) {
            func_002E9350();
        } else {
            func_002E8CA0();
            func_001D8860();
        }
    }
}

//@ func_00287680 0x287680
static void func_00287680(void) {
    func_001BF220();
    func_002E8CA0();
    func_001D8860();
    func_0029C000();
    func_0028C210();
}

//@ func_002876C0 0x2876c0
T27_GET(func_002876C0, fa0)
//@ func_002876E0 0x2876e0
T27_SET(func_002876E0, fa0)
//@ func_00287710 0x287710
T27_GET(func_00287710, fa1)
//@ func_00287730 0x287730
T27_SET(func_00287730, fa1)
//@ func_00287760 0x287760
T27_GET(func_00287760, fa2)
//@ func_00287780 0x287780
T27_SET(func_00287780, fa2)
//@ func_002877B0 0x2877b0
T27_GET(func_002877B0, fa3)
//@ func_002877D0 0x2877d0
T27_SET(func_002877D0, fa3)
//@ func_00287800 0x287800
T27_GET(func_00287800, fa4)
//@ func_00287820 0x287820
T27_SET(func_00287820, fa4)
//@ func_00287850 0x287850
T27_GET(func_00287850, fa5)
//@ func_00287870 0x287870
T27_SET(func_00287870, fa5)
//@ func_002878A0 0x2878a0
T27_GET(func_002878A0, fa6)
//@ func_002878C0 0x2878c0
T27_SET(func_002878C0, fa6)
//@ func_002878F0 0x2878f0
T27_GET(func_002878F0, fa7)
//@ func_00287910 0x287910
T27_SET(func_00287910, fa7)
//@ func_00287940 0x287940
T27_GET(func_00287940, fa8)
//@ func_00287960 0x287960
T27_SET(func_00287960, fa8)

//@ func_00287990 0x287990
static int func_00287990(int k) {
    return D_0036CA30[k]();
}

//@ func_002879C0 0x2879c0
void func_002879C0(int k, int on, int x) {
    D_0036CA60[k](on);
    D_005C127A.f09 = x;
}

//@ func_00287A10 0x287a10
static char *func_00287A10(int k, int j) {
    T27Msg *r = D_0038C430[T27_GAME->pl[j].f15];
    func_00244530(r[k].f2);
    return D_00396420[r[k].f0];
}

//@ func_00287AA0 0x287aa0
static char *func_00287AA0(int k, int j) {
    T27Msg *r = D_0038C430[T27_GAME->pl[j].f15];
    func_00244580(r[k].f2);
    return D_00396420[r[k].f0];
}

//@ func_00287B30 0x287b30
T27_GET(func_00287B30, fb0)
//@ func_00287B50 0x287b50
T27_SET(func_00287B50, fb0)
//@ func_00287B80 0x287b80
T27_GET(func_00287B80, fb1)
//@ func_00287BA0 0x287ba0
T27_SET(func_00287BA0, fb1)
//@ func_00287BD0 0x287bd0
T27_GET(func_00287BD0, fb2)
//@ func_00287BF0 0x287bf0
T27_SET(func_00287BF0, fb2)
//@ func_00287C20 0x287c20
T27_GET(func_00287C20, fb3)
//@ func_00287C40 0x287c40
T27_SET(func_00287C40, fb3)
//@ func_00287C70 0x287c70
T27_GET(func_00287C70, fb4)
//@ func_00287C90 0x287c90
T27_SET(func_00287C90, fb4)
//@ func_00287CC0 0x287cc0
T27_GET(func_00287CC0, fb5)
//@ func_00287CE0 0x287ce0
T27_SET(func_00287CE0, fb5)
//@ func_00287D10 0x287d10
T27_GET(func_00287D10, fb6)
//@ func_00287D30 0x287d30
T27_SET(func_00287D30, fb6)
//@ func_00287D60 0x287d60
T27_GET(func_00287D60, fb7)
//@ func_00287D80 0x287d80
T27_SET(func_00287D80, fb7)
//@ func_00287DB0 0x287db0
T27_GET(func_00287DB0, fc0)
//@ func_00287DD0 0x287dd0
T27_SET(func_00287DD0, fc0)
//@ func_00287E00 0x287e00
T27_GET(func_00287E00, fc1)
//@ func_00287E20 0x287e20
T27_SET(func_00287E20, fc1)
//@ func_00287E50 0x287e50
T27_GET(func_00287E50, fc2)
//@ func_00287E70 0x287e70
T27_SET(func_00287E70, fc2)
//@ func_00287EA0 0x287ea0
T27_GET(func_00287EA0, fc3)
//@ func_00287EC0 0x287ec0
T27_SET(func_00287EC0, fc3)
//@ func_00287EF0 0x287ef0
T27_GET(func_00287EF0, fc4)
//@ func_00287F10 0x287f10
T27_SET(func_00287F10, fc4)
//@ func_00287F40 0x287f40
T27_GET(func_00287F40, fc5)
//@ func_00287F60 0x287f60
T27_SET(func_00287F60, fc5)
//@ func_00287F90 0x287f90
T27_GET(func_00287F90, fc6)
//@ func_00287FB0 0x287fb0
T27_SET(func_00287FB0, fc6)
//@ func_00287FE0 0x287fe0
T27_GET(func_00287FE0, fc7)
//@ func_00288000 0x288000
T27_SET(func_00288000, fc7)

//@ func_00288030 0x288030
static int func_00288030(int k) {
    return D_0036CA90[k]();
}

//@ func_00288060 0x288060
void func_00288060(int k, int on) {
    D_0036CAB0[k](on);
}

//@ func_002880A0 0x2880a0
static int func_002880A0(int k) {
    return D_0036CAD0[k]();
}

//@ func_002880D0 0x2880d0
static void func_002880D0(int k, int on) {
    D_0036CAF0[k](on);
}

//@ func_00288110 0x288110
static char *func_00288110(int k, int i) {
    T27Msg *p = &D_0038C980[k];
    if (p->f2 <= i) {
        return D_00396420[p->f0];
    }
    return D_00396420[p->f0 + i];
}

//@ func_00288170 0x288170
static int func_00288170(int k) {
    return D_0038C980[k].f2;
}

/* t27_cell with a u32 square: the second load of a direction test */
static inline T27Cell *t27_cellu(u32 sq) {
    if (D_005C127A.size == 1) {
        return (T27Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T27Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
/* the diagonals: the link goes into out[a] and also into the straight direction out[b] */
#define T27_ST2(a, b) { int e_ = list[k]; out[a] = e_; c++; out[b] = e_; }

/* The eight neighbours of board square sq: out[0..7] = the linked square lying in that
   direction, 0x50 = none */
//@ func_00288190 0x288190
static void func_00288190(int sq, int *out, int prev, int more) {
    int list[4];
    int n;
    int k;
    int v;
    s16 x, z;
    int c;

    if (D_005C127A.size == 0) {
        more = 0;
    }
    n = 0;
    for (k = 0; k < 3; k++) {
        v = t27_cell(sq)->link[k];
        if (v != 0xFF && prev != v) {
            list[n] = v;
            n++;
        }
    }
    if (more) {
        v = t27_cell(sq)->fA;
        if (v != 0xFF && prev != v) {
            list[n] = v;
            n++;
        }
    }
    x = t27_cell(sq)->x;
    z = t27_cell(sq)->z;
    out[0] = 0x50;
    for (k = 0; k < n; k++) {
        if (x == t27_cell(list[k])->x && z < t27_cellu(list[k])->z) {
            out[0] = list[k];
        }
    }
    out[4] = 0x50;
    for (k = 0; k < n; k++) {
        if (x == t27_cell(list[k])->x && t27_cellu(list[k])->z < z) {
            out[4] = list[k];
        }
    }
    out[2] = 0x50;
    for (k = 0; k < n; k++) {
        if (z == t27_cell(list[k])->z && x < t27_cellu(list[k])->x) {
            out[2] = list[k];
        }
    }
    out[6] = 0x50;
    for (k = 0; k < n; k++) {
        if (z == t27_cell(list[k])->z && t27_cellu(list[k])->x < x) {
            out[6] = list[k];
        }
    }
    c = 0;
    out[1] = 0x50;
    for (k = 0; k < n; k++) {
        if (z < t27_cell(list[k])->z && x < t27_cellu(list[k])->x) {
            T27_ST2(1, 0)
        }
    }
    out[3] = 0x50;
    for (k = 0; k < n; k++) {
        if (t27_cell(list[k])->z < z && x < t27_cellu(list[k])->x) {
            T27_ST2(3, 4)
        }
    }
    if (c == 1) {
        if (out[1] != 0x50) {
            out[2] = out[1];
        } else {
            out[2] = out[3];
        }
    }
    c = 0;
    out[7] = 0x50;
    for (k = 0; k < n; k++) {
        if (z < t27_cell(list[k])->z && t27_cellu(list[k])->x < x) {
            T27_ST2(7, 0)
        }
    }
    out[5] = 0x50;
    for (k = 0; k < n; k++) {
        if (t27_cell(list[k])->z < z && t27_cellu(list[k])->x < x) {
            T27_ST2(5, 4)
        }
    }
    if (c == 1) {
        if (out[7] != 0x50) {
            out[6] = out[7];
        } else {
            out[6] = out[5];
        }
    }
}
