/* tu_00327170.c -- 0x327170-0x329680 (17 functions, 0x2510 bytes). Written from scratch
   in batch 196 (staging), promoted in batch 195.
   The board game's ("sugoroku") main scene: func_00328F10 is the per-frame step, a switch on
   the phase byte D_0039C7D0 (its table jtbl_00398E70 is this unit's .rodata) over the phase
   functions func_003271F0 .. func_00328ED0 (each returns the next phase) and three inline
   phases (the mode switch when the loading screen is done, the hold timer D_0039C7D4);
   func_00329290 sets the scene up, func_00329370 ends it (when the mode is 0x16: the board
   squares, the objects of ModelSugo6.c, the players' records), func_00329210 / 0x329230
   draw. func_003271D0 / 0x3271E0 are getters PartsSugo6.c and SceneCharaSel.c call.
   Functions in address order; a function still in asm is an INCLUDE_ASM line.
   Notes: docs/notes/batch196.md.

   Data:
     .rodata 0x398E70-0x398E9C (this unit's): jtbl_00398E70 (func_00328F10, from C); the zero
             word 0x398E9C-0x398EA0 after it stays an asm gap chunk (batch 195)
     .sdata  0x39C2A8-0x39C2B0, .sbss 0x39C7D0-0x39C7D8 (D_0039C7D0 .. D_0039C7D5): externs;
             the six .sbss bytes are one struct T327Sb at D_0039C7D0 since batch 207
     other units' data: D_005C1290 (PartsSugo6.c's work block: its lerps, the bytes 0x587 ..
             0x590), D_005BE140 (the board game block,
             sugoroku.h; the turn bytes D_005C127A are its 0x313A), D_005C5C30 (ModelSugo6.c's object block), D_0038C9F0 (the square
             tables), D_0043FA00 (the pads), D_0039C894 (the mode block) */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* pads, mode block, ready_4E5BCE, D_0038C9F0, D_004E2DC8 / DDC */
#include "linkdata.h"       /* func_00102930 */
#include "SceneLoading.h"   /* func_00355010 / 0x3550D0 / 0x355130 / 0x355150 */
#include "SceneTitle.h"     /* func_002A6910 / 6A80 / 6CD0 / 6D50 / 6DE0 / 6E60 / 6F30 */
#include "SceneCharaSel.h"  /* func_002ADEE0, func_002AF330 / F3A0 / F460 / F4B0 / F680 */
#include "PartsSugo6.h"     /* func_00292EA0, func_0029C000 */
#include "tu_0017BFE0.h"    /* func_0017C150, func_0017C170 */
#include "SeManager.h"      /* func_00244890 */
#include "vu0.h"            /* vu0CopyVector (func_00329370) */
#include "tu_0028AFD0.h"    /* func_0028AFD0, func_0028C210 */

/* ---- types ---- */

/* an interpolator of PartsSugo6.c's work block (PsLerp, Bullet.c's BulletLerp; 0x14) */
typedef struct {
    s16 cur[4];
    s16 tgt[4];         /* 0x08 */
    u8 f10;
    u8 f11;             /* 0x11 alpha target */
    u8 len;             /* 0x12 */
    u8 time;            /* 0x13 */
} T327Lerp;

typedef struct {
    u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
} T327Bits;             /* sugoroku.h SgBits */

/* PartsSugo6.c's work block D_005C1290 (PsWork, 0x5A4) with the members this unit uses */
typedef struct {
    u8 pad000[0x308];
    T327Lerp lerp[6];   /* 0x308 D_005C1598 (PsWork.s.lerp; [2] .. [5] = D_005C15C0 .. 15FC) */
    u8 pad380[0x586 - 0x380];
    T327Bits f586;      /* 0x586 D_005C1816: b0 = fewer than two pads in use (func_003271F0) */
    u8 f587;            /* 0x587 D_005C1817 (PsWork.s.f507): the board UI mode */
    u8 f588;            /* 0x588 D_005C1818: the mode before */
    u8 f589;            /* 0x589 D_005C1819 */
    u8 pad58A[0x590 - 0x58A];
    u8 f590;            /* 0x590 D_005C1820: the player whose turn it is (func_00327840) */
    u8 f591;            /* 0x591 D_005C1821 */
    u8 pad592[0x594 - 0x592];
    u8 f594;            /* 0x594 D_005C1824: the stage choice (0..7, two columns of 4; func_00328850) */
    u8 f595;            /* 0x595 D_005C1825: the choice's option (mod the table D_0039C2A8) */
    u8 pad596[0x5A4 - 0x596];
} T327Ps;
extern T327Ps D_005C1290;
#define PS D_005C1290

