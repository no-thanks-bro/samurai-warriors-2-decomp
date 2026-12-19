/* tu_00337D30: written from scratch as a staging file (batch 280). The file-map row
   tu_00337D30 (0x337D30-0x339C10, 4 functions) between src/tu_00332E20.c and the event-mode
   rows of batch 264 (tu_00339C10). Boundary: docs/notes/batch280.md, "Unit boundary:
   tu_00337D30".

   The board game's (sugoroku) battle hand-over: func_00337D30 gives game-state player j the
   pad, vibration and key set-up of board player k; func_00337ED0 / func_00338910 /
   func_00339300 are the three battle set-ups tu_00329680.c's func_00329680 calls with
   (j, 4), state machines on D_005BE133 that return 1 when the step reaches 10.
   func_00337D30 and func_00337ED0 match; func_00338910 and func_00339300 are parked at
   99.5% (staging/nonmatching/tu_00337D30/).

   Data of the row: .data 0x36E7C0-0x36E7E0 (func_00337ED0's local table {0, 4, 1, 2, 3},
   0x14 bytes, then zeros), .rodata 0x399400-0x399470 (the jump tables of func_00337ED0 /
   0x338910 / 0x339300; only the first is from C while the other two are asm). */

#include "common.h"
#include "types.h"          /* D_004DEAB0, D_0043FA00 (tu_00103060.h), padn_ok */
#include "sugoroku.h"       /* D_005BE140, SgBits */

/* ---- types ---- */

/* the game state as this unit reads it (a cast view: the offsets stay in the displacement) */
typedef struct {
    u8 key[0x11];       /* 0x00 (StateConfig.c's PadRec) */
    u8 fl;              /* 0x11 */
} T337Pad; /* 0x12 */
typedef struct {
    int chara;          /* 0x00 */
    u8 pad04[0x42 - 0x04];
    u8 f42;             /* 0x42 pad index */
    u8 f43;             /* 0x43 (set to 10 after the battle set-up) */
    SgBits f44;         /* 0x44 b1 = computer player */
    u8 pad45[0x48 - 0x45];
} T337Pl; /* 0x48 */
typedef struct {
    u8 pad0000[0x2E1C];
    T337Pad pad[2];             /* 0x2E1C */
    u8 pad2E40[0x4340 - 0x2E40];
    T337Pl pl[2];               /* 0x4340 */
} T337Gs;
#define T337_GS ((T337Gs *)&D_004DEAB0)

/* the board game's player record as this unit reads it: D_005BE140 + 0x2E4C + 0x30 * k
   (sugoroku.h's SgPl starts 4 bytes later) */
typedef struct {
    u8 f00;
    u8 key[16];         /* 0x01 the key set-up */
    u8 pad11[0x28 - 0x11];
    SgBits fl;          /* 0x28 (SgPl.f24): b1 vibration set, b2 vibration off, b3 the pad flag */
    u8 pad29[0x30 - 0x29];
} T337SgPl; /* 0x30 */
typedef struct {
    u8 pad[0x2E4C];
    T337SgPl pl[4];             /* 0x2E4C */
} T337Sg;
#define T337_SG ((T337Sg *)D_005BE140)

/* the same record seen from 0x2E48 (tu_00329680.c's T329Pl) */
typedef struct {
    int money;          /* 0x2E48 + 0x30 * j */
    u8 f04;             /* 0x2E4C the player's pad (T337SgPl.f00) */
    u8 pad05[0x15 - 0x05];
    u8 kind;            /* 0x2E5D the player kind */
    u8 f16;
    u8 sq;              /* 0x2E5F the board square */
    u8 pad18[0x2B - 0x18];
    u8 col;             /* 0x2E73 the piece colour (sugoroku.h SgPl.f23) */
    SgBits f2C;         /* 0x2E74 (= T337SgPl.fl): b1 = human player */
    u8 pad2D[0x30 - 0x2D];
} T337Rec; /* 0x30 */
/* a board square, 6 bytes at 0x2F08 (tu_00329680.c's T329Sq) */
typedef struct {
    s16 price;          /* 0x2F08 + 6 * i */
    u8 pad2[4];
} T337Sq;
typedef struct {
    u8 pad[0x2E48];
    T337Rec pl[4];              /* 0x2E48 */
    T337Sq sq[0x50];            /* 0x2F08 */
} T337Game;
#define T337_GAME ((T337Game *)D_005BE140)

/* the turn block at .bss 0x5C127A (tu_00329680.c's T329Turn) */
typedef struct {
    u8 ord[4];          /* 0x00 D_005C127A: player of turn slot k */
    u8 turn;            /* 0x04 D_005C127E: current turn slot */
    u8 pad05[0x14 - 0x05];      /* (as tu_00329680.c's T329Turn: no gp-relative access) */
} T337Turn;
#define T337_CUR (D_005C127A.ord[D_005C127A.turn])

/* the game's MIN / MAX (guide §6) and the money clamp (tu_00329680.c's T329_CLAMP) */
#define T337_MIN(a, b) ((a) > (b) ? (b) : (a))
#define T337_MAX(a, b) ((a) > (b) ? (a) : (b))
#define T337_CLAMP(m) T337_MAX(T337_MIN(m, 99999), -99999)

