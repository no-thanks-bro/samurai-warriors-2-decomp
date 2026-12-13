/* tu_00329680: staging file (batch 190), written from scratch. The file map's row
   0x329680-0x332310 (33 functions); .rodata 0x398EA0-0x398FD0 - the map's row starts at
   0x398EB0, but the "%s" at 0x398EA0 is func_00329C00's; boundary: docs/notes/batch190.md,
   "Unit boundary".

   The special squares of the board game (sugoroku): when a player stops on such a square,
   tu_0027C110.c's func_00285EF0 calls func_00332030 (square kind 7). It throws the two dice
   (func_0027CBB0), takes the event number from them (D_005BE132 = 0..35) and runs the event
   through the dispatcher func_00331D60: each event is a small state machine on the step byte
   D_005BE131 that shows a message (D_00396420[k] into PartsSugo6.c's message box D_005C1610,
   bit b5 of D_005C1815 = box shown), waits 180 frames (D_005BE128) and then acts: money
   (clamped to -99999 .. 99999), the player pieces, the dice objects (ModelSugo6.c's
   D_005C5C30), a move of the camera (D_005C1550 / D_005C1570), a battle (func_00329680).
   Each returns 1 when done, 0 while running. Batch 190 put the functions under 0x400 bytes in C
   (16 match); batch 199 applied study 200's six fixes and matched func_0032A530,
   func_0032AD30, func_0032E8C0 and func_0032F1C0 (27 match); batch 201 matched func_0032C910,
   func_0032D360 and func_00330AD0 (30 match); batch 207 applied study 208's fix of
   func_00332030 (31 match); batch 211 matched func_0032B650 (99.9% in batch 209; 32 match);
   func_00331B60 is parked in nonmatching/tu_00329680/. */

#include "common.h"
#include "types.h"          /* D_004DEAB0, D_0039C894 + MODE_NONE, D_004E2DC8, D_0038C9F0, QVec,
                               func_00120820 / func_00120C98 */
#include "macros.h"         /* SPR */
#include "sugoroku.h"       /* SgBits, D_005BE140, func_00289970 */
#include "SeManager.h"      /* func_00244890 */
#include "vu0.h"            /* vu0CopyVector, vu0SubVector, vu0Distance2 */

/* ---- types ---- */

/* a player record of the board-game block seen from 0x2E48 (tu_0027C110.c's T27Pl,
   tu_0033BE60.c's T33Pl; sugoroku.h's SgPl starts at 0x2E50) */
typedef struct {
    int money;          /* 0x2E48 + 0x30 * j */
    u8 f04;             /* 0x2E4C: pad index (tu_0027C110.c's T27Pl.f04) */
    u8 pad05[0x15 - 0x05];
    u8 kind;            /* 0x2E5D: = SgPl.fD, the player kind (T329_GS->chara[kind]) */
    u8 f16;
    u8 sq;              /* 0x2E5F: = SgPl.fF, board square */
    u8 last;            /* 0x2E60: the square before (0x50 = none) */
    u8 pad19[0x1C - 0x19];
    u8 f1C;             /* 0x2E64: = SgPl.f14; 1 = out of the money events, 2 = set by event 18 */
    u8 pad1D[0x2A - 0x1D];
    u8 obj;             /* 0x2E72: = SgPl.f22, the player's object (ModelSugo6.c's b[obj]) */
    u8 pad2B;
    SgBits f2C;         /* 0x2E74: = SgPl.f24; b1 = human player, b4..b6 = goals taken */
    u8 pad2D[3];
} T329Pl;

/* a board square, 6 bytes at 0x2F08 (tu_0027C110.c's T27Sq) */
typedef struct {
    s16 price;          /* 0x2F08 + 6 * i */
    u8 owner;           /* 0x2F0A */
    u8 pad3;
    SgBits f4;          /* 0x2F0C: b0 = price changed by event 8 / 20 (func_0032B210 / 0x32ED80) */
    u8 pad5;
} T329Sq;

typedef struct {
    u8 pad[0x2E48];
    T329Pl pl[4];       /* 0x2E48 */
    T329Sq sq[1];       /* 0x2F08 */
} T329Game;
#define T329_GAME ((T329Game *)D_005BE140)
/* the block seen one player record (0x30 bytes) further: a pointer stepped this way reads
   player k as g->pl[0], with the 0x2E48 in the loads (func_00331550 / func_00331750) */
#define T329_NEXT(g) ((T329Game *)((u8 *)(g) + sizeof(T329Pl)))

/* the game state through a cast view: the member offset stays in the load (guide §6) */
#define T329_GS ((GameState *)&D_004DEAB0)

/* the turn block at .bss 0x5C127A (tu_0027C110.c's T27Turn, tu_0033BE60.c's T33Turn) */
typedef struct {
    u8 ord[4];          /* 0x00 D_005C127A: player of turn slot k */
    u8 turn;            /* 0x04 D_005C127E: current turn slot */
    u8 size;            /* 0x05 D_005C127F: 1 = big board */
    u8 pad06[8];
    u8 f0E;             /* 0x0E D_005C1288 (tu_0027C110.c's T27Turn.f0E) */
    u8 pad0F[7];
} T329Turn;
#define T329_CUR (D_005C127A.ord[D_005C127A.turn])

/* ModelSugo6.c's object block D_005C5C30 (SgBlk): the two dice objects, f1D4 nonzero = drawn */
typedef struct {
    u8 pad00[0x1D4];
    int f1D4;           /* 0x1D4 */
} T329Obj;
/* its player objects (SgObjB, 0x2A0 bytes): f290 = shown */
typedef struct {
    u8 pad[0x290];
    int f290;           /* 0x290 */
} T329ObjB;
typedef struct {
    T329Obj *a[2];      /* 0x000 */
    T329ObjB *b[4];     /* 0x008 D_005C5C38 */
    u8 pad18[0x1F0 - 0x18];
} T329Blk;

/* a square of the board tables in D_0038C9F0: 14 bytes, the big board's from 0, the small
   board's from 0x460 (tu_0027C110.c's T27Cell) */
typedef struct {
    s16 x;              /* 0x0 */
    s16 z;              /* 0x2 */
    u8 pad4[2];
    u8 kind;            /* 0x6 square kind (tu_0027C110.c's T27Cell.kind) */
    u8 link[3];         /* 0x7 the next squares (0xFF = none; func_0032B210 / 0x32ED80) */
    u8 padA[4];
} T329Cell;

/* the home squares in D_0038C9F0: 3 bytes per player kind at 0x77E, the square on the big
   board and on the small one (tu_0027C110.c's T27Home; through this view 0x77E stays in the
   load's displacement) */
typedef struct {
    u8 big;
    u8 small;
    u8 f2;
} T329Home;
typedef struct {
    u8 pad[0x77E];
    T329Home h[1];      /* 0x77E */
} T329HomeTbl;
#define T329_HT ((T329HomeTbl *)D_0038C9F0)

/* ---- data (all extern) ---- */

extern u8 D_005BE122[];             /* the event machine's next state (tu_0027C110.c) */
extern u8 D_005BE12D[];             /* the square picked in func_0032F1C0 (func_0027FCE0) */
extern u8 D_005BE12E[];             /* square kind of the current event (tu_0027C110.c) */
extern u8 D_005BE128[];             /* the event timer */
extern u8 D_005BE130[];             /* event step (func_00332030) */
extern u8 D_005BE131[];             /* step of the special event */
extern u8 D_005BE132[];             /* the special event 0..35 (from the dice) */
extern u8 D_005BE133[];
extern u8 D_005BE134[];             /* the computer's move step (tu_0033BE60.c) */
extern u8 D_005BE12C[];             /* state (tu_0027C110.c) */
extern u8 D_005C1288[];             /* = T329Turn.f0E (func_0032B650 stores it and compares the stored byte) */
/* tu_0027C110's event bytes 0x5BE120..0x5BE140 as one struct (lui-addressed, 0x20 bytes) -
   func_00332030 reads them as members (batch 208: a member's load is killed by the pointer
   stores, the incomplete arrays above are not); the other functions keep the labels. */
typedef struct {
    u8 f0;              /* 0x00 D_005BE120 */
    u8 f1;              /* 0x01 D_005BE121 */
    u8 next;            /* 0x02 D_005BE122 the event machine's next state */
    u8 pad03[5];
    u8 timer;           /* 0x08 D_005BE128 the event timer */
    u8 pad09[7];
    u8 step;            /* 0x10 D_005BE130 the event step */
    u8 f11;             /* 0x11 D_005BE131 */
    u8 ev;              /* 0x12 D_005BE132 the special event 0..35 */
    u8 pad13[0x20 - 0x13];
} T329Ev;
extern T329Ev D_005BE120;
#define T329_EV D_005BE120
extern char *D_00396420[];          /* .rodata message pointers (another unit's) */
extern char D_005C1610[];           /* .bss message box text (PartsSugo6.c's work block + 0x380) */
extern SgBits D_005C1815[];         /* .bss PartsSugo6.c's work block + 0x585: b5 = message shown */
extern QVec D_005C14E0;             /* .bss the camera's look-at point (PartsSugo6.c PsSub.at) */
extern QVec D_005C1550;             /* .bss the camera target (PartsSugo6.c PsSub.f240) */
extern int D_005C1570[];            /* .bss the square the camera follows (PsSub.f260) */
extern T329Turn D_005C127A;
extern T329Blk D_005C5C30;

