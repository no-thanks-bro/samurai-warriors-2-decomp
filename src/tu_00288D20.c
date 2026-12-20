/* tu_00288D20: written from scratch as a staging file (batch 228). The file map's row
   0x288D20-0x2890D0 (3 functions); no data of its own (0.2f is built with lui / ori).
   Boundary: docs/notes/batch228.md, "Unit boundary".

   The level of a board square (sugoroku): func_00288DB0 raises square sq's level by one (to
   6 at most) and its price by 0.4 of the price (func_00288C90, tu_00288B80), func_00288F40
   lowers it by one (down to 1) and the price by 0.2 of the price (func_00288D20); outside
   player j's home square the square's model is moved to its new place (ModelSugo6.c), then
   an effect and a sound. Callers: tu_0027C110.c func_00280520 / func_00280960.

   Data used (all extern, other units'):
     .bss    0x5BE140   the board-game block (sugoroku.h; players from 0x2E48, squares from
                        0x2F08)
     .bss    0x5C127A   the turn block (tu_0027C110.c; the board size at +5), read here as
                        D_005BE140 + 0x313A (T28D_TURN, batch 284)
     .rodata 0x38C9F0   the square tables (types.h; the home squares at 0x77E) */

#include "common.h"
#include "types.h"          /* D_0038C9F0, QVec */
#include "sugoroku.h"       /* D_005BE140 */
#include "SeManager.h"      /* func_00244890 */

/* a player record of the board-game block seen from 0x2E48 (tu_0027C110.c's T27Pl) */
typedef struct {
    u8 pad00[0x15];
    u8 kind;            /* 0x2E5D: the player kind (row of the home table) */
    u8 pad16[0x30 - 0x16];
} T28DPl;

/* a board square, 6 bytes at 0x2F08 (tu_0027C110.c's T27Sq) */
typedef struct {
    s16 price;          /* 0x2F08 + 6 * i */
    u8 owner;           /* 0x2F0A: player, 4 = nobody */
    u8 lv;              /* 0x2F0B: the level, 1..6 */
    u8 f4;
    u8 pad5;
} T28DSq;

typedef struct {
    u8 pad[0x2E48];
    T28DPl pl[4];       /* 0x2E48 */
    T28DSq sq[0x50];    /* 0x2F08 */
} T28DGame;
#define T28D_GAME ((T28DGame *)D_005BE140)

/* the home squares in D_0038C9F0: 3 bytes per player kind at 0x77E */
typedef struct {
    u8 big;
    u8 small;
    u8 lv;
} T28DHome;
typedef struct {
    u8 pad[0x77E];
    T28DHome h[1];      /* 0x77E */
} T28DHomeTbl;
#define T28D_HT ((T28DHomeTbl *)D_0038C9F0)

/* the turn block at .bss 0x5C127A (tu_0027C110.c's T27Turn) */
typedef struct {
    u8 ord[4];          /* 0x00 */
    u8 turn;            /* 0x04 */
    u8 size;            /* 0x05 D_005C127F: 1 = big board (0x50 squares, else 0x39) */
    u8 pad06[0x16 - 0x06];          /* (a struct of 8 bytes or less would be gp-addressed) */
} T28DTurn;
/* read through the board block (D_005BE140 + 0x313A), not as its own symbol D_005C127A:
   then the price store into the block may alias the size byte, and the size's lui stays
   after the `sh` as in the original (batch 284; as D_005C127A.size: 99.0%) */
#define T28D_TURN ((T28DTurn *)(D_005BE140 + 0x313A))

void func_002E72F0(int i, int *t0, int *t1);        /* ModelSugo6.c */
void func_002E7A60(int i, int t0, int t1);          /* ModelSugo6.c */
void func_002E7B50(int i, int id, QVec *ofs);       /* ModelSugo6.c */

int func_00288D20(int sq);
int func_00288DB0(int sq, int j);
int func_00288F40(int sq, int j);

/* player j's home square on the current board (an enum local: the select keeps its
   branches, tu_00289490's t289_home) */
typedef enum { T28D_H0 } T28DH;
static inline int t28d_home(int j) {
    T28DH h;
    if (T28D_TURN->size == 1) {
        h = T28D_HT->h[T28D_GAME->pl[j].kind].big;
    } else {
        h = T28D_HT->h[T28D_GAME->pl[j].kind].small;
    }
    return h;
}

//@ func_00288D20 0x288D20
int func_00288D20(int sq) {
    if (T28D_GAME->sq[sq].lv == 1) {
        return 0;
    }
    return 0.2f * (u32)T28D_GAME->sq[sq].price;
}

/* func_00288DB0 (0x190): raises the level: + 0.4 of the price. Matched by batch 284 (study) once the board size is
   read through the board block (T28D_TURN); before: 99.0%, the size's lui before the
   price's sh. What made it: no square pointer (each access through T28D_GAME->sq[sq]),
   the price read into an int local before the call, v declared first. */
//@ func_00288DB0 0x288db0
int func_00288DB0(int sq, int j) {
    int v;
    int t0;
    int t1;
    if (T28D_GAME->sq[sq].lv >= 6U) {
        func_002E7B50(sq, 0xAA, 0);
        func_00244890(6, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 0;
    }
    v = T28D_GAME->sq[sq].price;
    T28D_GAME->sq[sq].price = v + func_00288C90(sq);
    if (sq != t28d_home(j)) {
        T28D_GAME->sq[sq].lv++;
        func_002E72F0(sq, &t0, &t1);
        func_002E7A60(sq, t0, t1);
    }
    func_002E7B50(sq, 0xAA, 0);
    func_00244890(6, 0, 0x2CDC, 0x2CDC, 0x1000);
    return 1;
}

/* func_00288F40 (0x190): lowers the level: - 0.2 of the price. Matched by batch 284 (study) once the board size is
   read through the board block (T28D_TURN); before: 99.0%, the size's lui before the
   price's sh. What made it: no square pointer (each access through T28D_GAME->sq[sq]),
   the price read into an int local before the call, v declared first. */
//@ func_00288F40 0x288f40
int func_00288F40(int sq, int j) {
    int v;
    int t0;
    int t1;
    if (T28D_GAME->sq[sq].lv == 1) {
        func_002E7B50(sq, 0xB9, 0);
        func_00244890(0x231, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 0;
    }
    v = T28D_GAME->sq[sq].price;
    T28D_GAME->sq[sq].price = v - func_00288D20(sq);
    if (sq != t28d_home(j)) {
        T28D_GAME->sq[sq].lv--;
        func_002E72F0(sq, &t0, &t1);
        func_002E7A60(sq, t0, t1);
    }
    func_002E7B50(sq, 0xB9, 0);
    func_00244890(0x231, 0, 0x2CDC, 0x2CDC, 0x1000);
    return 1;
}