/* ---- data (all extern, other units') ---- */

extern u8 D_005BE128[];             /* the event timer (tu_00329680.c) */
extern u8 D_005BE12C[];             /* state (tu_0027C110.c) */
extern u8 D_005BE133[];             /* the step of the battle set-ups */
extern u8 D_004E2FD9[];             /* the battle's result: 0, 1, 2 (tu_00289F90.c) */
extern u16 D_005C1228[];            /* .bss the money kept back */
extern char *D_00396420[];          /* .rodata message pointers (another unit's) */
extern char D_005C1610[];           /* .bss message box text (PartsSugo6.c) */
extern SgBits D_005C1815[];         /* .bss b5 = message shown (PartsSugo6.c) */
extern T337Turn D_005C127A;
extern u8 D_005C1817[];             /* .bss the board UI mode (PartsSugo6.c PsWork.s.f507) */
extern u8 D_005C1818[];             /* .bss the mode before */
extern u8 D_005C181C[];             /* .bss PartsSugo6.c's work bytes: the two players of the battle, */
extern u8 D_005C181D[];             /*      j and k (func_00337ED0) */
extern u8 D_005C181E[];
extern u8 D_005C181F[];             /* .bss 1 = the second player's button 0x40 pressed */
extern u8 D_005C1308[];             /* .bss PartsSugo6.c's f78 / f79: the two players' choices */
extern u8 D_005C1309[];             /*      (10 and more = none) */
extern s16 D_004E2FD6[];            /* .bss the game state's square price of the battle */
extern u8 D_004E2FD8[];             /* .bss the battle count (tu_00289F90.c, at most 19) */

/* ---- functions of other units ---- */

void func_0017C150(void);                       /* tu_0017BFE0 (tu_0017BFE0.h) */
char *func_0019D0B0(char *buf, int n);          /* tu_0019D020.c: the name of record n */
void func_00244890(int id, int a1, int a2, int a3, int a4);  /* SeManager.c */
int func_00280520(int sq, int j, void *p, int a3);  /* tu_0027C110, asm */
int func_00280960(int sq, int j, int a2);       /* tu_0027C110, asm (parked) */
int func_0028A7F0(void);                        /* tu_00289F90.c */
void func_002E8010(int j, int id, QVec *ofs);   /* ModelSugo6.c */
void func_002879C0(int k, int on, int x);       /* tu_0027C110.c */
void func_0028A5F0(int a, int k);               /* tu_00289F90.c */
void func_00297810(void);                       /* PartsSugo6.c */
int func_00297830(void);                        /* PartsSugo6.c */
int func_00297890(void);                        /* PartsSugo6.c */
void func_002978F0(void);                       /* PartsSugo6.c */
void func_00297A00(void);                       /* PartsSugo6.c */
void func_00299BF0(u8 k);                       /* PartsSugo6.c: the board UI mode */
void func_002E87B0(int c);                      /* ModelSugo6.c */
void func_002E8A80(int c);                      /* ModelSugo6.c */
int func_0033E6E0(int j, int k);                /* tu_0033BE60.c */

/* a new board UI mode k (tu_00327170.c's PS.f588 = PS.f587; PS.f587 = k; func_00299BF0(k)) */
#define T337_MODE(k) D_005C1818[0] = D_005C1817[0]; D_005C1817[0] = k; func_00299BF0(k)

/* ---- code ---- */

/* the vibration switch, materialised with branches (the guide's enum-typed 0 / 1 local) */
typedef enum { T337_OFF, T337_ON } T337Bool;

//@ func_00337D30 0x337d30
void func_00337D30(int j, int k, int pad)
{
    SgBits *f;
    int i;
    T337_GS->pl[j].f42 = pad;
    f = &T337_SG->pl[k].fl;
    if (f->b1) {
        T337Bool on;
        int v;
        T103Flags *fl;
        if (f->b2) {
            on = T337_OFF;
        } else {
            on = T337_ON;
        }
        func_001036C0(pad, on);
        v = f->b3 != 0;
        fl = &D_0043FA00[pad].fl;
        if (padn_ok(pad)) {
            fl->b3 = v ? 1 : 0;     /* `v != 0` gives the sltu in another register */
        }
    }
    for (i = 0; i < 16; i++) {
        T337_GS->pad[j].key[i] = T337_SG->pl[k].key[i];
    }
}