/* the board game block D_005BE140 (sugoroku.h SgGame): the players' 0x30 records seen from
   0x2E48 (this unit writes 0x2E48 / 0x2E4C, before sugoroku.h's SgPl start 0x2E50), the
   squares (6 bytes) at 0x2F08 and the turn bytes at 0x313A (= D_005C127A, PartsSugo6.c's
   SgTurn: as members of this block the colour stores of func_003283A0 keep each ord load
   after the store before it) */
typedef struct {
    int f00;            /* 0x2E48 + 0x30 * j: 0x7D0 at the start */
    u8 f04;             /* 0x2E4C */
    u8 pad05[0x15 - 5];
    u8 f15;             /* 0x2E5D = SgPl.fD: the player's character */
    u8 pad16;
    u8 f17;             /* 0x2E5F = SgPl.fF: the square */
    u8 f18;             /* 0x2E60: the square before */
    u8 pad19[0x2B - 0x19];
    u8 f2B;             /* 0x2E73 = SgPl.f23: piece colour */
    T327Bits f2C;       /* 0x2E74: b1 = the player takes part (func_003271F0) */
    u8 pad2D[3];
} T327Pl;
typedef struct {
    s16 f0;             /* 0x2F08 + 6 * i: the square table's f4 */
    u8 owner;           /* 0x2F0A */
    u8 f3;
    T327Bits f4;        /* 0x2F0C */
    u8 f5;
} T327Sq;
typedef struct {
    u8 pad[0x2E48];
    T327Pl pl[4];       /* 0x2E48 */
    T327Sq sq[0x50];    /* 0x2F08 */
    u8 pad30E8[0x313A - 0x30E8];
    u8 ord[4];          /* 0x313A D_005C127A: the players in turn order (SgGame.ord; PartsSugo6.c
                           SgTurn, ModelSugo6.c's D_005C127A[]) */
    u8 turn;            /* 0x313E D_005C127E */
    u8 size;            /* 0x313F D_005C127F: 1 = the big board (0x50 squares) */
    u8 f3140;           /* 0x3140 D_005C1280: the set-up panel's second option (0..3) */
} T327Game;
/* a struct-typed global here (sugoroku.h: `u8 D_005BE140[]` + a cast view, so this file does not
   include it): its members fold into %lo (ord[i] = %lo(D_005C127A), size = %lo(D_005C127F)),
   are reloaded after the stores through it, and a store with a variable index kills the
   other members' loads */
extern T327Game D_005BE140;
#define G (&D_005BE140)
/* the cast view keeps a member offset in the access (func_00327DB0's 0x2E4C(v1)) */
#define GC ((T327Game *)&D_005BE140)

/* D_0038C9F0: the squares of the big board (0x50 records of 14 bytes), the small board's at
   0x460 (0x39), the home squares (3 bytes per character) at 0x77E (tu_0027C110.c T27Home) */
typedef struct {
    s16 x;
    s16 z;
    s16 f4;
    u8 f6;
    u8 pad7[7];
} T327SqT;
typedef struct {
    u8 big;
    u8 small;
    u8 f2;
} T327Home;
typedef struct {
    u8 pad[0x77E];
    T327Home h[1];      /* 0x77E */
} T327HomeTbl;
#define T327_HT ((T327HomeTbl *)D_0038C9F0)

/* ModelSugo6.c's object block D_005C5C30 (SgBlk): the objects this unit touches */
typedef struct {
    u8 pad[0x1D4];
    int f1D4;           /* 0x1D4 nonzero = drawn */
} T327ObjA;
typedef struct {
    u8 pad[0x290];
    int f290;           /* 0x290 */
} T327ObjB;
typedef struct {
    u8 pad[0x2E0];
    QVec pos;           /* 0x2E0 */
} T327ObjC;
typedef struct {
    T327ObjA *a[2];     /* 0x000 D_005C5C30 */
    T327ObjB *b[4];     /* 0x008 D_005C5C38 */
    T327ObjC *c[0x50];  /* 0x018 D_005C5C48 */
} T327Blk;
extern T327Blk D_005C5C30;

/* SceneCharaSel.c's work block D_005C1B00 (CsWork, 0x1F8): the cursor and the character list */
typedef struct {
    u8 pad[0x1D6];
    u8 cur;             /* 0x1D6 D_005C1CD6 cursor in list */
    u8 pad1D7[5];
    u8 list[0x1A];      /* 0x1DC D_005C1CDC character ids */
} T327Cs;
extern T327Cs D_005C1B00;
#define CSW D_005C1B00

