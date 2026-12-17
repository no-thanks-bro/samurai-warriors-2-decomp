/* tu_002890D0: written from scratch as a staging file (batch 228). The file map's row
   0x2890D0-0x289490 (4 functions); no data of its own. Boundary: docs/notes/batch228.md,
   "Unit boundary".

   Board-game (sugoroku) helpers: func_002890D0 takes the side piece of player j standing on
   square sq (goal k of the player, its bit in the player's flags), func_00289350 gives square
   sq to player j (or to nobody, j = 4) and moves its model, func_00289270 raises a player's
   icon count to the count of its chara's level (func_002892D0: 3 / 4 / 5). Callers:
   tu_0027C110.c, tu_00329680.c, tu_0033BE60.c, tu_00337D30 (asm).

   Data used (all extern, other units'):
     .bss    0x5BE140   the board-game block (sugoroku.h; players from 0x2E48, squares from
                        0x2F08)
     .bss    0x4DEAB0   the game state (types.h; the chara levels) */

#include "common.h"
#include "types.h"          /* GameState, D_004DEAB0, QVec */
#include "sugoroku.h"       /* D_005BE140, SgBits */
#include "SeManager.h"      /* func_00244890 */

/* a player record of the board-game block seen from 0x2E48 (tu_0027C110.c's T27Pl) */
typedef struct {
    u8 pad00[0x15];
    u8 kind;            /* 0x2E5D: the player kind (row of the home table, the chara) */
    u8 pad16[0x19 - 0x16];
    u8 side[3];         /* 0x2E61: squares of the three side pieces (= SgPl.f11) */
    u8 pad1C;
    u8 icons;           /* 0x2E65: count of icons (= SgPl.f15) */
    u8 pad1E[0x2B - 0x1E];
    u8 colour;          /* 0x2E73: piece colour (= SgPl.f23) */
    SgBits f2C;         /* 0x2E74: b4..b6 = goal 0..2 taken (= SgPl.f24) */
    u8 pad2D[3];
} T289DPl;

/* a board square, 6 bytes at 0x2F08 (tu_0027C110.c's T27Sq) */
typedef struct {
    s16 price;          /* 0x2F08 + 6 * i */
    u8 owner;           /* 0x2F0A: player, 4 = nobody */
    u8 lv;              /* 0x2F0B: the level, 1..6 (0 = nobody's) */
    u8 f4;
    u8 pad5;
} T289DSq;

typedef struct {
    u8 pad[0x2E48];
    T289DPl pl[4];      /* 0x2E48 */
    T289DSq sq[0x50];   /* 0x2F08 */
} T289DGame;
#define T289D_GAME ((T289DGame *)D_005BE140)

void func_00288060(int k, int on);                  /* tu_0027C110.c */
void func_002E72F0(int i, int *t0, int *t1);        /* ModelSugo6.c */
void func_002E7A60(int i, int t0, int t1);          /* ModelSugo6.c */
void func_002E7AF0(int i, int c);                   /* ModelSugo6.c */
void func_002E7B50(int i, int id, QVec *ofs);       /* ModelSugo6.c */
void func_002E83A0(int a, int b, int id, QVec *ofs);    /* ModelSugo6.c */

int func_002890D0(int sq, int j, int snd);
void func_00289270(int j);
int func_002892D0(int j);
void func_00289350(int sq, int j, int a2);

/* goal k (0..2) of player j already taken (tu_00329680.c's t329_used) */
static inline int t289d_used(int j, int k) {
    int f;
    if (k == 0) {
        f = T289D_GAME->pl[j].f2C.b4 != 0;
    } else if (k == 1) {
        f = T289D_GAME->pl[j].f2C.b5 != 0;
    } else {
        f = T289D_GAME->pl[j].f2C.b6 != 0;
    }
    return f;
}

/* set goal k (0..2) of player j (tu_00329680.c's t329_set) */
static inline void t289d_set(int j, int k, int on) {
    if (k == 0) {
        T289D_GAME->pl[j].f2C.b4 = on;
    } else if (k == 1) {
        T289D_GAME->pl[j].f2C.b5 = on;
    } else if (k == 2) {
        T289D_GAME->pl[j].f2C.b6 = on;
    }
}

/* the colour of player j's pieces, 4 for nobody */
static inline int t289d_colour(int j) {
    if (j >= 4) {
        return 4;
    }
    return T289D_GAME->pl[j].colour;
}

//@ func_002890D0 0x2890D0
int func_002890D0(int sq, int j, int snd) {
    int k;
    for (k = 0; k < 3; k++) {
        if (sq == T289D_GAME->pl[j].side[k] && !t289d_used(j, k)) {
            func_00288060(5, 1);
            func_002E83A0(j, k, 0x32, 0);
            if (snd) {
                func_00244890(9, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            t289d_set(j, k, 1);
            return 1;
        }
    }
    return 0;
}

//@ func_00289270 0x289270
void func_00289270(int j) {
    u32 n = func_002892D0(j);
    if (T289D_GAME->pl[j].icons < n) {
        T289D_GAME->pl[j].icons = n;
    }
}

//@ func_002892D0 0x2892D0
int func_002892D0(int j) {
    int lv = ((GameState *)&D_004DEAB0)->chara[T289D_GAME->pl[j].kind].f28;
    if (lv < 3) {
        return 3;
    }
    if (lv < 5) {
        return 4;
    }
    return 5;
}

//@ func_00289350 0x289350
void func_00289350(int sq, int j, int a2) {
    int t0;
    int t1;
    if (j < 4) {
        T289D_GAME->sq[sq].owner = j;
        T289D_GAME->sq[sq].lv = 1;
        func_002E7AF0(sq, t289d_colour(j));
    } else {
        T289D_GAME->sq[sq].owner = 4;
        T289D_GAME->sq[sq].lv = 0;
        func_002E7AF0(sq, 4);
    }
    if (a2) {
        func_002E7B50(sq, 0xAA, 0);
        func_00244890(6, 0, 0x2CDC, 0x2CDC, 0x1000);
    } else {
        func_002E7B50(sq, 0xB9, 0);
        func_00244890(0x231, 0, 0x2CDC, 0x2CDC, 0x1000);
    }
    func_002E72F0(sq, &t0, &t1);
    func_002E7A60(sq, t0, t1);
}
