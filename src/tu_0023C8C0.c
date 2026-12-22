/* tu_0023C8C0: 0x23C8C0-0x240BA0 (23 functions). An in-battle menu state, a sibling of
   StatePreBattle.c (the same pad / sound / camera-focus code): func_0023C8F0 sets the page,
   the page handlers take the player p (pad 0 or 4). func_002406C0 since batch 75; the twelve
   small functions since batch 125 (docs/notes/batch125.md); most larger ones in later batches,
   func_00240230 / func_002406E0 in batch 155, func_0023C9A0 in batch 157, func_0023D6A0 in
   batch 161; the last one, func_0023FD00, in batch 311: all 23 in C. */

#include "common.h"
#include "types.h"          /* func_0034C130 (batch 75), SpbCam D_005F3BB0 / SpbObj D_005F3C70 / func_0034CC10 (batch 125), Mode39C894, Big4E5BE0 D_004E5BE0, pads, D_0039C4C0, func_001914B0 / func_001BF590 / func_00120820 / func_001B5390 / func_001B6660 */
#include "tu_0023C8C0.h"    /* this unit's functions other units call (batch 75) */
#include "tu_0017BFE0.h"    /* func_0017C020 / func_0017C150 */
#include "SeManager.h"      /* func_00244890, func_00244F10 */
#include "StateBattle.h"    /* func_001D9150 / func_001DA950 */
#include "Stage.h"          /* func_00194670 */
#include "ScenePreBattle.h" /* func_002CDBF0 (batch 137) */
#include "vu0.h"
#include "macros.h"         /* MIN (batch 137) */
#include "tu_0030B0B0.h"  /* batch 257 */
#include "tu_002BBF00.h"   /* D_005C4D40, func_002BC070 (batch 141) */
#include "tu_00204B00.h"     /* func_00205D80 / 0x205DC0 (batch 167; was in types.h) */
#include "tu_001D5740.h"     /* func_001D83F0 (batch 169: was called without a prototype) */
#include "tu_002C2160.h"     /* func_002C9D70 (batch 189) */

/* ---- types ---- */

/* a record of sc_ctrl.c's 0x4C7970 block (ScEnt, 0x170) as this unit reads it */
typedef struct {
    u8 pad00[0xC];
    u8 n;           /* 0x0C point count */
    u8 m;           /* 0x0D unit count */
    u8 pad0E[2];
    f32 pt[8][2];   /* 0x10 points */
    int f50[8];     /* 0x50 unit indices */
    u8 pad70[0x100];
} T23Ent; /* 0x170 */

/* sc_ctrl.c's ScEnts (D_004C7970) */
typedef struct {
    T23Ent e[16];   /* 0x0000 */
    u32 f1700;      /* 0x1700 */
} T23Ents;

/* the 0x110-byte records of the 0x4C9730 block (tu_0030B0B0, asm): a ring of 16 */
typedef struct {
    u8 pad00[8];
    f32 pt[2];      /* 0x08 */
    u8 pad10[0x100];
} T23Hist; /* 0x110 */

typedef struct {
    T23Hist r[16];  /* 0x0000 */
    u32 f1100;      /* 0x1100 */
    u32 f1104;      /* 0x1104 the newest record */
} T23Hists;

/* the two block pointers at 0x59AA44 */
typedef struct {
    T23Ents *ents;  /* 0x59AA44 = &D_004C7970 */
    T23Hists *hist; /* 0x59AA48 = &D_004C9730 */
} T23Ptrs;

/* the team record D_0059A5E0 (0x464; StatePreBattle.c's SpbTeam on D_00598640) */
typedef struct {
    int f0[3];              /* 0x000 units of each kind */
    int fC[3];              /* 0x00C */
    int f18[3][30];         /* 0x018 */
    Unit88 *f180[3][30];    /* 0x180 the units of each kind */
    Unit88 *f2E8[3][30];    /* 0x2E8 */
    Unit88 *f450;           /* 0x450 */
    Unit88 *f454;           /* 0x454 */
    u8 pad458[8];
    u8 f460;                /* 0x460 kinds in f461 */
    u8 f461[3];             /* 0x461 the kinds with units */
} T23Team; /* 0x464 */

/* D_0058DBA0 (types.h u8 []) as per-player records of 0x290 (StatePreBattle.c's SpbPlF) */
typedef struct {
    u8 pad0[0x283];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;      /* 0x283 bit 2: no camera focus */
    u8 rest : 5;
    u8 pad284[0x290 - 0x284];
} T23PlF;

/* ---- data ---- */