/* .sbss: the phase, two counters other units read, the phase after the hold, the hold timer */
/* the unit's .sbss bytes 0x39C7D0-0x39C7D6 as one struct (batch 207, study 208: a byte stored
   into a member of a bigger object is never forwarded - func_003271F0's remainder guard reloads
   the player count) */
typedef struct {
    u8 phase;           /* 0x0 D_0039C7D0: the phase (func_00328F10's switch) */
    u8 n;               /* 0x1 D_0039C7D1: the player count */
    u8 cur;             /* 0x2 D_0039C7D2: the player who picks */
    u8 next;            /* 0x3 D_0039C7D3: the phase after the hold */
    u8 hold;            /* 0x4 D_0039C7D4: the hold timer */
    u8 step;            /* 0x5 D_0039C7D5: the stage choice step */
} T327Sb;
extern T327Sb D_0039C7D0;
#define T327_SB D_0039C7D0

/* ---- other units' functions (asm) ---- */
void func_00289490(int j, int k);           /* tu_00289490 (tu_0027C110.c) */
void func_00292CB0(void);                   /* PartsSugo6.c */
void func_00292D80(void);
void func_00292F50(void);
void func_00292FD0(void);
void func_00293AB0(void);
void func_0029BD70(void);
void func_0029C020(void);                   /* PartsSugo6.c */
void func_0029C750(void);
void func_00299BF0(u8 a);                   /* PartsSugo6.c: the board UI mode */
int func_0029A830(int k);                   /* PartsSugo6.c (C since batch 239) */
void func_001DB2E0(void);                   /* StateBattle.c */
void func_001DB380(void);                   /* tu_001DB380? asm */
void func_002E8B20(void);                   /* ModelSugo6.c */

/* ---- this unit ---- */
static int func_00327170(void);
int func_003271D0(void);
int func_003271E0(void);
static int func_003271F0(void);
static u8 func_003277D0(int m);
static int func_00327840(void);
static int func_00327DB0(void);
static int func_00327EA0(void);
static int func_003283A0(void);
static int func_00328670(void);
static int func_00328850(void);
static int func_00328ED0(void);
int func_00328F10(void);
void func_00329210(void);
void func_00329230(void);
void func_00329290(void);
void func_00329370(void);

/* ---- helpers ---- */

/* the scratchpad LCG (0x7000015C; PartsSugo6.c ps_rand_raw) */
static inline u32 t327_rand(void)
{
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return SPR(u32, 0x15C) >> 16;
}

/* the lerp of a board panel: to (0, 0, -1, -1) with alpha a in 60 frames */
#define T327_LSET(l, a)                                                                   \
    (l)->tgt[0] = 0;                                                                      \
    (l)->tgt[1] = 0;                                                                      \
    (l)->tgt[2] = -1;                                                                     \
    (l)->tgt[3] = -1;                                                                     \
    (l)->f11 = (a);                                                                       \
    (l)->len = 0x3C;

/* a lerp still running (func_003283A0) */
static inline int t327_busy(T327Lerp *l)
{
    if (l->len == 0) {
        return 0;
    }
    if (l->time == l->len) {
        return 0;
    }
    return 1;
}

/* request mode m unless one is pending (StateBattle.c's mode_req) */
static inline void t327_mode_req(int m)
{
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        D_0039C894.next = m;
    }
}

