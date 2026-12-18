/* tu_001A0380: written from scratch as a staging file (batch 268). The file map's row
   tu_001A0380 (0x1A0380-0x1A0B20, 2 functions), before the row tu_001A0B20 (not part of this
   batch). Boundary: docs/notes/batch268.md, "Unit boundary: tu_001A0380".

   Player rewards: func_001A0380 raises four of the player's counters (the words at +0x24 ..
   +0x30 of GsPlayer, each marked in the bit mask at +0x1C) to at least 300 x (1 + the
   character's item 0x26 level / the .rodata divisor D_0037A34F, as ItemModel.c), then calls
   func_001D7F30 on the player's Chara. Data: D_0037A34F (.rodata, another unit's byte table:
   ItemModel.c reads it too) stays extern. */

#include "common.h"
#include "types.h"          /* GameState D_004DEAB0, Chara D_00484350, D_004E5BE0, D_00378680 */
#include "tu_00250FD0.h"    /* func_002513E0 */
#include "effect.h"         /* func_001CEF70 */
#include "macros.h"         /* SPR */

/* ---- other units ---- */

extern u8 D_0037A34F[];             /* .rodata, one byte (ItemModel.c) */
extern u8 D_0037A2B7[];             /* .rodata, one byte (ItemModel.c's D_0037A30F row) */
void func_001D7F30(Chara *o);       /* tu_001D5740.c */
int func_0019F230(int ch, int lv, int f);   /* tu_0019F230 (asm) */
void func_00262740(int p);          /* asm */
void func_00201470(int p, int lv, int f, int a);    /* asm */

/* ---- this unit ---- */

/* the player record (GsPlayer) as these functions use it */
typedef struct {
    int chara;          /* 0x00 */
    u8 pad04[0x10 - 0x04];
    u32 f10;            /* 0x10 experience pool, at most 99999 */
    u8 pad14[0x1C - 0x14];
    u32 f1C;            /* 0x1C bit k: f20[k] set */
    u32 f20[5];         /* 0x20 */
    u8 pad34[0x3C - 0x34];
    s16 f3C;            /* 0x3C divisor of the strength word */
    u16 f3E;            /* 0x3E at most 5000 */
    u8 pad40[0x48 - 0x40];
} T1A0Pl; /* 0x48 */

/* the character record (GameChara) as func_001A0580 uses it */
typedef struct {
    u8 pad00[0x24];
    u32 exp;            /* 0x24 experience (GameChara.f24), at most 99999 */
    u8 lv;              /* 0x28 level 0..0x31 (GameChara.f28) */
    u8 pad29[0xC5 - 0x29];
    u8 fC5[0xEC - 0xC5];    /* 0xC5 a byte per item kind */
} T1A0Ch; /* 0xEC */
typedef struct {
    T1A0Ch chara[0x24];     /* 0x0000 */
    u8 pad2130[0x4340 - 0x24 * 0xEC];
    T1A0Pl pl[2];           /* 0x4340 */
} T1A0Gs;
#define T1A0_GS ((T1A0Gs *)&D_004DEAB0)

/* the unit entry's strength block (Big4E5BE0.e[k] + 0x80; tu_001A1CA0's T1A1Hp) */
typedef struct {
    s16 max;            /* 0x0 */
    s16 f2;
    s16 cur;            /* 0x4 */
    s16 f6;             /* 0x6 */
} T1A0Hp;
#define T1A0_HP(k) ((T1A0Hp *)(D_004E5BE0.e[k].data + 0x80))

/* experience needed for level l (.rodata u32 table at D_00378680 + 0x1D28, 0x32 words) */
typedef struct {
    u8 pad[0x1D28];
    u32 next[0x32];     /* 0x1D28 */
} T1A0Tbl;
#define T1A0_NEXT(l) (((u32 *)(D_00378680 + 0x1D28))[l])

/* item byte: bits 0..6 the level, bit 7 off-switch (ItemModel.c im_on) */
static inline int t1a0_on(u8 x)
{
    return x == 0 ? 0 : (x & 0x80) == 0;
}

/* mark counter k and raise it to at least v */
static inline void t1a0_raise(T1A0Pl *q, int k, u32 v)
{
    u32 *f = &q->f20[k];
    q->f1C |= 1 << k;
    if (*f < v) {
        *f = v;
    }
}

void func_001A0380(int pl);

/* func_001A0380: asm -- PARKED best 62.2% (the flag word's address in a register), staging/nonmatching/tu_001A0380/func_001A0380.c */

/* func_001A0580: asm -- PARKED best 71.1% (frame 0xA0 vs 0xB0, item-byte CSE), staging/nonmatching/tu_001A0380/func_001A0580.c */
