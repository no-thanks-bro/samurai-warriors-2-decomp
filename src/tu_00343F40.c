/* tu_00343F40: a C unit since batch 173 (written from scratch in staging, batch 174). The file map's row
   0x343F40-0x346AD0 (24 functions); boundary: docs/notes/batch174.md, "Unit boundary".

   The battle's mission rules of the special game modes (D_004E2DC8[0] = mode 0..7): the
   per-frame driver func_00346750 (sc_ctrl.c), the start of each mode (the unit placements
   func_003449B0 ... func_00346140 through func_00344530 / func_00343F40, which put the
   battle-map units of D_004E5BE0 on random cells of nine-entry position tables), the
   message func_00344250, the item drops func_003442D0 / func_00345B40, the kill counter
   func_00346390 (ItemModel.c) and the mode block D_004CA840 (T343Mode, also read by the asm
   units tu_00339C10 / tu_0033A640).

   Data: the position tables are initialised local arrays (f32 / int [9]): MWCC copies each
   from its own .data template, the 24 templates are the unit's whole .data row
   0x36F610-0x36FA90 (in function order). The C object emits them - see the promotion list.
   .rodata: the jump tables of func_00346390 / func_00346750 (0x399650-0x3996B0) come from C;
   the drop table D_00399600 (0x399600-0x399650, func_00345B40) is an extern. No .bss of its
   own: D_004CA840 / D_004C90A0 / D_004C91B0 (sc_ctrl.c's row) stay extern. */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* Big4E5BE0 D_004E5BE0, Unit88, UnitCell, Sc4C794C D_004C794C, GameState D_004DEAB0, D_004E2F70 / 2F80 / 2FAC / 2DC8, func_001F6470, func_00120820, func_00255E90, func_001914B0, func_00191510 */
#include "linkdata.h"       /* func_00102930 */
#include "tu_00100840.h"    /* func_00100A70 */
#include "tu_0017BFE0.h"    /* func_0017C020, func_0017C170 */
#include "tu_001F2180.h"    /* func_001F5A90 */
#include "tu_00343F40.h"    /* this unit's functions other units call (batch 173) */
#include "tu_00114ED0.h"    /* func_00114ED0 (batch 265) */
#include "MiniMap.h"        /* func_00219AA0 */
#include "tu_0031DDD0.h"    /* func_0031E100 (batch 245) */
#include "tu_0023BAE0.h"    /* func_0023BE00, func_0023C070 (batch 253) */

/* ---- types ---- */

/* an x / z point (copied with ld / sd) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T343XZ;

/* a battle-map unit (types.h Unit88, 0x88) as this unit uses it */
typedef struct T343U {
    u8 pad00[4];
    u8 *f04;            /* 0x04 its 0x20-byte record in D_004C794C.f4[] */
    u8 pad08[0x20 - 0x08];
    f32 f20;            /* 0x20 direction */
    f32 f24;            /* 0x24 */
    T343XZ f28;         /* 0x28 x / z point */
    T343XZ f30;         /* 0x30 the same */
    u8 pad38[0x40 - 0x38];
    UnitCell f40;       /* 0x40 map cell (x / 50) */
    u8 pad42[0x46 - 0x42];
    UnitCell f46;       /* 0x46 cell (x / 10) */
    u8 pad48[0x7F - 0x48];
    u8 f7F;             /* 0x7F 0..9 */
    u32 flags;          /* 0x80 bit 0: used, bit 1: placed by the mode */
    u32 f84;            /* 0x84 */
} T343U; /* 0x88 */

/* a 0x20-byte record of D_004C794C.f4 */
typedef struct {
    u8 pad00[0x14];
    u16 f14;            /* 0x14 index into D_004E5BE0.unit (0x184 = none) */
    u8 pad16[0x20 - 0x16];
} T343Rec;

/* a player's grid in the mode block: the modes use it with rows of 6, 3 or 8 bytes */
typedef union {
    u8 a[0x30];
    u8 r6[8][6];
    u8 r3[16][3];
} T343Grid;