/* ---- functions of other units ---- */

int func_0027CBB0(int sq, int k);               /* tu_0027C110, asm: the dice throw (k = 1: computer) */
void func_002879C0(int k, int on, int x);       /* tu_0027C110.c */
void func_00288060(int k, int on);              /* tu_0027C110.c */
void func_002890D0(int sq, int j, int a);       /* tu_002890D0, asm: puts player j on square sq */
void func_00289270(int j);                      /* tu_002890D0, asm */
void func_00288B80(void);                       /* tu_00288B80, asm (tu_0033BE60.c's declaration) */
u8 func_00280D60(int sq, int j);                /* tu_0027C110.c: the kind of square sq for player j */
void func_00289490(int j, int k);               /* tu_00289490, asm */
u32 func_00289BE0(int *sq);                     /* tu_00289490, asm: a list of squares, returns the count */
int func_00289AF0(int j, int *sq, int a2);      /* tu_00289490, asm: the squares player j may go to,
                                                   returns the count (tu_0033BE60.c) */
int func_00280960(int sq, int j, int a2);       /* tu_0027C110, asm (parked) */
int func_00280520(int sq, int j, void *p, int a3);  /* tu_0027C110, asm (tu_0027C110.c) */
int func_0027FCE0(int j, int *sq, int k);       /* tu_0027C110, asm: a square picked by player j */
int func_002897C0(int j);                       /* tu_00289490, asm */
int func_0033E330(int j);                       /* tu_0033BE60.c: the computer's yes / no */
void func_002E72F0(int i, int *t0, int *t1);    /* ModelSugo6.c */
void func_002E7A60(int i, int t0, int t1);      /* ModelSugo6.c */
void func_0019F230(int c, int n, int x);        /* asm */
char *func_0019D0B0(void *buf, int n);          /* asm: the name of chara n into buf (SceneTitle.c's declaration) */
int func_002E6F10(int i);                       /* ModelSugo6.c: die i's number */
void func_002E7B50(int i, int id, QVec *ofs);   /* ModelSugo6.c */
void func_002E8010(int j, int id, QVec *ofs);   /* ModelSugo6.c */
int func_00337ED0(int j, int k);                /* tu_00337D30, asm */
int func_00338910(int j, int k);                /* tu_00337D30, asm */
int func_00339300(int j, int k);                /* tu_00337D30, asm */
int func_0033E150(int j);                       /* tu_0033BE60.c: the computer's square */
void func_002E8770(void);                       /* ModelSugo6.c */
void func_0027C110(int a0);                     /* tu_0027C110, asm */
int func_00289F90(int *sq);                     /* tu_00289F90, asm (tu_0033BE60.c) */
int func_0028A060(int j, int *sq);              /* tu_00289F90, asm (tu_0033BE60.c) */
int func_0033D680(int j);                       /* tu_0033BE60 (parked): the computer's square */
int func_0033DA40(int j);                       /* tu_0033BE60 (parked): the computer's square */
int func_0028A2D0(int j, int *sq);              /* tu_00289F90, asm (tu_0033BE60.c) */
u8 func_0033E530(int j);                        /* tu_0033BE60.c (defined there as int: the u8
                                                   here is what func_0032B650 matched with) */
void func_00289350(int sq, int j, int a2);      /* tu_002890D0, asm (tu_0027C110.c) */

/* ---- prototypes ---- */

static int func_00329680(int j);
static int func_00329890(int sq, int j);
static int func_00329C00(int j);
static int func_00329EF0(int j);
static int func_0032A1A0(int sq, int j);
static int func_0032A530(int sq, int j);
static int func_0032AD30(int j);
static int func_0032B210(int sq);
static int func_0032B650(int j);
static int func_0032C910(int j);
static int func_0032D360(int j);
static int func_0032DE50(void);
static int func_0032E010(void);
static int func_0032E1D0(int j);
static int func_0032E320(int j, int sq);
static int func_0032E4F0(int j);
static int func_0032E760(int j);
static int func_0032E8C0(int j);
static int func_0032ED80(int sq);
static int func_0032F1C0(int sq, int j);
static int func_0032F7F0(int j);
static int func_0032FC60(int j);
static int func_0032FFA0(int j);
static int func_003302E0(int j);
static int func_00330620(int j);
static int func_00330AD0(int j);
static int func_003313C0(int sq);
static int func_00331550(void);
static int func_00331750(void);
static int func_00331950(void);
int func_00331B60(void);
static int func_00331D60(int k, int sq, int j);
int func_00332030(int sq, int j);

/* ---- helpers ---- */

/* the game's MIN / MAX (guide §6: MIN is `a > b ? b : a`) */
#define T329_MIN(a, b) ((a) > (b) ? (b) : (a))
#define T329_MAX(a, b) ((a) > (b) ? (a) : (b))
#define T329_CLAMP(m) T329_MAX(T329_MIN(m, 99999), -99999)

/* step 0 of a message event: message k into the message box, show it for 180 frames */
#define T329_MSG(buf, k)                                \
    func_00120C98(buf, D_00396420[k]);                  \
    func_00120C98(D_005C1610, buf);                     \
    D_005C1815[0].b5 = 1;                               \
    D_005BE128[0] = 0xB4;                               \
    func_00244890(8, 0, 0x2CDC, 0x2CDC, 0x1000)

/* the money message (D_00396420[77], a format with the amount) */
#define T329_MONEY(fmt, buf, v)                         \
    func_00120C98(fmt, D_00396420[77]);                 \
    func_00120820((u8 *)buf, fmt, v);                   \
    func_00120C98(D_005C1610, buf)

/* goal k (0..2) of player j already taken (tu_0033BE60.c's t33_used) */
static inline int t329_used(int j, int k) {
    int f;
    if (k == 0) {
        f = T329_GAME->pl[j].f2C.b4 != 0;
    } else if (k == 1) {
        f = T329_GAME->pl[j].f2C.b5 != 0;
    } else {
        f = T329_GAME->pl[j].f2C.b6 != 0;
    }
    return f;
}

/* set goal k (0..2) of player j */
static inline void t329_set(int j, int k, int on) {
    if (k == 0) {
        T329_GAME->pl[j].f2C.b4 = on;
    } else if (k == 1) {
        T329_GAME->pl[j].f2C.b5 = on;
    } else if (k == 2) {
        T329_GAME->pl[j].f2C.b6 = on;
    }
}

