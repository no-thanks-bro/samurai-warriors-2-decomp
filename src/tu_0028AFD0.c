/* tu_0028AFD0: written from scratch as a staging file (batch 336). The file map's row
   0x28AFD0-0x28CC60 (2 functions). No data of its own from C; it is the likely owner of the
   .bss block 0x5BE144-0x5C1294 (extern here).

   Board game (sugoroku): the game block D_005BE140. Its first 0x2E48 bytes are a copy of the
   first 0x2E48 bytes of the game state D_004DEAB0 (what the save holds), kept while the board
   game uses the game state for its own battles. func_0028AFD0 sets a game up, func_0028C210
   is the way back. Both functions match (batch 336).

   Not included on purpose: types.h (its D_004DEAB0 is a GameState) and sugoroku.h (its
   D_005BE140 is a u8 array). The copy matches only as an assignment between two OBJECTS of the
   struct type below: MWCC then copies member by member (every array a loop, every bit field on
   its own) and folds each member's offset into %lo; through a cast it is one block copy. */

#include "common.h"
#include "tu_0028AFD0.h"
#include "tu_00103060.h"  /* D_0043FA00, func_001036C0 */

/* ---- types ---- */

/* a byte of eight flags (sugoroku.h SgBits, types.h ShopBits) */
typedef struct {
    u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
} T28FBits;

typedef struct {
    u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1;
} T28FBits6;

/* the settings at 0x4E18F0 (types.h Flags4E18F0): only the bits the copy takes over */
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 f3 : 2;
    u8 f5 : 2;
} T28FCfg;
typedef struct {
    u8 g0 : 2;
} T28FCfg1;

/* a player's pad set-up (StateConfig.c PadRec) */
typedef struct {
    u8 key[0x11];
    T28FBits fl;        /* 0x11: b1 = vibration on, b2 = the pad's flag b3 */
} T28FPad;              /* 0x12 */

/* the saved part of the game state. The split into members is what the copy shows: an array of
   up to 4 bytes is copied as loads, then stores (so f2E1A is an array of 2), a longer one as a
   loop, two bytes a turn when its size is even. Names: types.h GameState where it has one. */
typedef struct {
    u32 w[0xEC / 4];
} T28FChara;            /* 0xEC: types.h GameChara, from its f04 on */
typedef struct {
    int f0000;          /* 0x0000 not 0 = the block holds a saved state */
    T28FChara chara[26]; /* 0x0004 the playable characters */
    u32 f17FC[0x252];   /* 0x17FC the other characters */
    u8 flags[4];        /* 0x2144 = D_004E0BF4 */
    u32 money;          /* 0x2148 */
    u32 f214C;          /* 0x214C frame counter (tu_001A1EB0.c) */
    int f2150[0xFC];    /* 0x2150 */
    s16 f2540;          /* 0x2540 = D_004E0FF0, the highest floor */
    u8 f2542[7];
    u8 f2549;
    u8 f254A[0x60];
    u8 f25AA[0x801];
    u8 f2DAB[0x13];
    u8 f2DBE[0x11];     /* 0x2DBE = D_004E186E, bit array */
    u8 f2DCF[0xA];      /* 0x2DCF = D_004E187F, bit array (treasures) */
    u8 f2DD9[5];        /* 0x2DD9 = D_004E1889, the BGM unlocked bits */
    u8 f2DDE[0x10];     /* 0x2DDE = D_004E188E, bit array (items seen) */
    u8 f2DEE[7];        /* 0x2DEE = D_004E189E, bit array */
    u8 f2DF5[2];        /* 0x2DF5 = D_004E18A5, bit array */
    u8 f2DF7[0x13];     /* 0x2DF7 = D_004E18A7, one bit per scene seen */
    u8 l2E0A[8];        /* 0x2E0A item list */
    u8 l2E12[3];        /* 0x2E12 list */
    u8 f2E15;           /* 0x2E15 = D_004E18C5 */
    u8 f2E16;
    u8 f2E17;
    T28FBits f2E18;     /* 0x2E18 = D_004E18C8 */
    T28FBits6 f2E19;    /* 0x2E19 = D_004E18C9 */
    u8 f2E1A[2];
    T28FPad pad[2];     /* 0x2E1C the pad set-ups of the two players */
    T28FCfg f2E40;      /* 0x2E40 = D_004E18F0, the settings */
    T28FCfg1 f2E41;
    u8 f2E42;
    u8 f2E43;
    u8 f2E44;
    s8 f2E45;
    s8 f2E46;
    u8 f2E47;
} T28FSave;             /* 0x2E48 */