/* the mode block D_004CA840 (sc_ctrl.c's .bss row; tu_00339C10 / tu_0033A640 read it too) */
typedef struct {
    int f0;             /* 0x00 1 = the mode's message is up */
    int f4[2];          /* 0x04 per player (-1: func_003464E0) */
    T343Grid g[2];      /* 0x0C per player */
} T343Mode; /* 0x6C */

/* the message window block D_004C90A0 (sc_ctrl.c's Sc4C90A0) */
typedef struct {
    u8 pad00[8];
    u8 f8[0x134 - 8];   /* 0x008 the text */
    int f134;           /* 0x134 */
    u8 pad138[0x14C - 0x138];
    int f14C;           /* 0x14C */
} T343Msg;

/* ---- data ---- */

extern T343Mode D_004CA840;
extern T343Msg D_004C90A0;
extern int D_004C91B0[];        /* .bss (tu_0023BAE0_gs) */
extern s16 D_004E2FD6[];        /* the price of the square the battle is on (tu_0027C110.c) */
extern u32 D_004E2DF4[];        /* kill counters of the two players (PartsSugo6 asm, tu_00289F90) */
extern u32 D_004E2E3C[];
extern u8 D_004E5973[];         /* (StateBattle.c) */
extern f32 D_003772B0[];        /* angle table (another unit's .rodata; sc_ubase.c) */
extern f32 D_00399600[10][2];   /* the drop points of func_00345B40 (this unit's .rodata) */

/* ---- other units' functions ---- */

void func_00106C10(void);
void func_001A36D0(int i, u32 n);          /* tu_001A1EB0 (asm) */
void func_001B6810(int);
void func_001F9EC0(T343U *u);              /* tu_001F6F20.c */
void func_001F9FC0(T343U *u);              /* tu_001F6F20.c */
int func_00244490(int id);                  /* SeManager.c */
void func_00255030(void);                   /* ItemModel.c */

/* ---- this unit ---- */

static void func_00343F40(u32 lo1, u32 hi1, u32 lo2, u32 hi2, f32 *tx, f32 *tz);
static void func_00344200(int k);
static void func_00344250(int id, int arg);
static void func_003442D0(f32 x, f32 z);
static int func_00344370(u32 k, u32 lo1, u32 hi1, u32 lo2, u32 hi2, f32 *xz, int *out, f32 *tx, f32 *tz,
                  int *tk, int flag);
static void func_00344530(u32 lo1, u32 hi1, u32 lo2, u32 hi2, f32 *tx, f32 *tz, int *tk, int flag, int flag2);
static void func_003447B0(int a);
static void func_00344850(int a, int b, int c);
static void func_003449B0(void);
static void func_00344C00(int a, int b, int c);
static void func_00345150(void);
static void func_00345430(int a, int b, int c);
static void func_00345590(void);
static void func_003457E0(int a, int b, int c);
static void func_00345850(void);
static void func_00345B40(int p);
static void func_00345C90(int a, int b, int c);
static void func_00345D50(void);
static void func_00346020(int a, int b, int c);
static void func_00346140(void);
/* func_00346390 / func_00346750: include/tu_00343F40.h */
void func_003464E0(int p);
void func_00346500(int p, int kind, int c, void *pos);

/* the scratchpad LCG (0x7000015C), as effect.c's RAND_SP */
#define T343_RAND() \
    (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345, (SPR(u32, 0x15C) >> 16) & 0xFFFF)

/* the price class of the battle's square */
static inline int t343_rank(void) {
    s16 v = D_004E2FD6[0];
    if (v < 400) {
        return 0;
    }
    if (v < 800) {
        return 1;
    }
    if (v < 1200) {
        return 2;
    }
    return 3;
}

/* angle wrapped into [-pi, pi] (ModelManager.c's wrap_pi) */
static inline f32 t343_wrap(f32 a) {
    if (3.1415927f < a) {
        return a - 6.2831855f;
    }
    if (!(-3.1415927f < a)) {
        return 6.2831855f + a;
    }
    return a;
}

/* the record holds a unit (a u8 bool: the original keeps xori; sltu; beqz) */
static inline u8 t343_used(T343Rec *r) {
    return r->f14 != 0x184;
}