/* square sq of the board tables (tu_0027C110.c's t27_cell) */
static inline T329Cell *t329_cell(int sq) {
    if (D_005C127A.size == 1) {
        return (T329Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T329Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}

/* request mode m unless one is pending (tu_0027C110.c's t27_mode_req) */
static inline void t329_mode_req(int m) {
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        D_0039C894.next = m;
    }
}

/* advance the mode block (tu_0027C110.c's t27_mode_step) */
static inline void t329_mode_step(void) {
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

/* scratchpad LCG (0x7000015C), as PartsSugo6.c's */
static inline u32 t329_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* the pad buttons of player j, 0 for a computer player (tu_0027C110.c's t27_trig; an int
   parameter: the record address computed once) */
static inline int t329_trig(int j) {
    if (!T329_GAME->pl[j].f2C.b1) {
        return 0;
    }
    return padn_trig(T329_GAME->pl[j].f04);
}

/* batch 200's helpers (docs/notes/batch200.md, Rules 1 / 2): the board size passed in by
   the caller, and the board-game block seen up to its turn bytes */
/* the board-game block D_005BE140 seen up to its turn bytes at 0x313A (sugoroku.h's SgGame
   has them as ord[4]; T329Turn = D_005C127A, so turn.size is the byte at 0x5C127F) */
typedef struct {
    u8 pad[0x2E48];
    T329Pl pl[4];       /* 0x2E48 */
    T329Sq sq[0x50];    /* 0x2F08 */
    u8 pad30E8[0x313A - 0x30E8];
    T329Turn turn;      /* 0x313A = D_005C127A */
} T329GameX;
#define T329_GX ((T329GameX *)D_005BE140)
/* player j's home square on the current board (the size read inside: the first lookup) */
static inline int t329_homeu(u32 j) {
    if (D_005C127A.size == 1) {
        return T329_HT->h[T329_GAME->pl[j].kind].big;
    }
    return T329_HT->h[T329_GAME->pl[j].kind].small;
}
/* the same with the size passed in, an int and an enum index (two lookups of one index type
   share the address) */
typedef enum { T329_E0 } T329E;
static inline int t329_homes(int s, int j) {
    if (s == 1) {
        return T329_HT->h[T329_GAME->pl[j].kind].big;
    }
    return T329_HT->h[T329_GAME->pl[j].kind].small;
}
static inline int t329_homese(int s, T329E j) {
    if (s == 1) {
        return T329_HT->h[T329_GAME->pl[j].kind].big;
    }
    return T329_HT->h[T329_GAME->pl[j].kind].small;
}
/* the board table's square sq, the board size passed in by the caller (an int and a u32 square
   number: with two int ones MWCC shares the address; tu_0033BE60.c's t33_cellb / t33_cellbu) */
static inline T329Cell *t329_cells(int s, int sq) {
    if (s == 1) {
        return (T329Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T329Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
static inline T329Cell *t329_cellsu(int s, u32 sq) {
    if (s == 1) {
        return (T329Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T329Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}

/* square sq is a player's home on the board of size s (an enum index into t329_homese: the
   player record's address is computed in each arm, no pointer IV; func_0032D360) */
static inline int t329_ishome(int s, int sq) {
    int i;
    for (i = 0; i < 4; i++) {
        if (sq == t329_homese(s, (T329E)i)) {
            return 1;
        }
    }
    return 0;
}

/* ---- code ---- */

/* events 0, 7, 14, 21, 28, 35: a battle (D_004E2DC8 = k / 7) */
//@ func_00329680 0x329680
static int func_00329680(int j) {
    switch (D_005BE131[0]) {
    case 0:
        func_00244890(0x220, 0, 0x2CDC, 0x2CDC, 0x1000);
        if (!T329_GAME->pl[j].f2C.b1) {
            D_005BE131[0] = 3;
        } else {
            D_005BE131[0]++;
        }
        break;
    case 1:
        if (func_00337ED0(j, 4)) {
            D_005BE133[0] = 0;
            t329_mode_req(9);
            t329_mode_step();
            D_005BE131[0]++;
        }
        break;
    case 2:
        if (func_00338910(j, 4)) {
            D_005BE133[0] = 0;
            D_005BE131[0] = 10;
        }
        break;
    case 3:
        if (func_00339300(j, 4)) {
            D_005BE133[0] = 0;
            D_005BE131[0] = 10;
        }
        break;
    }
    if (D_005BE131[0] >= 10) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 1: one die thrown again, money = die * (level + 10) * 5 (at most 1000) */
//@ func_00329890 0x329890
static int func_00329890(int sq, int j) {
    char fmt[0x100];
    char buf[0x100];
    int add;
    int m;
    u8 lv; int d;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(fmt, 41);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005C5C30.a[0]->f1D4 = 1;
                D_005C5C30.a[1]->f1D4 = 0;
                D_005BE131[0]++;
            }
        }
        break;
    case 2:
        if (func_0027CBB0(sq, !T329_GAME->pl[j].f2C.b1)) {
            lv = T329_GS->chara[T329_GAME->pl[j].kind].f28;
            d = func_002E6F10(0);
            add = d * ((lv + 10) * 5);
            add = add < 1000 ? add : 1000;
            m = add + T329_GAME->pl[j].money;
            T329_GAME->pl[j].money = T329_CLAMP(m);
            T329_MONEY(fmt, buf, add);
            D_005C1815[0].b5 = 1;
            D_005BE128[0] = 0xB4;
            func_00244890(9, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE131[0]++;
        }
        break;
    case 3:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 4) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 3: money by the rank of the player, (5 - place) * (level + 10) * 6 (at most 1000) */
//@ func_00329C00 0x329c00
static int func_00329C00(int j) {
    char fmt[0x100];
    char buf[0x100];
    int ord[4];
    int add;
    int m;
    u8 lv;
    int d;
    switch (D_005BE131[0]) {
    case 0:
        func_00120820((u8 *)fmt, "%s", D_00396420[44]);
        func_00120C98(D_005C1610, fmt);
        D_005C1815[0].b5 = 1;
        D_005BE128[0] = 0xB4;
        func_00244890(8, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                lv = T329_GS->chara[T329_GAME->pl[j].kind].f28;
                d = 5 - func_00289970(j, ord);
                add = d * ((lv + 10) * 6);
                add = add < 1000 ? add : 1000;
                m = add + T329_GAME->pl[j].money;
                T329_GAME->pl[j].money = T329_CLAMP(m);
                T329_MONEY(fmt, buf, add);
                D_005BE128[0] = 0xB4;
                func_00244890(9, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE131[0]++;
            }
        }
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 3) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 4: money (level + 5) * 20 */
//@ func_00329EF0 0x329ef0
static int func_00329EF0(int j) {
    char fmt[0x100];
    char buf[0x100];
    int add;
    int m;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(fmt, 45);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                add = (T329_GS->chara[T329_GAME->pl[j].kind].f28 + 5) * 20;
                m = add + T329_GAME->pl[j].money;
                T329_GAME->pl[j].money = T329_CLAMP(m);
                T329_MONEY(fmt, buf, add);
                D_005BE128[0] = 0xB4;
                func_00244890(9, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE131[0]++;
            }
        }
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 3) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 2: both dice thrown again, money = (level + 10) * 4 * sum (at most 1500) */
//@ func_0032A1A0 0x32a1a0
static int func_0032A1A0(int sq, int j) {
    char fmt[0x100];
    char buf[0x100];
    int add;
    int m;
    u8 lv; int d;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(fmt, 41);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005C5C30.a[0]->f1D4 = 1;
                D_005C5C30.a[1]->f1D4 = 1;
                D_005BE131[0]++;
            }
        }
        break;
    case 2:
        if (func_0027CBB0(sq, !T329_GAME->pl[j].f2C.b1)) {
            lv = T329_GS->chara[T329_GAME->pl[j].kind].f28;
            add = (func_002E6F10(0) + func_002E6F10(1)) * ((lv + 10) * 4);
            add = add < 1500 ? add : 1500;
            m = add + T329_GAME->pl[j].money;
            T329_GAME->pl[j].money = T329_CLAMP(m);
            T329_MONEY(fmt, buf, add);
            D_005C1815[0].b5 = 1;
            D_005BE128[0] = 0xB4;
            func_00244890(9, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE131[0]++;
        }
        break;
    case 3:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 4) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* the yes / no event (matched in batch 199): message 42, then 43 with the cursor (b4 = yes,
   b3 = shown); the pad of the current player or, for a computer, func_0033E330 at 90 frames
   and the confirm at 0; yes throws the die: even doubles the money, odd halves it (both
   clamped), the amount in message 77 / 82 */
//@ func_0032A530 0x32a530
static int func_0032A530(int sq, int j) {
    char fmt[0x100];
    char buf[0x100];
    QVec o;
    int trig;
    int v;
    int m;
    int even;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(fmt, 42);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                func_00120C98(D_005C1610, D_00396420[43]);
                D_005C1815[0].b4 = 1;
                D_005C1815[0].b3 = 1;
                D_005BE131[0]++;
                if (!T329_GAME->pl[j].f2C.b1) {
                    D_005BE128[0] = 0xB4;
                }
            }
        }
        break;
    case 2:
        trig = t329_trig(T329_CUR);
        if (!T329_GAME->pl[j].f2C.b1) {
            trig = 0;
            if (D_005BE128[0] > 0) {
                D_005BE128[0]--;
                if (D_005BE128[0] == 0x5A) {
                    if (!func_0033E330(j)) {
                        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        D_005C1815[0].b4 = 0;
                    }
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
                D_005BE131[0] = 10;
            } else {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005C5C30.a[0]->f1D4 = 1;
                D_005C5C30.a[1]->f1D4 = 0;
                D_005BE128[0] = 0xB4;
                D_005BE131[0]++;
            }
            D_005C1815[0].b3 = 0;
        } else if (trig & 0x10) {
            if (D_005C1815[0].b4) {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 0;
        }
        break;
    case 3:
        if (func_0027CBB0(sq, !T329_GAME->pl[j].f2C.b1)) {
            /* the test in a local first (`xor; sltiu; beqz` - as the if's condition: bnez) */
            even = func_002E6F10(0) % 2 == 0;
            if (even) {
                v = T329_GAME->pl[j].money;
                m = v * 2;
                T329_GAME->pl[j].money = T329_CLAMP(m);
                func_00120C98(fmt, D_00396420[77]);
                func_00120820((u8 *)buf, fmt, v);
            } else {
                v = T329_GAME->pl[j].money / 2;
                m = T329_GAME->pl[j].money - v;
                T329_GAME->pl[j].money = T329_CLAMP(m);
                func_00120C98(fmt, D_00396420[82]);
                func_00120820((u8 *)buf, fmt, v);
            }
            func_00120C98(D_005C1610, buf);
            D_005C1815[0].b5 = 1;
            D_005BE128[0] = 0xB4;
            o.x = 0.0f;
            o.y = -150.0f;
            o.z = 0.0f;
            o.w = 0.0f;
            func_002E8010(j, 0xED, &o);
            func_00244890(0xD, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE131[0]++;
        }
        break;
    case 4:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005BE131[0] = 10;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 10) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* func_0032E8C0's twin (matched in batch 199; message 46 / 78, the price up to 1.2, step 4 waits
   for func_00280520) */
//@ func_0032AD30 0x32ad30
static int func_0032AD30(int j) {
    char buf[0x100];
    int list[0x50];
    QVec v;
    int n;
    int sq;
    T329Cell *c;
    /* a dead read of the square's cell: its branch on the board size stays, empty (the
       original's `bne size, 1, next` at the entry; written as an empty `if` or a bare
       `t329_cell(j);` the branch goes) */
    c = t329_cell(j);
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 46);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                n = func_00289AF0(j, list, 1);
                if (n == 0) {
                    func_00120C98(buf, D_00396420[78]);
                    func_00120C98(D_005C1610, buf);
                    D_005BE128[0] = 0xB4;
                    D_005BE131[0]++;
                } else {
                    D_005C1815[0].b5 = 0;
                    sq = list[n != 0 ? t329_rand() % n : 0];
                    if (sq < 0x50) {
                        D_005C1570[0] = sq;
                    }
                    {
                        int k = D_005C1570[0];
                        v.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                        v.y = 0.0f;
                        v.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                    }
                    v.w = 1.0f;
                    vu0CopyVector(&D_005C1550, &v);
                    T329_GAME->sq[D_005C1570[0]].price = (u32)(1.2f * (u32)T329_GAME->sq[(u32)D_005C1570[0]].price);
                    func_002E7B50(D_005C1570[0], 0xAA, NULL);
                    func_00244890(6, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_005BE128[0] = 0xB4;
                    D_005BE131[0] = 3;
                }
            }
        }
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005BE131[0] = 10;
            }
        }
        break;
    case 3:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005BE131[0]++;
            }
        }
        break;
    case 4:
        if (func_00280520(D_005C1570[0], j, NULL, 1)) {
            D_005BE131[0] = 10;
        }
        break;
    }
    if (D_005BE131[0] >= 10) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* func_0032B210: matched in batch 199 (batch 200's Rule 1: the square k in a named local, the board size as the cell inlines' argument, docs/notes/batch200.md) */
