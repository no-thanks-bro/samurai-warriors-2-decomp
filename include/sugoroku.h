#ifndef SUGOROKU_H
#define SUGOROKU_H
/* The board-game (sugoroku) state block at .bss 0x5BE140 (batch 55). Its owner is still asm
   (tu_0028AFD0 per the file map); ModelSugo6.c and PartsSugo6.c read it. Only the bytes the C
   reads are named. The turn bytes at 0x5C127A stay unit-local: ModelSugo6.c reaches them as
   incomplete arrays (D_005C127A / 7E / 7F), PartsSugo6.c as one struct (SgTurn) - each form is
   what its unit's matches need. */

typedef struct {
    u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
} SgBits;

/* per-player record, 0x30 bytes at 0x2E50 + 0x30 * j */
typedef struct {
    u8 pad00[0xD];
    u8 fD;          /* 0x2E5D + 0x30 * j */
    u8 fE;
    u8 fF;          /* 0x2E5F + 0x30 * j: board square (players on one square are spread out) */
    u8 pad10;
    u8 f11[3];      /* 0x2E61 + 0x30 * j: squares of the three side pieces (PartsSugo6 func_0029C020) */
    u8 f14;         /* 0x2E64 + 0x30 * j: 1 = second piece model (ModelSugo6 func_002E72F0) */
    u8 f15;         /* 0x2E65 + 0x30 * j: count of icons drawn by PartsSugo6 func_002948C0 */
    u8 pad16[0xC];
    u8 f22;         /* 0x2E72 + 0x30 * j: object index */
    u8 f23;         /* 0x2E73 + 0x30 * j: piece colour (ModelSugo6 func_002E9140) */
    SgBits f24;     /* 0x2E74 + 0x30 * j: b4..b6 = row 0..2 hidden (ModelSugo6 func_002E8280) */
    u8 pad25[0xB];
} SgPl;

typedef struct {
    u8 pad[0x2E50];
    SgPl pl[4];     /* 0x2E50 */
    u8 pad2F10[0x313A - 0x2F10];   /* (0x2F0A + 6 * i = owner of board square i) */
    u8 ord[4];      /* 0x313A: player of turn slot k (PartsSugo6 func_0029BA10) */
} SgGame;

/* an incomplete array (lui-addressed); effect.c declares the same */
extern u8 D_005BE140[];
#define SG_GAME ((SgGame *)D_005BE140)

/* (batch 181) tu_00289490 (asm): fills ord[4] with the players in rank order (by money) and
   returns player j's place in it (4 when j >= 4); PartsSugo6.c / tu_0027C110.c drop the result,
   tu_0033BE60.c switches on it. */
int func_00289970(int j, int *ord);
/* (batch 181) tu_00289F90 (asm): the money goal (tu_0033BE60.c compares it unsigned) */
u32 func_0028AD50(void);

#endif /* SUGOROKU_H */
