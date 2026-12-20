/* func_001A0380 - NON-MATCHING (batch 268): best 62.2% (52 bad, orig 125 / compiled 127 insns)
 * against src/tu_0019E2E0.c (a --variants file: the version below replaces the
 * function's placeholder there). Diff class: the flag word GsPlayer +0x1C - the original keeps
 * its address (D_004DEAB0 + pl * 0x48 + 0x435C, from the base, not from q) in t0 and does the
 * first `|= 2` before the float-to-u32 conversion of 300 * m (the store sits in the bc1t delay
 * slot), the next three through t0; ours reads / writes it as q->f1C each time (2 insns more
 * and the registers shifted from there). The head (chara byte, the 1 + level / D_0037A34F
 * factor), the counter pointers and the four compares are the original's.
 * Tried (7 runs + the full pragma sweep, nothing above 62.2%): v converted once before four
 * raises (46.5%), the compare written either way, the counter as q->f20[k] or a pointer
 * (the pointer is right), the float passed to the inline (the conversion then CSEs: 62.2%),
 * the flag word as a pointer parameter / local (&q->f1C, &gs->pl[pl] cast, the global macro:
 * 52.7-65.9% with D_004DEAB0 loaded a second time), a macro body.
 * Lead: something must make `&...f1C` a common subexpression from the GameState base before
 * the conversion; untried: a GsPlayer member f1C / f20[] in include/types.h (the real-build
 * lane) instead of the T1A0Pl cast view, an inline with (gs, pl, k) that takes &f1C first.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0019E2E0.c --variants nonmatching/tu_0019E2E0/func_001A0380.c --short
 */
/* ---- the context of batch 268's staging/tu_001A0380.c (joined into tu_0019E2E0 in batch 269) ---- */
#include "tu_00250FD0.h"    /* func_002513E0 */

extern u8 D_0037A34F[];             /* .rodata, one byte (ItemModel.c) */
extern u8 D_0037A2B7[];             /* .rodata, one byte (ItemModel.c's D_0037A30F row) */
void func_001D7F30(Chara *o);       /* tu_001D5740.c */
int func_0019F230(int ch, int lv, int f);   /* tu_0019E2E0 (asm; its callers disagree) */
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

//@ func_001A0380 0x1A0380
//== best
void func_001A0380(int pl)
{
    GameState *gs = &D_004DEAB0;
    T1A0Pl *q = (T1A0Pl *)&gs->pl[pl];
    u8 x = gs->chara[q->chara].fC5[0x26];
    f32 m = 1.0f;

    if (t1a0_on(x)) {
        m += (f32)(u8)(x & ~0x80) / (f32)D_0037A34F[0];
    }
    t1a0_raise(q, 1, 300.0f * m);
    t1a0_raise(q, 2, 300.0f * m);
    t1a0_raise(q, 4, 300.0f * m);
    t1a0_raise(q, 3, 300.0f * m);
    func_001D7F30(&D_00484350[pl]);
}