//@ func_0032B210 0x32b210
static int func_0032B210(int sq) {
    char buf[0x100];
    QVec v;
    int i;
    int n;
    switch (D_005BE131[0]) {
    case 0:
        func_00120C98(buf, D_00396420[47]);
        func_00120C98(D_005C1610, buf);
        D_005C1815[0].b5 = 1;
        func_00288B80();
        D_005BE128[0] = 0xB4;
        func_00244890(8, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                
                for (i = 0; i < 3; i++) {
                    n = t329_cell(sq)->link[i];
                    if (n != 0xFF && t329_cell(n)->kind < 3U && !T329_GAME->sq[n].f4.b0) {
                        T329_GAME->sq[n].f4.b0 = 1;
                        break;
                    }
                }
                if (i < 3) {
                    if (n < 0x50) {
                        D_005C1570[0] = n;
                    }
                    {
                        int k = D_005C1570[0];
                        v.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                        v.y = 0.0f;
                        v.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                    }
                    v.w = 1.0f;
                    vu0CopyVector(&D_005C1550, &v);
                    T329_GAME->sq[D_005C1570[0]].price = (u32)(1.2f * (u32)T329_GAME->sq[(u32)D_005C1570[0]].price);
                    func_002E7B50(D_005C1570[0], 0xAA, NULL);
                    func_00244890(6, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_005BE128[0] = 0x3C;
                } else {
                    D_005BE131[0]++;
                }
            }
        }
        break;
    }
    if (D_005BE131[0] >= 2) {
        func_00288B80();
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 9 (message 48, the toll of the square under the camera): step 1 asks func_0028A2D0(j)
   for squares (none: message 84, out); 2 the player (or the computer, func_0033E530) picks one
   with the cursor; 3 a square of kind 1 / 2 owned by another player (not price-locked, f4.b2)
   whose doubled price the player can pay: the format message 36 with the amount; 4 yes / no;
   5 the player pays 2 * price (clamped), the owner (if any) gets it, func_00289350; 6..8 the
   wait and the moves (func_00280960 / func_00280520); 9 the human player's yes / no again.
   Matched in batch 211 (99.9% in batch 209; the shape: docs/notes/batch209.md): the pad read
   (t329_trig) in each of cases 2 / 3 / 4 / 9; the bit stores of D_005C1815 before the step
   store; D_005C1288 an incomplete u8 array assigned in the test; the money test as a u32
   compare; the owner block re-reads the square index (volatile), indexes with (T329E) / (u32),
   stores the owner through T329_GX->turn.f0E and doubles as `q->price << 1`; the player's
   payment as `-price * 2 - -money` (the original's `negu; sll; addu v1(-2 price), v0(money)`:
   every `+ money` form puts money in rs) */
//@ func_0032B650 0x32b650
static int func_0032B650(int j) {
    char buf[0x100];
    char msg[0x100];
    QVec v;
    int trig;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 48);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                if (func_0028A2D0(j, NULL) > 0) {
                    D_005C1815[0].b5 = 0;
                    func_00120C98(D_005C1610, D_00396420[49]);
                    D_005C1815[0].b4 = 1;
                    D_005C1815[0].b3 = 1;
                    D_005BE131[0]++;
                    if (!T329_GAME->pl[j].f2C.b1) {
                        D_005BE128[0] = 0xB4;
                        D_005C1288[0] = 0x50;
                    }
                } else {
                    func_00120C98(D_005C1610, D_00396420[84]);
                    D_005C1815[0].b5 = 1;
                    D_005BE128[0] = 0xB4;
                    D_005BE131[0] = 10;
                }
            }
        }
        break;
    case 2:
        trig = t329_trig(T329_CUR);
        if (!T329_GAME->pl[j].f2C.b1) {
            trig = 0;
            if (D_005BE128[0] > 0) {
                D_005BE128[0]--;
                if (D_005BE128[0] == 0x5A) {
                    if ((D_005C1288[0] = func_0033E530(j)) >= 0x50) {
                        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                        D_005C1815[0].b4 = 0;
                    }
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
                D_005BE131[0] = 20;
            } else {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE128[0] = 0x28;
                if (!T329_GAME->pl[j].f2C.b1) {
                    if (D_005C1288[0] < 0x50) {
                        D_005C1570[0] = D_005C1288[0];
                    }
                    {
                        int k = D_005C1570[0];
                        v.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                        v.y = 0.0f;
                        v.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                    }
                    v.w = 1.0f;
                    vu0CopyVector(&D_005C1550, &v);
                }
                D_005BE131[0]++;
            }
            D_005C1815[0].b3 = 0;
        } else if (trig & 0x10) {
            if (D_005C1815[0].b4) {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 0;
        }
        break;
    case 3:
        trig = t329_trig(T329_CUR);
        if (!T329_GAME->pl[j].f2C.b1) {
            trig = 0;
            if (D_005BE128[0] > 0) {
                D_005BE128[0]--;
                if (D_005BE128[0] == 0) {
                    trig |= 0x40;
                }
            }
        }
        if (trig & 0x40) {
            if ((u32)(t329_cell(D_005C1570[0])->kind - 1) < 2) {
                if ((u32)(T329_GAME->sq[D_005C1570[0]].price * 2) <= (u32)T329_GAME->pl[j].money && j != T329_GAME->sq[D_005C1570[0]].owner && !T329_GAME->sq[D_005C1570[0]].f4.b2) {
                    func_00120C98(buf, D_00396420[36]);
                    func_00120820((u8 *)msg, buf, T329_GAME->sq[D_005C1570[0]].price * 2);
                    func_00120C98(D_005C1610, msg);
                    D_005C1815[0].b4 = 1;
                    D_005C1815[0].b3 = 1;
                    if (!T329_GAME->pl[j].f2C.b1) {
                        D_005BE128[0] = 0xB4;
                        D_005C1815[0].b4 = 1;
                    }
                    D_005BE131[0]++;
                }
            }
        } else if (trig & 0x10) {
            func_00120C98(D_005C1610, D_00396420[50]);
            D_005C1815[0].b4 = 1;
            D_005C1815[0].b3 = 1;
            D_005BE131[0] = 9;
        } else {
            func_0027C110(0);
        }
        break;
    case 4:
        trig = t329_trig(T329_CUR);
        if (!T329_GAME->pl[j].f2C.b1) {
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
                D_005BE131[0] = 3;
            } else {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE128[0] = 0xB4;
                D_005BE131[0]++;
            }
            D_005C1815[0].b3 = 0;
        } else if (trig & 0x10) {
            if (D_005C1815[0].b4) {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 0;
        }
        break;
    case 5:
        {
            int m = -T329_GAME->sq[D_005C1570[0]].price * 2 - -T329_GAME->pl[j].money;
            T329_GAME->pl[j].money = T329_CLAMP(m);
        }
        if (T329_GAME->sq[(u32)D_005C1570[0]].owner < 4) {
            T329Sq *q = &T329_GAME->sq[(T329E)((volatile int *)D_005C1570)[0]];
            int m;
            T329_GX->turn.f0E = q->owner;
            m = (q->price << 1) + T329_GAME->pl[q->owner].money;
            T329_GAME->pl[q->owner].money = T329_CLAMP(m);
        } else {
            T329_GX->turn.f0E = 4;
        }
        func_00289350(D_005C1570[0], j, 1);
        D_005BE12C[0] = 0;
        D_005BE128[0] = 0x28;
        D_005BE131[0]++;
        break;
    case 6:
        D_005BE128[0] -= T329_MIN(D_005BE128[0], 1);
        if (D_005BE128[0] == 0) {
            if (D_005C1288[0] < 4) {
                D_005BE131[0]++;
            } else {
                D_005BE131[0] = 8;
            }
        }
        break;
    case 7:
        if (func_00280960(D_005C1570[0], D_005C1288[0], 0)) {
            D_005BE131[0]++;
        }
        break;
    case 8:
        if (func_00280520(D_005C1570[0], j, NULL, 0)) {
            D_005BE131[0] = 20;
        }
        break;
    case 9:
        trig = t329_trig(T329_CUR);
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
            if (D_005C1815[0].b4) {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE131[0] = 20;
            } else {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE131[0] = 3;
            }
            D_005C1815[0].b3 = 0;
        } else if (trig & 0x10) {
            if (D_005C1815[0].b4) {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 0;
        }
        break;
    case 10:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005BE131[0] = 20;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 20) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 10 (message 51): if func_00289F90 finds squares, player j picks one of them (the
   cursor through func_0027C110; a computer player with func_0033D680) - only a square of kind 1
   or 2 owned by nobody (4) is taken - and moves there; else message 79. Matched in batch 201
   (Rule 1; the camera's square read with an enum index `pl[(T329E)j].sq`: the int index reuses
   the record address kept in s0, the original computes it again). */
//@ func_0032C910 0x32c910
static int func_0032C910(int j) {
    char buf[0x100];
    QVec v;
    QVec w;
    QVec d;
    int trig = t329_trig(T329_CUR);
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 51);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                if (func_00289F90(NULL) > 0) {
                    D_005BE131[0] = 3;
                    D_005BE128[0] = 0x3C;
                } else {
                    func_00120C98(buf, D_00396420[79]);
                    func_00120C98(D_005C1610, buf);
                    D_005C1815[0].b5 = 1;
                    D_005BE128[0] = 0xB4;
                    D_005BE131[0]++;
                }
            }
        }
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005BE131[0] = 10;
            }
        }
        break;
    case 3:
        if (!T329_GAME->pl[j].f2C.b1) {
            trig = 0;
            if (D_005BE128[0] > 0) {
                D_005BE128[0]--;
                if (D_005BE128[0] == 0) {
                    int h;
                    trig |= 0x40;
                    h = func_0033D680(j);
                    if (h < 0x50) {
                        D_005C1570[0] = h;
                    }
                    {
                        int k = D_005C1570[0];
                        v.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                        v.y = 0.0f;
                        v.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                    }
                    v.w = 1.0f;
                    vu0CopyVector(&D_005C1550, &v);
                }
            }
        }
        if (trig & 0x40) {
            if ((u32)(t329_cell(D_005C1570[0])->kind - 1) < 2 && T329_GAME->sq[D_005C1570[0]].owner == 4) {
                D_005C1815[0].b4 = 1;
                D_005C1815[0].b3 = 1;
                func_00120C98(D_005C1610, D_00396420[26]);
                if (!T329_GAME->pl[j].f2C.b1) {
                    D_005BE128[0] = 0xB4;
                    D_005C1815[0].b4 = 1;
                }
                D_005BE131[0]++;
            }
        } else {
            func_0027C110(0);
        }
        break;
    case 4:
        if (!T329_GAME->pl[j].f2C.b1) {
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
                D_005BE131[0] = 3;
            } else {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                T329_GAME->pl[j].last = 0x50;
                T329_GAME->pl[j].sq = D_005C1570[0];
                if (T329_GAME->pl[j].sq < 0x50) {
                    D_005C1570[0] = T329_GAME->pl[j].sq;
                }
                {
                    int k = T329_GAME->pl[(T329E)j].sq;
                    w.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                    w.y = 0.0f;
                    w.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                }
                w.w = 1.0f;
                vu0CopyVector(&D_005C1550, &w);
                func_002890D0(D_005C1570[0], j, 1);
                func_002E8770();
                D_005BE131[0]++;
                func_002E8010(j, 0x47, NULL);
                func_00244890(0x239, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b3 = 0;
        } else if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE131[0] = 3;
            D_005C1815[0].b3 = 0;
        }
        break;
    case 5:
        {
            QVec *pb = &D_005C14E0;
            QVec *pa = &D_005C1550;
            QVec *pd = &d;
            vu0SubVector(pd, pa, pb);
        }
        if (!(3600.0f < vu0Distance2(&d, (void *)0x700000C0))) {
            D_005BE12E[0] = func_00280D60(D_005C1570[0], j);
            D_005BE131[0] = 10;
            if (D_005BE12E[0] != 9) {
                D_005BE122[0] = 7;
            } else {
                D_005BE122[0] = 0xD;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 10) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 11 (message 52): as event 10 with func_0028A060 / func_0033DA40, and the square must
   also be owned by another player and be nobody's home (t329_ishome). Matched in batch 201:
   the function under `opt_rebuildconditionals off` (the `nop` after each arm's `lbu` in the home
   loop, as tu_0027C110.c's func_00280D60). */
#pragma push
#pragma opt_rebuildconditionals off
//@ func_0032D360 0x32d360
static int func_0032D360(int j) {
    char buf[0x100];
    QVec v;
    QVec w;
    QVec d;
    int trig = t329_trig(T329_CUR);
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 52);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                if (func_0028A060(j, NULL) > 0) {
                    D_005BE131[0] = 3;
                    D_005BE128[0] = 0x3C;
                } else {
                    func_00120C98(buf, D_00396420[79]);
                    func_00120C98(D_005C1610, buf);
                    D_005C1815[0].b5 = 1;
                    D_005BE128[0] = 0xB4;
                    D_005BE131[0]++;
                }
            }
        }
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005BE131[0] = 10;
            }
        }
        break;
    case 3:
        if (!T329_GAME->pl[j].f2C.b1) {
            trig = 0;
            if (D_005BE128[0] > 0) {
                D_005BE128[0]--;
                if (D_005BE128[0] == 0) {
                    int h;
                    trig |= 0x40;
                    h = func_0033DA40(j);
                    if (h < 0x50) {
                        D_005C1570[0] = h;
                    }
                    {
                        int k = D_005C1570[0];
                        v.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                        v.y = 0.0f;
                        v.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                    }
                    v.w = 1.0f;
                    vu0CopyVector(&D_005C1550, &v);
                }
            }
        }
        if (trig & 0x40) {
            if ((u32)(t329_cell(D_005C1570[0])->kind - 1) < 2 && T329_GAME->sq[D_005C1570[0]].owner != 4 && j != T329_GAME->sq[D_005C1570[0]].owner && !t329_ishome(D_005C127A.size, D_005C1570[0])) {
                D_005C1815[0].b4 = 1;
                D_005C1815[0].b3 = 1;
                func_00120C98(D_005C1610, D_00396420[26]);
                if (!T329_GAME->pl[j].f2C.b1) {
                    D_005BE128[0] = 0xB4;
                    D_005C1815[0].b4 = 1;
                }
                D_005BE131[0]++;
            }
        } else {
            func_0027C110(0);
        }
        break;
    case 4:
        if (!T329_GAME->pl[j].f2C.b1) {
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
                D_005BE131[0] = 3;
            } else {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                T329_GAME->pl[j].last = 0x50;
                T329_GAME->pl[j].sq = D_005C1570[0];
                if (T329_GAME->pl[j].sq < 0x50) {
                    D_005C1570[0] = T329_GAME->pl[j].sq;
                }
                {
                    int k = T329_GAME->pl[(T329E)j].sq;
                    w.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                    w.y = 0.0f;
                    w.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                }
                w.w = 1.0f;
                vu0CopyVector(&D_005C1550, &w);
                func_002890D0(D_005C1570[0], j, 1);
                func_002E8770();
                D_005BE131[0]++;
                func_002E8010(j, 0x47, NULL);
                func_00244890(0x239, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b3 = 0;
        } else if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE131[0] = 3;
            D_005C1815[0].b3 = 0;
        }
        break;
    case 5:
        {
            QVec *pb = &D_005C14E0;
            QVec *pa = &D_005C1550;
            QVec *pd = &d;
            vu0SubVector(pd, pa, pb);
        }
        if (!(3600.0f < vu0Distance2(&d, (void *)0x700000C0))) {
            D_005BE12E[0] = func_00280D60(D_005C1570[0], j);
            D_005BE131[0] = 10;
            if (D_005BE12E[0] != 9) {
                D_005BE122[0] = 7;
            } else {
                D_005BE122[0] = 0xD;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 10) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}