/* the unit's .bss (0x59A420-0x59AA90; separate objects, each reached with its own lui) */
extern u8 D_0059A420[];         /* the two sides (ScenePreBattle func_002CF4C0) */
extern T23Team D_0059A5E0;      /* the team record (func_0023EB00) */
extern T23Ptrs D_0059AA44[];
extern u8 D_0059AA4C[];         /* how many records back */
extern u8 D_0059AA4D[];
extern int D_0059AA50[];
extern int D_0059AA54[];        /* page */
extern int D_0059AA58[];        /* page sub-state (2 / 4) */
extern int D_0059AA5C[];
/* one object: func_0023FD00 matches only when the mark is stored as a member of it */
typedef struct {
    int p;                      /* 0x00 the player who chose (func_0023DDD0) */
    u8 pad04[0xE];              /* 0x04 D_0059AA64 .. below */
    u8 mark;                    /* 0x12 D_0059AA72 below */
    u8 pad13;
} T23Pick;
extern T23Pick D_0059AA60;
extern u8 D_0059AA64[];         /* the list (ScenePreBattle func_002CF860) */
extern u8 D_0059AA72[];         /* the marked kind (func_0023FD00; 0x10 = none) */
extern u8 D_0059AA73[];         /* cursor 0 / 1; 0..39 or 0xFF in func_0023F910 */
extern u8 D_0059AA74[];         /* [2] main-page cursor per player */
extern u8 D_0059AA76[];         /* tens of the cursor while it is 0xFF (func_0023F910) */
extern u8 D_0059AA77[];         /* team page: kind */
extern u8 D_0059AA78[];         /* team page: unit */
extern u8 D_0059AA79[];         /* team page: last step 0 / 1 (back) / 2 (on) */
extern u8 D_0059AA7A[];         /* which block: 0 = history, 1 = sc_ctrl's records */
extern u8 D_0059AA7B[];         /* 1 = choosing a record of the block (func_0023F3F0) */
extern int D_0059AA7C[];
extern int D_0059AA80[];
extern int D_0059AA84[];        /* [2] per player */
extern void *D_0039C6A0;        /* .sbss: the camera to restore */
extern int D_0039C410;          /* .sbss (asm owner): set to 1 by func_0023C9A0's page 12 */

/* other units */
extern T23Ents D_004C7970;      /* sc_ctrl.c (ScEnts) */
extern T23Hists D_004C9730;     /* tu_0030B0B0 (asm) */
extern char *const D_003890B4;
extern char *const D_003890B8;  /* .rodata message pointers */
extern char *const D_003890D8;
extern int D_005C4D34[];        /* tu_002BBF00's .bss: the stage record index (func_0023C9A0) */

/* ---- functions ---- */

static void func_0023C8F0(int k);
static void func_0023F180(void);
void func_001BF340(void);       /* tu_001B5390.c */

/* ---- helpers ---- */

/* request mode m unless one is pending (StateBattle.c's mode_req) */
static inline void t23_mode_req(int m) {
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        D_0039C894.next = m;
    }
}

