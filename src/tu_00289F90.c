/* tu_00289F90: written from scratch as a staging file (batch 228). The file map's row
   0x289F90-0x28AFD0 (16 functions); data: .rodata 0x38C9A0-0x38C9F0 (the jump tables of
   func_0028A490 / func_0028A5F0, from C; the file map's row runs to 0x38C9FE, but
   0x38C9F0 is the square table D_0038C9F0 of the next rows). Boundary:
   docs/notes/batch228.md, "Unit boundary".

   Board-game (sugoroku) rules on the game block D_005BE140 (sugoroku.h; its owner is
   tu_0028AFD0.c): the squares free to buy or to take, the step test between two
   squares, the money goal (func_0028AD50, sugoroku.h) and the end test, the turn change,
   the three chance tests of the special events (func_0028A960 / 0x28AAB0 / 0x28AC00), and
   two battle set-up helpers on the game state (func_0028A490: the item buff of a player at
   the battle start; func_0028A5F0: the battle's win flag D_004E2FD9). Callers:
   tu_0027C110.c, tu_00329680.c, tu_0033BE60.c, PartsSugo6.c, StateBattle.c, tu_00337D30.

   Data used (all extern, other units'):
     .bss    0x5BE140            the board-game block (players from 0x2E48, squares from
                                 0x2F08, 6 bytes each, the turn order at 0x313A)
     .bss    0x5C127A            the turn block (tu_0027C110.c T27Turn)
     .bss    0x4DEAB0, 0x4E5BE0  the game state, the unit block (types.h)
     .bss    0x4E2DC8 ...        battle words of the game state (types.h / below)
     .rodata 0x38C9F0            the square tables (types.h D_0038C9F0) */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* D_004DEAB0, D_004E5BE0, D_004E2DC8, D_004E2F80, D_0038C9F0 */
#include "sugoroku.h"       /* D_005BE140, SgBits, func_00289970, func_0028AD50 */

/* ---- types ---- */

/* a player record of the board-game block seen from 0x2E48 (tu_0027C110.c's T27Pl,
   tu_00329680.c's T329Pl; sugoroku.h's SgPl starts at 0x2E50) */
typedef struct {
    int money;          /* 0x2E48 + 0x30 * j */
    u8 f04;             /* 0x2E4C: pad index */
    u8 key[0x10];       /* 0x2E4D: pad key bytes (PartsSugo6.c's SgKey.key) */
    u8 kind;            /* 0x2E5D: the player kind (row of the home table) */
    u8 f16;
    u8 sq;              /* 0x2E5F: board square */
    u8 pad18[0x1C - 0x18];
    u8 f1C;             /* 0x2E64: = SgPl.f14; 1 = out of the game */
    u8 pad1D[0x2C - 0x1D];
    SgBits f2C;         /* 0x2E74: = SgPl.f24; b1 = human player */
    u8 pad2D[3];
} T28APl;

/* a board square, 6 bytes at 0x2F08 (tu_0027C110.c's T27Sq) */
typedef struct {
    s16 price;          /* 0x2F08 + 6 * i */
    u8 owner;           /* 0x2F0A: player, 4 = nobody */
    u8 pad3;
    SgBits f4;          /* 0x2F0C: b1 = a side piece stands here */
    u8 pad5;
} T28ASq;

typedef struct {
    u8 pad[0x2E48];
    T28APl pl[4];       /* 0x2E48 */
    T28ASq sq[0x50];    /* 0x2F08 */
    u8 pad30E8[0x313A - 0x30E8];
    u8 ord[4];          /* 0x313A = D_005C127A, the turn order */
} T28AGame;
#define T28A_GAME ((T28AGame *)D_005BE140)