#pragma pop

/* event 12: one die for the next move */
//@ func_0032DE50 0x32de50
static int func_0032DE50(void) {
    char buf[0x100];
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 53);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005C5C30.a[0]->f1D4 = 1;
                D_005C5C30.a[1]->f1D4 = 0;
                if (!T329_GAME->pl[T329_CUR].f2C.b1) {
                    D_005BE134[0] = 0;
                    D_005BE122[0] = 2;
                } else {
                    D_005BE122[0] = 5;
                }
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 2) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 13: both dice for the next move */
//@ func_0032E010 0x32e010
static int func_0032E010(void) {
    char buf[0x100];
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 54);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005C5C30.a[0]->f1D4 = 1;
                D_005C5C30.a[1]->f1D4 = 1;
                if (!T329_GAME->pl[T329_CUR].f2C.b1) {
                    D_005BE134[0] = 0;
                    D_005BE122[0] = 2;
                } else {
                    D_005BE122[0] = 5;
                }
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 2) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 15 */
//@ func_0032E1D0 0x32e1d0
static int func_0032E1D0(int j) {
    char buf[0x100];
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 55);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                func_00289270(j);
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 2) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 16: the player's character gains a level (up to 49); sq comes in a1, which the
   dispatcher leaves as it got it */
//@ func_0032E320 0x32e320
static int func_0032E320(int j, int sq) {
    char buf[0x100];
    int c;
    int lv;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 56);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                c = T329_GAME->pl[j].kind;
                lv = (u8)(T329_GS->chara[c].f28 + 1);
                if (lv < 0x31) {
                    func_0019F230(c, lv, 0);
                    func_002E7B50(sq, 0x25, 0);
                    func_00244890(7, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 2) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 17: all three goals of the player taken */
//@ func_0032E4F0 0x32e4f0
static int func_0032E4F0(int j) {
    char buf[0x100];
    int k;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 57);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                for (k = 0; k < 3; k++) {
                    if (!t329_used(j, k)) {
                        func_002879C0(3, 1, j);
                    }
                    t329_set(j, k, 1);
                }
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 2) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 18 */
//@ func_0032E760 0x32e760
static int func_0032E760(int j) {
    char buf[0x100];
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 58);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                T329_GAME->pl[j].f1C = 2;
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 2) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* func_0032ED80's twin (matched in batch 199 at the first compile, Rule 1's cell block): the
   message, then a random square of the ones player j may go to (func_00289AF0), the camera
   moved there and its price down to 0.8; step 4 waits for func_00280960 */
