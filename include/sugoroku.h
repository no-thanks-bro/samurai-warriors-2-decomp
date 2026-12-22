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

/* (batch 181) tu_00289490 (C since batch 227): fills ord[4] with the players in rank order (by money) and
   returns player j's place in it (4 when j >= 4); PartsSugo6.c / tu_0027C110.c drop the result,
   tu_0033BE60.c switches on it. */
int func_00289970(int j, int *ord);
/* (batch 181) tu_00289F90 (C since batch 227): the money goal (tu_0033BE60.c compares it unsigned) */
u32 func_0028AD50(void);

/* (batch 301) tu_0027C110.c: the marked squares go up / down one after the other, 1 = done */
int func_00280520(int sq, int j, int *out, int a3);
int func_00280960(int sq, int j, int a2);
/* (batch 227) the board-game rule rows 0x2889A0-0x28AFD0 (C units since batch 227: tu_002889A0,
   tu_00288B80, tu_002890D0, tu_00289490, tu_00289F90), moved from the local copies of
   tu_0027C110.c, tu_00329680.c, tu_0033BE60.c and StateBattle.c - the definitions' types, which
   every user already had. tu_00327170.c keeps its own func_00289490 (it declares D_005BE140 as
   its own struct and cannot include this header). */
int func_00288B30(int j, int sq);           /* tu_002889A0: steps from j's square to sq */
void func_00288B80(void);                   /* tu_00288B80: clears the path search's marks and path */
int func_00288C90(int sq);                  /* tu_00288B80: the price square sq fetches (0.4 of its price) */
int func_00288DB0(int sq, int j);           /* tu_00288D20: square sq's level up by one */
int func_00288F40(int sq, int j);           /* tu_00288D20: square sq's level down by one */
int func_002890D0(int sq, int j, int snd);  /* tu_002890D0: takes player j's side piece on sq, 1 = taken */
void func_00289270(int j);                  /* tu_002890D0 */
void func_00289350(int sq, int j, int a2);  /* tu_002890D0 */
void func_00289490(int j, int k);           /* tu_00289490 */
int func_002896A0(int j);                   /* tu_00289490 */
int func_00289700(int j);                   /* tu_00289490 */
int func_00289780(int j);                   /* tu_00289490 */
int func_002897C0(int j);                   /* tu_00289490 */
int func_00289AF0(int j, int *sq, int a2);  /* tu_00289490: the squares player j may go to, returns the count */
u32 func_00289BE0(int *sq);                 /* tu_00289490: a list of squares, returns the count */
int func_00289C90(int j, u8 area, int *sq); /* tu_00289490: j's squares in an area */
int func_00289D50(int j, u8 area, int *sq); /* tu_00289490: the other players' squares in an area */
int func_00289F90(int *sq);                 /* tu_00289F90 */
int func_0028A060(int j, int *sq);          /* tu_00289F90 */
int func_0028A1F0(int j, int *sq);          /* tu_00289F90 */
int func_0028A2D0(int j, int *sq);          /* tu_00289F90 */
int func_0028A3D0(int from, int to);        /* tu_00289F90: 1 = a step leads from -> to */
void func_0028A490(int k);                  /* tu_00289F90 */
int func_0028ADB0(void);                    /* tu_00289F90 (asm, parked) */
void func_0028AE70(void);                   /* tu_00289F90 */
int func_0028A7F0(void);                    /* tu_00289F90 (batch 301, moved from the .c files) */
int func_0028A820(int j, int sq);           /* tu_00289F90 (batch 301, moved from its .c) */
int func_002892D0(int j);                   /* tu_002890D0 (batch 301, moved from its .c) */
/* (batch 301) the three battle set-ups, moved from tu_00329680.c: 1 = the last step is done */
int func_00337ED0(int j, int k);            /* tu_00337D30 */
int func_00338910(int j, int k);            /* tu_00337D30 */
int func_00339300(int j, int k);            /* tu_00337D30 */

#endif /* SUGOROKU_H */