/* go to the requested mode, else the next one (SceneChapterTitle.c) */
static inline void t327_mode_go(void)
{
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

/* the board's square count (ModelSugo6.c sg_sq_count: the enum keeps the select as branches;
   func_00329370, parked) */
typedef enum { T327_SQ_SMALL = 0x39, T327_SQ_BIG = 0x50 } T327SqCount;
static inline int t327_sq_count(void)
{
    T327SqCount n;
    if (G->size == 1) {
        n = T327_SQ_BIG;
    } else {
        n = T327_SQ_SMALL;
    }
    return n;
}

/* ---- functions ---- */

/* the number of pads in use */
//@ func_00327170 0x327170
static int func_00327170(void)
{
    int n = 0;
    int i;

    for (i = 0; i < 5; i++) {
        if (padn_ok(i)) {
            n++;
        }
    }
    return n;
}

//@ func_003271D0 0x3271D0
int func_003271D0(void)
{
    return T327_SB.cur;
}

//@ func_003271E0 0x3271E0
int func_003271E0(void)
{
    return T327_SB.n;
}

/* Phase 0, the player count. Batch 207 (study 208's fix, was parked at 90.2%): the count as
   the member T327_SB.n - the remainder guard of the unrolled first loop reloads it (a byte
   stored into a whole one-byte object is forwarded); the back test is pad_rep(). */
//@ func_003271F0 0x3271f0
static int func_003271F0(void)
{
    int n = func_00327170();
    int i;
    T327Lerp *l;

    if (t327_busy(&PS.lerp[2])) {
        return 0;
    }
    if (n < 2) {
        PS.f586.b0 = 1;
    } else {
        PS.f586.b0 = 0;
    }
    if (pad_rep() & 0x1000) {
        func_0029BC70();
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);

    } else if (pad_rep() & 0x4000) {
        func_0029BCF0();
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
    } else if ((pad_trig() & 0x800) || (pad_trig() & 0x40)) {
        if (n < 2 && PS.f589 != 0 && PS.f589 != 4) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            return 0;
        }
        if (PS.f589 == 4) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            PS.f588 = PS.f587;
            PS.f587 = 0xE;
            func_00299BF0(0xE);
            return 6;
        }
        T327_SB.n = PS.f589 + 1;
        for (i = 0; i < T327_SB.n; i++) {
            G->pl[i].f2C.b1 = 1;
        }
        for (; i < 4; i++) {
            G->pl[i].f2C.b1 = 0;
        }
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        PS.f588 = PS.f587;
        PS.f587 = 1;
        l = &PS.lerp[2];
        T327_LSET(l, 0)
        l = &PS.lerp[3];
        T327_LSET(l, 0)
        l = &PS.lerp[4];
        T327_LSET(l, 0)
        func_00299BF0(1);
        func_002ADEE0(6);
        G->pl[0].f15 = CSW.list[CSW.cur];
        return 1;
    } else if (pad_rep() & 0x10) {
        t327_mode_req(1);
        func_001BF590(0, 6, 8);
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 8;
    }
    return 0;
}

/* the first pad whose trigger bits meet m (5 = none) */
//@ func_003277D0 0x3277D0
static u8 func_003277D0(int m)
{
    int i;

    for (i = 0; i < 5; i++) {
        if (m & padn_trig(i)) {
            break;
        }
    }
    return i;
}

/* phase 1, the character picks: left / right move the cursor (sound 0 when the character
   changes), confirm takes the cursor's character for player D_0039C7D2 unless an earlier
   player has it (else sound 4): the pad that confirmed is the player's f04, the fourth pick ->
   board UI mode 3, lerps 3-5, D_005C1819 = 0 -> 3; start with fewer (D_0039C7D2 < D_0039C7D1)
   -> mode 2, lerps 3 / 4, -> 2; back drops the last pick (none left: mode 0, lerp 2 -> 0).
   What decided it (batch 195): the set-up end stores f590, f591, f589 in that order and the
   compare written `D_0039C7D1 > D_0039C7D2` (each the other way: one byte out); the cursor's
   character through SceneCharaSel.c's block as a struct global (CSW: %lo-folded outside
   the loop, base + 0x1DC in the hoisted loop load); the pads as func_00327EA0's */