/* take the requested mode (StatePreBattle.c's mode_step) */
static inline void t23_mode_step(void) {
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

/* leave the menu: mode 10 unless one is pending, then page 0xB */
static inline void t23_quit(void) {
    D_0039C890[0] = 1;
    t23_mode_req(10);
    func_0023C8F0(0xB);
}

/* the stage word for the camera tables (StatePreBattle.c spb_ddm) */
static inline int t23_ddm(void) {
    if (D_004DEAB0.f4310 != 2) {
        return D_004E2DDC[0];
    }
    return D_004E2DDC[D_004E2FA8[0] % 5];
}

/* kind i is marked for player p (bit 6 of the game list for player 1, bit 7 otherwise) */
static inline int t23_mark(int p, int i) {
    if (p == 1) {
        return (D_004DEAB0.l2E12[i] & 0x40) != 0;
    }
    return (D_004DEAB0.l2E12[i] & 0x80) != 0;
}

/* the other player has pressed already (two-pad mode, 0x4E2F70 bit 1): a value, not a branch */
static inline int t23_waiting(int p) {
    return (D_004E2F70[0] & 2) && D_0059AA84[p];
}

//@ func_0023C8C0 0x23c8c0
static void func_0023C8C0(void) {
    T23Ptrs *const p = &D_0059AA44[0];
    p->hist = &D_004C9730;
    p->ents = &D_004C7970;
}

//@ func_0023C8F0 0x23c8f0
static void func_0023C8F0(int k) {
    if (k == 0xB) {
        D_0059AA54[0] = k;
        D_0059AA58[0] = 4;
        func_001BF590(0, 6, 0x80);
    }
    if (k == 0xC) {
        func_001BF590(0, 6, 8);
        if (func_0017C020()) {
            func_0017C150();
        }
        D_0059AA54[0] = k;
        D_0059AA58[0] = 4;
    } else {
        D_0059AA54[0] = k;
        D_0059AA58[0] = 2;
    }
}

/* the pre-battle menu's camera at each page (batch 157): the twin of StatePreBattle.c's
   func_0022FB10, written from it - this menu's page word D_0059AA54 and page calls
   func_002BC070, case 6 written before case 5 (the original's body order), cases 9 / 10 empty;
   the only change the compare asked for: D_0059AA78 stored before D_0059AA77 in case 3 */
//@ func_0023C9A0 0x23c9a0
static void func_0023C9A0(void)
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
    func_0030C130();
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
    func_0034BB30(s->f50, &D_00399710[t23_ddm()], 0xF, D_00399DA0[t23_ddm()].f0);
    D_005C4D40[0] = 1;
    switch (D_0059AA54[0]) {
    case 0:
        func_002BC070(1);
        D_005F3BB0.fB8 = 0;
        {
            f32 y = D_00399EA0[t23_ddm()].y;
            f32 x = D_00399EA0[t23_ddm()].x;
            s->fA8 = x;
            s->fAC = y;
            s->fB4 = 0xF;
        }
        vu0CopyVector(&v, &D_00399B00[t23_ddm()]);
        s->f38 = 0xF;
        s->f10 = v;
        func_0034BB30(s->f50, &D_00399710[t23_ddm()], 0xF, D_00399DA0[t23_ddm()].f0);
        D_0059AA7C[0] = 1;
        if (D_0059AA50[0] == 2) {
            D_005F3BB0.fB8 = 0;
        } else {
            func_0034C150(s->f50, 2);
        }
        break;
    case 1:
        func_002BC070(3);
        if (D_0059AA50[0] == 0) {
            func_002BC070(0x14);
        }
        break;
    case 2:
        func_002BC070(7);
        D_005F3BB0.fB8 = 0;
        {
            f32 y = D_00399F4C[0];
            f32 x = D_00399F48[0];
            s->fB4 = 0xF;
            s->fAC = y;
            s->fA8 = x;
        }
        vu0CopyVector(&v, &D_00399C50[t23_ddm()]);
        s->f38 = 0xF;
        s->f10 = v;
        func_0034BB30(s->f50, &D_00399860[t23_ddm()], 0xF, D_00399DA0[t23_ddm()].f4);
        D_0059AA7C[0] = 1;
        D_005C5418[0] = D_0059AA60.p;
        if (D_0059AA50[0] == 0) {
            func_002BC070(0x14);
        }
        break;
    case 3:
        func_002BC070(9);
        D_0059AA78[0] = 0;
        D_0059AA77[0] = 0;
        D_005F3BB0.fB8 = 1;
        if (!((T23PlF *)D_0058DBA0)[D_0059AA60.p].b2) {
            s->fB4 = 0xF;
            s->fA8 = 2048.0f;
            s->fAC = 2048.0f;
            {
                T23Team *const t = &D_0059A5E0;
                Unit88 *u = t->f180[t->f461[D_0059AA77[0]]][D_0059AA78[0]];
                func_001914B0(&p, (u->flags & 0x20000) ? u->f30 : u->f28);
            }
            s->f38 = 0xF;
            s->f10 = p;
            func_0034BB30(s->f50, &D_003999B0[t23_ddm()], 0xF, D_00399DA0[t23_ddm()].f8);
            func_0034C150(s->f50, 1);
            D_0059AA7C[0] = 1;
        } else {
            s->fA8 = 2048.0f;
            s->fB4 = 0xF;
            s->fAC = 2020.0f;
            vu0AddVector(&a, pp, pp + 0x10);
            vu0ScaleVector(&a, &a, 0.5f);
            vu0CopyVector(&v, &a);
            s->f38 = 0xF;
            s->f10 = v;
            func_0034BB30(s->f50, &D_003999B0[t23_ddm()], 0xF, D_00399DA0[t23_ddm()].f8);
            func_0034C150(s->f50, 1);
            D_0059AA7C[0] = 1;
        }
        D_005C5418[0] = D_0059AA60.p;
        if (D_0059AA50[0] == 0) {
            func_002BC070(0x14);
        }
        break;
    case 4:
        func_002BC070(0xD);
        if (D_0059AA50[0] == 0) {
            func_002BC070(0x14);
        }
        break;
    case 6:
        func_002BC070(0xF);
        if (D_0059AA50[0] == 0) {
            func_002BC070(0x14);
        }
        func_002C9D70();
        break;
    case 5:
        func_002BC070(0xB);
        D_0059AA7A[0] = 0;
        D_0059AA7B[0] = 0;
        D_0059AA4C[0] = 0;
        D_0059AA4D[0] = 0;
        s->fB4 = 0xF;
        D_005F3BB0.fB8 = 1;
        s->fA8 = 2048.0f;
        s->fAC = 2020.0f;
        vu0AddVector(&a, pp, pp + 0x10);
        vu0ScaleVector(&a, &a, 0.5f);
        vu0CopyVector(&v, &a);
        s->f38 = 0xF;
        s->f10 = v;
        func_0034BB30(s->f50, &D_003999B0[t23_ddm()], 0xF, D_00399DA0[t23_ddm()].f8);
        func_0034C150(s->f50, 1);
        D_0059AA7C[0] = 1;
        D_005C4D34[0] = D_0059AA60.p;
        if (D_0059AA50[0] == 0) {
            func_002BC070(0x14);
        }
        break;
    case 7:
        func_002BC070(0x13);
        D_0059AA80[0] = 0;
        if (D_0059AA50[0] == 0) {
            func_002BC070(0x14);
        }
        break;
    case 8:
        D_005EC5D8[0] = 0;
        func_002BC070(5);
        break;
    case 11:
        t23_mode_step();
        break;
    case 12:
        if (D_004E2F7C[0] != 1) {
            D_0039C410 = 1;
        } else {
            if (func_0017C020()) {
                func_0017C150();
            }
            t23_mode_req(1);
            t23_mode_step();
            func_001D83F0();
        }
        break;
    }
    D_0059AA73[0] = 0;
    D_0059AA50[0] = D_0059AA54[0];
    D_0059AA58[0] = 0;
    D_005C4D40[0] = 1;
}

/* the leave entry: page 0xB, then mode 10 (quit) or mode 7 (battle) */
static inline void t23_leave(void) {
    func_0023C8F0(0xB);
    if (D_004E2F7C[0] != 1) {
        D_0039C890[0] = 1;
        t23_mode_req(10);
    } else {
        t23_mode_req(7);
        if (func_0017C020()) {
            func_0017C150();
        }
    }
}

/* the other main page (the sibling of func_0023DDD0, no two-pad wait): the cursor
   D_0059AA74[p] over n = 6 / 7 entries; entry 6 (5 in the one-player mode, D_004E2F7C == 1)
   leaves. The leave test is written out: as an inline returning the || it is 85%. */