//@ func_00337ED0 0x337ed0
int func_00337ED0(int j, int k)
{
    switch (D_005BE133[0]) {
    case 0:
        D_005C1815[0].b7 = 0;
        D_005C1815[0].b0 = 0;
        D_005C181C[0] = j;
        D_005C181D[0] = k;
        T337_GS->pl[0].chara = T337_GAME->pl[j].kind;
        /* `0 ==` gives the original's `xor; sltiu` (with `!`: 96.6%) */
        T337_GS->pl[0].f44.b1 = 0 == T337_GAME->pl[j].f2C.b1;
        if (k < 4) {
            T337_GS->pl[1].chara = T337_GAME->pl[k].kind;
            T337_GS->pl[1].f44.b1 = 0 == T337_GAME->pl[k].f2C.b1;
        } else {
            T337_MODE(6);
            func_00337D30(0, j, T337_GAME->pl[j].f04);
            func_00337D30(1, j, T337_GAME->pl[j].f04);
            D_005BE128[0] = 0xB4;
            D_005BE133[0] = 6;
            break;
        }
        if (!T337_GAME->pl[j].f2C.b1) {
            func_00337D30(0, j, T337_GAME->pl[j].f04);
            func_00337D30(1, k, T337_GAME->pl[k].f04);
            T337_MODE(8);
            func_00297810();
            D_005BE133[0] = 2;
        } else if (!T337_GAME->pl[k].f2C.b1) {
            func_00337D30(0, j, T337_GAME->pl[j].f04);
            func_00337D30(1, k, T337_GAME->pl[k].f04);
            T337_MODE(8);
            func_00297810();
            D_005BE133[0] = 2;
        } else {
            D_005BE133[0]++;
            T337_MODE(7);
            D_005C181E[0] = 0;
            D_005C181F[0] = 0;
            func_00337D30(0, j, T337_GAME->pl[j].f04);
            if (T337_GAME->pl[j].f04 == T337_GAME->pl[k].f04) {
                int tbl[5] = {0, 4, 1, 2, 3};
                int i;
                for (i = 0; i < 5; i++) {
                    if (i != T337_GAME->pl[j].f04 && (D_0043FA00[tbl[i]].f64 & 1)) {
                        func_00337D30(1, k, tbl[i]);
                        break;
                    }
                }
            } else {
                func_00337D30(1, k, T337_GAME->pl[k].f04);
                D_005BE133[0] = 2;
                T337_MODE(8);
                func_00297810();
            }
        }
        break;
    case 1:
        {
            int b = 0;
            if (k < 4) {
                b = padn_trig(T337_GS->pl[1].f42);
            }
            if (b & 0x40) {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005C181F[0] = 1;
            }
        }
        if (D_005C181F[0] == 1) {
            D_005BE133[0]++;
            T337_MODE(8);
            func_00297810();
        }
        break;
    case 2:
        {
            int a = 0;
            int b = 0;
            if (T337_GAME->pl[j].f2C.b1) {
                a = padn_trig(T337_GS->pl[0].f42);
            }
            if (k < 4 && T337_GAME->pl[k].f2C.b1) {
                b = padn_trig(T337_GS->pl[1].f42);
            }
            if (a & 0x40) {
                if (func_00297830()) {
                    func_00244890(7, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
                if (!T337_GAME->pl[k].f2C.b1) {
                    func_00297890();
                }
            }
            if (b & 0x40) {
                if (!T337_GAME->pl[j].f2C.b1) {
                    func_00297830();
                }
                if (func_00297890()) {
                    func_00244890(7, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            }
        }
        if (D_005C1308[0] < 10 && D_005C1309[0] < 10) {
            D_005BE128[0] = 0xB4;
            D_005BE133[0]++;
        }
        break;
    case 3:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005BE133[0]++;
                T337_GS->pl[0].f43 = D_005C1308[0];
                T337_GS->pl[1].f43 = D_005C1309[0];
                func_00297810();
                D_005C1818[0] = D_005C1817[0];
                D_005C1817[0] = 9;
                func_002978F0();
                func_00299BF0(9);
            }
        }
        break;
    case 4:
        if (D_005C1817[0] == 0xA) {
            func_001BF590(0, 6, 8);
            func_0017C150();
            D_005BE133[0]++;
        }
        break;
    case 5:
        if (!ready_4E5BCE()) {
            func_0019DA50(0, 0);
            if (k < 4) {
                func_0019DA50(1, 0);
            }
            /* the price first (with the step first the base is computed after its store) */
            D_004E2FD6[0] = T337_GAME->sq[T337_GAME->pl[j].sq].price;
            D_005BE133[0] = 10;
        }
        break;
    case 6:
        if (padn_trig(T337_GS->pl[0].f42) & 0x40) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005C1818[0] = D_005C1817[0];
            D_005C1817[0] = 9;
            func_002978F0();
            func_00299BF0(9);
            D_005BE133[0]++;
        }
        break;
    case 7:
        if (D_005C1817[0] == 0xA) {
            D_005BE133[0] = 5;
            func_001BF590(0, 6, 8);
            func_0017C150();
        }
        break;
    }
    if (D_005BE133[0] >= 10) {
        if (k >= 4) {
            u64 n = D_004E2FD8[0];
            n += 1;
            D_004E2FD8[0] = T337_MIN(n, 19);
        }
        return 1;
    }
    return 0;
}

/* func_00338910: asm -- PARKED best 99.5% (step 5: the clamp join schedules the lui of D_005C1228 before the money store), staging/nonmatching/tu_00337D30/func_00338910.c */

/* func_00339300: asm -- PARKED best 99.5% (step 6: the clamp join schedules the lui of D_005C1228 before the money store), staging/nonmatching/tu_00337D30/func_00339300.c */