//@ func_00327840 0x327840
static int func_00327840(void)
{
    u32 rep = 0;
    u32 trig = 0;
    int i;
    T327Lerp *l;

    for (i = 0; i < 5; i++) {
        rep |= padn_rep(i);
        trig |= padn_trig(i);
    }
    GC->pl[T327_SB.cur].f15 = CSW.list[CSW.cur];
    if (func_002AF320() < 0x10) {
        return 1;
    }
    if (rep & 0x8000) {
        u8 old = CSW.list[CSW.cur];
        func_002AD730();
        if (old != CSW.list[CSW.cur]) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    } else if (rep & 0x2000) {
        u8 old = CSW.list[CSW.cur];
        func_002AD520();
        if (old != CSW.list[CSW.cur]) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    } else if (trig & 0x40) {
        int found = 0;
        for (i = 0; i < T327_SB.cur; i++) {
            if (GC->pl[i].f15 == CSW.list[CSW.cur]) {
                found = 1;
                break;
            }
        }
        if (!found) {
            GC->pl[T327_SB.cur].f04 = func_003277D0(0x40);
            T327_SB.cur++;
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (T327_SB.cur < 4) {
                func_002ADEE0(0x12);
                return 1;
            }
            PS.f588 = PS.f587;
            PS.f587 = 3;
            l = &PS.lerp[3];
            T327_LSET(l, 0)
            l = &PS.lerp[4];
            T327_LSET(l, 0x80)
            l = &PS.lerp[5];
            T327_LSET(l, 0)
            func_00299BF0(3);
            func_002ADEE0(0x13);
            PS.f589 = 0;
            return 3;
        } else {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    } else if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        if (T327_SB.cur == 0) {
            PS.f588 = PS.f587;
            PS.f587 = 0;
            l = &PS.lerp[2];
            T327_LSET(l, 0x80)
            func_00299BF0(0);
            func_002ADEE0(0x14);
            return 0;
        }
        GC->pl[T327_SB.cur].f04 = 5;
        GC->pl[T327_SB.cur].f15 = 0x1A;
        T327_SB.cur--;
        GC->pl[T327_SB.cur].f04 = 5;
        func_002ADEE0(0x12);
        return 1;
    } else if ((trig & 0x20) && T327_SB.n > T327_SB.cur) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        GC->pl[T327_SB.cur].f04 = func_003277D0(0x20);
        PS.f588 = PS.f587;
        PS.f587 = 2;
        l = &PS.lerp[3];
        T327_LSET(l, 0x80)
        l = &PS.lerp[4];
        T327_LSET(l, 0)
        func_00299BF0(2);
        func_002ADEE0(0x13);
        PS.f590 = T327_SB.cur;
        PS.f591 = 0;
        PS.f589 = 0;
        return 2;
    }
    return 1;
}

/* phase 2: when func_0029A830 says so, board UI mode 1, player D_0039C7D2's f04 = 5, the
   panels 2-4 faded in; next phase 1, else 2 */
//@ func_00327DB0 0x327DB0
static int func_00327DB0(void)
{
    T327Lerp *l;

    if (func_0029A830(PS.f590)) {
        GC->pl[T327_SB.cur].f04 = 5;  /* first: after the two bytes below 67.2% */
        PS.f588 = PS.f587;
        PS.f587 = 1;
        l = &PS.lerp[2];
        T327_LSET(l, 0)
        l = &PS.lerp[3];
        T327_LSET(l, 0)
        l = &PS.lerp[4];
        T327_LSET(l, 0)
        func_00299BF0(1);
        func_002ADEE0(6);
        return 1;
    }
    return 2;
}

/* func_00327EA0 (tu_00327170, 0x500) - MATCH, batch 288 (study): the parked file's best version with the back path's index reloaded into the reused counter i for the first store only (`i = T327_SB.cur; GC->pl[i].f04 = 5; GC->pl[T327_SB.cur].f15 = ...;`): i's later web puts the index load before the constant 5 (tools/regwhatif.py: r211 after r212). Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00327170.c --variants staging/fixes/tu_00327170__func_00327EA0.c */
void func_00292D50(void);
extern u8 D_005C1CD6[];
extern u8 D_005C1CDC[];


//@ func_00327EA0 0x327ea0
static int func_00327EA0(void)
{
    u32 rep = 0;
    u32 trig = 0;
    int i;
    T327Lerp *l;

    if (t327_busy(&PS.lerp[4])) {
        return 3;
    }
    for (i = 0; i < 5; i++) {
        rep |= padn_rep(i);
        trig |= padn_trig(i);
    }
    if (rep & 0x1000) {
        int old = PS.f589;
        int n = (old + 2) % 3;

        PS.f589 = n;
        if (old != n) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    } else if (rep & 0x4000) {
        int old = PS.f589;
        int n = (old + 1) % 3;

        PS.f589 = n;
        if (old != n) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    } else if (rep & 0x8000) {
        switch (PS.f589) {
        case 0: {
            int old = G->size;
            int n = old - MIN(old, 1);

            G->size = n;
            if (old != n) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            break;
        }
        case 1: {
            int old = G->f3140;
            int n = old - MIN(old, 1);

            G->f3140 = n;
            if (old != n) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            break;
        }
        }
    } else if (rep & 0x2000) {
        switch (PS.f589) {
        case 0: {
            int old = G->size;
            int n = (old + 1 > 1) ? 1 : old + 1;
            G->size = n;
            if (old != n) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            break;
        }
        case 1: {
            int old = G->f3140;
            int n = (old + 1 > 3) ? 3 : old + 1;
            G->f3140 = n;
            if (old != n) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            break;
        }
        }
    } else if (trig & 0x840) {
        if (PS.f589 != 2) {
            PS.f589 = 2;
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            PS.f588 = PS.f587;
            PS.f587 = 4;
            l = &PS.lerp[4];
            T327_LSET(l, 0)
            l = &PS.lerp[5];
            T327_LSET(l, 0x80)
            func_00299BF0(4);
            func_00292D50();
            return 4;
        }
    } else if (trig & 0x10) {
        PS.f588 = PS.f587;
        PS.f587 = 1;
        l = &PS.lerp[2];
        T327_LSET(l, 0)
        l = &PS.lerp[3];
        T327_LSET(l, 0)
        l = &PS.lerp[4];
        T327_LSET(l, 0)
        func_00299BF0(1);
        func_002ADEE0(6);
        T327_SB.cur--;
        i = T327_SB.cur;
        GC->pl[i].f04 = 5;
        GC->pl[T327_SB.cur].f15 = D_005C1CDC[D_005C1CD6[0]];
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 1;
    }
    return 3;
}