//@ func_00343F40 0x343F40
static void func_00343F40(u32 lo1, u32 hi1, u32 lo2, u32 hi2, f32 *tx, f32 *tz) {
    /* the cast view keeps the list's address in a register */
    Sc4C794C *s = (Sc4C794C *)(u8 *)&D_004C794C;
    T343XZ p;
    UnitCell h;
    UnitCell g;
    u32 i;
    u32 n = *s->p;
    T343Rec *r = (T343Rec *)s->f4;
    T343U *u;
    for (i = 0; i < n; i++, r++) {
        if (t343_used(r)) {
            u = (T343U *)&D_004E5BE0.unit[r->f14];
            if ((u->flags & 2) && ((lo1 <= i && i <= hi1) || (lo2 <= i && i <= hi2))) {
                func_001F5A90((Unit88 *)u);
                p.x = tx[T343_RAND() % 9];
                if (lo2 <= i && i <= hi2) {
                    p.x += 200.0f;
                }
                p.z = tz[T343_RAND() % 9];
                p.x *= 100.0f;
                p.z *= 100.0f;
                g.x = (int)p.x / 1000;
                g.z = (int)p.z / 1000;
                h.x = (int)p.x / 5000;
                h.z = (int)p.z / 5000;
                func_001F9EC0(u);
                u->f28 = p;
                u->f30 = p;
                u->f46.w = g.w;
                u->f40.w = h.w;
                func_001F9FC0(u);
                u->f7F = T343_RAND() % 10;
            }
        }
    }
}

//@ func_00344200 0x344200
static void func_00344200(int k) {
    func_001F6470(&D_004E5BE0.unit[((T343Rec *)D_004C794C.f4)[k].f14]);
}

//@ func_00344250 0x344250
static void func_00344250(int id, int arg) {
    u8 buf[0x100];
    T343Msg *const m = &D_004C90A0;
    func_0023BE00(buf, id);
    func_00120820(m->f8, (char *)buf, arg);
    m->f14C = 0;
    m->f134 = 0;
    func_00244490(5);
    D_004C91B0[0] = 5;
    D_004CA840.f0 = 1;
}

//@ func_003442D0 0x3442D0
static void func_003442D0(f32 x, f32 z) {
    QVec v;
    T343XZ xz;
    int k;
    u32 r = T343_RAND() % 100;
    if (r >= 50) {
        if (r < 75) {
            k = 10;
        } else {
            k = 11;
        }
        xz.x = 100.0f * x;
        xz.z = 100.0f * z;
        func_001914B0(&v, &xz);
        func_00255E90(k, &v);
    }
}

//@ func_00344370 0x344370
static int func_00344370(u32 k, u32 lo1, u32 hi1, u32 lo2, u32 hi2, f32 *xz, int *out, f32 *tx, f32 *tz,
                  int *tk, int flag) {
    int r = 1;
    if (k == 0x36) {
        xz[0] = tx[8];
        xz[1] = tz[8];
        *out = tk[8];
    } else if (k < 0x1B) {
        if (lo1 <= k && k <= hi1) {
            k -= lo1;
        } else {
            k = T343_RAND() % 9;
            r = 0;
        }
        xz[0] = tx[k];
        xz[1] = tz[k];
        *out = tk[k];
    } else if (D_004E2F70[0] & 2) {
        if (k == 0x37) {
            k = 8;
        } else if (lo2 <= k && k <= hi2) {
            k -= lo2;
        } else {
            k = T343_RAND() % 9;
            r = 0;
        }
        xz[0] = tx[k];
        xz[1] = tz[k];
        *out = tk[k];
        if (flag) {
            xz[0] += 150.0f;
        } else {
            xz[0] += 200.0f;
        }
    } else {
        xz[0] = 0.0f;
        xz[1] = 0.0f;
        *out = 8;
        r = 0;
    }
    return r;
}

