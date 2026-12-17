/* tu_00288B80: written from scratch as a staging file (batch 228). The file map's row
   0x288B80-0x288D20 (2 functions); no data of its own (0.4f is built with lui / ori).
   Boundary: docs/notes/batch228.md, "Unit boundary".

   Two helpers of the board game (sugoroku): func_00288B80 clears the marks and the path of
   the path search (tu_002889A0) before a search (callers: tu_0027C110.c, tu_00289F90,
   tu_00329680.c, tu_0033BE60.c); func_00288C90 is the price a square fetches (0.4 of its
   price; 0 from level 6 on) (callers: tu_00288D20, tu_0033BE60.c).

   Data used (all extern, other units'):
     .bss    0x5BE140   the board-game block (sugoroku.h; squares from 0x2F08, the path at
                        0x30EA) */

#include "common.h"
#include "sugoroku.h"       /* D_005BE140, SgBits */

/* a board square, 6 bytes at 0x2F08 (tu_0027C110.c's T27Sq) */
typedef struct {
    s16 price;          /* 0x2F08 + 6 * i */
    u8 owner;           /* 0x2F0A: player, 4 = nobody */
    u8 lv;              /* 0x2F0B */
    SgBits f4;          /* 0x2F0C: b0 = visited by the path search */
    u8 pad5;
} T28BSq;

typedef struct {
    u8 pad[0x2F08];
    T28BSq sq[0x50];    /* 0x2F08 */
    u8 pad30E8[0x30EA - 0x30E8];
    u8 path[0x50];      /* 0x30EA: the squares of the search, in order */
} T28BGame;
#define T28B_GAME ((T28BGame *)D_005BE140)

void func_00288B80(void);
int func_00288C90(int sq);

//@ func_00288B80 0x288b80
void func_00288B80(void) {
    int i;
    for (i = 0; i < 0x50; i++) {
        T28B_GAME->sq[i].f4.b0 = 0;
        T28B_GAME->path[(u32)i] = 0x50;
    }
}

//@ func_00288C90 0x288c90
int func_00288C90(int sq) {
    if (T28B_GAME->sq[sq].lv >= 6U) {
        return 0;
    }
    return 0.4f * (u32)T28B_GAME->sq[sq].price;
}