//@ func_0023D6A0 0x23d6a0
static int func_0023D6A0(int p) {
    int n;
    int k;
    int trig;
    int rep;
    u8 *c;

    if (D_004E2F7C[0] == 1) {
        n = 6;
    } else {
        n = 7;
    }
    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    rep = padn_rep(k);
    if (trig & 0x40) {
        c = &D_0059AA74[p];
        if ((*c == 6 && D_004E2F7C[0] != 1) || (*c == 5 && D_004E2F7C[0] == 1)) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            t23_leave();
            D_0059AA60.p = p;
            return 1;
        } else if (*c < 3) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0023C8F0(*c + 1);
            D_0059AA60.p = p;
            return 1;
        } else if (*c == 5) {
            if (p == 0) {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                func_0023C8F0(7);
                D_0059AA60.p = p;
            } else {
                func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else if (*c > 2) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0023C8F0(*c + 2);
            if (*c + 2 == 6) {
                D_005EC5D8[0] = p;
            }
            D_0059AA60.p = p;
            return 1;
        }
    } else if (trig & 0x20) {
    } else if (trig & 0x800) {
        c = &D_0059AA74[p];
        if ((*c == 6 && D_004E2F7C[0] != 1) || (*c == 5 && D_004E2F7C[0] == 1)) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            t23_leave();
            return 1;
        } else {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            if (D_004E2F7C[0] != 1) {
                *c = 6;
            } else {
                *c = 5;
            }
            return 1;
        }
    } else if (trig & 0x10) {
        if (D_004E2F7C[0] != 1) {
            D_0059AA74[p] = 6;
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0023C8F0(0xB);
            D_0039C890[0] = 1;
            t23_mode_req(10);
        } else {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0023C8F0(0xC);
        }
        return 1;
    } else if (rep & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_0059AA74[p] = (D_0059AA74[p] + n - 1) % n;
    } else if (rep & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_0059AA74[p] = (D_0059AA74[p] + 1) % n;
    }
    func_0034CC10(k);
    return 0;
}

//@ func_0023DCA0 0x23dca0
static void func_0023DCA0(int k) {
    if (D_004E2F70[0] & 2) {
        if (D_0059AA84[(k + 1) % 2]) {
            t23_mode_req(7);
            func_0023C8F0(0xB);
            if (func_0017C020()) {
                func_0017C150();
            }
        } else if (!D_0059AA84[k]) {
            D_0059AA84[k] = 1;
        }
    } else {
        t23_mode_req(7);
        func_0023C8F0(0xB);
        if (func_0017C020()) {
            func_0017C150();
        }
    }
}

/* the main page: the cursor D_0059AA74[p] over n = 6 / 7 entries */
//@ func_0023DDD0 0x23ddd0
static int func_0023DDD0(int p) {
    char buf[0x100];
    int n;
    int k;
    int trig;
    int rep;
    u8 *c;

    if (D_004E2F7C[0] == 1) {
        n = 6;
    } else {
        n = 7;
    }
    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    rep = padn_rep(k);
    if (t23_waiting(p)) {
        if (trig & 0x10) {
            D_0059AA84[p] = 0;
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            return 1;
        }
        return 0;
    }
    if (trig & 0x40) {
        c = &D_0059AA74[p];
        if (*c == 5) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0023DCA0(p);
            D_0059AA60.p = p;
            return 1;
        } else if (*c < 3) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0023C8F0(*c + 1);
            D_0059AA60.p = p;
            return 1;
        } else if (*c > 2) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0023C8F0(*c + 2);
            if (*c + 2 == 6) {
                D_005EC5D8[0] = p;
            }
            D_0059AA60.p = p;
            return 1;
        }
    } else if (trig & 0x20) {
    } else if (trig & 0x800) {
        c = &D_0059AA74[p];
        if (*c == 5) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_0023DCA0(p);
        } else {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            *c = 5;
        }
        return 1;    } else if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_00120C98(buf, D_003890B4);
        func_001B5390(1, (u8 *)buf, 1);
        func_001B6660(1, k);
        D_0059AA5C[0] = 3;
        return 1;
    } else if (rep & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_0059AA74[p] = (D_0059AA74[p] + n - 1) % n;
    } else if (rep & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_0059AA74[p] = (D_0059AA74[p] + 1) % n;
    }
    func_0034CC10(k);
    return 0;
}

/* a four-item page: the cursor D_0059AA74[p] + 7 is the item (7..10; 10 leaves) */
//@ func_0023E200 0x23e200
static int func_0023E200(int p) {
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
    if (trig & 0x40) {
        switch (D_0059AA74[p] + 7) {
        case 7:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005EC5D8[0] = p;
            func_0023C8F0(1);
            break;
        case 8:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005EC5D8[0] = p;
            func_0023C8F0(6);
            break;
        case 9:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820((u8 *)buf, D_003890D8);
            func_001B5390(1, (u8 *)buf, 1);
            func_001B6640(1);
            D_0059AA5C[0] = 2;
            break;
        case 10:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            t23_quit();
            break;
        }
        return 1;
    } else if (trig & 0x10) {
        D_0059AA74[p] = 10;
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        t23_quit();
        return 1;
    } else if (trig & 0x20) {
    } else if (trig & 0x800) {
        u8 *c = &D_0059AA74[p];
        if (*c + 7 != 10) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            *c = 3;
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            t23_quit();
        }
        return 1;
    } else if (rep & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_0059AA74[p] = (D_0059AA74[p] + 3) % 4;
        return 1;
    } else if (rep & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_0059AA74[p] = (D_0059AA74[p] + 1) % 4;
        return 1;
    }
    return 0;
}

//@ func_0023E660 0x23e660
static void func_0023E660(int p) {
    int trig;
    int rep;

    if (p == 0) {
        trig = pad_trig();
        rep = pad_rep();
    } else if (p == 1) {
        trig = pad1_trig();
    }
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0023C8F0(0);
    } else if (trig & 0x20) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0023C8F0(8);
    }
}

