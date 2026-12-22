/* tu_0033BE60: written from scratch in staging (batch 180), a C unit since batch 181. The file map's row
   0x33BE60-0x33F050 (23 functions); boundary: docs/notes/batch180.md, "Unit boundary".

   The computer player of the board game (sugoroku): path search over the board squares
   and the choice of the next target. A Dijkstra search (func_0033C1F0 / func_0033C020)
   fills a node table (previous square, distance, done) from a start square, with extra
   costs for up to three "penalty" squares; func_0033C2D0 walks a path back to the square
   at a given distance. func_0033CBE0 picks the square a computer player j moves to with
   a throw of d (stored in its plan record), func_0033EB00 runs the computer's move step
   for the event machine of tu_0027C110.c (func_00286D40); the rest are the decisions the
   event steps ask the computer (buy, upgrade, target players / squares).

   Data: .bss 0x5F2B30-0x5F2C50 is this unit's (D_005F2B30: the four plan records, the
   node table, the penalty squares, two counters), extern; the board-game block
   D_005BE140, the turn block D_005C127A, the square tables D_0038C9F0 (.rodata) and the
   event bytes D_005BE128 .. D_005BE134 belong to other units. .data D_0036E7E0 (five
   floats, the unit's .data row) is read by func_0033E6E0 only. */

#include "common.h"
#include "types.h"          /* D_0038C9F0, D_004DEAB0 */
#include "macros.h"         /* SPR */
#include "sugoroku.h"       /* SgPl / SgGame, D_005BE140, SG_GAME */
#include "SeManager.h"      /* func_00244890 */
#include "vu0.h"            /* vu0CopyVector */

/* ---- types ---- */

/* the plan of computer player j (D_005F2B30.pl[j]), 6 bytes */
typedef struct {
    s16 price;          /* 0x0 price of the target square */
    u8 sq;              /* 0x2 target square */
    u8 f3;              /* 0x3 the square on the way at the throw's distance */
    u8 dist;            /* 0x4 distance to the target */
    u8 next;            /* 0x5 the square to move to */
} T33Plan;

/* a node of the path search (D_005F2B30.n[sq]), 3 bytes */
typedef struct {
    u8 prev;            /* 0x0 previous square on the path (0x50 = none) */
    u8 dist;            /* 0x1 distance from the start (0x50 = not reached) */
    u8 done;            /* 0x2 */
} T33Node;

/* a penalty square of the search (D_005F2B30.pen[k]), 4 bytes */
typedef struct {
    u8 a;               /* 0x0 the square (0x50 = none) */
    u8 b;               /* 0x1 only when entered from this square (0x50 = any) */
    u8 c;               /* 0x2 only at this distance (0x50 = any) */
    u8 d;               /* 0x3 the extra cost */
} T33Pen;

/* the unit's .bss block 0x5F2B30-0x5F2C50 */
typedef struct {
    T33Plan pl[4];      /* 0x000 */
    T33Node n[0x50];    /* 0x018 */
    T33Pen pen[3];      /* 0x108 */
    u8 f114;            /* 0x114 D_005F2C44: steps walked on the current leg (func_0033EB00) */
    u8 f115;            /* 0x115: steps of the throw used by the legs before */
    u8 pad116[0x120 - 0x116];
} T33Ai; /* 0x120 */

/* the turn block at .bss 0x5C127A (tu_0027C110.c's T27Turn, PartsSugo6.c's SgTurn) */
typedef struct {
    u8 ord[4];          /* 0x00 D_005C127A: player of turn slot k */
    u8 turn;            /* 0x04 D_005C127E: current turn slot */
    u8 size;            /* 0x05 D_005C127F: 1 = big board (0x50 squares, else 0x39) */
    u8 pad06[0x10];
} T33Turn;

/* a player record of the board-game block seen from 0x2E48 (tu_0027C110.c's T27Pl) */
typedef struct {
    int money;          /* 0x2E48 + 0x30 * j */
    u8 pad04[0x15 - 0x04];
    u8 kind;            /* 0x2E5D: = SgPl.fD, the player kind (row of the home table) */
    u8 f16;
    u8 sq;              /* 0x2E5F: = SgPl.fF, board square */
    u8 last;            /* 0x2E60: the square before */
    u8 pad19[0x30 - 0x19];
} T33Pl;

/* a board square, 6 bytes at 0x2F08 (tu_0027C110.c's T27Sq) */
typedef struct {
    s16 price;          /* 0x2F08 + 6 * i */
    u8 owner;           /* 0x2F0A: player, 4 = nobody */
    u8 f3;              /* 0x2F0B */
    u8 f4;              /* 0x2F0C */
    u8 pad5;
} T33Sq;

typedef struct {
    u8 pad[0x2E48];
    T33Pl pl[4];        /* 0x2E48 */
    T33Sq sq[0x50];     /* 0x2F08 */
    u8 pad30E8[0x30EA - 0x30E8];
    u8 f30EA[0x50];     /* 0x30EA */
} T33Game;
#define T33_GAME ((T33Game *)D_005BE140)