/* the turn block at .bss 0x5C127A (tu_0027C110.c's T27Turn) */
typedef struct {
    u8 ord[4];          /* 0x00 D_005C127A: player of turn slot k */
    u8 turn;            /* 0x04 D_005C127E */
    u8 size;            /* 0x05 D_005C127F: 1 = big board (0x50 squares, else 0x39) */
    u8 goal;            /* 0x06 D_005C1280: the money goal 0..3 */
    u8 pad07[6];
    SgBits f0D;         /* 0x0D D_005C1287: b4..b6 = special event 0..2 done */
    u8 pad0E[8];
} T28ATurn;

/* a square of the board tables in D_0038C9F0: 14 bytes, the big board's from 0, the small
   board's from 0x460 (tu_0027C110.c's T27Cell) */
typedef struct {
    s16 x;              /* 0x0 */
    s16 z;              /* 0x2 */
    u8 pad4[2];
    u8 kind;            /* 0x6 square kind */
    u8 link[3];         /* 0x7 the next squares (0xFF = none) */
    u8 fA;              /* 0xA one more link (0xFF = none) */
    u8 padB;
    u8 area;            /* 0xC */
    u8 padD;
} T28ACell;

/* the home squares in D_0038C9F0: 3 bytes per player kind at 0x77E */
typedef struct {
    u8 big;
    u8 small;
    u8 lv;
} T28AHome;
typedef struct {
    u8 pad[0x77E];
    T28AHome h[1];      /* 0x77E */
} T28AHomeTbl;
#define T28A_HT ((T28AHomeTbl *)D_0038C9F0)

/* GameState.pl[] (types.h GsPlayer, 0x48) as ItemModel.c's ImPl sees it: the buffs */
typedef struct {
    int chara;          /* 0x00 */
    u8 pad04[0x18];
    u32 f1C;            /* 0x1C buff flags 2 / 4 / 8 / 0x10 */
    u8 pad20[4];
    int f24;            /* 0x24 frames of buff 2 */
    int f28;            /* 0x28 frames of buff 4 */
    int f2C;            /* 0x2C frames of buff 8 */
    int f30;            /* 0x30 frames of buff 0x10 */
    u8 pad34[0x43 - 0x34];
    u8 f43;             /* 0x43 the item taken into the battle */
    u8 pad44[4];
} T28APlB;
typedef struct {
    u8 pad[0x4340];
    T28APlB pl[2];      /* 0x4340 */
} T28AGs;
#define T28A_GS ((T28AGs *)&D_004DEAB0)

/* +0x98 of a D_004E5BE0.e[] record (ItemModel.c's ImE98): the timed buffs of a side */
typedef struct {
    f32 f0;             /* 0x98 */
    f32 f4;             /* 0x9C */
    f32 f8;             /* 0xA0 */
    u8 padC[0x1D - 0xC];
    u8 f1D;             /* 0xB5 */
} T28AE98;

/* ---- data (all extern) ---- */

extern T28ATurn D_005C127A;
extern u32 D_004E2DF4[];            /* the battle's count (compared with the limits) */
extern u32 D_004E2E3C[];
extern u8 D_004E2FD8[];
extern u8 D_004E2FD9[];             /* the battle's result: 0, 1, 2 */

/* ---- functions of other units ---- */


/* ---- this unit ---- */

void func_0028A5F0(int a, int k);
int func_0028A960(int j);
int func_0028AAB0(int j);
int func_0028AC00(int j);
void func_0028AF20(int j);

/* the board's square count (an enum target: the select stays branches with padded labels,
   ModelSugo6.c's sg_sq_count) */
typedef enum { T28A_SQ_SMALL = 0x39, T28A_SQ_BIG = 0x50 } T28ASqN;
static inline int t28a_count(void) {
    T28ASqN n;
    if (D_005C127A.size == 1) {
        n = T28A_SQ_BIG;
    } else {
        n = T28A_SQ_SMALL;
    }
    return n;
}

/* the cell of square sq on the current board */
static inline T28ACell *t28a_cell(int sq) {
    if (D_005C127A.size == 1) {
        return (T28ACell *)(D_0038C9F0 + sq * 14);
    }
    return (T28ACell *)(D_0038C9F0 + sq * 14 + 0x460);
}