//@ func_0032E8C0 0x32e8c0
static int func_0032E8C0(int j) {
    char buf[0x100];
    int list[0x50];
    QVec v;
    int n;
    int sq;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 59);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                n = func_00289AF0(j, list, 1);
                if (n == 0) {
                    func_00120C98(buf, D_00396420[80]);
                    func_00120C98(D_005C1610, buf);
                    D_005BE128[0] = 0xB4;
                    D_005BE131[0]++;
                } else {
                    D_005C1815[0].b5 = 0;
                    sq = list[n != 0 ? t329_rand() % n : 0];
                    if (sq < 0x50) {
                        D_005C1570[0] = sq;
                    }
                    {
                        int k = D_005C1570[0];
                        v.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                        v.y = 0.0f;
                        v.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                    }
                    v.w = 1.0f;
                    vu0CopyVector(&D_005C1550, &v);
                    T329_GAME->sq[D_005C1570[0]].price = (u32)(0.8f * (u32)T329_GAME->sq[(u32)D_005C1570[0]].price);
                    func_002E7B50(D_005C1570[0], 0xB9, NULL);
                    func_00244890(0x231, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_005BE128[0] = 0x3C;
                    D_005BE131[0] = 3;
                }
            }
        }
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005BE131[0] = 10;
            }
        }
        break;
    case 3:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005BE131[0]++;
            }
        }
        break;
    case 4:
        if (func_00280960(D_005C1570[0], j, 1)) {
            D_005BE131[0] = 10;
        }
        break;
    }
    if (D_005BE131[0] >= 10) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* func_0032ED80: matched in batch 199 (func_0032B210's twin, the same change, docs/notes/batch200.md) */
//@ func_0032ED80 0x32ed80
static int func_0032ED80(int sq) {
    char buf[0x100];
    QVec v;
    int i;
    int n;
    switch (D_005BE131[0]) {
    case 0:
        func_00120C98(buf, D_00396420[60]);
        func_00120C98(D_005C1610, buf);
        D_005C1815[0].b5 = 1;
        func_00288B80();
        D_005BE128[0] = 0xB4;
        func_00244890(8, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                
                for (i = 0; i < 3; i++) {
                    n = t329_cell(sq)->link[i];
                    if (n != 0xFF && t329_cell(n)->kind < 3U && !T329_GAME->sq[n].f4.b0) {
                        T329_GAME->sq[n].f4.b0 = 1;
                        break;
                    }
                }
                if (i < 3) {
                    if (n < 0x50) {
                        D_005C1570[0] = n;
                    }
                    {
                        int k = D_005C1570[0];
                        v.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                        v.y = 0.0f;
                        v.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                    }
                    v.w = 1.0f;
                    vu0CopyVector(&D_005C1550, &v);
                    T329_GAME->sq[D_005C1570[0]].price = (u32)(0.8f * (u32)T329_GAME->sq[(u32)D_005C1570[0]].price);
                    func_002E7B50(D_005C1570[0], 0xB9, NULL);
                    func_00244890(0x231, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_005BE128[0] = 0x3C;
                } else {
                    D_005BE131[0]++;
                }
            }
        }
        break;
    }
    if (D_005BE131[0] >= 2) {
        func_00288B80();
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* the money event (matched in batch 199): a die throw takes (level + 10) * 5 * die (at most
   1000) from player j; step 3: with money left a message with the amount, in debt a message
   with the debt when func_002897C0(j) > 0, else the player out (f1C = 1, his object hidden,
   his piece home); steps 6 / 7 pick a square (func_0027FCE0) and wait for func_00280960 */
//@ func_0032F1C0 0x32f1c0
static int func_0032F1C0(int sq, int j) {
    char fmt[0x100];
    char buf[0x100];
    int p;
    int t0;
    int t1;
    int add;
    int m;
    int h;
    int d;
    u8 lv;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(fmt, 61);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005C5C30.a[0]->f1D4 = 1;
                D_005C5C30.a[1]->f1D4 = 0;
                D_005BE131[0]++;
            }
        }
        break;
    case 2:
        if (func_0027CBB0(sq, !T329_GAME->pl[j].f2C.b1)) {
            lv = T329_GS->chara[T329_GAME->pl[j].kind].f28;
            /* the die in a local of its own (written in the product, the mult takes its
               operands the other way round) */
                        d = func_002E6F10(0);
                        add = d * ((lv + 10) * 5);
            add = add < 1000 ? add : 1000;
            D_005BE131[0]++;
            m = T329_GAME->pl[j].money - add;
            T329_GAME->pl[j].money = T329_CLAMP(m);
            func_002E7B50(sq, 0xED, NULL);
            func_00244890(0xD, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
        break;
    case 3:
        if (T329_GAME->pl[j].money >= 0) {
            lv = T329_GS->chara[T329_GAME->pl[j].kind].f28;
            /* the die in a local of its own (written in the product, the mult takes its
               operands the other way round) */
                        d = func_002E6F10(0);
                        add = d * ((lv + 10) * 5);
            add = add < 1000 ? add : 1000;
            func_00120C98(fmt, D_00396420[82]);
            func_00120820((u8 *)buf, fmt, add);
            func_00120C98(D_005C1610, buf);
            D_005C1815[0].b5 = 1;
            D_005BE128[0] = 0xB4;
            D_005BE131[0]++;
        } else if (func_002897C0(j) > 0) {
            func_00120C98(fmt, D_00396420[81]);
            func_00120820((u8 *)buf, fmt, -T329_GAME->pl[j].money);
            func_00120C98(D_005C1610, buf);
            D_005C1815[0].b5 = 1;
            D_005BE128[0] = 0xB4;
            D_005BE131[0] = 5;
        } else {
            T329_GAME->pl[j].f1C = 1;
            D_005C5C30.b[T329_GAME->pl[j].obj]->f290 = 0;
            h = t329_homes(D_005C127A.size, j);
            func_002E72F0(h, &t0, &t1);
            func_002E7A60(h, t0, t1);
            D_005BE122[0] = 10;
            D_005BE131[0] = 10;
        }
        break;
    case 4:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005BE131[0] = 10;
            }
        }
        break;
    case 5:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005BE131[0]++;
            }
        }
        break;
    case 6:
        if (func_0027FCE0(j, &p, !T329_GAME->pl[j].f2C.b1)) {
            D_005BE12D[0] = p;
            D_005BE131[0]++;
        }
        break;
    case 7:
        if (func_00280960(D_005BE12D[0], j, 0)) {
            D_005BE131[0] = 3;
        }
        break;
    }
    if (D_005BE131[0] >= 10) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 23 (message 62): the ranking (func_00289970) is walked from the last place up; the
   first player still in the money events (f1C != 1) gets message 63 if it is j, else j pays
   him a tenth of his money (message 83 with the amount and his name, model 0xED, sound 0xD) */