/* a square of the board tables in D_0038C9F0: 14 bytes, the big board's from 0, the small
   board's from 0x460 (tu_0027C110.c's T27Cell) */
typedef struct {
    s16 x;              /* 0x0 */
    s16 z;              /* 0x2 */
    u8 pad4[2];
    u8 kind;            /* 0x6 */
    u8 pad7[5];
    u8 area;            /* 0xC */
    u8 padD;
} T33Cell;

/* the home squares in D_0038C9F0: 3 bytes per player kind at 0x77E (tu_0027C110.c's
   T27HomeTbl; through the cast view the 0x77E stays in the load's displacement) */
typedef struct {
    u8 big;             /* 0x77E + 3 * k: the home square on the big board */
    u8 small;           /* 0x77F: on the small one */
    u8 lv;              /* 0x780: the kind's strength 0..5 (the computer's caution) */
} T33Home;
typedef struct {
    u8 pad[0x77E];
    T33Home h[1];       /* 0x77E */
} T33HomeTbl;
#define T33_HT ((T33HomeTbl *)D_0038C9F0)

/* ---- data (all extern) ---- */

extern T33Ai D_005F2B30;
extern T33Turn D_005C127A;
extern u8 D_005BE128[];             /* the event timer (tu_0027C110.c) */
extern u8 D_005BE12A[];             /* the throw: steps to walk */
extern u8 D_005BE12E[];             /* square kind of the current event */
extern u8 D_005BE130[];             /* event step */
extern u8 D_005BE134[];             /* the computer's move step (func_0033EB00) */
extern QVec D_005C1550;             /* the camera target */
extern int D_005C1570[];            /* the square the camera follows (PartsSugo6.c's PsWork) */

/* ModelSugo6.c's object block D_005C5C30 (its SgBlk; tu_0027C110.c's T27Blk): the two piece
   objects, f1D4 nonzero = drawn */
typedef struct {
    u8 pad00[0x1D4];
    int f1D4;           /* 0x1D4 */
} T33Obj;
typedef struct {
    T33Obj *a[2];       /* 0x000 */
    u8 pad08[0x1F0 - 0x08];
} T33Blk;
extern T33Blk D_005C5C30;

/* ---- functions of other units ---- */

int func_0027CBB0(int sq, int k);               /* tu_0027C110: the dice throw (k = 1: computer) */
u8 func_00280D60(int sq, int j);                /* tu_0027C110.c: the square's event kind */
int func_002E6F10(int i);                       /* ModelSugo6.c: die i's number */

/* ---- prototypes ---- */

/* Linkage (batch 181, tools/static_scan.py): nine functions have no user outside the unit.
   Static: BF40, C020, C250, C320, C400, CBE0. Global, because static breaks a caller:
   func_0033BEB0 (func_0033C1F0 30.4%), func_0033C2D0 (func_0033C400 72.8%), and one of
   BF40 / BFB0 (both static: func_0033CBE0 98.2%; either alone is fine). */
void func_0033BEB0(void);
static void func_0033BF40(int j);
void func_0033BFB0(void);
static int func_0033C020(int s);
void func_0033C1F0(int s);
static int func_0033C250(int lim);
int func_0033C2D0(int sq, int d);
static int func_0033C320(int *cnt, int j);
static int func_0033C400(int j, int sq, int d);
static int func_0033C5A0(int j, int from, int sq, int d, int far);
static int func_0033C8C0(int j, int from, int sq, int d);
int func_0033D680(int j);

/* ---- inlines ---- */