//@ func_00344530 0x344530
static void func_00344530(u32 lo1, u32 hi1, u32 lo2, u32 hi2, f32 *tx, f32 *tz, int *tk, int flag,
                   int flag2) {
    Sc4C794C *s = &D_004C794C;   /* spilled with sq: a pointer local */
    T343XZ xz;
    int k;
    UnitCell h;                  /* h before g: the stack slots */
    UnitCell g;
    u32 i;
    T343U *u = (T343U *)D_004E5BE0.unit;
    for (i = 0; i < 0x184; i++, u++) {
        if (u->flags & 1) {
            if (func_00344370((u->f04 - s->f4) / 32, lo1, hi1, lo2, hi2, &xz.x, &k, tx, tz, tk,
                              flag2) &&
                flag) {
                func_001F6470((Unit88 *)u);
            }
            if (k < 8) {
                xz.x *= 100.0f;
                xz.z *= 100.0f;
                g.x = (int)xz.x / 1000;
                g.z = (int)xz.z / 1000;
                h.x = (int)xz.x / 5000;
                h.z = (int)xz.z / 5000;
                func_001F9EC0(u);
                u->f28 = xz;
                u->f30 = xz;
                u->f46.w = g.w;     /* word copies (a struct copy gives lh, not lhu) */
                u->f40.w = h.w;
                func_001F9FC0(u);
                u->f20 = t343_wrap(D_003772B0[k]);
            }
        }
    }
}

//@ func_003447B0 0x3447B0
static void func_003447B0(int a) {
    D_004E2F80[0] = a ? 0 : 3;
    func_0031E100();
    func_00102930(1);
    func_0017C170(a ? 0x1F : 0x21);
    func_00106C10();
    while (func_0017C020()) {
        func_00114ED0();
        break;
    }
}

//@ func_00344850 0x344850
static void func_00344850(int a, int b, int c) {
    f32 tx[9] = {125.0f, 105.0f, 145.0f, 125.0f, 105.0f, 145.0f, 105.0f, 145.0f, 125.0f};
    f32 tz[9] = {545.0f, 525.0f, 525.0f, 505.0f, 545.0f, 545.0f, 505.0f, 505.0f, 525.0f};
    if (b == 0) {
        func_00344250(a ? 0x33 : 0x32, c);
        D_004E5BE0.unit[0].f84 |= 1;
        if (a) {
            D_004E5BE0.unit[1].f84 |= 1;
        }
    }
    func_00343F40(0, 0xF, 0x1B, 0x2A, tx, tz);
}

//@ func_003449B0 0x3449B0
static void func_003449B0(void) {
    f32 tx[9] = {125.0f, 105.0f, 145.0f, 125.0f, 105.0f, 145.0f, 105.0f, 145.0f, 125.0f};
    f32 tz[9] = {545.0f, 525.0f, 525.0f, 505.0f, 545.0f, 545.0f, 505.0f, 505.0f, 525.0f};
    int tk[9] = {2, 4, 0, 6, 7, 5, 1, 3, 2};
    func_00344530(8, 0xF, 0x23, 0x2A, tx, tz, tk, 1, 0);
    switch (t343_rank()) {
    case 3:
        func_00344200(3);
    case 2:
        func_00344200(2);
    case 1:
        func_00344200(1);
    case 0:
        func_00344200(0);
    }
    if (!(D_004E2F70[0] & 2)) {
        func_003442D0(125.0f, 535.0f);
    }
}

/* a mini-map marker record (12 per map, 0x1C bytes) and the map object of D_0058DBA0
   (0x290 per map; MiniMap.c's map objects, here as the marker list and two bytes) */
typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    f32 f10;
    f32 f14;
    int f18;
} T343MRec;
typedef struct {
    u8 pad0[0x10];
    T343MRec r[12];
    u8 pad160[0x280 - 0x160];
    u8 f280;
    u8 pad281[2];
    u8 f283;
    u8 pad284[0x290 - 0x284];
} T343Map;

/* map k: put a marker at x (the free record, or the oldest); the record pointers and the
   oldest counter are set up before the test of `on` (the original computes them before
   the second map's `D_004E2F70 & 2` test: called with on = that test, batch 173) */