//@ func_0023E790 0x23e790
static void func_0023E790(int p) {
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
    if (trig & 0x40) {
        if (D_0059AA73[0] == 0) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820((u8 *)buf, D_003890B8);
            func_001B5390(1, (u8 *)buf, 1);
            func_001B6660(1, k);
            D_0059AA5C[0] = 1;
        } else if (D_0059AA73[0] == 1) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_00120820((u8 *)buf, D_003890D8);
            func_001B5390(1, (u8 *)buf, 1);
            func_001B6660(1, k);
            D_0059AA5C[0] = 2;
        }
    } else if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0023C8F0(0);
    } else if (rep & 0x1000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_0059AA73[0] = (D_0059AA73[0] + 1) % 2;
    } else if (rep & 0x4000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_0059AA73[0] = (D_0059AA73[0] + 1) % 2;
    }
}

//@ func_0023EA10 0x23ea10
static void func_0023EA10(int p) {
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
        func_0023C8F0(0);
    }
    func_0034CC10(k);
}

/* a team page: kind D_0059AA77, unit D_0059AA78, list position D_0059AA73 (StatePreBattle.c
   func_00231540 is the same code on that unit's team record); the camera follows the unit */
//@ func_0023EB00 0x23eb00
static void func_0023EB00(int p) {
    SpbObj *const o = &D_005F3C70;
    T23Team *const t = &D_0059A5E0;
    SpbCam *const s = &D_005F3BB0;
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
        /* volatile as in the sibling: the kind is read again for func_0030B810's last
           argument */
        int c = t->f0[t->f461[*(volatile u8 *)D_0059AA77]];
        n = MIN(c, 11);
    }
    D_0059AA79[0] = 0;
    if (trig & 0x40) {
    } else if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0023C8F0(0);
    } else if (trig & 0x8000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_0059AA79[0] = 1;
        D_0059AA73[0] = 0;
        D_0059AA78[0] = 0;
        D_0059AA77[0] = (D_0059AA77[0] + t->f460 - 1) % t->f460;
        if (!((T23PlF *)D_0058DBA0)[p].b2) {
            Unit88 *u = t->f180[t->f461[D_0059AA77[0]]][D_0059AA78[0]];
            func_001914B0(&v, (u->flags & 0x20000) ? u->f30 : u->f28);
            s->f38 = 0xF;
            s->f34 = 0;
            s->f00 = o->f1D0;
            D_0059AA7C[0] = 1;
            s->f10 = v;
        }
    } else if (trig & 0x2000) {
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_0059AA79[0] = 2;
        D_0059AA73[0] = 0;
        D_0059AA78[0] = 0;
        D_0059AA77[0] = (D_0059AA77[0] + 1) % t->f460;
        if (!((T23PlF *)D_0058DBA0)[p].b2) {
            Unit88 *u = t->f180[t->f461[D_0059AA77[0]]][D_0059AA78[0]];
            func_001914B0(&v, (u->flags & 0x20000) ? u->f30 : u->f28);
            s->f38 = 0xF;
            s->f34 = 0;
            s->f00 = o->f1D0;
            D_0059AA7C[0] = 1;
            s->f10 = v;
        }
    } else if (func_0030B810(k, D_0059AA73, D_0059AA78, n, t->f0[t->f461[*(volatile u8 *)D_0059AA77]])) {
        if (!((T23PlF *)D_0058DBA0)[p].b2) {
            Unit88 *u = t->f180[t->f461[D_0059AA77[0]]][D_0059AA78[0]];
            func_001914B0(&v, (u->flags & 0x20000) ? u->f30 : u->f28);
            s->f38 = 0xF;
            s->f34 = 0;
            s->f00 = o->f1D0;
            D_0059AA7C[0] = 1;
            s->f10 = v;
        }
    }
}

//@ func_0023EF90 0x23ef90
static void func_0023EF90(int p) {
    int trig;
    int rep;

    if (p == 0) {
        trig = pad_trig();
        rep = pad_rep();
    } else if (p == 1) {
        trig = pad1_trig();
    }
    if (!(trig & 0x40) && (trig & 0x10)) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0023C8F0(0);
    }
}

//@ func_0023F090 0x23f090
static void func_0023F090(int p) {
    int trig;

    if (p == 0) {
        trig = pad_trig();
    } else if (p == 1) {
        trig = pad1_trig();
    }
    if (trig & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0023C8F0(0);
    }
}

//@ func_0023F180 0x23f180
static void func_0023F180(void) {
    QVec w;
    QVec v;
    u8 *p = func_00194670();
    SpbObj *const o = &D_005F3C70;
    SpbCam *const s = &D_005F3BB0;

    vu0AddVector(&v, p, p + 0x10);
    vu0ScaleVector(&v, &v, 0.5f);
    vu0CopyVector(&w, &v);
    s->f38 = 0xF;
    s->f34 = 0;
    s->f00 = o->f1D0;
    D_0059AA7C[0] = 1;
    s->f10 = w;
}

//@ func_0023F220 0x23f220
static void func_0023F220(void) {
    SpbObj *const o = &D_005F3C70;
    SpbCam *const s = &D_005F3BB0;
    QVec v;
    f32 *pt;
    int found = 1;

    switch (D_0059AA7A[0]) {
    case 1: {
        T23Ent *e = &D_004C7970.e[D_0059AA44[0].ents->f1700 - D_0059AA4C[0] - 1];
        if (e->n > 0) {
            pt = e->pt[e->n - 1];
        } else if (e->m > 0) {
            int i = e->m - 1;   /* an index local: the -1 stays its own addiu */
            Unit88 *u = &D_004E5BE0.unit[e->f50[i]];
            pt = (u->flags & 0x20000) ? u->f30 : u->f28;
        } else {
            found = 0;
        }
        break;
    }
    case 0: {
        T23Hists *h = D_0059AA44[0].hist;
        pt = h->r[(h->f1104 - D_0059AA4C[0] + 0xF) & 0xF].pt;
        break;
    }
    }
    if (found) {
        if (pt[0] <= 0.0f && pt[1] <= 0.0f) {
            func_0023F180();
        } else {
            func_001914B0(&v, pt);
            s->f38 = 0xF;
            s->f34 = 0;
            s->f00 = o->f1D0;
            D_0059AA7C[0] = 1;
            s->f10 = v;
        }
    } else {
        func_0023F180();
    }
}

