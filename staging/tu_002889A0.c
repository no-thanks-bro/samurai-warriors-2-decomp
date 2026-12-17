/* tu_002889A0: written from scratch as a staging file (batch 228). The file map's row
   0x2889A0-0x288B80 (3 functions); no data of its own. Boundary: docs/notes/batch228.md,
   "Unit boundary".

   The path search of the board game (sugoroku): from square sq, the squares of player j that
   can be reached through the board links, each marked visited (bit 0 of the square's flag
   byte) and written into the path bytes of the game block (0x30EA). func_00288B30 is the entry
   (callers: tu_0027C110.c, tu_00289F90, tu_0033BE60.c); func_00288B80 (tu_00288B80) clears the
   marks first.

   Data used (all extern, other units'):
     .bss    0x5BE140   the board-game block (sugoroku.h; squares from 0x2F08, the path at
                        0x30EA)
     .bss    0x5C127A   the turn block (tu_0027C110.c; the board size at +5)
     .rodata 0x38C9F0   the square tables (types.h) */

#include "common.h"
#include "types.h"          /* D_0038C9F0 */
#include "sugoroku.h"       /* D_005BE140, SgBits */

/* a board square, 6 bytes at 0x2F08 (tu_0027C110.c's T27Sq) */
typedef struct {
    s16 price;          /* 0x2F08 + 6 * i */
    u8 owner;           /* 0x2F0A: player, 4 = nobody */
    u8 lv;              /* 0x2F0B */
    SgBits f4;          /* 0x2F0C: b0 = visited by the path search */
    u8 pad5;
} T288Sq;

typedef struct {
    u8 pad[0x2F08];
    T288Sq sq[0x50];    /* 0x2F08 */
    u8 pad30E8[0x30EA - 0x30E8];
    u8 path[0x50];      /* 0x30EA: the squares of the search, in order */
} T288Game;
#define T288_GAME ((T288Game *)D_005BE140)

/* a square of the board tables in D_0038C9F0: 14 bytes, the big board's from 0, the small
   board's from 0x460 (tu_0027C110.c's T27Cell) */
typedef struct {
    u8 pad0[7];
    u8 link[3];         /* 0x7 the next squares (0xFF = none) */
    u8 padA[4];
} T288Cell;

/* the turn block at .bss 0x5C127A (tu_0027C110.c's T27Turn) */
typedef struct {
    u8 ord[4];          /* 0x00 */
    u8 turn;            /* 0x04 */
    u8 size;            /* 0x05 D_005C127F: 1 = big board (0x50 squares, else 0x39) */
    u8 pad06[0x16 - 0x06];          /* (a struct of 8 bytes or less would be gp-addressed) */
} T288Turn;
extern T288Turn D_005C127A;

int func_002889A0(int j, int sq, int *out);
int func_00288A70(int j, int sq, int depth);
int func_00288B30(int j, int sq);

/* the cell of square sq on the current board */
static inline T288Cell *t288_cell(int sq) {
    if (D_005C127A.size == 1) {
        return (T288Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T288Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}

//@ func_002889A0 0x2889A0
int func_002889A0(int j, int sq, int *out) {
    int n = 0;
    int k;
    int v;
    for (k = 0; k < 3; k++) {
        v = t288_cell(sq)->link[k];
        if (v != 0xFF && j == T288_GAME->sq[v].owner && !T288_GAME->sq[v].f4.b0) {
            *out = v;
            n++;
            out++;
            T288_GAME->sq[v].f4.b0 = 1;
        }
    }
    return n;
}

//@ func_00288A70 0x288a70
int func_00288A70(int j, int sq, int depth) {
    int next[3];
    int n;
    int r;
    int i;
    n = func_002889A0(j, sq, next);
    if (n == 0) {
        return 0;
    }
    r = 0;
    for (i = 0; i < n; i++) {
        T288_GAME->path[(u32)(depth + r)] = next[i]; /* (u32): guide section 6 (B) */
        r++;
        r += func_00288A70(j, next[i], depth + r);
    }
    return r;
}

//@ func_00288B30 0x288B30
int func_00288B30(int j, int sq) {
    T288_GAME->sq[sq].f4.b0 = 1;
    return func_00288A70(j, sq, 0);
}