/* player k's home square on the current board; k is u32 (guide section 6 (B): an index with
   a signedness conversion is not strength-reduced - func_0028A060 computes k * 0x30 in each
   arm) */
typedef enum { T28A_H0 } T28AH;
static inline int t28a_home(u32 k) {
    T28AH h;
    if (D_005C127A.size == 1) {
        h = T28A_HT->h[T28A_GAME->pl[k].kind].big;
    } else {
        h = T28A_HT->h[T28A_GAME->pl[k].kind].small;
    }
    return h;
}

/* a 0 / 1 result kept as branches (an enum local, guide section 6) */
typedef enum { T28A_NO, T28A_YES } T28ABool;

/* scratchpad LCG (0x7000015C) */
static inline u32 t28a_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

//@ func_00289F90 0x289F90
int func_00289F90(int *sq) {
    int n = 0;
    int i;
    T28ACell *c;
    for (i = 0; t28a_count() > i; i++) {
        c = t28a_cell(i);
        if ((c->kind == 1 || c->kind == 2) && T28A_GAME->sq[i].owner == 4) {
            if (sq != NULL) {
                sq[n] = i;
            }
            n++;
        }
    }
    return n;
}

/* 1 when square sq is the home square of a player */
static inline int t28a_is_home(int sq) {
    int k;
    for (k = 0; k < 4; k++) {
        if (sq == t28a_home(k)) {
            return 1;
        }
    }
    return 0;
}

//@ func_0028A060 0x28A060
int func_0028A060(int j, int *sq) {
    int n = 0;
    int i;
    int o;
    T28ACell *c;
    for (i = 0; t28a_count() > i; i++) {
        c = t28a_cell(i);
        if (c->kind == 1 || c->kind == 2) {
            o = T28A_GAME->sq[i].owner;
            if (o != 4 && j != o && !t28a_is_home(i)) {
                if (sq != NULL) {
                    sq[n] = i;
                }
                n++;
            }
        }
    }
    return n;
}

//@ func_0028A1F0 0x28A1F0
int func_0028A1F0(int j, int *sq) {
    int n = 0;
    int i;
    for (i = 0; t28a_count() > i; i++) {
        if (t28a_cell(i)->kind == 4) {
            if (sq != NULL) {
                sq[n] = i;
            }
            n++;
        } else if (j == T28A_GAME->sq[i].owner) {
            if (sq != NULL) {
                sq[n] = i;
            }
            n++;
        }
    }
    return n;
}

//@ func_0028A2D0 0x28a2d0
int func_0028A2D0(int j, int *sq) {
    int n = 0;
    int i;
    T28ACell *c;
    for (i = 0; t28a_count() > i; i++) {
        c = t28a_cell(i);
        if ((c->kind == 1 || c->kind == 2) && !T28A_GAME->sq[i].f4.b2 &&
                        T28A_GAME->sq[i].price * 2 <= (u32)T28A_GAME->pl[j].money &&
            j != T28A_GAME->sq[i].owner) {
            if (sq != NULL) {
                sq[n] = i;
            }
            n++;
        }
    }
    return n;
}

//@ func_0028A3D0 0x28A3D0
int func_0028A3D0(int from, int to) {
    int k;
    int v;
    for (k = 0; k < 3; k++) {
        v = t28a_cell(from)->link[k];
        if (v != 0xFF && v == to) {
            return 1;
        }
    }
    v = t28a_cell(from)->fA;
    if (v != 0xFF && v == to) {
        return 1;
    }
    return 0;
}

typedef enum { T28A_S0, T28A_S1 } T28ASide;
static inline int t28a_side(int k) {
    if (!k) {
        return 0;
    }
    return 1;
}

