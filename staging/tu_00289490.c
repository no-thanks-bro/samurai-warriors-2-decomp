/* tu_00289490: written from scratch as a staging file (batch 228). The file map's row
   0x289490-0x289F90 (13 functions); no data of its own (the file map gives the row no
   .rodata / .data / .bss row). Boundary: docs/notes/batch228.md, "Unit boundary".

   Board-game (sugoroku) queries on the game block D_005BE140 (sugoroku.h; its owner is the
   asm row tu_0028AFD0): the squares a player owns (count, price sum, the list of an area),
   the rank order of the players by money (func_00289970, sugoroku.h), the squares a side
   piece may be moved to (func_00289E20, with the path search of tu_0033BE60.c) and the
   move of a side piece (func_00289490). Callers: tu_0027C110.c, tu_00327170.c,
   tu_00329680.c, tu_0033BE60.c, PartsSugo6.c.

   Data used (all extern, other units'):
     .bss    0x5BE140            the board-game block (players from 0x2E48, squares from
                                 0x2F08, 6 bytes each)
     .bss    0x5C127A            the turn block (ord[4], turn, size; tu_0027C110.c T27Turn)
     .bss    0x5F2B30            tu_0033BE60.c's search block (T33Ai: the distances n[sq])
     .bss    0x4DEAB0            the game state (types.h GameState)
     .rodata 0x38C9F0            the square tables (types.h D_0038C9F0) */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* D_004DEAB0 / GameState, D_0038C9F0 */
#include "sugoroku.h"       /* D_005BE140, SgBits, func_00289970 */

/* ---- types ---- */

/* a player record of the board-game block seen from 0x2E48 (tu_0027C110.c's T27Pl,
   tu_00329680.c's T329Pl; sugoroku.h's SgPl starts at 0x2E50) */
typedef struct {
    int money;          /* 0x2E48 + 0x30 * j */
    u8 pad04[0x15 - 0x04];
    u8 kind;            /* 0x2E5D: = SgPl.fD, the player kind (row of the home table) */
    u8 f16;
    u8 sq;              /* 0x2E5F: = SgPl.fF, board square */
    u8 last;            /* 0x2E60 */
    u8 side[3];         /* 0x2E61: = SgPl.f11, the squares of the three side pieces */
    u8 f1C;             /* 0x2E64: = SgPl.f14 */
    u8 pad1D[0x2C - 0x1D];
    SgBits f2C;         /* 0x2E74: = SgPl.f24; b4..b6 = side piece 0..2 placed */
    u8 pad2D[3];
} T289Pl;

/* a board square, 6 bytes at 0x2F08 (tu_0027C110.c's T27Sq) */
typedef struct {
    s16 price;          /* 0x2F08 + 6 * i */
    u8 owner;           /* 0x2F0A: player, 4 = nobody */
    u8 pad3;
    SgBits f4;          /* 0x2F0C: b1 = a side piece stands here, b2 = blocked */
    u8 pad5;
} T289Sq;

typedef struct {
    u8 pad[0x2E48];
    T289Pl pl[4];       /* 0x2E48 */
    T289Sq sq[0x50];    /* 0x2F08 */
} T289Game;
#define T289_GAME ((T289Game *)D_005BE140)

/* the turn block at .bss 0x5C127A (tu_0027C110.c's T27Turn) */
typedef struct {
    u8 ord[4];          /* 0x00 D_005C127A: player of turn slot k */
    u8 turn;            /* 0x04 D_005C127E */
    u8 size;            /* 0x05 D_005C127F: 1 = big board (0x50 squares, else 0x39) */
    u8 pad06[0x10];
} T289Turn;

/* a square of the board tables in D_0038C9F0: 14 bytes, the big board's from 0, the small
   board's from 0x460 (tu_0027C110.c's T27Cell) */
typedef struct {
    s16 x;              /* 0x0 */
    s16 z;              /* 0x2 */
    u8 pad4[2];
    u8 kind;            /* 0x6 square kind */
    u8 pad7[5];
    u8 area;            /* 0xC */
    u8 padD;
} T289Cell;

/* the home squares in D_0038C9F0: 3 bytes per player kind at 0x77E (through the cast view
   the 0x77E stays in the load's displacement) */