//@ func_0032F7F0 0x32f7f0
static int func_0032F7F0(int j) {
    char buf[0x100];
    char out[0x100];
    char name[0x40];
    int ord[4];
    int k;
    int m;
    switch (D_005BE131[0]) {
    case 0:
        func_00120C98(buf, D_00396420[62]);
        func_00120C98(D_005C1610, buf);
        D_005C1815[0].b5 = 1;
        D_005BE128[0] = 0xB4;
        func_00244890(8, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                func_00289970(j, ord);
                for (k = 3; k >= 0; k--) {
                    if (T329_GAME->pl[ord[k]].f1C != 1) {
                        if (j == ord[k]) {
                            func_00120C98(out, D_00396420[63]);
                        } else {
                            func_00120C98(buf, D_00396420[83]);
                            {
                                /* t assigned twice: the ord[k] load is issued before the
                                   money load, as in the original (guide §6, batch 76) */
                                int t;
                                t = ord[k];
                                m = T329_GAME->pl[j].money;
                                t = T329_GAME->pl[t].kind;
                                func_00120820((u8 *)out, buf, m / 10, func_0019D0B0(name, t));
                            }
                            m = T329_GAME->pl[j].money / 10 + T329_GAME->pl[ord[k]].money;
                            T329_GAME->pl[ord[k]].money = T329_CLAMP(m);
                            /* `m - m / 10` gives `mult 0x66666667; subu` (93.6%) */
                            m = T329_GAME->pl[j].money + T329_GAME->pl[j].money / -10;
                            T329_GAME->pl[j].money = T329_CLAMP(m);
                            func_002E8010(j, 0xED, NULL);
                            func_00244890(0xD, 0, 0x2CDC, 0x2CDC, 0x1000);
                        }
                        func_00120C98(D_005C1610, out);
                        D_005C1815[0].b5 = 1;
                        D_005BE128[0] = 0xB4;
                        break;
                    }
                }
                D_005BE131[0]++;
            }
        }
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 3) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* events 24 / 25 / 26 (the player is moved to a square; wait for the camera) */

/* func_0032FC60: matched in batch 199 (batch 200's Rule 1: k read once into a local, docs/notes/batch200.md) */
//@ func_0032FC60 0x32fc60
static int func_0032FC60(int j) {
    char buf[0x100];
    QVec v;
    QVec d;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 64);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                T329_GAME->pl[j].last = 0x50;
                T329_GAME->pl[j].sq = 0xB;
                D_005C1570[0] = 0xB;
                {
                    int k = T329_GAME->pl[j].sq;
                    v.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                    v.y = 0.0f;
                    v.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                }
                v.w = 1.0f;
                vu0CopyVector(&D_005C1550, &v);
                func_002890D0(0xB, j, 1);
                func_002E8010(j, 0x47, 0);
                func_00244890(0x239, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE131[0]++;
            }
        }
        break;
    case 2:
        {
            QVec *pb = &D_005C14E0;
            QVec *pa = &D_005C1550;
            QVec *pd = &d;
            vu0SubVector(pd, pa, pb);
        }
        if (!(3600.0f < vu0Distance2(&d, (void *)0x700000C0))) {
            D_005BE131[0]++;
        }
        break;
    }
    if (D_005BE131[0] >= 3) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* func_0032FFA0: matched in batch 199 (func_0032FC60's sibling, the same change, docs/notes/batch200.md) */
//@ func_0032FFA0 0x32ffa0
static int func_0032FFA0(int j) {
    char buf[0x100];
    QVec v;
    QVec d;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 66);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                T329_GAME->pl[j].last = 0x50;
                T329_GAME->pl[j].sq = 0x42;
                D_005C1570[0] = 0x42;
                {
                    int k = T329_GAME->pl[j].sq;
                    v.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                    v.y = 0.0f;
                    v.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                }
                v.w = 1.0f;
                vu0CopyVector(&D_005C1550, &v);
                func_002890D0(0x42, j, 1);
                func_002E8010(j, 0x47, 0);
                func_00244890(0x239, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE131[0]++;
            }
        }
        break;
    case 2:
        {
            QVec *pb = &D_005C14E0;
            QVec *pa = &D_005C1550;
            QVec *pd = &d;
            vu0SubVector(pd, pa, pb);
        }
        if (!(3600.0f < vu0Distance2(&d, (void *)0x700000C0))) {
            D_005BE131[0]++;
        }
        break;
    }
    if (D_005BE131[0] >= 3) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* func_003302E0: matched in batch 199 (func_0032FC60's sibling, the same change, docs/notes/batch200.md) */
//@ func_003302E0 0x3302e0
static int func_003302E0(int j) {
    char buf[0x100];
    QVec v;
    QVec d;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 68);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                T329_GAME->pl[j].last = 0x50;
                T329_GAME->pl[j].sq = 0x47;
                D_005C1570[0] = 0x47;
                {
                    int k = T329_GAME->pl[j].sq;
                    v.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                    v.y = 0.0f;
                    v.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                }
                v.w = 1.0f;
                vu0CopyVector(&D_005C1550, &v);
                func_002890D0(0x47, j, 1);
                func_002E8010(j, 0x47, 0);
                func_00244890(0x239, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE131[0]++;
            }
        }
        break;
    case 2:
        {
            QVec *pb = &D_005C14E0;
            QVec *pa = &D_005C1550;
            QVec *pd = &d;
            vu0SubVector(pd, pa, pb);
        }
        if (!(3600.0f < vu0Distance2(&d, (void *)0x700000C0))) {
            D_005BE131[0]++;
        }
        break;
    }
    if (D_005BE131[0] >= 3) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* func_00330620: matched in batch 199 (batch 200's Rule 2: the size read through the block the stores go into, docs/notes/batch200.md) */
//@ func_00330620 0x330620
static int func_00330620(int j) {
    char buf[0x100];
    QVec v;
    QVec d;
    int h;
    int s;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 70);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                h = t329_homeu(j);
                T329_GAME->pl[j].last = 0x50;
                T329_GAME->pl[j].sq = h;
                s = T329_GX->turn.size;
                h = t329_homes(s, j);
                if (h < 0x50) {
                    D_005C1570[0] = h;
                }
                h = t329_homese(s, (T329E)j);
                v.x = 330.0f * t329_cells(s, h)->x;
                v.y = 0.0f;
                v.z = 330.0f * t329_cellsu(s, h)->z;
                v.w = 1.0f;
                vu0CopyVector(&D_005C1550, &v);
                func_002E8010(j, 0x47, 0);
                func_00244890(0x239, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE131[0]++;
            }
        }
        break;
    case 2:
        {
            QVec *pb = &D_005C14E0;
            QVec *pa = &D_005C1550;
            QVec *pd = &d;
            vu0SubVector(pd, pa, pb);
        }
        if (!(3600.0f < vu0Distance2(&d, (void *)0x700000C0))) {
            D_005BE12E[0] = func_00280D60(D_005C1570[0], j);
            D_005BE131[0]++;
            if (D_005BE12E[0] != 9) {
                            D_005BE122[0] = 7;
                        } else {
                            D_005BE122[0] = 0xD;
                        }
        }
        break;
    }
    if (D_005BE131[0] >= 3) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 29 (message 71): player j moves to a square of his choice - the cursor through
   func_0027C110 (message 26 asks to confirm: b4 = yes, b3 = shown), a computer player picks with
   func_0033E150; the camera follows the square, then the piece is put there (func_002890D0).
   Matched in batch 201, written with batch 200's Rule 1 from the start (one run). */