/* a player record (tu_00289F90.c T28APl, tu_0027C110.c T27Pl) */
typedef struct {
    int money;          /* 0x2E48 + 0x30 * j */
    u8 f04;             /* 0x2E4C: pad index */
    u8 key[0x10];       /* 0x2E4D: pad key bytes */
    u8 kind;            /* 0x2E5D: the player kind, starts as 0x1A */
    u8 f16;
    u8 sq;              /* 0x2E5F: board square */
    u8 f18;
    u8 f19[3];          /* 0x2E61: squares of the side pieces, 0x50 = none */
    u8 f1C;
    u8 f1D;             /* 0x2E65 */
    u8 f1E[12];         /* 0x2E66: the squares walked, 0x50 = none */
    u8 f2A;             /* 0x2E72: object index */
    u8 f2B;             /* 0x2E73: piece colour */
    T28FBits f2C;       /* 0x2E74 */
    u8 pad2D[3];
} T28FPl;

/* a board square (tu_00289F90.c T28ASq) */
typedef struct {
    s16 price;          /* 0x2F08 + 6 * i */
    u8 owner;           /* 0x2F0A: player, 4 = nobody */
    u8 pad3;
    T28FBits f4;
    u8 pad5;
} T28FSq;

typedef struct {
    T28FSave save;      /* 0x0000 */
    T28FPl pl[4];       /* 0x2E48 */
    T28FSq sq[0x50];    /* 0x2F08 */
    u8 f30E8[2];
    u8 f30EA[0x50];     /* 0x30EA: the path, 0x50 = none */
    u8 ord[4];          /* 0x313A = D_005C127A: player of turn slot k */
    u8 turn;            /* 0x313E */
    u8 size;            /* 0x313F: 1 = big board */
    u8 goal;            /* 0x3140: the money goal 0..3 */
    u8 f3141;
    u8 f3142;           /* 0x3142: kind of the special event, 8 = none */
    u8 f3143;
    T28FBits f3144[4];  /* 0x3144 */
    u8 f3148;
    u8 f3149;
    u8 pad314A[2];
} T28FGame;             /* 0x314C */

/* a square of the board tables in D_0038C9F0: 14 bytes, the big board's from 0, the small
   board's from 0x460 (tu_00289F90.c T28ACell) */
typedef struct {
    s16 x;              /* 0x0 */
    s16 z;              /* 0x2 */
    s16 price;          /* 0x4 */
    u8 kind;            /* 0x6 */
    u8 link[3];         /* 0x7 */
    u8 fA;
    u8 padB;
    u8 area;            /* 0xC */
    u8 padD;
} T28FCell;

/* func_001036C0's second argument */
typedef enum { T28F_ON, T28F_OFF } T28FOff;

/* ---- data (all extern) ---- */

extern T28FGame D_005BE140;
extern T28FSave D_004DEAB0;
extern const u8 D_0038C9F0[];       /* types.h */
extern u8 D_004E1889[];             /* types.h: = D_004DEAB0.f2DD9, the BGM unlocked bits */

/* ---- functions of other units ---- */

void func_00118BC0(void *p, u32 size);  /* types.h: clear memory */
void func_001A63F0(int c);              /* tu_001A1EB0: resets character c */

/* ---- this unit ---- */

/* the cell of square sq on the current board (tu_00289F90.c t28a_cell) */
static inline T28FCell *t28f_cell(int sq) {
    if (D_005BE140.size == 1) {
        return (T28FCell *)(D_0038C9F0 + sq * 14);
    }
    return (T28FCell *)(D_0038C9F0 + sq * 14 + 0x460);
}

/* player j's pad keys back to the default: the body of func_0028AF20, the function just before
   this unit. The loop goes through a cast (the address is base + j * 0x30, made once per
   player), the single stores are direct. */