static inline T33Cell *t33_cell(int sq) {
    if (D_005C127A.size == 1) {
        return (T33Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T33Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}

/* ---- code ---- */

//@ func_0033BE60 0x33be60
void func_0033BE60(void) {
    int i;

    func_0033BEB0();
    for (i = 0; i < 4; i++) {
        func_0033BF40(i);
    }
    func_0033BFB0();
}

//@ func_0033BEB0 0x33beb0
void func_0033BEB0(void) {
    int i;

    for (i = 0; i < 0x50; i++) {
        D_005F2B30.n[i].prev = 0x50;
        D_005F2B30.n[i].dist = 0x50;
        D_005F2B30.n[i].done = 0;
    }
}

//@ func_0033BF40 0x33bf40
static void func_0033BF40(int j) {
    D_005F2B30.pl[j].price = 0;
    D_005F2B30.pl[j].sq = 0x50;
    D_005F2B30.pl[j].f3 = 0x50;
    D_005F2B30.pl[j].dist = 0x50;
    D_005F2B30.pl[j].next = 0x50;
}

//@ func_0033BFB0 0x33bfb0
void func_0033BFB0(void) {
    D_005F2B30.pen[0].a = 0x50;
    D_005F2B30.pen[0].b = 0x50;
    D_005F2B30.pen[0].c = 0x50;
    D_005F2B30.pen[0].d = 0x50;
    D_005F2B30.pen[1].a = 0x50;
    D_005F2B30.pen[1].b = 0x50;
    D_005F2B30.pen[1].c = 0x50;
    D_005F2B30.pen[1].d = 0x50;
    D_005F2B30.pen[2].a = 0x50;
    D_005F2B30.pen[2].b = 0x50;
    D_005F2B30.pen[2].c = 0x50;
    D_005F2B30.pen[2].d = 0x50;
}

//@ func_0033C020 0x33c020
static int func_0033C020(int s) {
        T33Node *cur = &D_005F2B30.n[s];
        int i;
        int best = 0x50;
        int bd = best;
    int n;

    if (D_005C127A.size == 1) {
        n = best;
    } else {
        n = 0x39;
    }
    cur->done = 1;
    for (i = 0; i < n; i++) {
        T33Node *e = &D_005F2B30.n[i];
        if (e->done == 0) {
            if (func_0028A3D0(s, i)) {
                u8 c = 1;
                int k;
                for (k = 0; k < 3; k++) {
                    if (i == D_005F2B30.pen[k].a) {
                        break;
                    }
                }
                if (k < 3) {
                    int ok = 1;
                    if (((T33Ai *)&D_005F2B30)->pen[k].b != 0x50 && s != ((T33Ai *)&D_005F2B30)->pen[k].b) {
                        ok = 0;
                    }
                    if (((T33Ai *)&D_005F2B30)->pen[k].c != 0x50 && cur->dist != ((T33Ai *)&D_005F2B30)->pen[k].c) {
                        ok = 0;
                    }
                    if (ok) {
                        c += ((T33Ai *)&D_005F2B30)->pen[k].d;
                    }
                }
                if (cur->dist + c < e->dist) {
                    e->prev = s;
                    e->dist = cur->dist + c;
                }
            }
            if (e->dist < bd) {
                bd = e->dist;
                best = i;
            }
        }
    }
    return best;
}

//@ func_0033C1F0 0x33c1f0
void func_0033C1F0(int s) {
    func_0033BEB0();
    ((T33Ai *)&D_005F2B30)->n[s].prev = s;
    ((T33Ai *)&D_005F2B30)->n[s].dist = 0;
    while ((s = func_0033C020(s)) < 0x50) {
    }
}

//@ func_0033C250 0x33c250
static int func_0033C250(int lim) {
        int i;
        int n;
        int d;
        int best = 0;
        int r = 0x50;

    n = (D_005C127A.size == 1) ? r : 0x39;
    for (i = 0; i < n; i++) {
        d = D_005F2B30.n[i].dist;
        if (d < 0x50 && lim >= d && d > best) {
            best = d;
            r = i;
        }
    }
    return r;
}

//@ func_0033C2D0 0x33c2d0
int func_0033C2D0(int sq, int d) {
    for (;;) {
        int p;
        if (d == D_005F2B30.n[sq].dist) {
            break;
        }
        p = D_005F2B30.n[sq].prev;
        if (sq == p) {
            break;
        }
        if (p >= 0x50) {
            sq = 0x50;
            break;
        }
        sq = p;
    }
    return sq;
}

//@ func_0033C320 0x33c320
static int func_0033C320(int *cnt, int j) {
    int k;
    int bd = 0x50;
    int r = bd;

    *cnt = 0;
    for (k = 0; k < 3; k++) {
        int f;
        if (k == 0) {
            f = SG_GAME->pl[j].f24.b4 != 0;
        } else if (k == 1) {
            f = SG_GAME->pl[j].f24.b5 != 0;
        } else {
            f = SG_GAME->pl[j].f24.b6 != 0;
        }
        if (f) {
            (*cnt)++;
        } else {
            int sq = SG_GAME->pl[j].f11[k];
            int d = D_005F2B30.n[sq].dist;
            if (d < bd) {
                bd = d;
                r = sq;
            }
        }
    }
    return r;
}

//@ func_0033C400 0x33c400
static int func_0033C400(int j, int sq, int d) {
    int t;
    int o;

    if (d >= ((T33Ai *)&D_005F2B30)->n[sq].dist) {
        return sq;
    }
    t = func_0033C2D0(sq, d);
    if (t >= 0x50) {
        return func_0033C250(d);
    }
    D_005F2B30.pl[j].sq = t;
    D_005F2B30.pl[j].dist = D_005F2B30.n[sq].dist;
    D_005F2B30.pl[j].price = T33_GAME->sq[t].price;
    o = T33_GAME->sq[t].owner;
    if (j == o) {
        return t;
    }
    switch (t33_cell(t)->kind) {
    case 1:
    case 2:
        if (o == 4) {
            return t;
        }
        break;
    case 3:
    case 4:
        return t;
    }
    return 0x50;
}

/* The last test of func_0033C5A0 / func_0033C8C0: keep v unless the cost x is below diff
 * (an inline: the result goes through v1 and a `bnez; nop; b` pair). */
static inline int t33_pick(int x, int diff, int v, int t) {
    if (x >= diff) {
        return v;
    }
    return t;
}

/* computer player j looks for another way to sq that does not enter its target t the planned
   way, and gets the square v a throw of d reaches on it when the detour is worth it, else t
   (0x50 when far is set) */
//@ func_0033C5A0 0x33c5a0
static int func_0033C5A0(int j, int from, int sq, int d, int far) {
    int t;
    int price;
    int dist;
    int v;
    int diff;
    int o;
    int ok;

    t = D_005F2B30.pl[j].sq;
    dist = D_005F2B30.pl[j].dist;
    price = D_005F2B30.pl[j].price;
    D_005F2B30.pen[0].a = t;
    D_005F2B30.pen[0].b = D_005F2B30.n[t].prev;
    D_005F2B30.pen[0].c = D_005F2B30.n[D_005F2B30.n[t].prev].prev;
    D_005F2B30.pen[0].d = 0x50;
    func_0033C1F0(from);
    v = func_0033C2D0(sq, d);
    D_005F2B30.pl[j].f3 = v;
    if (far) {
        t = 0x50;
    }
    diff = D_005F2B30.n[sq].dist - dist;
    if (diff >= 0x19) {
        return t;
    }
    ok = 0;
    o = T33_GAME->sq[v].owner;
    if (j == o) {
        ok = 1;
    } else {
        switch (t33_cell(v)->kind) {
        case 1:
        case 2:
            if (o == 4) {
                ok = 1;
            }
            break;
        case 3:
        case 4:
            ok = 1;
            break;
        }
    }
    if (ok) {
        return t33_pick((int)(10.0f * ((f32)price / (f32)T33_GAME->pl[j].money)) + 4, diff, v, t);
    }
    return t33_pick((int)(20.0f * (1.0f - (f32)(u32)T33_GAME->sq[v].price / (f32)price)), diff, v, t);
}

/* as func_0033C5A0, with the square at the distance of the throw (the plan f3) as the one to
   avoid */
//@ func_0033C8C0 0x33c8c0
static int func_0033C8C0(int j, int from, int sq, int d) {
    int t = D_005F2B30.pl[j].sq;
    int u = D_005F2B30.pl[j].f3;
    int dist = D_005F2B30.pl[j].dist;
    int price = D_005F2B30.pl[j].price;
    int v;
    int diff;
    int o;
    int ok;

    D_005F2B30.pen[1].a = u;
    D_005F2B30.pen[1].b = D_005F2B30.n[u].prev;
    D_005F2B30.pen[1].c = D_005F2B30.n[D_005F2B30.n[u].prev].prev;
    D_005F2B30.pen[1].d = 0x50;
    func_0033C1F0(from);
    v = func_0033C2D0(sq, d);
    if (t == v || u == v) {
        return t;
    }
    diff = D_005F2B30.n[sq].dist - dist;
    if (diff >= 0x19) {
        return t;
    }
    ok = 0;
    o = T33_GAME->sq[v].owner;
    if (j == o) {
        ok = 1;
    } else {
        switch (t33_cell(v)->kind) {
        case 1:
        case 2:
            if (o == 4) {
                ok = 1;
            }
            break;
        case 3:
        case 4:
            ok = 1;
            break;
        }
    }
    if (ok) {
        return t33_pick((int)(10.0f * ((f32)price / (f32)T33_GAME->pl[j].money)) + 4, diff, v, t);
    }
    return t33_pick((int)(20.0f * (1.0f - (f32)(u32)T33_GAME->sq[v].price / (f32)price)), diff, v, t);
}

/* player j's home square on the current board (the home table row of its kind) */
static inline int t33_home(int j) {
    if (D_005C127A.size == 1) {
        return T33_HT->h[T33_GAME->pl[j].kind].big;
    }
    return T33_HT->h[T33_GAME->pl[j].kind].small;
}

//@ func_0033CBE0 0x33cbe0
static void func_0033CBE0(int j, int from, int avoid, int d) {
    int cnt;
    int sq;
    int far;
    int v;

    func_0033BF40(j);
    func_0033BFB0();
    if (avoid < 0x50) {
        D_005F2B30.pen[2].a = avoid;
        D_005F2B30.pen[2].b = from;
        D_005F2B30.pen[2].c = 0;
        D_005F2B30.pen[2].d = 0x50;
    }
    func_0033C1F0(from);
    sq = func_0033C320(&cnt, j);
    far = 0;
    if (cnt == 3) {
        sq = t33_home(j);
    } else if (cnt < 2) {
        far = 1;
    }
    if (sq < 3) {
        D_005F2B30.pl[j].next = func_0033C250(d);
        return;
    }
    v = func_0033C400(j, sq, d);
    if (v != 0x50) {
        D_005F2B30.pl[j].next = v;
        return;
    }
    v = func_0033C5A0(j, from, sq, d, far);
    if (v != 0x50) {
        D_005F2B30.pl[j].next = v;
        if (v == D_005F2B30.pl[j].sq) {
            D_005F2B30.pen[0].a = 0x50;
            D_005F2B30.pen[0].b = 0x50;
            D_005F2B30.pen[0].c = 0x50;
            D_005F2B30.pen[0].d = 0x50;
            func_0033C1F0(T33_GAME->pl[j].sq);
        }
        return;
    }
    D_005F2B30.pl[j].next = func_0033C8C0(j, from, sq, d);
    if (D_005F2B30.pl[j].sq == D_005F2B30.pl[j].next) {
        D_005F2B30.pen[0].a = 0x50;
        D_005F2B30.pen[0].b = 0x50;
        D_005F2B30.pen[0].c = 0x50;
        D_005F2B30.pen[0].d = 0x50;
        D_005F2B30.pen[1].a = 0x50;
        D_005F2B30.pen[1].b = 0x50;
        D_005F2B30.pen[1].c = 0x50;
        D_005F2B30.pen[1].d = 0x50;
        func_0033C1F0(T33_GAME->pl[j].sq);
    } else if (D_005F2B30.pl[j].f3 == D_005F2B30.pl[j].next) {
        D_005F2B30.pen[1].a = 0x50;
        D_005F2B30.pen[1].b = 0x50;
        D_005F2B30.pen[1].c = 0x50;
        D_005F2B30.pen[1].d = 0x50;
        func_0033C1F0(T33_GAME->pl[j].sq);
    }
}

#pragma push
#pragma opt_propagation off
//@ func_0033CF50 0x33cf50
int func_0033CF50(int j, int sq) {
    int n;
    f32 lim;

    n = (func_00289C90(j, t33_cell(sq)->area, NULL) + 1) * 2 + func_00289C90(4, t33_cell(sq)->area, NULL)
        - func_00289D50(j, t33_cell(sq)->area, NULL);
    lim = 0.01f * (4.0f * (n + 12));
    if ((f32)(u32)T33_GAME->sq[sq].price / (f32)T33_GAME->pl[j].money <= lim) {
        return 1;
    }
    return 0;
}
#pragma pop

//@ func_0033D100 0x33d100
int func_0033D100(int j, int sq, int k) {
    T33Sq *q = &T33_GAME->sq[sq];
    f32 lv;
    int n;

    if (T33_GAME->pl[k].money + q->price >= func_0028AD50()) {
        return 0;
    }
    lv = (f32)(u32)T33_HT->h[T33_GAME->pl[j].kind].lv;
    func_00288B80();
    n = func_00288B30(j, sq);
    if (n > 0) {
        if ((f32)(u32)q->price / (f32)T33_GAME->pl[j].money <= 0.01f * (2.0f * n * (10.0f - lv))) {
            return 1;
        }
    }
    n = func_00289C90(j, t33_cell(sq)->area, NULL);
    if (n >= 2) {
        if ((f32)(u32)q->price / (f32)T33_GAME->pl[j].money <= 0.01f * (3.0f * n * (6.0f - lv))) {
            return 1;
        }
    }
    n = func_00289C90(k, t33_cell(sq)->area, NULL);
    if (n >= 3) {
        if ((f32)(u32)q->price / (f32)T33_GAME->pl[j].money <= 0.01f * ((1.6f - 0.2f * lv) * ((f32)n * (f32)n))) {
            return 1;
        }
    }
    return 0;
}

//@ func_0033D4B0 0x33d4b0
int func_0033D4B0(int j) {
    int sq[0x50];
    int n;
    int div;
    int bsq;
    int best;
    int i;
    int m;
    int s;

    n = func_00289AF0(j, sq, 0);
    if (n == 0) {
        return 0x50;
    }
    if (n == 1) {
        return sq[0];
    }
    div = func_00289700(j);
    best = 0xFFFF;
    bsq = 0x50;
    for (i = 0; i < n; i++) {
        if (sq[i] < 0x50) {
            func_00288B80();
            switch (func_00288B30(j, sq[i])) {
            case 0:
                m = 1;
                break;
            case 1:
                m = 2;
                break;
            case 2:
                m = 4;
                break;
            case 3:
                m = 8;
                break;
            default:
                m = 0x10;
                break;
            }
            s = m * (int)(15.0f * ((f32)(u32)T33_GAME->sq[sq[i]].price / (f32)div));
            if (s < best) {
                best = s;
                bsq = sq[i];
            }
        }
    }
    return bsq;
}

/* Flag k (0..2) of player j's SgBits (b4..b6): goal k of the player already taken. */
static inline int t33_used(int j, int k) {
    int f;
    if (k == 0) {
        f = SG_GAME->pl[j].f24.b4 != 0;
    } else if (k == 1) {
        f = SG_GAME->pl[j].f24.b5 != 0;
    } else {
        f = SG_GAME->pl[j].f24.b6 != 0;
    }
    return f;
}

/* the board AI's choice of a square: the best route score of the squares sq[] (func_00289F90),
   else a square of the player's own three, else the nearest one to an unused own square or
   to home. MATCH since batch 231 (study 232): in the own-square test sq[i] is a local defined
   first and the f11[k] byte is read through a volatile pointer - the original keeps sq[i] in
   the higher register (brief section 5, the pin of the other chain). */
//@ func_0033D680 0x33d680
int func_0033D680(int j) {
    int sq[0x50];
    int bi;
    int best;
    int k;
    int s;
    int bj;
    int c;
    int i;
    int n;
    int bd;

    n = func_00289F90(sq);
    best = 0;
    for (i = 0; i < n; i++) {
        func_00288B80();
        c = func_00288B30(j, sq[i]);
        if (c != 0) {
            s = 0;
            for (k = 0; k < c; k++) {
                if (T33_GAME->f30EA[(u32)k] == 0x50) {
                    break;
                }
                s += func_00288C90(T33_GAME->f30EA[(u32)k]);
            }
            if (best < s) {
                best = s;
                bi = i;
            }
        }
    }
    if (best > 0) {
        return sq[bi];
    }
    for (i = 0; i < n; i++) {
        for (k = 0; k < 3; k++) {
            if (!t33_used(j, k)) {
                int v = sq[i];
                if (v == *(volatile u8 *)&SG_GAME->pl[j].f11[k]) {
                    return sq[i];
                }
            }
        }
    }
    func_0033BFB0();
    bd = 0x50;
    for (k = 0; k < 3; k++) {
        if (!t33_used(j, k)) {
            func_0033C1F0(SG_GAME->pl[j].f11[k]);
            for (i = 0; i < n; i++) {
                if (D_005F2B30.n[sq[i]].dist < bd) {
                    bd = D_005F2B30.n[sq[i]].dist;
                    bj = i;
                }
            }
        }
    }
    if (bd < 0x50) {
        return sq[bj];
    }
    func_0033C1F0(t33_home(j));
    bd = 0x50;
    for (i = 0; i < n; i++) {
        if (D_005F2B30.n[sq[i]].dist < bd) {
            bd = D_005F2B30.n[sq[i]].dist;
            bj = i;
        }
    }
    return sq[bj];
}

static inline u32 t33_p3i(int x) {
    return (u32)x / 3;
}
#define T33_PR(k) (T33_GAME->sq[k].price)
#define T33_PC(k) t33_p3i(T33_PR(k))
#define T33_PA(k) ((u32)T33_PR(k) / 3)

/* The computer player's choice of the square to buy, or the nearest one when none qualifies */
//@ func_0033DA40 0x33da40
int func_0033DA40(int j) {
    int sq[0x50];
    int n;
    int k;
    int bi;
    int i;
    int best;
    int m;
    int sum;
    int t;
    int bj;
    int r;

    n = func_0028A060(j, sq);
    best = 0;
    for (i = 0; i < n; i++) {
        if (T33_PC(sq[i]) <= T33_GAME->pl[j].money * 30 / 100) {
            func_00288B80();
            k = func_00288B30(j, sq[i]);
            if (k != 0) {
                sum = 0;
                {
                    u32 s;
                    for (s = 0; (int)s < k; s++) {
                        if (T33_GAME->f30EA[(int)s] == 0x50) {
                            break;
                        }
                        sum += func_00288C90(T33_GAME->f30EA[(int)s]);
                    }
                }
                if (best < sum) {
                    best = sum;
                    bj = i;
                }
            }
        }
    }
    if (best > 0) {
        return sq[bj];
    }
    best = 99999;
    for (m = 0; m < 3; m++) {
        if (!t33_used(j, m)) {
            for (i = 0; i < n; i++) {
                if (T33_PC(sq[i]) < best) {
                    bi = i;
                    best = T33_PA(sq[i]);
                }
            }
        }
    }
    if (best < 99999 && best <= T33_GAME->pl[j].money * 60 / 100) {
        return sq[bi];
    }
    func_0033BFB0();
    best = 99999;
    for (k = 0; k < 3; k++) {
        if (!t33_used(j, k)) {
            func_0033C1F0(SG_GAME->pl[j].f11[k]);
            for (i = 0; i < n; i++) {
                if (((T33Ai *)&D_005F2B30)->n[sq[i]].dist < 7) {
                    if (T33_PC(sq[i]) <= T33_GAME->pl[j].money * 30 / 100) {
                        if ((int)((u32)(int)(u32)T33_PR(sq[i]) / 3) < best) {
                            bi = i;
                            best = T33_PA(sq[i]);
                        }
                    }
                }
            }
        }
    }
    if (best < 99999) {
        return sq[bi];
    }
    best = 99999;
    func_0033C1F0(t33_home(j));
    for (i = 0; i < n; i++) {
        if (((T33Ai *)&D_005F2B30)->n[sq[i]].dist < 7) {
            if (T33_PC(sq[i]) < best) {
                bi = i;
                best = T33_PA(sq[i]);
            }
        }
    }
    if (best < 99999) {
        return sq[bi];
    }
    for (i = 0; i < n - 1; i++) {
        bi = i;
        best = T33_PA(sq[i]);
        for (r = i; r < n; r++) {
            if (T33_PC(sq[r]) < best) {
                bi = r;
                best = T33_PA(sq[r]);
            }
        }
        t = *(volatile int *)&sq[i];
        sq[i] = sq[bi];
        sq[bi] = t;
    }
    best = 99999;
    for (i = 0; i < n; i++) {
        k = ((T33Ai *)&D_005F2B30)->n[sq[i]].dist;
        if (k < best) {
            best = k;
            bi = i;
        }
    }
    return sq[bi];
}

//@ func_0033E150 0x33e150
int func_0033E150(int j) {
    int sq[0x50];
    int k;
    int best;
    int bi;
    int n;
    int i;

    if (func_00289F90(NULL) > 0) {
        return func_0033D680(j);
    }
    n = func_0028A1F0(j, sq);
    func_0033BFB0();
    best = 0x50;
    for (k = 0; k < 3; k++) {
        if (!t33_used(j, k)) {
            func_0033C1F0(SG_GAME->pl[j].f11[k]);
            for (i = 0; i < n; i++) {
                if (D_005F2B30.n[sq[i]].dist < best) {
                    best = D_005F2B30.n[sq[i]].dist;
                    bi = i;
                }
            }
        }
    }
    if (best < 0x50) {
        return sq[bi];
    }
    return t33_home(j);
}

/* the scratchpad LCG (0x7000015C), as ps_rand in PartsSugo6.c */
static inline u32 t33_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

//@ func_0033E330 0x33e330
int func_0033E330(int j) {
    int ord[4];
    int p;

    switch (func_00289970(j, ord)) {
    case 0:
        p = (T33_HT->h[T33_GAME->pl[j].kind].lv + 1) * 2;
        break;
    case 1:
        p = (T33_HT->h[T33_GAME->pl[j].kind].lv + 4) * 18 / 10;
        break;
    case 2:
        p = (T33_HT->h[T33_GAME->pl[j].kind].lv + 7) * 16 / 10;
        break;
    case 3:
        p = (T33_HT->h[T33_GAME->pl[j].kind].lv + 10) * 14 / 10;
        break;
    }
    return t33_rand() % 100 < p;
}

//@ func_0033E530 0x33e530
int func_0033E530(int j) {
    int sq[0x50];
    int c;
    int bs;
    int i;
    int best;
    int n;

    n = func_0028A2D0(j, sq);
    if (n <= 0) {
        return 0x50;
    }
    best = 0;
    bs = 0x50;
    for (i = 0; i < n; i++) {
        func_00288B80();
        c = func_00288B30(j, sq[i]);
        if (c != 0) {
            if (best < c) {
                bs = sq[i];
                best = c;
            } else if (best == c) {
                if (bs == 0x50) {
                    bs = sq[i];
                    best = c;
                } else if (t33_rand() % 100 < 50) {
                    bs = sq[i];
                    best = c;
                }
            }
        }
    }
    if (bs < 0x50) {
        if ((u32)(T33_GAME->sq[bs].price * 2) / (u32)T33_GAME->pl[j].money <= best * 2 / 10) {
            return bs;
        }
    }
    return 0x50;
}

/* A yes / no roll of player j's computer on its square against player k (k >= 4: no
   player); 1 = yes. Against no one: the chara's f28 plus 10 per level under 5, in percent;
   against a player: 50 + 4 per step of the distance difference + the ratio of the two
   charas' strengths (f28 * tbl[level]) times 8 / 10 / 12 / 14 by the square's price, at most
   90 - and 1 when the roll is NOT under it. Matched by: the k >= 4 branch falling through to
   the one `return 0` at the end (with `return 0;` in the branch MWCC if-converts it to sltu),
   the threshold in p before the roll, the chara level through ((GameChara *)&D_004DEAB0)[kind],
   kind read before the table, `f32 x;` before `f32 d;`, and the clamp as a ternary. */
//@ func_0033E6E0 0x33E6E0
int func_0033E6E0(int j, int k) {
    int kind = T33_GAME->pl[j].kind;
    f32 tbl[5] = {6.0f, 5.5f, 5.0f, 4.5f, 4.0f};
    int a;
    int b;
    int kk;
    f32 x;
    f32 d;
    f32 y;
    f32 r;
    u32 p;

    if (k >= 4) {
        p = ((GameChara *)&D_004DEAB0)[kind].f28 + (5 - T33_HT->h[kind].lv) * 10;
        if (t33_rand() % 100 < p) {
            return 1;
        }
    } else {
        func_00288B80();
        a = func_00288B30(j, T33_GAME->pl[j].sq);
        func_00288B80();
        b = func_00288B30(k, T33_GAME->pl[j].sq);
        if (a <= 0) {
            a = 1;
        }
        if (b <= 0) {
            b = 1;
        }
        d = (f32)((b - 1) * 4) - (f32)((a - 1) * 4);
        kk = T33_GAME->pl[k].kind;
        x = (f32)(u32)((GameChara *)&D_004DEAB0)[kind].f28 * tbl[T33_HT->h[kind].lv];
        y = (f32)(u32)((GameChara *)&D_004DEAB0)[kk].f28 * tbl[T33_HT->h[kk].lv];
        if ((u32)T33_GAME->sq[T33_GAME->pl[j].sq].price < 400) {
            r = 8.0f * y / x;
        } else if ((u32)T33_GAME->sq[T33_GAME->pl[j].sq].price < 800) {
            r = 10.0f * y / x;
        } else if ((u32)T33_GAME->sq[T33_GAME->pl[j].sq].price < 1200) {
            r = 12.0f * y / x;
        } else {
            r = 14.0f * y / x;
        }
        p = 50.0f + d + r;
        p = (p < 90) ? p : 90;
        if (t33_rand() % 100 >= p) {
            return 1;
        }
    }
    return 0;
}

/* the square selections of the move's camera target: an int and a u32 square number (with two
   int ones MWCC merges the two selections), the board size passed in after the square (as a
   parameter before it, the two get each other's registers) */
static inline T33Cell *t33_cellb(int big, int sq) {
    if (big == 1) {
        return (T33Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T33Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
static inline T33Cell *t33_cellbu(int big, u32 sq) {
    if (big == 1) {
        return (T33Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T33Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
/* square n's board position (330 x, 0, 330 z, 1) */
static inline void t33_pos(QVec *p, int n, int big) {
    p->x = 330.0f * t33_cellb(big, n)->x;
    p->y = 0.0f;
    p->z = 330.0f * t33_cellbu(big, n)->z;
    p->w = 1.0f;
}

/* The computer's move, a step of tu_0027C110.c's event machine (func_00286D40; the human
   player's steps are its func_00285C70 / func_00285E50): 0 throw the dice (func_0027CBB0),
   1 plan the route (func_0033CBE0), 2 walk it one square per 10 frames - when the planned
   square is reached with steps left, plan the next leg from there; 3 the square's event.
   Matched by: the counters as members of the unit's block (D_005F2B30.f114 / f115: the load of
   pl[j].next stays after the store), the camera target copied with vu0CopyVector (the copy's
   asm makes the later accesses recompute their addresses), the pointer q declared first and
   the position through t33_pos (the saved registers s2 / s1 / s0 = q / j / s). */
//@ func_0033EB00 0x33EB00
int func_0033EB00(void) {
    u8 *q;
    int j = D_005C127A.ord[D_005C127A.turn];
    int s;
    QVec v;

    switch (D_005BE134[0]) {
    case 0:
        if (func_0027CBB0(T33_GAME->pl[j].sq, 1)) {
            D_005BE12A[0] = func_002E6F10(0);
            if (D_005C5C30.a[1]->f1D4) {
                D_005BE12A[0] += (u8)func_002E6F10(1);
            }
            D_005F2B30.f114 = 0;
            D_005F2B30.f115 = 0;
            D_005BE128[0] = 30;
            D_005BE134[0]++;
        }
        break;
    case 1:
        func_0033CBE0(j, T33_GAME->pl[j].sq, T33_GAME->pl[j].last, D_005BE12A[0]);
        D_005BE128[0] = 60;
        D_005BE134[0]++;
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C5C30.a[0]->f1D4 = 0;
                D_005C5C30.a[1]->f1D4 = 0;
                D_005F2B30.f114++;
                s = func_0033C2D0(D_005F2B30.pl[j].next, D_005F2B30.f114);
                if (s >= 0x50) {
                    s = func_0033C250(D_005F2B30.f114);
                }
                func_00244890(3, 0, 0x2CDC, 0x2CDC, 0x1000);
                if (s < 0x50) {
                    D_005C1570[0] = s;
                }
                q = &T33_GAME->pl[j].sq;
                T33_GAME->pl[j].last = *q;
                *q = s;
                func_002890D0(s, j, 1);
                t33_pos(&v, *q, D_005C127A.size);
                vu0CopyVector(&D_005C1550, &v);
                D_005BE128[0] = 10;
                if (T33_GAME->pl[j].sq == ((T33Ai *)&D_005F2B30)->pl[j].next) {
                    if (T33_GAME->pl[j].sq == t33_home(j) && SG_GAME->pl[j].f24.b4 && SG_GAME->pl[j].f24.b5
                        && SG_GAME->pl[j].f24.b6) {
                        D_005BE134[0]++;
                    } else if ((u8)(D_005F2B30.f114 + D_005F2B30.f115) < D_005BE12A[0]) {
                        D_005F2B30.f115 += D_005F2B30.f114;
                        D_005F2B30.f114 = 0;
                        func_0033CBE0(j, T33_GAME->pl[j].sq, ((T33Ai *)&D_005F2B30)->n[T33_GAME->pl[j].sq].prev,
                                      D_005BE12A[0] - (D_005F2B30.f114 + D_005F2B30.f115));
                    } else {
                        D_005BE134[0]++;
                    }
                }
            }
        }
        break;
    }
    if (D_005BE134[0] >= 3) {
        D_005BE12E[0] = func_00280D60(T33_GAME->pl[j].sq, j);
        D_005BE130[0] = 0;
        return D_005BE12E[0] == 9 ? 8 : 7;
    }
    return 2;
}