//@ func_00330AD0 0x330ad0
static int func_00330AD0(int j) {
    char buf[0x100];
    QVec v;
    QVec w;
    QVec d;
    int trig = t329_trig(T329_CUR);
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 71);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005BE128[0] = 0x3C;
                D_005BE131[0]++;
            }
        }
        break;
    case 2:
        if (!T329_GAME->pl[j].f2C.b1) {
            trig = 0;
            if (D_005BE128[0] > 0) {
                D_005BE128[0]--;
                if (D_005BE128[0] == 0) {
                    int h;
                    trig |= 0x40;
                    h = func_0033E150(j);
                    if (h < 0x50) {
                        D_005C1570[0] = h;
                    }
                    {
                        int k = D_005C1570[0];
                        v.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                        v.y = 0.0f;
                        v.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                    }
                    v.w = 1.0f;
                    vu0CopyVector(&D_005C1550, &v);
                }
            }
        }
        if (trig & 0x40) {
            D_005C1815[0].b4 = 1;
            D_005C1815[0].b3 = 1;
            func_00120C98(D_005C1610, D_00396420[26]);
            if (!T329_GAME->pl[j].f2C.b1) {
                D_005BE128[0] = 0xB4;
                D_005C1815[0].b4 = 1;
            }
            D_005BE131[0]++;
        } else {
            func_0027C110(0);
        }
        break;
    case 3:
        if (!T329_GAME->pl[j].f2C.b1) {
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
                D_005BE131[0] = 2;
            } else {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                T329_GAME->pl[j].last = 0x50;
                T329_GAME->pl[j].sq = D_005C1570[0];
                if (T329_GAME->pl[j].sq < 0x50) {
                    D_005C1570[0] = T329_GAME->pl[j].sq;
                }
                {
                    int k = D_005C1570[0];
                    w.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                    w.y = 0.0f;
                    w.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                }
                w.w = 1.0f;
                vu0CopyVector(&D_005C1550, &w);
                func_002890D0(D_005C1570[0], j, 1);
                func_002E8770();
                D_005BE131[0]++;
                func_002E8010(j, 0x47, NULL);
                func_00244890(0x239, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b3 = 0;
        } else if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE131[0] = 2;
            D_005C1815[0].b3 = 0;
        }
        break;
    case 4:
        {
            QVec *pb = &D_005C14E0;
            QVec *pa = &D_005C1550;
            QVec *pd = &d;
            vu0SubVector(pd, pa, pb);
        }
        if (!(3600.0f < vu0Distance2(&d, (void *)0x700000C0))) {
            D_005BE12E[0] = func_00280D60(D_005C1570[0], j);
            D_005BE131[0]++;
            if (D_005BE12E[0] != 9) {
                D_005BE122[0] = 7;
            } else {
                D_005BE122[0] = 0xD;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 5) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 30: every player is moved to square sq */
//@ func_003313C0 0x3313c0
static int func_003313C0(int sq) {
    char buf[0x100];
    int k;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 72);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                for (k = 0; k < 4; k++) {
                    T329_GAME->pl[k].last = 0x50;
                    T329_GAME->pl[k].sq = sq;
                    func_002890D0(sq, k, 1);
                }
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 2) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 31: every player's money + 10% */
//@ func_00331550 0x331550
static int func_00331550(void) {
    char buf[0x100];
    int k;
    T329Game *g;
    int m;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 73);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                for (k = 0, g = T329_GAME; k < 4; k++, g = T329_NEXT(g)) {
                    if (g->pl[0].f1C != 1) {
                        m = g->pl[0].money + g->pl[0].money / 10;
                        g->pl[0].money = T329_CLAMP(m);
                    }
                }
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 2) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 32: every player's money - 10% */
//@ func_00331750 0x331750
static int func_00331750(void) {
    char buf[0x100];
    int k;
    T329Game *g;
    int m;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 74);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                for (k = 0, g = T329_GAME; k < 4; k++, g = T329_NEXT(g)) {
                    if (g->pl[0].f1C != 1) {
                        m = g->pl[0].money - g->pl[0].money / 10;
                        g->pl[0].money = T329_CLAMP(m);
                    }
                }
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 2) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 33: the goals not yet taken are given out again */
//@ func_00331950 0x331950
static int func_00331950(void) {
    char buf[0x100];
    int j;
    int k;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 75);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                for (j = 0; j < 4; j++) {
                    if (T329_GAME->pl[j].f1C != 1) {
                        for (k = 0; k < 3; k++) {
                            if (!t329_used(j, k)) {
                                func_00289490(j, k);
                            }
                        }
                    }
                }
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 2) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}

/* event 34: every player is moved to a random square of a list */
/* func_00331B60: NON-MATCHING (96.8% (schedule of one loop step)), best attempt in nonmatching/tu_00329680/func_00331B60.c */
INCLUDE_ASM("asm/nonmatchings/tu_00329680", func_00331B60);

/* the dispatcher: event k (D_005BE132) on square sq for player j */
//@ func_00331D60 0x331d60
static int func_00331D60(int k, int sq, int j) {
    int r = 0;
    switch (k) {
    case 0:
        D_004E2DC8[0] = 0;
        r = func_00329680(j);
        break;
    case 7:
        D_004E2DC8[0] = 1;
        r = func_00329680(j);
        break;
    case 14:
        D_004E2DC8[0] = 2;
        r = func_00329680(j);
        break;
    case 21:
        D_004E2DC8[0] = 3;
        r = func_00329680(j);
        break;
    case 28:
        D_004E2DC8[0] = 4;
        r = func_00329680(j);
        break;
    case 35:
        D_004E2DC8[0] = 5;
        r = func_00329680(j);
        break;
    case 1:
        r = func_00329890(sq, j);
        break;
    case 2:
        r = func_0032A1A0(sq, j);
        break;
    case 3:
        r = func_00329C00(j);
        break;
    case 4:
        r = func_00329EF0(j);
        break;
    case 5:
        r = func_0032A530(sq, j);
        break;
    case 6:
        r = func_0032AD30(j);
        break;
    case 8:
        r = func_0032B210(sq);
        break;
    case 9:
        r = func_0032B650(j);
        break;
    case 10:
        r = func_0032C910(j);
        break;
    case 11:
        r = func_0032D360(j);
        break;
    case 12:
        r = func_0032DE50();
        break;
    case 13:
        r = func_0032E010();
        break;
    case 15:
        r = func_0032E1D0(j);
        break;
    case 16:
        r = func_0032E320(j, sq);
        break;
    case 17:
        r = func_0032E4F0(j);
        break;
    case 18:
        r = func_0032E760(j);
        break;
    case 19:
        r = func_0032E8C0(j);
        break;
    case 20:
        r = func_0032ED80(sq);
        break;
    case 22:
        r = func_0032F1C0(sq, j);
        break;
    case 23:
        r = func_0032F7F0(j);
        break;
    case 24:
        r = func_0032FC60(j);
        break;
    case 25:
        r = func_0032FFA0(j);
        break;
    case 26:
        r = func_003302E0(j);
        break;
    case 27:
        r = func_00330620(j);
        break;
    case 29:
        r = func_00330AD0(j);
        break;
    case 30:
        r = func_003313C0(sq);
        break;
    case 31:
        r = func_00331550();
        break;
    case 32:
        r = func_00331750();
        break;
    case 33:
        r = func_00331950();
        break;
    case 34:
        r = func_00331B60();
        break;
    }
    return r;
}

/* square kind 7 of tu_0027C110.c's func_00285EF0: throw the dice, run the special event */
/* Batch 207 (study 208's fix): the event bytes as members of T329Ev - the tail's reload of
   next after the f1D4 pointer stores, and `step = 0` written before the read of next so
   MWCC lifts the load above it (two members it tells apart). */
//@ func_00332030 0x332030
int func_00332030(int sq, int j) {
    u8 a;
    u8 b;
    u8 r;
    switch (T329_EV.step) {
    case 0:
        func_00244890(0xB, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_00288060(6, 1);
        T329_EV.next = 13;
        D_005C5C30.a[0]->f1D4 = 1;
        D_005C5C30.a[1]->f1D4 = 1;
        T329_EV.step++;
        break;
    case 1:
        if (func_0027CBB0(sq, !T329_GAME->pl[j].f2C.b1)) {
            T329_EV.timer = 30;
            T329_EV.step++;
        }
        break;
    case 2:
        if (T329_EV.timer > 0) {
            T329_EV.timer--;
            if (T329_EV.timer == 0) {
                a = func_002E6F10(1);
                b = func_002E6F10(0);
                T329_EV.ev = (b - 1) + (a - 1) * 6;
                D_005C5C30.a[0]->f1D4 = 0;
                D_005C5C30.a[1]->f1D4 = 0;
                if (D_005C127A.size == 0) {
                    if (T329_EV.ev == 0x18) {
                        T329_EV.ev = 1;
                    } else if (T329_EV.ev == 0x19) {
                        T329_EV.ev = 0xC;
                    } else if (T329_EV.ev == 0x1A) {
                        T329_EV.ev = 0xD;
                    }
                }
                T329_EV.step++;
            }
        }
        break;
    case 3:
        if (func_00331D60(T329_EV.ev, sq, j)) {
            T329_EV.step = 10;
        }
        break;
    }
    if (T329_EV.next < 13) {
        if (T329_EV.next != 2) {
            if (T329_EV.next != 5) {
                D_005C5C30.a[0]->f1D4 = 0;
                D_005C5C30.a[1]->f1D4 = 0;
            }
        }
        T329_EV.step = 0;
        r = T329_EV.next;
        T329_EV.next = 13;
        return r;
    }
    if (T329_EV.step >= 10) {
        D_005C5C30.a[0]->f1D4 = 0;
        D_005C5C30.a[1]->f1D4 = 0;
        T329_EV.step = 0;
        return 8;
    }
    return 7;
}