static inline void t343_mark(int k, f32 x, int on) {
    T343Map *b = &((T343Map *)D_0058DBA0)[k];
    T343MRec *r = ((T343Map *)D_0058DBA0)[k].r;
    T343MRec *best = NULL;
    int i;
    int min = 0xF0;
    if (on) {
        for (i = 0; i < 12; i++, r++) {
            if (r->f0 == 0) {
                best = r;
                break;
            }
            if (r->f0 < min) {
                min = r->f0;
                best = r;
            }
        }
        if (best) {
            best->f0 = 0xF0;
            best->f10 = x;
            best->f14 = 63500.0f;
            best->f4 = 0;
            best->f8 = 0;
            best->fC = 0;
            if (((T343Map *)D_0058DBA0)[k].f283 & 1) {
                b->f280 = 0xF0;
                func_00219AA0(k, 0);
            } else if (b->f280 > 0) {
                b->f280 = 0xF0;
            }
        }
    }
}

/* mode 3 / 4: at t == 0 the message (0x28, both players 0x29) and the markers, then each
   player's count raised to a share of 100 by the height of its unit (51000..63000). i
   declared before k (their registers), the player record read before the height and
   indexed through `(int)i` (recomputed each pass, as the original) - batch 173 */
//@ func_00344C00 0x344C00
static void func_00344C00(int two, int t, int msg) {
        u32 i;
        int id;
        u32 n;
        u32 v;
        f32 y;
        u32 k;
    if (t == 0) {
        if (two) {
            id = 0x29;
            t343_mark(0, 67500.0f, 1);
            t343_mark(1, 67500.0f, D_004E2F70[0] & 2);
        } else {
            id = 0x28;
        }
        func_00344250(id, msg);
        t343_mark(0, 52500.0f, 1);
        t343_mark(1, 52500.0f, D_004E2F70[0] & 2);
        D_004E5BE0.unit[0].f84 |= 1;
        if (two) {
            D_004E5BE0.unit[1].f84 |= 1;
        }
    }
    if (t < 1800) {
        n = two ? 2 : 1;
        for (i = 0; i < n; i++) {
                        v = *(u32 *)&D_004DEAB0.pl[(int)i].f04;
                        y = (*(f32 **)&D_004E5BE0.e[i].data[0x14])[0x12];
            if (!(y < 63000.0f)) {
                k = 100;
            }
            if (51000.0f <= y && y <= 63000.0f) {
                k = 100.0f * (y - 51000.0f) / 12000.0f;
                k = k < v ? v : k;
            } else if (y < 51000.0f) {
                k = v;
            }
            if (k - v != 0) {
                func_00346390(i, k - v);
            }
        }
    }
}

//@ func_00345150 0x345150
static void func_00345150(void) {
    f32 tx[9] = {522.5f, 522.5f, 522.5f, 522.5f, 0.0f, 0.0f, 0.0f, 0.0f, 522.5f};
    f32 tz[9] = {517.5f, 577.5f, 537.5f, 597.5f, 0.0f, 0.0f, 0.0f, 0.0f, 510.0f};
    int tk[9] = {6, 6, 6, 6, 6, 6, 6, 6, 2};
    u32 p;
    u32 j;
    int k;
    func_00344530(0, 3, 0, 0, tx, tz, tk, 0, 1);
    switch (t343_rank()) {
    case 3:
        func_00344200(3);
    case 2:
        func_00344200(2);
    case 1:
        func_00344200(1);
    case 0:
        func_00344200(0);
    }
    for (p = 0; p < 2; p++) {
        for (j = 0; j < 18; j += 6) {
            for (k = 0; k < 6; k++) {
                D_004CA840.g[p].a[j + k] = 0;
            }
        }
        D_004CA840.f4[p] = T343_RAND() % 3;
    }
    if (!(D_004E2F70[0] & 2)) {
        func_003442D0(522.5f, 515.0f);
    }
}

//@ func_00345430 0x345430
static void func_00345430(int a, int b, int c) {
    f32 tx[9] = {125.0f, 115.0f, 135.0f, 125.0f, 115.0f, 135.0f, 115.0f, 135.0f, 125.0f};
    f32 tz[9] = {335.0f, 325.0f, 325.0f, 315.0f, 335.0f, 335.0f, 315.0f, 315.0f, 325.0f};
    if (b == 0) {
        func_00344250(a ? 0x1F : 0x1E, c);
        D_004E5BE0.unit[0].f84 |= 1;
        if (a) {
            D_004E5BE0.unit[1].f84 |= 1;
        }
    }
    func_00343F40(0, 0xF, 0x1B, 0x2A, tx, tz);
}