/* the record page: block D_0059AA7A (0 = history, 1 = sc_ctrl's records) and, once chosen
   (D_0059AA7B = 1), a record of it by the list cursor; the camera follows the record */
//@ func_0023F3F0 0x23f3f0
static void func_0023F3F0(int p) {
    int k;
    int trig;
    int rep;
    u8 cnt[2];
    u8 cur;

    if (p == 0) {
        k = 0;
    } else if (p == 1) {
        k = 4;
    }
    trig = padn_trig(k);
    rep = padn_rep(k);
    cnt[1] = D_0059AA44[0].ents->f1700;
    cnt[0] = D_0059AA44[0].hist->f1100;
    if (p == 0) {
        trig = pad_trig();
        rep = pad_rep();
    } else if (p == 1) {
        trig = pad1_trig();
        rep = pad1_rep();
    }
    if (trig & 0x40) {
        if (D_0059AA7B[0] == 0) {
            if (cnt[D_0059AA7A[0]] > 0) {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_0059AA7B[0] = 1;
                D_005EC594[0] = D_005EC596[0];
                D_005EC598[0] = 0;
                D_005EC59C[0] = 1;
                if (!((T23PlF *)D_0058DBA0)[p].b2) {
                    func_0023F220();
                }
            } else {
                func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        }
    } else if (trig & 0x10) {
        if (D_0059AA7B[0] == 1) {
            D_0059AA7B[0] = 0;
            if (!((T23PlF *)D_0058DBA0)[p].b2) {
                func_0023F180();
            }
            D_005EC594[0] = D_005EC596[0];
            D_005EC598[0] = 1;
            D_005EC59C[0] = 0;
        } else if (D_0059AA7B[0] == 0) {
            func_0023C8F0(0);
        }
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
    } else {
        if (D_0059AA7B[0] == 1) {
            cur = D_0059AA4C[0];
            if (func_0030BC00(k, &cur, D_0059AA4C, 1, cnt[D_0059AA7A[0]])) {
                if (!((T23PlF *)D_0058DBA0)[p].b2) {
                    func_0023F220();
                }
            }
        } else if (D_0059AA7B[0] == 0) {
            if (rep & 0x4000) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_0059AA4C[0] = 0;
                D_0059AA4D[0] = 0;
                D_0059AA7A[0] = (D_0059AA7A[0] + 1) % 2;
            } else if (rep & 0x1000) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_0059AA4C[0] = 0;
                D_0059AA4D[0] = 0;
                D_0059AA7A[0] = (D_0059AA7A[0] + 1) % 2;
            }
        }
    }
}


/* a number page: the cursor D_0059AA73 0..39 by ones (left / right) and tens (up / down);
   0xFF = on the tens field, its value kept in D_0059AA76 */
//@ func_0023F910 0x23f910
static void func_0023F910(int p) {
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
        func_0023C8F0(1);
    } else if (trig & 0x20) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_0023C8F0(1);
    } else if (rep & 0x4000) {
        if (D_0059AA73[0] == 0xFF) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_0059AA73[0] = D_0059AA76[0] * 10;
            func_002CDBF0(10);
        } else if (D_0059AA73[0] % 10 < 9) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_0059AA73[0]++;
            func_002CDBF0(10);
        }
    } else if (rep & 0x1000) {
        if (D_0059AA73[0] != 0xFF) {
            if (D_0059AA73[0] % 10 == 0) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_0059AA76[0] = D_0059AA73[0] / 10;
                D_0059AA73[0] = 0xFF;
                func_002CDBF0(10);
            } else {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_0059AA73[0]--;
                func_002CDBF0(10);
            }
        }
    } else if (rep & 0x2000) {
        if (D_0059AA73[0] != 0xFF && D_0059AA73[0] < 30) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_0059AA73[0] += 10;
            func_002CDBF0(10);
        }
    } else if (rep & 0x8000) {
        if (D_0059AA73[0] != 0xFF && D_0059AA73[0] >= 10) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_0059AA73[0] -= 10;
            func_002CDBF0(10);
        }
    }
}

/* Sets the page up: the cursors, the marked kind of the player who chose, the team record, the
   side and the list, then the camera block */
