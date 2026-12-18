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

void func_00352BB0(int side, int k);                /* tu_00352680 (asm) */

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

/* func_0024DB00: NON-MATCHING (83.0%, case 3: the saved registers and the reloaded 60.0f; cases 0-2 need opt_propagation off), best attempt in nonmatching/tu_0024DAA0/func_0024DB00.c */
INCLUDE_ASM("asm/nonmatchings/tu_0024DAA0", func_0024DB00);