//@ func_00345590 0x345590
static void func_00345590(void) {
    f32 tx[9] = {125.0f, 115.0f, 135.0f, 125.0f, 115.0f, 135.0f, 115.0f, 135.0f, 125.0f};
    f32 tz[9] = {335.0f, 325.0f, 325.0f, 315.0f, 335.0f, 335.0f, 315.0f, 315.0f, 325.0f};
    int tk[9] = {2, 4, 0, 6, 7, 5, 1, 3, 2};
    func_00344530(8, 0xF, 0x23, 0x2A, tx, tz, tk, 1, 0);
    switch (t343_rank()) {
    case 3:
        func_00344200(3);
    case 2:
        func_00344200(2);
    case 1:
        func_00344200(1);
    case 0:
        func_00344200(0);
    }
    if (!(D_004E2F70[0] & 2)) {
        func_003442D0(125.0f, 330.0f);
    }
}

//@ func_003457E0 0x3457E0
static void func_003457E0(int a, int b, int c) {
    if (b == 0) {
        func_00344250(a ? 0x15 : 0x14, c);
        D_004E5BE0.unit[0].f84 |= 1;
        if (a) {
            D_004E5BE0.unit[1].f84 |= 1;
        }
    }
}

//@ func_00345850 0x345850
static void func_00345850(void) {
    f32 tx[9] = {525.0f, 525.0f, 525.0f, 525.0f, 525.0f, 525.0f, 525.0f, 525.0f, 525.0f};
    f32 tz[9] = {325.0f, 325.0f, 325.0f, 325.0f, 325.0f, 325.0f, 325.0f, 325.0f, 325.0f};
    int tk[9] = {7, 6, 5, 0, 4, 1, 2, 3, 2};
    u32 n;
    u32 p;
    int k;
    T343Mode *m;
    func_00344530(0, 3, 0, 0, tx, tz, tk, 0, 0);
    switch (t343_rank()) {
    case 3:
        func_00344200(3);
    case 2:
        func_00344200(2);
    case 1:
        func_00344200(1);
    case 0:
        func_00344200(0);
    }
    m = &D_004CA840;
    n = (D_004E2F70[0] & 2) ? 2 : 1;
    for (p = 0; p < n; p++) {
        for (k = 0; k < 8; k++) {
            m->g[p].a[k] = 0;
        }
        m->g[p].a[4] = 1;
        m->f4[p] = T343_RAND() & 7;
    }
    if (!(*(volatile u32 *)D_004E2F70 & 2)) {
        func_003442D0(525.0f, 330.0f);
    }
}

/* entry j of a point table (the accessor gives the original's addu operand order) */
static inline T343XZ *t343_pt(T343XZ *t, u32 j) {
    return &t[j];
}

//@ func_00345B40 0x345B40
static void func_00345B40(int p) {
    QVec v;
    T343XZ xz;
    int k;
    T343XZ *t;
    u32 i;
    u32 j;
    u32 r = T343_RAND() % 100;
    if (r < 5) {
        k = 0x10;
    } else if (r < 25) {
        k = 0xF;
    } else if (r < 50) {
        k = 0xE;
    } else {
        k = 0xD;
    }
    i = T343_RAND() % 10;
    j = T343_RAND() % 10;
    t = (T343XZ *)D_00399600;
    xz.x = t343_pt(t, i)->x;
    xz.z = t343_pt(t, j)->z;
    if (p == 1) {
        xz.x += 200.0f;
    }
    xz.x *= 100.0f;
    xz.z *= 100.0f;
    func_001914B0(&v, &xz);
    func_00255E90(k, &v);
}

//@ func_00345C90 0x345C90
static void func_00345C90(int a, int b, int c) {
    if (b == 0) {
        func_00344250(a ? 0xB : 0xA, c);
        D_004E5BE0.unit[0].f84 |= 1;
        if (a) {
            D_004E5BE0.unit[1].f84 |= 1;
        }
    } else if (b % 60 == 0 && b < 1800) {
        func_00345B40(0);
        if (D_004E2F70[0] & 2) {
            func_00345B40(1);
        }
    }
}