typedef struct {
    u8 big;
    u8 small;
    u8 lv;
} T289Home;
typedef struct {
    u8 pad[0x77E];
    T289Home h[1];      /* 0x77E */
} T289HomeTbl;
#define T289_HT ((T289HomeTbl *)D_0038C9F0)

/* tu_0033BE60.c's search block (T33Ai): only the nodes */
typedef struct {
    u8 prev;
    u8 dist;            /* distance from the start of the search */
    u8 done;
} T289Node;
typedef struct {
    u8 pad00[0x18];
    T289Node n[0x50];   /* 0x018 */
    u8 pad108[0x120 - 0x108];
} T289Ai;

/* ---- data (all extern) ---- */

extern T289Turn D_005C127A;
extern T289Ai D_005F2B30;

/* ---- functions of other units ---- */

void func_0033C1F0(int s);          /* tu_0033BE60.c: the path search from square s */

/* ---- this unit ---- */

void func_00289490(int j, int k);
int func_00289630(int j);
int func_002896A0(int j);
int func_00289700(int j);
int func_00289780(int j);
int func_002897C0(int j);
int func_002898A0(int j);
int func_00289AF0(int j, int *sq, int a2);
u32 func_00289BE0(int *sq);
int func_00289C90(int j, u8 area, int *sq);
int func_00289D50(int j, u8 area, int *sq);
static int func_00289E20(int j, int *sq);

/* the board's square count (the enum target keeps the select as branches with padded
   labels, ModelSugo6.c's sg_sq_count) */
typedef enum { T289_SQ_SMALL = 0x39, T289_SQ_BIG = 0x50 } T289SqN;
static inline int t289_count(void) {
    T289SqN n;
    if (D_005C127A.size == 1) {
        n = T289_SQ_BIG;
    } else {
        n = T289_SQ_SMALL;
    }
    return n;
}