//@ func_0028A490 0x28a490
void func_0028A490(int k) {
        T28ASide s;
        T28AE98 *b;
        if (k == 0) {
            s = T28A_S0;
        } else {
            s = T28A_S1;
        }
        b = (T28AE98 *)(D_004E5BE0.e[s].data + 0x98);
    switch (T28A_GS->pl[k].f43) {
    case 0:
        T28A_GS->pl[k].f1C |= 0x10;
                if (T28A_GS->pl[k].f30 != -1) {
                    T28A_GS->pl[k].f30 = -1;
                }
        break;
    case 2:
        T28A_GS->pl[k].f1C |= 4;
        if (T28A_GS->pl[k].f28 != -1) {
            T28A_GS->pl[k].f28 = -1;
        }
        break;
    case 1:
        T28A_GS->pl[k].f1C |= 2;
        if (T28A_GS->pl[k].f24 != -1) {
            T28A_GS->pl[k].f24 = -1;
        }
        break;
    case 3:
        b->f8 = 30.0f;
        break;
    case 4:
        T28A_GS->pl[k].f1C |= 8;
        if (T28A_GS->pl[k].f2C != -1) {
            T28A_GS->pl[k].f2C = -1;
        }
        break;
    case 5:
        b->f1D = 1;
        break;
    case 7:
        b->f4 = -2.0f;
        break;
    case 6:
        b->f0 = -2.0f;
        break;
    case 8:
        b->f8 = -60.0f;
        break;
    case 9:
        break;
    }
}

static inline void t28a_vs(void) {
    if (D_004E2F80[0] == 1) {
        D_004E2FD9[0] = 1;
    } else if (D_004E2F80[0] == 2) {
        D_004E2FD9[0] = 0;
    } else if (D_004E2DF4[0] > D_004E2E3C[0]) {
        D_004E2FD9[0] = 0;
    } else if (D_004E2DF4[0] <= D_004E2E3C[0]) {
        D_004E2FD9[0] = 1;
    } else {
        D_004E2FD9[0] = 2;
    }
}

//@ func_0028A5F0 0x28a5f0
void func_0028A5F0(int a, int k) {
    int t = 0;
    if (k < 4) {
        t = 1;
    }
    if (t) {
        if (D_004E2F80[0] == 1) {
            D_004E2FD9[0] = 1;
        } else if (D_004E2F80[0] == 2) {
            D_004E2FD9[0] = 0;
        } else if (D_004E2DF4[0] > D_004E2E3C[0]) {
            D_004E2FD9[0] = 0;
        } else if (D_004E2DF4[0] <= D_004E2E3C[0]) {
            D_004E2FD9[0] = 1;
        } else {
            D_004E2FD9[0] = 2;
        }
        return; /* the arm's branches join at this return's own b (batch 228) */
    }
    switch (D_004E2DC8[0]) {
    case 0:
        if (D_004E2DF4[0] >= 30) {
            D_004E2FD9[0] = 0;
        } else {
            D_004E2FD9[0] = 2;
        }
        break;
    case 1:
        if (D_004E2DF4[0] >= 500) {
            D_004E2FD9[0] = 0;
        } else {
            D_004E2FD9[0] = 2;
        }
        break;
    case 2:
        if (D_004E2DF4[0] >= 100) {
            D_004E2FD9[0] = 0;
        } else {
            D_004E2FD9[0] = 2;
        }
        break;
    case 3:
        if (D_004E2DF4[0] >= 10) {
            D_004E2FD9[0] = 0;
        } else {
            D_004E2FD9[0] = 2;
        }
        break;
    case 4:
        if (D_004E2DF4[0] >= 100) {
            D_004E2FD9[0] = 0;
        } else {
            D_004E2FD9[0] = 2;
        }
        break;
    case 5:
        if (D_004E2DF4[0] >= 7) {
            D_004E2FD9[0] = 0;
        } else {
            D_004E2FD9[0] = 2;
        }
        break;
    }
}

//@ func_0028A7F0 0x28A7F0
int func_0028A7F0(void) {
    return (D_004E2FD8[0] + 1) * 50;
}

