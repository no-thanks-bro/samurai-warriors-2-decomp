/* tu_0033A640: written from scratch as a staging file (batch 264). The file map's row
   tu_0033A640 (0x33A640-0x33AAC0, 1 function). Boundary: docs/notes/batch264.md,
   "Unit boundary: tu_0033A640".

   The battle entries' routine of event mode 4 (tu_0020A1F0's func_0020CBF0 switches on
   D_004E2DC8[0]: 0 / 1 tu_0033B5C0, 2 tu_00339C10, 3 tu_0033A180, 4 func_0033A640, 5
   tu_0033AAC0). The same square fields as mode 2 (D_004CA840, .bss of the sc_ctrl.c row;
   tu_00339C10.c's T339Map): after an attack (fBC 0x200000) the side's current square moves
   one step sideways (column 0 right, 2 left, 1 a random side) and the entry advances (fBC 4);
   an advancing entry takes the first taken square of its row and moves a row down. The entry
   walks to the square's point (past the last row: to its own x at z 63750), stepping 2000
   back when the way is blocked (func_001FB880); there it attacks or waits.

   The entry view T33A6E is tu_0020A1F0.c's T20AE. No data of its own. */

#include "common.h"
#include "types.h"          /* Chara, QVec */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0CopyVector */

/* ---- types ---- */

/* an x / z pair (tu_0020A1F0.c's T20AXZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T33A6XZ;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_0020A1F0.c's T20AE) */
typedef struct {
    u8 pad00[0x14];
    Chara *f14;         /* 0x14 its character */
    T33A6XZ f18;        /* 0x18 x / z of f20 */
    QVec f20;           /* 0x20 goal position */
    u8 pad30[0x78 - 0x30];
    u16 f78;            /* 0x78 timer */
    u8 pad7A[3];
    u8 f7D;             /* 0x7D state */
    u8 pad7E[0xB8 - 0x7E];
    u32 fB8;            /* 0xB8 mode flags (4: side 0) */
    u32 fBC;            /* 0xBC flags (4: advancing, 0x200000: attacked; bits 6..18 a field) */
} T33A6E; /* 0xC0 */

/* the two sides' square fields (D_004CA840, .bss; tu_00339C10.c's T339Map) */
typedef struct {
    u32 f00;            /* 0x00 */
    u32 cur[2];         /* 0x04 the current square of each side */
    u8 cell[2][0x30];   /* 0x0C the squares of each side (rows of 3; nonzero = taken) */
} T33A6Map;

extern T33A6Map D_004CA840;

/* the unit's boolean (tu_0020A1F0.c's T20ABool): a 0 / 1 value assigned in two arms keeps
   its branches */
typedef enum { T33A6_FALSE, T33A6_TRUE } T33A6Bool;

/* ---- functions of other units ---- */

void func_0020AA80(T33A6E *e);                      /* tu_0020A1F0.c (T20AE *) */
void func_0020D840(T33A6E *e, int k);               /* tu_0020A1F0 (asm) */
void func_0020D890(T33A6E *e);                      /* tu_0020A1F0.c */
int func_0020F9B0(T33A6E *e);                       /* tu_0020A1F0.c */
void func_0020FB70(T33A6E *e, T33A6XZ *p);          /* tu_0020A1F0.c */
void func_00278750(T33A6E *e, int k);               /* tu_00277F50.c (T20AE *) */
int func_001FB880(void *a, void *b);                /* StgTexture.c */

/* ---- helpers (tu_0020A1F0.c's forms) ---- */

/* the LCG of the scratchpad seed 0x15C */
static inline u32 t33a6_rand(void) {
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}

/* stop the character: clear its move flags, copy the zero vector of the scratchpad */
static inline void t33a6_stop(Chara *c) {
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t33a6_state(T33A6E *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* the entry's side: 0 with the mode flag 4, else 1 */
static inline T33A6Bool t33a6_side(T33A6E *e) {
    if (e->fB8 & 4) {
        return 0;
    }
    return 1;
}

/* ---- functions ---- */

/* mode 4 (see the head comment) */
/* func_0033A640: asm -- PARKED best 69.0% (staging/nonmatching/tu_0033A640/func_0033A640.c) */