//@ func_00345D50 0x345D50
static void func_00345D50(void) {
    f32 tx[9] = {525.0f, 525.0f, 515.0f, 535.0f, 515.0f, 535.0f, 515.0f, 535.0f, 525.0f};
    f32 tz[9] = {115.0f, 135.0f, 135.0f, 135.0f, 125.0f, 125.0f, 115.0f, 115.0f, 125.0f};
    int tk[9] = {7, 6, 5, 0, 4, 1, 2, 3, 2};
    u32 n;
    u32 p;
    u32 j;
    func_00344530(0x13, 0x14, 0x2E, 0x2F, tx, tz, tk, 1, 0);
    switch (t343_rank()) {
    case 3:
        func_00344200(1);
    case 2:
        func_00344200(0);
    case 1:
        func_00344200(0x10);
        func_00344200(0x11);
    case 0:
        func_00344200(8);
    }
    n = (D_004E2F70[0] & 2) ? 2 : 1;
    for (p = 0; p < n; p++) {
        for (j = 0; j < 3; j++) {
            func_00345B40(p);
        }
    }
    if (!(D_004E2F70[0] & 2)) {
        func_003442D0(525.0f, 130.0f);
    }
}

//@ func_00346020 0x346020
static void func_00346020(int a, int b, int c) {
    f32 tx[9] = {115.0f, 125.0f, 135.0f, 115.0f, 135.0f, 115.0f, 125.0f, 135.0f, 125.0f};
    f32 tz[9] = {135.0f, 135.0f, 135.0f, 125.0f, 125.0f, 115.0f, 115.0f, 115.0f, 125.0f};
    if (b == 0) {
        func_00344250(a != 0, c);
    }
    func_00343F40(0, 0x1A, 0x1B, 0x35, tx, tz);
}

//@ func_00346140 0x346140
static void func_00346140(void) {
    f32 tx[9] = {115.0f, 125.0f, 135.0f, 115.0f, 135.0f, 115.0f, 125.0f, 135.0f, 125.0f};
    f32 tz[9] = {135.0f, 135.0f, 135.0f, 125.0f, 125.0f, 115.0f, 115.0f, 115.0f, 125.0f};
    int tk[9] = {7, 6, 5, 0, 4, 1, 2, 3, 2};
    func_00344530(0x13, 0x1A, 0x2E, 0x35, tx, tz, tk, 1, 0);
    switch (t343_rank()) {
    case 3:
        func_00344200(1);
    case 2:
        func_00344200(0);
    case 1:
        func_00344200(0x10);
        func_00344200(0x11);
    case 0:
        func_00344200(8);
    }
    if (!(D_004E2F70[0] & 2)) {
        func_003442D0(125.0f, 130.0f);
    }
}

//@ func_00346390 0x346390
void func_00346390(int i, int n) {
    u32 v;
    u32 lim;
    if (D_004E2FAC[0] < 1800) {
        if (D_004E2F70[0] & 2) {
            func_001A36D0(i, n);
            if (D_004E2DC8[0] == 1) {
                *(u32 *)&D_004E5BE0.e[i].data[0xBC] |= 0x200000;
            }
        } else {
            v = *(u32 *)&D_004DEAB0.pl[i].f04;
            switch (D_004E2DC8[0]) {
            case 0:
                lim = 30;
                break;
            case 1:
                lim = 500;
                break;
            case 2:
                lim = 100;
                break;
            case 3:
                lim = 10;
                break;
            case 4:
                lim = 100;
                break;
            case 5:
                lim = 7;
                break;
            default:
                return;
            }
            if (v < lim) {
                func_001A36D0(i, (u32)n < lim - v ? n : lim - v);
            }
        }
    }
}

//@ func_003464E0 0x3464E0
void func_003464E0(int p) {
    D_004CA840.f4[p] = -1;
}