/* func_0028A820 (tu_00289F90, 0x140) - MATCH, batch 288 (study): the parked file's best version with the second money through the reused local top (`top = T28A_GAME->pl[ord[1]].money; if (T28A_GAME->pl[j].money < top * 3 / 2)`): a second definition of top keeps the ord[1] load in its own statement, numbered before player j's money (tools/regwhatif.py: number r61 (ord[1]) before r60 (j's money)). `top = ord[1]` as the index matches too; a new single-definition local k does not (substituted). func_0028A960 has the same residue (batch 228) - the same form is worth one run there. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00289F90.c --variants staging/fixes/tu_00289F90__func_0028A820.c */
/* func_0028A820 (tu_00289F90, 0x140): PARKED by batch 228 - best 93.6% (my money vs the second money: a0 / a1 swapped). A --variants
   file against src/tu_00289F90.c (batch 228 wrote it against staging/tu_00289F90.c).

   Best: "best" 93.6% (5 bad of 78) - registers only: in `pl[j].money < pl[ord[1]].money * 3 /
   2` the original holds ord[1] in a1 and the player's money in a0 (ours the other way round).
   Tried (3 runs + one pragma_variants run, --set all: nothing above 93.6%): a T28APl pointer
   for player j (89.9%), the operands swapped (`> `, 87.2%), `3 * m / 2`, the b1 test through
   the pointer. func_0028A960 has the same residue (the ord[1] load scheduled earlier). */

//@ func_0028A820 0x28a820
int func_0028A820(int j, int sq) {
    int ord[4];
    int top;
    if (!T28A_GAME->pl[j].f2C.b1) {
        return 0;
    }
    if (func_00289970(j, ord) != 0) {
        return 0;
    }
    top = T28A_GAME->pl[ord[0]].money;
    if (top <= (int)func_0028AD50() / 2) {
        return 0;
    }
    top = T28A_GAME->pl[ord[1]].money;
    if (T28A_GAME->pl[j].money < top * 3 / 2) {
        return 0;
    }
    func_00288B80();
    return func_00288B30(j, sq) >= 2;
}

/* func_0028A960 (tu_00289F90, 0x150) - MATCH, batch 288 Part C (study): the parked best with the ord[1] index loaded into the reused local top before the comparison, top = ord[1]; if (T28A_GAME->pl[j].money < T28A_GAME->pl[top].money * 3 / 2) (tools/regwhatif.py class of func_0028A820: the ord[1] load numbered first). The func_0028A820 form (top = the second money) gives [order] 89.2% here. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00289F90.c --variants staging/fixes/tu_00289F90__func_0028A960.c */
/* func_0028A960 (tu_00289F90, 0x150): PARKED by batch 228 - best 94.0% (the ord[1] load scheduled after the base). A --variants
   file against src/tu_00289F90.c (batch 228 wrote it against staging/tu_00289F90.c).

   Best: "best" 94.0% (6 bad of 83) - the original loads ord[1] (`lw a0, 0x34(sp)`) right after
   j * 3, before the base's addiu, and reuses a0 for the player's money; ours loads it later
   into v1. What made it (81.9% -> 94.0%): the 0 / 1 result as an enum local (T28ABool r; if /
   else), which keeps the branches (`sltiu at; beqz; b; li 1; li 0`); the twins func_0028AAB0
   and func_0028AC00 MATCH with it.
   Tried (2 runs + one pragma_variants run, --set all: nothing above 94.0%): locals for ord[1],
   for player j's money, for the second money and a T28APl pointer (all 94.0%), the operands
   swapped (67.5%). Same residue as func_0028A820. */

//@ func_0028A960 0x28a960
int func_0028A960(int j) {
    int ord[4];
    int top;
    T28ABool r;
    
    if (D_005C127A.f0D.b4) {
        return 0;
    }
    if (func_00289970(j, ord) != 0) {
        return 0;
    }
    top = T28A_GAME->pl[ord[0]].money;
    if (top < (int)func_0028AD50() / 2) {
        return 0;
    }
    top = ord[1];
    if (T28A_GAME->pl[j].money < T28A_GAME->pl[top].money * 3 / 2) {
        return 0;
    }
    if (t28a_rand() % 100 < 20) {
        r = T28A_YES;
    } else {
        r = T28A_NO;
    }
    return r;
}