//@ func_0023FD00 0x23fd00
void func_0023FD00(void) {
    SpbCam *const s = &D_005F3BB0;
    int i;

    D_0059AA60.p = 0;
    D_0059AA74[0] = 0;
    D_0059AA74[1] = 0;
    D_0059AA76[0] = 0;
    func_001BF340();
    if (D_004E2F7C[0] != 1) {
        func_00244F10(0);
    }
    for (i = 0; i < 3; i++) {
        if (t23_mark(D_0059AA60.p, i)) {
            D_0059AA60.mark = D_004E18C2[i] & ~0xC0;
            break;
        }
        D_0059AA60.mark = 0x10;
    }
    func_0023C8F0(0);
    func_002CEF70((struct PbTeam *)&D_0059A5E0);
    func_0023C8C0();
    func_002CF4C0((struct PbSide *)D_0059A420);
    func_002CF860((struct PbList *)D_0059AA64);
    D_0059AA7C[0] = 0;
    func_0034BED0();
    {
        f32 y = D_00399EA0[t23_ddm()].y;
        f32 x = D_00399EA0[t23_ddm()].x;
        s->fA0 = x;
        s->fA4 = y;
        s->fB0 = 0;
    }
    {
        f32 y = D_00399EA0[t23_ddm()].y;
        f32 x = D_00399EA0[t23_ddm()].x;
        s->fA8 = x;
        s->fAC = y;
        s->fB4 = 0;
    }
    s->f10 = s->f00 = D_00399B00[t23_ddm()];
    s->f34 = 0;
    s->f38 = 0;
    func_0034BE10(s->f50, &D_00399710[t23_ddm()], D_00399DA0[t23_ddm()].f0);
    func_0034BB30(s->f50, &D_00399710[t23_ddm()], 0, D_00399DA0[t23_ddm()].f0);
    D_0059AA5C[0] = 0;
    func_0030C0C0();
    func_0030C100();
    func_0030C130();
    D_0059AA84[0] = 0;
    D_0059AA84[1] = 0;
    D_0059AA50[0] = 0;
    D_0059AA54[0] = 0;
    D_0059AA58[0] = 0;
    func_002BC070(0);
    D_005C4D40[0] = 1;
    if (D_0039C894.prev == 10) {
        func_001BF590(1, 6, 0x80);
    }
}

//@ func_002401F0 0x2401f0
void func_002401F0(void) {
    D_0039C4C0 = D_0039C6A0;
    D_004E2F70[0] &= ~0x20000;
    func_00244F10(1);
}

/* func_00240230: the pre-battle menu's update (func_002406E0 is its draw). A pending save request
 * (D_0059AA80) is polled first; then the player of the open sub-window (E3090(p).f11F, p = 0 / 1,
 * 5 = none) and its state f120; player 1 in state 4 handles D_0059AA5C; then the sub-state
 * D_0059AA58 (0 -> 1, 2 / 3 / 4 wait for func_0023C9A0's window); then the page switch (jump table
 * jtbl_0037C570, cases 0..8; the bodies in the source order 0, 1, 2, 3, 4, 6, 5, 7, 8).
 * Batch 149 reached 82.2% (`int p = 5;` first, the 1-or-8 test as an inline with two returns);
 * batch 155 matched it with four changes: the two switches whose default returns 1 like the
 * other cases end in `default: goto ret;` with the label on the shared return after the switch
 * (the delay-slot `b; li v0, 1` join, not a copied return); the sub-state switch lists an empty
 * `case 1: break;` (the original tests 1 before 0); case 4's inner path falls to the shared
 * `return 0`; the page switch's case 0 is one if / else-if / else chain ending in break (an early
 * `return 1` in the first arm made the DDD0 arm's branch copy the return's li into its slot). */
int func_00322ED0(int k);       /* called with 5 here; saveload.h has (void), so that header stays out */
void func_0031FE60(int k);
void func_0031FD10(void);
void func_0031FDF0(void);
static void func_0023C9A0(void);
static int func_0023D6A0(int p);
static inline int t23_k18(u8 x) {
    if (x == 1 || x == 8) {
        return 1;
    }
    return 0;
}

//@ func_00240230 0x240230
int func_00240230(void) {
    int p = 5;
    int s;
    if (D_0059AA80[0]) {
        switch (func_00322ED0(5)) {
        case 0:
            break;
        case 1:
        case 2:
            D_0059AA80[0] = 0;
            func_0031FDF0();
            break;
        default:
            goto ret;
        }
    ret:
        return 1;
    }
    
    if (D_004E5723[0]) {
        p = 0;
    } else if (D_004E584B[0]) {
        p = 1;
    }
    if (p == 5) {
        s = 0;
    } else {
        s = E3090(p).f120;
    }
    if (p == 1) {
        if (s == 4) {
            switch (D_0059AA5C[0]) {
            case 0:
                break;
            case 1:
                func_0031FD10();
                func_0031FE60(1);
                D_0059AA80[0] = 1;
                D_0059AA5C[0] = 0;
                break;
            case 2:
                func_0023C8F0(0xC);
                D_0059AA5C[0] = 0;
                break;
            case 3:
                func_0023C8F0(0xC);
                D_0059AA5C[0] = 0;
                break;
            default:
                goto ret1;
            }
        }
    ret1:
        return 1;
    }
    if (t23_k18(D_004E5723[0])) {
        return 1;
    }
    if (t23_k18(D_004E584B[0])) {
        return 1;
    }
    switch (D_0059AA58[0]) {
    case 0:
        D_0059AA58[0] = 1;
        return 1;
    case 1:
        break;
    case 2:
        if (!D_005C4D40[0]) {
            func_0023C9A0();
        }
        return 1;
    case 3:
        if (!ready_4E5BCE()) {
            D_0059AA58[0] = 0;
            func_0023C9A0();
        }
        return 1;
    case 4:
        if (!ready_4E5BCE()) {
            if (D_004E2F7C[0] == 1) {
                if (!func_0017C020()) {
                    func_0023C9A0();
                }
            } else {
                func_0023C9A0();
            }
        }
        return 0;
    }
    switch (D_0059AA50[0]) {
    case 0:
        if (D_004E2DC0[0] == 2) {
            func_0023E200(D_0059AA60.p);
        } else if (D_004E2F7C[0] == 1) {
            if (!func_0023DDD0(0) && (D_004E2F70[0] & 2)) {
                func_0023DDD0(1);
            }
        } else {
            if (!func_0023D6A0(0) && (D_004E2F70[0] & 2)) {
                func_0023D6A0(1);
            }
        }
        break;
    case 1:
        func_0023E660(D_0059AA60.p);
        break;
    case 2:
        func_0023EA10(D_0059AA60.p);
        break;
    case 3:
        func_0023EB00(D_0059AA60.p);
        break;
    case 4:
        func_0023EF90(D_0059AA60.p);
        break;
    case 6:
        func_0023F090(D_0059AA60.p);
        break;
    case 5:
        func_0023F3F0(D_0059AA60.p);
        break;
    case 7:
        func_0023E790(D_0059AA60.p);
        break;
    case 8:
        func_0023F910(D_0059AA60.p);
        break;
    }
    return 1;
}

