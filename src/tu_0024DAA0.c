/* tu_0024DAA0: written from scratch in staging (batch 242). The file map's row tu_0024DAA0
   (0x24DAA0-0x24DFE0, 3 functions) with its .data 0x36C370-0x36C390 (the time table of
   func_0024DB00, kept extern under its labels); boundary: docs/notes/batch242.md, "Unit
   boundary". The next function, 0x24DFE0, is tu_0024DFE0.c's.

   Item effects of a character (called from tu_00151020's func_0015AEF0 with the item
   record t):
   - func_0024DAA0 / func_0024DAD0: the status bits b19E_0 / b19E_1 for 600 frames (c->f15E;
     the second one also keeps the item's byte 0x19 in c->f1BF);
   - func_0024DB00: a random player buff by the item's level bits (0x20 / 0x10 / none: the
     tiers of rand % 100), its time from D_0036C370[level] (seconds), the flag bits 2 / 4 /
     0x10 in the player's word 0x1C of GameState.pl[side] and the longest time in 0x24 /
     0x28 / 0x30 (ItemModel.c's IM_TIMER), the item name (func_002513E0) and, for a player
     side, func_00352BB0. */

#include "common.h"
#include "types.h"          /* Chara, D_004DEAB0 */
#include "macros.h"         /* SPR */
#include "tu_00250FD0.h"    /* func_002513E0 */

/* ---- types ---- */

/* the item record the start functions read (tu_00151020's func_0015AEF0 passes it) */
typedef struct {
    u8 pad00[0x19];
    u8 f19;             /* 0x19 */
    u8 pad1A[0x2C - 0x1A];
    u32 f2C;            /* 0x2C flags (0x20 / 0x10: level) */
} T24DBItem;

/* GameState.pl[] as func_0024DB00 sees it (ItemModel.c's ImPl; types.h GsPlayer has pads at
   0x1C..0x3F) */
typedef struct {
    int chara;          /* 0x00 */
    u8 pad04[0x18];
    u32 f1C;            /* 0x1C buff flags 2 / 4 / 8 / 0x10 */
    u8 pad20[4];
    u32 f24;            /* 0x24 frames of buff 2 */
    u32 f28;            /* 0x28 frames of buff 4 */
    u32 f2C;            /* 0x2C frames of buff 8 */
    u32 f30;            /* 0x30 frames of buff 0x10 */
    u8 pad34[0x48 - 0x34];
} T24DBPl;              /* 0x48 */
typedef struct {
    u8 pad0[0x4340];
    T24DBPl pl[3];
} T24DBGs;
#define T24DB_GS ((T24DBGs *)&D_004DEAB0)

/* Chara byte past types.h's fields */
#define T24DB_F1BF(c) (*(u8 *)((u8 *)(c) + 0x1BF))

/* .data 0x36C370: the buff times in seconds per level, one row of 4 s16 per level */
extern s16 D_0036C370[][4];

/* ---- functions of other units ---- */

void func_00352BB0(int side, int k);                /* tu_00352680.c */

inline u32 t24db_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* ---- functions ---- */

//@ func_0024DAA0 0x24DAA0
void func_0024DAA0(Chara *c) {
    c->b19E_0 = 1;
    c->f15E = 600;
}

//@ func_0024DAD0 0x24DAD0
void func_0024DAD0(Chara *c, T24DBItem *t) {
    c->b19E_1 = 1;
    c->f15E = 600;
    T24DB_F1BF(c) = t->f19;
}

/* a buff's time in frames, D_0036C370 is in seconds */
#define T24DB_FRAMES(LV, K) (60.0f * D_0036C370[LV][K] / 60.0f)
/* one buff: its flag bit in WORD, its time TM = max(TM, V); V is computed before the flag is written */
#define T24DB_BUFF(WORD, TM, FLAG, V) \
    { \
        const int v = V; \
        u32 *tm; \
        WORD |= FLAG; \
        tm = &(TM); \
        if (*tm < v) { \
            *tm = v; \
        } \
    }

/* gives a player a random buff by the item's level: draws the kind, sets the flag bit and the
   longest time, shows the item name */
//@ func_0024DB00 0x24db00
void func_0024DB00(Chara *c, T24DBItem *t) {
    int side;
    int r;
    int k;
    int lv;
    side = c->f14E;
    r = t24db_rand() % 100;
    if (t->f2C & 0x20) {
        if (r < 50) {
            k = 0;
        } else if (r < 80) {
            k = 1;
        } else if (r < 95) {
            k = 2;
        } else {
            k = 3;
        }
        lv = 2;
    } else if (t->f2C & 0x10) {
        if (r < 20) {
            k = 0;
        } else if (r < 70) {
            k = 1;
        } else {
            k = 2;
        }
        lv = 1;
    } else {
        if (r < 15) {
            k = 0;
        } else if (r < 50) {
            k = 1;
        } else {
            k = 2;
        }
        lv = 0;
    }
    switch (k) {
    case 0:
        T24DB_BUFF(T24DB_GS->pl[side].f1C, T24DB_GS->pl[side].f24, 2, T24DB_FRAMES(lv, 0))
        func_002513E0(c->f14E, 9, 6);
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 0);
        }
        break;
    case 1:
        T24DB_BUFF(T24DB_GS->pl[side].f1C, T24DB_GS->pl[side].f28, 4, T24DB_FRAMES(lv, 1))
        func_002513E0(c->f14E, 0xB, 6);
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 1);
        }
        break;
    case 2:
        T24DB_BUFF(T24DB_GS->pl[side].f1C, T24DB_GS->pl[side].f30, 0x10, T24DB_FRAMES(lv, 2))
        func_002513E0(c->f14E, 0xF, 6);
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 2);
        }
        break;
    case 3: {
        const int v = T24DB_FRAMES(lv, 0);
        u32 *flags = &T24DB_GS->pl[side].f1C;
        T24DBPl *p = &T24DB_GS->pl[side];
        u32 *tm;

        *flags |= 2;
        tm = &p->f24;
        if (*tm < v) {
            *tm = v;
        }
        func_002513E0(c->f14E, 9, 6);
        T24DB_BUFF(*flags, p->f28, 4, T24DB_FRAMES(lv, 1))
        func_002513E0(c->f14E, 0xB, 6);
        T24DB_BUFF(*flags, p->f30, 0x10, T24DB_FRAMES(lv, 2))
        func_002513E0(c->f14E, 0xF, 6);
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 0);
            func_00352BB0(c->f14E, 1);
            func_00352BB0(c->f14E, 2);
        }
        break;
    }
    }
}