//@ func_00346500 0x346500
void func_00346500(int p, int kind, int c, void *pos) {
    T343Mode *m = &D_004CA840;
    T343XZ xz;
    u8 cx;
    u8 cz;
    int n;
    int col;
    int row;
    func_00191510(&xz, pos);
    cx = (int)xz.x / 1000;
    cz = (int)xz.z / 1000;
    if (kind >= 0 && kind < 5) {
        switch (kind) {
        case 0:
            n = 10;
            break;
        case 1:
            n = 15;
            break;
        case 2:
            n = 30;
            break;
        case 3:
            n = 20;
            break;
        case 4:
            n = 10;
            break;
        default:
            n = 0;
            break;
        }
        func_00346390(p, n);
        if (c == 0) {
                        row = (cz - 0x1F) * 3;
                        if (p == 0) {
                            col = cx - 0x33;
                        } else {
                            col = cx - 0x47;
                        }
                        row += col;
                        m->g[p].a[row] = 1;
        }
    } else if (kind >= 5 && kind < 6) {
                row = ((cz + 1) / 2 - 0x1A) * 3;
                if (p == 0) {
                    col = cx - 0x33;
                } else {
                    col = cx - 0x42;
                }
                row += col;
                m->g[p].a[row] = 1;
        m->f4[p] += 3;
        *(u32 *)&D_004E5BE0.e[p].data[0xBC] &= ~0x200000;
    }
}

//@ func_00346750 0x346750
void func_00346750(int first) {
    T343Mode *m;
    int mode;
    int t;
    int flag;
    u32 lim;
    int done;
    if (!(D_004E2F70[0] & 8)) {
        return;
    }
    mode = D_004E2DC8[0];
    m = &D_004CA840;
    if (first) {
        m->f0 = 0;
        switch (mode) {
        case 0:
            func_00346140();
            break;
        case 1:
            func_00345D50();
            break;
        case 2:
            func_00345850();
            break;
        case 3:
            func_00345590();
            break;
        case 4:
            func_00345150();
            break;
        case 5:
            func_003449B0();
            break;
        case 6:
        case 7:
            func_00346140();
            D_004E2F70[0] |= 0x4000000;
            func_001014A0(0);
            break;
        }
        D_004E2DF4[0] = 0;
        D_004E2E3C[0] = 0;
        return;
    }
    if (func_00102930(0)) {
        if (m->f0) {
            func_0023C070(1);
            m->f0 = 0;
        } else if (D_004E5973[0] == 3) {
            func_001B6810(2);
        }
    }
    t = D_004E2FAC[0];
    done = 0;
    if (t < 1800) {
        flag = D_004E2F70[0] & 2;
        switch (mode) {
        case 0:
            lim = 30;
            func_00346020(flag, t, lim);
            break;
        case 1:
            lim = 500;
            func_00345C90(flag, t, lim);
            break;
        case 2:
            lim = 100;
            func_003457E0(flag, t, lim);
            break;
        case 3:
            lim = 10;
            func_00345430(flag, t, lim);
            break;
        case 4:
            lim = 100;
            func_00344C00(flag, t, lim);
            break;
        case 5:
            lim = 7;
            func_00344850(flag, t, lim);
            break;
                case 6:
                    lim = -1;
                    func_003447B0(0);
                    break;
                case 7:
                    lim = -1;
                    func_003447B0(1);
                    break;
        default:
            lim = 0;
            break;
        }
        if (flag) {
            if (mode == 4) {
                if (D_004E2DF4[0] >= lim || D_004E2E3C[0] >= lim) {
                    D_004E2FAC[0] = 1800;
                    done = 1;
                }
            }
        } else if (D_004E2DF4[0] >= lim) {
            D_004E2FAC[0] = 1800;
            done = 1;
        }
    } else if (t == 1800) {
        done = 1;
    } else if (t >= 0x7F8) {
        if (func_00102930(0)) {
            D_004E2F70[0] |= 0x8000000;
        } else {
            func_00100A70();
            m->f0 = 0;
        }
    }
    if (done) {
        func_00255030();
                D_004E2F70[0] |= 0x4000000;
                D_004E2F80[0] = 4;
        func_00344250(0x3B, 0);
    }
}