/* func_003283A0 (tu_00327170, 0x2D0) - MATCH, batch 288 Part C (study): the parked best with the second colour store through the reused loop counter k, k = G->ord[1]; GC->pl[k].f2B = 1; (tools/regwhatif.py: the constant 1 r110 after the ord[1] load r111 - the class of func_00327EA0), and the four colour stores through the cast view GC (the 0x2E73 member offset stays in the sb; through G it folds into the base: [referent]). Also matching: t (the swap byte) instead of k, the counter for stores 1-3 or 0-3. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00327170.c --variants staging/fixes/tu_00327170__func_003283A0.c */
extern u8 D_005C127A[];

//@ func_003283A0 0x3283a0
static int func_003283A0(void)
{
    u32 m = 0;
    u32 i;
    u32 j;
    u8 t;
    T327Lerp *l;
    int k;

    if (!(func_00102090() & 3)) {
        func_00244890(3, 0, 0x2CDC, 0x2CDC, 0x1000);
    }
    i = t327_rand() & 3;
    j = t327_rand() & 3;
    t = D_005C127A[i];
    D_005C127A[i] = D_005C127A[j];
    D_005C127A[j] = t;
    if (t327_busy(&PS.lerp[5])) {
        return 4;
    }
    for (k = 0; k < 5; k++) {
        m |= padn_trig(k);
    }
    if (m & 0x40) {
        T327_SB.hold = 0x78;
        T327_SB.next = 5;
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        GC->pl[G->ord[0]].f2B = 0;
        k = G->ord[1];
        GC->pl[k].f2B = 1;
        GC->pl[G->ord[2]].f2B = 2;
        GC->pl[G->ord[3]].f2B = 3;
        func_0017C150();
        return 7;
    }
    if (m & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        PS.f588 = PS.f587;
        PS.f587 = 3;
        l = &PS.lerp[3];
        T327_LSET(l, 0)
        l = &PS.lerp[4];
        T327_LSET(l, 0x80)
        l = &PS.lerp[5];
        T327_LSET(l, 0)
        func_00299BF0(3);
        PS.f589 = 0;
        return 3;
    }
    return 4;
}

/* phase 5: unless the loading screen still runs (-> 5), mode 0x16 requested, the players on
   their home squares, the board parts set up, the loading screen started for a random
   player's character -> 9 */
/* matched with a pragma (the sweep; plain C 91.5%: the table base and the square in t6 /
   t5 instead of t5 / t6; ModelSugo6.c's func_002E72F0 reads the same home table under the
   same pragma) */
//@ func_00328670 0x328670
#pragma push
#pragma opt_rebuildconditionals off
static int func_00328670(void)
{
    int i;

    if (ready_4E5BCE()) {
        return 5;
    }
    t327_mode_req(0x16);
    for (i = 0; i < 4; i++) {
        int sq;
        int k = G->pl[i].f15;

        if (G->size == 1) {
            sq = T327_HT->h[k].big;
        } else {
            sq = T327_HT->h[k].small;
        }
        G->pl[i].f00 = 0x7D0;
        G->pl[i].f18 = G->pl[i].f17;
        G->pl[i].f17 = sq;
        G->sq[sq].owner = i;
        G->sq[sq].f4.b2 = 1;
    }
    func_00292FD0();
    func_002AF460();
    func_002A6A80();
    func_002A6F30();
    func_002A6D50();
    func_0029C000();
    func_00103810(0);
    func_00355010(GC->pl[t327_rand() & 3].f15, 0x17);
    func_0029BD70();
    func_00293AB0();
    func_00292D80();
    func_001DB2E0();
    func_001BF590(1, 6, 8);
    return 9;
}
#pragma pop