//@ func_0028AAB0 0x28AAB0
int func_0028AAB0(int j) {
    int ord[4];
    int top;
    T28ABool r;
    if (D_005C127A.f0D.b5) {
        return 0;
    }
    if (func_00289970(j, ord) != 3) {
        return 0;
    }
    top = T28A_GAME->pl[ord[0]].money;
    if (top < (int)func_0028AD50() / 2) {
        return 0;
    }
    if (T28A_GAME->pl[j].money >= T28A_GAME->pl[ord[0]].money / 2) {
        return 0;
    }
    if (t28a_rand() % 100 < 20) {
        r = T28A_YES;
    } else {
        r = T28A_NO;
    }
    return r;
}

//@ func_0028AC00 0x28AC00
int func_0028AC00(int j) {
    int ord[4];
    int top;
    T28ABool r;
    if (D_005C127A.f0D.b6) {
        return 0;
    }
    func_00289970(j, ord);
    top = T28A_GAME->pl[ord[0]].money;
    if (top < (int)func_0028AD50() / 2) {
        return 0;
    }
    if (T28A_GAME->pl[ord[3]].money < T28A_GAME->pl[ord[0]].money * 75 / 100) {
        return 0;
    }
    if (t28a_rand() % 100 < 20) {
        r = T28A_YES;
    } else {
        r = T28A_NO;
    }
    return r;
}

//@ func_0028AD50 0x28AD50
u32 func_0028AD50(void) {
    u32 r;
    switch (D_005C127A.goal) {
    case 0:
        r = 5000;
        break;
    case 1:
        r = 10000;
        break;
    case 2:
        r = 20000;
        break;
    case 3:
        r = 50000;
        break;
    }
    return r;
}

/* The end test of the board game: a player has the money goal, three are out, or no human player
   is still in */
//@ func_0028ADB0 0x28adb0
int func_0028ADB0(void) {
    int g = func_0028AD50();
    int k;
    int n;
    int f;
    T28AGame *q;
    for (k = 0; k < 4; k++) {
        if (g <= T28A_GAME->pl[k].money) {
            return 1;
        }
    }
    n = 0;
    f = 0;
    for (k = 0; k < 4; k++) {
        q = (T28AGame *)(D_005BE140 + k * 0x30);
        if (q->pl[0].f1C == 1) {
            n++;
        } else if (q->pl[0].f2C.b1) {
            f = 1;
        }
    }
    if (n >= 3) {
        return 1;
    }
    return !f;
}

//@ func_0028AE70 0x28ae70
void func_0028AE70(void) {
    int t;
    func_00288B80();
    D_005C127A.turn = (D_005C127A.turn + 1) % 4;
    for (;;) {
        t = D_005C127A.turn;
        if (T28A_GAME->pl[T28A_GAME->ord[t]].f1C != 1) {
            break;
        }
        D_005C127A.turn = (t + 1) % 4;
    }
}

//@ func_0028AF20 0x28af20
void func_0028AF20(int j) {
    int i;
    for (i = 0; i < 16; i++) {
        T28A_GAME->pl[j].key[i] = 10;
    }
    T28A_GAME->pl[j].key[7] = 0;
    T28A_GAME->pl[j].key[4] = 1;
    T28A_GAME->pl[j].key[5] = 2;
    T28A_GAME->pl[j].key[3] = 3;
    T28A_GAME->pl[j].key[2] = 4;
    T28A_GAME->pl[j].key[6] = 5;
    T28A_GAME->pl[j].key[1] = 6;
    T28A_GAME->pl[j].key[0] = 7;
    T28A_GAME->pl[j].key[11] = 8;
    T28A_GAME->pl[j].key[9] = 9;
}