/* the cell of square sq on the current board */
static inline T289Cell *t289_cell(int sq) {
    if (D_005C127A.size == 1) {
        return (T289Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T289Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}

/* player j's home square on the current board (an enum target, as t289_count: inside a
   loop the select stays branches with padded labels) */
typedef enum { T289_H0 } T289H;
static inline int t289_home(int j) {
    T289H h;
    if (D_005C127A.size == 1) {
        h = T289_HT->h[T289_GAME->pl[j].kind].big;
    } else {
        h = T289_HT->h[T289_GAME->pl[j].kind].small;
    }
    return h;
}

/* scratchpad LCG (0x7000015C) and a roll below n (0 when n is 0) */
static inline u32 t289_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}
static inline u32 t289_roll(u32 n) {
    if (n != 0) {
        return t289_rand() % n;
    }
    return 0;
}

//@ func_00289490 0x289490
void func_00289490(int j, int k) {
    int sq[0x50];
    u8 *p = &((u8 *)&T289_GAME->pl[j])[k + 0x19];
    int s = *p;
    int n;
    if (s < 0x50) {
        T289_GAME->sq[s].f4.b1 = 0;
    }
    n = func_00289E20(j, sq);
    s = sq[t289_roll(n)];
    *p = s;
    T289_GAME->sq[s].f4.b1 = 1;
    if (k == 0) {
        T289_GAME->pl[j].f2C.b4 = 0;
    } else if (k == 1) {
        T289_GAME->pl[j].f2C.b5 = 0;
    } else if (k == 2) {
        T289_GAME->pl[j].f2C.b6 = 0;
    }
}

//@ func_00289630 0x289630
int func_00289630(int j) {
    int n = 0;
    int i;
    for (i = 0; t289_count() > i; i++) {
        if (j == T289_GAME->sq[i].owner) {
            n++;
        }
    }
    return n;
}

//@ func_002896A0 0x2896A0
int func_002896A0(int j) {
    return (((GameState *)&D_004DEAB0)->chara[T289_GAME->pl[j].kind].f28 + 1) * 50 + 750;
}

//@ func_00289700 0x289700
int func_00289700(int j) {
    int n = 0;
    int i;
    for (i = 0; t289_count() > i; i++) {
        if (j == T289_GAME->sq[i].owner) {
            n += T289_GAME->sq[i].price;
        }
    }
    return n;
}

//@ func_00289780 0x289780
int func_00289780(int j) {
    return func_00289700(j) * 4 / 10;
}

//@ func_002897C0 0x2897C0
int func_002897C0(int j) {
    int n = 0;
    int i;
    for (i = 0; t289_count() > i; i++) {
        if (i != t289_home(j) && j == T289_GAME->sq[i].owner) {
            n += T289_GAME->sq[i].price;
        }
    }
    return n;
}

//@ func_002898A0 0x2898A0
int func_002898A0(int j) {
    int n = 0;
    int i;
    for (i = 0; t289_count() > i; i++) {
        if (i != t289_home(j) && j == T289_GAME->sq[i].owner) {
            n++;
        }
    }
    return n;
}

//@ func_00289970 0x289970
int func_00289970(int j, int *ord) {
    int m[4];
    int i;
    int k;
    int v;   /* declared before b: b gets the lower register (batch 96) */
    int b;
    int t;
    m[0] = T289_GAME->pl[D_005C127A.ord[0]].money;
    ord[0] = D_005C127A.ord[0];
    m[1] = T289_GAME->pl[D_005C127A.ord[1]].money;
    ord[1] = D_005C127A.ord[1];
    m[2] = T289_GAME->pl[D_005C127A.ord[2]].money;
    ord[2] = D_005C127A.ord[2];
    m[3] = T289_GAME->pl[D_005C127A.ord[3]].money;
    ord[3] = D_005C127A.ord[3];
    for (i = 0; i < 3; i++) {
        b = i;
        v = m[i];
        for (k = i + 1; k < 4; k++) {
            if (v < m[k]) {
                v = m[k];
                b = k;
            }
        }
        if (b != i) {
            t = m[b];
            m[b] = m[i];
            m[i] = t;
            t = ord[b];
            ord[b] = ord[i];
            ord[i] = t;
        }
    }
    if (j >= 4) {
        return 4;
    }
    for (i = 0; i < 4; i++) {
        if (j == ord[i]) {
            break;
        }
    }
    return i;
}

//@ func_00289AF0 0x289AF0
int func_00289AF0(int j, int *sq, int a2) {
    int n = 0;
    int i;
    for (i = 0; t289_count() > i; i++) {
        if (j == T289_GAME->sq[i].owner) {
            if (a2 == 0 && i == t289_home(j)) {
                continue;
            }
            if (sq != NULL) {
                sq[n] = i;
            }
            n++;
        }
    }
    return n;
}

//@ func_00289BE0 0x289BE0
u32 func_00289BE0(int *sq) {
    u32 n = 0;
    int i;
    T289Cell *c;
    for (i = 0; t289_count() > i; i++) {
        c = t289_cell(i);
        if (c->kind == 1 || c->kind == 2) {
            if (sq != NULL) {
                sq[n] = i;
            }
            n++;
        }
    }
    return n;
}

//@ func_00289C90 0x289C90
int func_00289C90(int j, u8 area, int *sq) {
    int n = 0;
    int i;
    for (i = 0; t289_count() > i; i++) {
        if (area == t289_cell(i)->area && j == T289_GAME->sq[i].owner) {
            if (sq != NULL) {
                sq[n] = i;
            }
            n++;
        }
    }
    return n;
}

//@ func_00289D50 0x289D50
int func_00289D50(int j, u8 area, int *sq) {
    int n = 0;
    int i;
    int o;
    for (i = 0; t289_count() > i; i++) {
        if (area == t289_cell(i)->area) {
            o = T289_GAME->sq[i].owner;
            if (o < 4 && j != o) {
                if (sq != NULL) {
                    sq[n] = i;
                }
                n++;
            }
        }
    }
    return n;
}

//@ func_00289E20 0x289e20
static int func_00289E20(int j, int *sq) {
    int n;
    int i;
    T289Node *nd;
    func_0033C1F0(t289_home(j));
    n = 0;
    for (i = 0; t289_count() > i; i++) {
        nd = &D_005F2B30.n[i];
        if (!T289_GAME->sq[i].f4.b2 && !T289_GAME->sq[i].f4.b1 && i != T289_GAME->pl[j].sq &&
            nd->dist >= 10) {
            if (sq != NULL) {
                sq[n] = i;
            }
            n++;
        }
    }
    return n;
}