//@ func_002406C0 0x2406c0
void func_002406C0(void) {
    func_0034C130();
}

/* func_002406E0: the pre-battle menu's draw (batch 155, MATCH at the first run): StatePreBattle.c's
 * func_002345D0 with this menu's objects - the GS packets, the team / side panels between
 * func_00205D80 / 0x205DC0 (the list and side addresses as initialised locals, kept in s1 / s0),
 * the page's panel (first switch, jtbl_0037C5D0), func_002BDA50 and the page's help line (second
 * switch, jtbl_0037C5A0). The callees' prototypes are tu_002BBF00.c's (u8 parameters decide the
 * argument load order); the help strings are .rodata pointers, as StateConfig.c declares them. */
extern char *const D_00389330[];
extern char *const D_00389334[];
extern char *const D_00389358[];
extern char *const D_0038935C[];
extern char *const D_00389360[];
extern char *const D_00389368[];
extern char *const D_0038936C[];
extern char *const D_00389370[];
extern char *const D_00389374[];
void func_00323100(void);
void func_002BCAC0(void);
void func_002BDA50(int k, int c);
void func_002BDFE0(u8 *sel, void *l, void *t, int *p);
void func_002BEDC0(int k);
void func_002BFA60(int p, u8 side);
void func_002C0190(int p);
void func_002C0460(void *s, void *unused, int p2);
void func_002C0490(int p0, u8 p1, u8 p2, u8 p3, int p4, void *t);
void func_002C1570(int sel, T23Ptrs *t, u8 p1, u8 p, u8 u);
void func_002C1A70(int a);
void func_002C1FA0(int a, void *o);

//@ func_002406E0 0x2406e0
void func_002406E0(void) {
    u8 *l = D_0059AA64;
    u8 *s = D_0059A420;
    u64 *p;
    func_002BCAC0();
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
        if (D_004E2DC0[0] != 2) {
            if (D_0059AA7C[0]) {
                D_0059AA7C[0] = func_0034CB00();
                D_0059AA7C[0] = func_0034C1E0() || D_0059AA7C[0];
            }
            func_00196040();
        }
        func_00205D80();
        func_002D3850((struct PbTeam *)&D_0059A5E0);
        func_002D48F0((int)l, (struct PbSide *)s);
        func_00205DC0();
    }
    switch (D_0059AA50[0]) {
    case 0:
        if (D_004E2DC0[0] == 2) {
            func_002C1FA0(D_0059AA74[D_0059AA60.p], D_0059A420);
        } else {
            func_002BDFE0(D_0059AA74, D_0059AA64, &D_0059A5E0, D_0059AA84);
        }
        break;
    case 1:
        func_002BEDC0(D_0059AA60.p);
        break;
    case 2:
        func_002C0460(D_0059A420, D_0059AA64, 0);
        break;
    case 3:
        func_002C0490(D_0059AA60.p, D_0059AA73[0], D_0059AA78[0], D_0059AA79[0], D_0059AA77[0],
                      &D_0059A5E0);
        break;
    case 4:
        func_002DB870();
        break;
    case 6:
        func_002C0190(D_0059AA60.p);
        break;
    case 5:
        func_002C1570(D_0059AA7A[0], D_0059AA44, D_0059AA7B[0], D_0059AA4C[0],
                      D_0059AA4D[0] - D_0059AA4C[0]);
        break;
    case 7:
        func_002C1A70(D_0059AA73[0]);
        func_00323100();
        break;
    case 8:
        func_002BFA60(D_0059AA60.p, D_0059AA73[0]);
        break;
    }
    func_002BDA50(D_0059AA50[0], D_0059AA60.p);
    switch (D_0059AA50[0]) {
    case 0:
        if (D_004E2DC0[0] == 2) {
            func_001AD6D0(D_00389334[0], 0x80, 0);
            return;
        }
        func_001AD6D0(D_00389330[0], 0x80, 0);
        break;
    case 1:
        func_001AD6D0(D_00389368[0], 0x80, 0);
        break;
    case 2:
        func_001AD6D0(D_00389358[0], 0x80, 0);
        break;
    case 3:
        func_001AD6D0(D_0038935C[0], 0x80, 0);
        break;
    case 4:
        func_001AD6D0(D_0038935C[0], 0x80, 0);
        break;
    case 6:
        func_001AD6D0(D_00389360[0], 0x80, 0);
        break;
    case 5:
        if (D_0059AA7B[0] == 0) {
            func_001AD6D0(D_00389370[0], 0x80, 0);
        } else {
            func_001AD6D0(D_00389374[0], 0x80, 0);
        }
        break;
    case 7:
        func_001AD6D0(D_00389334[0], 0x80, 0);
        break;
    case 8:
        func_001AD6D0(D_0038936C[0], 0x80, 0);
        break;
    }
}

//@ func_00240B70 0x240b70
static void func_00240B70(void) {
    func_001D9150();
    func_001DA950();
}