static inline void t28f_keys(int j) {
    int k;
    for (k = 0; k < 16; k++) {
        ((T28FGame *)&D_005BE140)->pl[j].key[k] = 10;
    }
    D_005BE140.pl[j].key[7] = 0;
    D_005BE140.pl[j].key[4] = 1;
    D_005BE140.pl[j].key[5] = 2;
    D_005BE140.pl[j].key[3] = 3;
    D_005BE140.pl[j].key[2] = 4;
    D_005BE140.pl[j].key[6] = 5;
    D_005BE140.pl[j].key[1] = 6;
    D_005BE140.pl[j].key[0] = 7;
    D_005BE140.pl[j].key[11] = 8;
    D_005BE140.pl[j].key[9] = 9;
}

/* sets the board game up: a state still held goes back to the game state, the block is cleared,
   squares and players get their start values, the game state is saved and its 26 characters are
   reset. The (u32) indices are not strength-reduced (each address is base + index). */
//@ func_0028AFD0 0x28afd0
void func_0028AFD0(void) {
    int i;
    int k;
    if (D_005BE140.save.f0000) {
        D_004DEAB0 = D_005BE140.save;
    }
    func_00118BC0(&D_005BE140, 0x314C);
    D_005BE140.size = 1;
    D_005BE140.goal = 0;
    for (i = 0; i < 0x50; i++) {
        D_005BE140.sq[i].price = t28f_cell(i)->price;
        D_005BE140.sq[i].owner = 4;
        D_005BE140.f30EA[(u32)i] = 0x50;
    }
    for (i = 0; i < 4; i++) {
        D_005BE140.pl[i].f04 = 5;
        t28f_keys(i);
        D_005BE140.pl[i].f2C.b2 = 1;
        D_005BE140.pl[i].f2C.b3 = 1;
        D_005BE140.pl[i].kind = 0x1A;
        D_005BE140.pl[i].f1D = 3;
        for (k = 0; k < 12; k++) {
            D_005BE140.pl[i].f1E[(u32)k] = 0x50;
        }
        D_005BE140.pl[i].f2A = i;
        D_005BE140.ord[(u32)i] = i;
        D_005BE140.pl[i].f2B = i;
        D_005BE140.pl[i].f19[0] = 0x50;
        D_005BE140.pl[i].f19[1] = 0x50;
        D_005BE140.pl[i].f19[2] = 0x50;
    }
    D_005BE140.f3142 = 8;
    D_005BE140.f3143 = 4;
    D_005BE140.f3149 = 4;
    D_004E1889[29 >> 3] |= 1 << (29 & 7);
    D_005BE140.save = D_004DEAB0;
    for (i = 0; i < 26; i++) {
        func_001A63F0(i);
    }
    D_005BE140.size = 0;
    D_005BE140.goal = 0;
}

/* the vibration of pad k as in player pl's set-up (the bit set = on) */
static inline void t28f_vib(int k, int pl) {
    func_001036C0(k, D_004DEAB0.pad[pl].fl.b1 ? T28F_ON : T28F_OFF);
}

/* player pl's flag for t28f_pad_b3 */
static inline int t28f_b2(int pl) {
    return D_004DEAB0.pad[pl].fl.b2 != 0;
}

/* pad k is open and was read this frame (types.h padn_ok, without its pointer) */
static inline int t28f_pad_ok(int k) {
    if (D_0043FA00[k].fl.open) {
        return D_0043FA00[k].ok == 1;
    }
    return 0;
}

static inline void t28f_pad_b3(int k, int v) {
    if (t28f_pad_ok(k)) {
        D_0043FA00[k].fl.b3 = v ? 1 : 0;
    }
}

/* the way back from the board game: the game state takes over the held one, only its frame
   counter runs on; nothing is held any more. Then the pads get their set-up again: 0 and 4 the
   two players', 1 to 3 without vibration. */
//@ func_0028C210 0x28c210
void func_0028C210(void) {
    u32 cnt = D_004DEAB0.f214C;
    D_004DEAB0 = D_005BE140.save;
    D_005BE140.save.f0000 = 0;
    D_004DEAB0.f214C = cnt;
    t28f_vib(0, 0);
    t28f_vib(4, 1);
    func_001036C0(1, T28F_OFF);
    func_001036C0(2, T28F_OFF);
    func_001036C0(3, T28F_OFF);
    t28f_pad_b3(0, t28f_b2(0));
    t28f_pad_b3(4, t28f_b2(1));
    t28f_pad_b3(1, 0);
    t28f_pad_b3(2, 0);
    t28f_pad_b3(3, 0);
}