/* the option counts of the eight stage choices (.sdata D_0039C2A8: 1 2 1 5 2 2 4 2) */
typedef struct { u8 v[8]; } T327N;
extern T327N D_0039C2A8;

/* phase 6, the stage choice (D_0039C7D5 = 0) and its option (1): back from the choice ->
   board UI mode 0, lerp 2 -> 0; confirm -> mode 0xF, step 1; down / up move within the
   column of four (0..3 / 4..7), left / right switch columns (sound 0 on a change); in step 1
   confirm steps the option PS.f595 (sound 3) until the last, then (and on back) mode 0xE,
   step 0; else 6.
   What decided it (batch 195; 11 runs): the counts as a struct local copied from the
   struct-typed extern (`ld / sd`), then into two byte arrays through a cast pointer (`*(T327N
   *)a = n;`, MWCC's byte-pair loop straight into the array; a struct local or an inline's
   by-value parameter goes through a temporary that the second copy reuses, 91%), the arrays
   declared first (their slots above n), PS.f595 read once into a local after the first copy
   (the cast store into b would reload it); up as `x = old - 1; if (x < 4) x = 4;` with the
   `old >= 4` arm first (MAX gives other branches) */
//@ func_00328850 0x328850
static int func_00328850(void)
{
    int old = PS.f594;
    int done = 0;
    T327Lerp *l;

    switch (T327_SB.step) {
    case 0:
        if (pad_trig() & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            PS.f588 = PS.f587;
            PS.f587 = 0;
            l = &PS.lerp[2];
            T327_LSET(l, 0x80)
            func_00299BF0(0);
            done = 1;
        } else if (pad_trig() & 0x40) {
            PS.f588 = PS.f587;
            PS.f587 = 0xF;
            func_00299BF0(0xF);
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            T327_SB.step++;
        } else if (pad_rep() & 0x4000) {
            if (old < 4) {
                PS.f594 = MIN(old + 1, 3);
            } else {
                PS.f594 = MIN(old + 1, 7);
            }
            if (old != PS.f594) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else if (pad_rep() & 0x1000) {
            if (old >= 4) {
                int x = old - 1;
                if (x < 4) {
                    x = 4;
                }
                PS.f594 = x;
            } else {
                int x = old - 1;
                if (x < 0) {
                    x = 0;
                }
                PS.f594 = x;
            }
            if (old != PS.f594) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else if (pad_rep() & 0x2000) {
            PS.f594 = (old + 4) % 8;
            if (old != PS.f594) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else if (pad_rep() & 0x8000) {
            PS.f594 = (old + 4) % 8;
            if (old != PS.f594) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        }
        break;
    case 1:
        if (pad_trig() & 0x10) {
            PS.f588 = PS.f587;
            PS.f587 = 0xE;
            func_00299BF0(0xE);
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            PS.f595 = 0;
            T327_SB.step--;
        } else if (pad_trig() & 0x40) {
            u8 a[8];
            u8 b[8];
            T327N n = D_0039C2A8;
            int c;

            *(T327N *)a = n;
            c = PS.f595;
            if (c < a[old] - 1) {
                *(T327N *)b = n;
                PS.f595 = (c + 1) % b[old];
                func_00244890(3, 0, 0x2CDC, 0x2CDC, 0x1000);
            } else {
                PS.f595 = 0;
                PS.f588 = PS.f587;
                PS.f587 = 0xE;
                func_00299BF0(0xE);
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                T327_SB.step--;
            }
        }
        break;
    }
    if (done) {
        return 0;
    }
    return 6;
}

/* phase 9: the loading screen; when the file waits are done -> 10 */
//@ func_00328ED0 0x328ED0
static int func_00328ED0(void)
{
    if (!func_00102930(0)) {
        func_00355130();
        return 9;
    }
    func_00103810(1);
    return 10;
}

/* the scene's step: the phase functions, 7 = the hold (0x40 cuts it short), 8 / 10 = the
   mode switch once the loading screen is done */
//@ func_00328F10 0x328F10
int func_00328F10(void)
{
    func_0029C020();
    func_002AF4B0();
    switch (T327_SB.phase) {
    case 0:
        T327_SB.phase = func_003271F0();
        break;
    case 1:
        T327_SB.phase = func_00327840();
        break;
    case 2:
        T327_SB.phase = func_00327DB0();
        break;
    case 3:
        T327_SB.phase = func_00327EA0();
        break;
    case 4:
        T327_SB.phase = func_003283A0();
        break;
    case 5:
        T327_SB.phase = func_00328670();
        break;
    case 6:
        T327_SB.phase = func_00328850();
        break;
    case 9:
        T327_SB.phase = func_00328ED0();
        break;
    case 10:
        if (!ready_4E5BCE()) {
            t327_mode_go();
        }
        break;
    case 7:
        if (T327_SB.hold > 0) {
            int i;          /* before m: m in a0, i in a1 */
            u32 m = 0;

            T327_SB.hold--;
            for (i = 0; i < 5; i++) {
                m |= padn_trig(i);
            }
            if (m & 0x40) {
                T327_SB.hold = 0;
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            if (T327_SB.hold == 0) {
                if (T327_SB.next == 5) {
                    func_001BF590(0, 6, 8);
                }
                T327_SB.phase = T327_SB.next;
                T327_SB.next = 0xB;
            }
        }
        break;
    case 8:
        if (!ready_4E5BCE()) {
            t327_mode_go();
        }
        break;
    }
    return 1;
}

//@ func_00329210 0x329210
void func_00329210(void)
{
    func_0029C750();
}

/* the draw: the loading screen in phase 9, else the board parts (and the character-select
   parts before phase 9) */
//@ func_00329230 0x329230
void func_00329230(void)
{
    if (T327_SB.phase == 9) {
        func_00355150();
    } else {
        func_0029C7A0();
        if (T327_SB.phase < 9) {
            func_002AF680();
        }
    }
}

/* the scene's set-up */
//@ func_00329290 0x329290
void func_00329290(void)
{
    func_00101440(1);
    D_004E2DDC[0] = 0x15;
    D_004E2DC8[0] = 8;
    func_00102930(1);
    func_0028AFD0();
    if (D_0039C894.prev == 0x16) {
        func_0029C000();
        func_002A6CD0();
        func_002A6DE0();
        func_002A6E60();
        func_002A6910();
        func_002AF330();
    }
    func_002AF3A0();
    func_0029BD70();
    func_00292F50();
    func_00292CB0();
    func_0017C170(0x1D);
    T327_SB.next = 0xB;
    T327_SB.phase = 0;
    T327_SB.n = 0;
    T327_SB.cur = 0;
    T327_SB.hold = 0;
    T327_SB.step = 0;
    func_001BF590(1, 6, 8);
}

/* a square of the board tables: the big board's from 0, the small board's from 0x460 */
static inline T327SqT *t327_sq(int i)
{
    const u8 *e;
    if (G->size == 1) {
        e = D_0038C9F0 + i * 14;
    } else {
        e = D_0038C9F0 + i * 14 + 0x460;
    }
    return (T327SqT *)e;
}
/* the same in two steps (keeps the arms as branches) */
static inline T327SqT *t327_sq_step(int i)
{
    const u8 *e;
    if (G->size == 1) {
        e = D_0038C9F0 + i * 14;
    } else {
        e = D_0038C9F0 + i * 14;
        e += 0x460;
    }
    return (T327SqT *)e;
}

/* The end of the sugoroku board's loading scene: sets the squares and their objects up and goes
   to board UI mode 5, or frees the board's parts */
//@ func_00329370 0x329370
void func_00329370(void)
{
    int i;
    int j;
    QVec v;

    if (D_0039C894.cur == 0x16) {
        func_003550D0();
        func_001DB380();
        for (i = 0; t327_sq_count() > i; i++) {
            G->sq[i].f0 = t327_sq(i)->f4;
        }
        func_002E8B20();
        D_005C5C30.a[0]->f1D4 = 0;
        D_005C5C30.a[1]->f1D4 = 0;
        D_005C5C30.b[0]->f290 = 1;
        D_005C5C30.b[1]->f290 = 1;
        D_005C5C30.b[2]->f290 = 1;
        D_005C5C30.b[3]->f290 = 1;
        for (i = 0; t327_sq_count() > i; i++) {
            v.x = 330.0f * t327_sq(i)->x;
            v.y = 0.0f;
            v.z = 330.0f * t327_sq(i)->z;
            v.w = 1.0f;
            vu0CopyVector(&(&D_005C5C30)->c[i]->pos, &v);
            G->sq[i].f0 = t327_sq_step(i)->f4;
        }
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 3; i++) {
                func_00289490(j, i);
            }
        }
        PS.f588 = PS.f587;
        PS.f587 = 5;
        func_00299BF0(5);
    } else {
        func_0017C150();
        func_00292FD0();
        func_00292EA0();
        func_0029C000();
        func_0028C210();
    }
}
