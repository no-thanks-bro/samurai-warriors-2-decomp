/* func_0024DB00 - NON-MATCHING (batch 242): best 83.0% (64 bad, orig 312 / compiled 311 insns), standalone file (the same
 * after the promotion, batch 243); diff class: case 3 (all three buffs) only - the
 * original keeps p = &pl[side] in s0 and &p->f1C in s1, indexes the three tables by labels
 * D_0036C372 / D_0036C374 + lv * 8 (s2) and reloads 60.0f (lui 0x4270) in each block; ours keeps
 * 60.0f in $f20 over the calls (an extra swc1 / frame 0x60). Cases 0 / 1 / 2 match exactly with
 * `#pragma opt_propagation off` and the table value read into a local first (macro T24DB_TIMER).
 * Without the pragma: best 65.7% (the table chain needs a volatile pin; the cases' statements are
 * forward-substituted in any order). Tried (12 runs + the core pragma sweep): statement orders of
 * the buff (all 6), inline helpers taking the value / pointers in any order, u32 / int value (u32
 * gives the long float->u32 sequence: int it is), the table as s16 [][4] / folded index /
 * separate labels (labels + volatile pin: 61.4%), case 3 through p / p + f1C pointer.
 * Untried: case 3 with the 60.0f in a local f32 written per block; opt_propagation off plus
 * opt_common_subs off around case 3 only (not possible inside one function - an inline for case 3).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/tu_0024DAA0/func_0024DB00.c --diff
 */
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

//@ func_0024DB00 0x24DB00
#define T24DB_TIMER(F, FLAG, J) \
    { \
        int s = D_0036C370[lv][J]; \
        u32 *tm; \
        int v; \
        v = 60.0f * s / 60.0f; \
        tm = &T24DB_GS->pl[side].F; \
        T24DB_GS->pl[side].f1C |= FLAG; \
        if (*tm < v) { \
            *tm = v; \
        } \
    }
#define T24DB_TIMERP(F, FLAG, J) \
    { \
        int s = D_0036C370[lv][J]; \
        u32 *tm; \
        int v; \
        v = 60.0f * s / 60.0f; \
        tm = &p->F; \
        p->f1C |= FLAG; \
        if (*tm < v) { \
            *tm = v; \
        } \
    }
#define T24DB_TIMERQ(F, FLAG, J) \
    { \
        int s = D_0036C370[lv][J]; \
        u32 *tm; \
        int v; \
        v = 60.0f * s / 60.0f; \
        tm = &p->F; \
        *f |= FLAG; \
        if (*tm < v) { \
            *tm = v; \
        } \
    }

#pragma push
#pragma opt_propagation off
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
        T24DB_TIMER(f24, 2, 0)
        func_002513E0(c->f14E, 9, 6);
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 0);
        }
        break;
    case 1:
        T24DB_TIMER(f28, 4, 1)
        func_002513E0(c->f14E, 0xB, 6);
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 1);
        }
        break;
    case 2:
        T24DB_TIMER(f30, 0x10, 2)
        func_002513E0(c->f14E, 0xF, 6);
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 2);
        }
        break;
    case 3:
        {
            T24DBPl *p = &T24DB_GS->pl[side];
            u32 *f = &p->f1C;
            T24DB_TIMERQ(f24, 2, 0)
            func_002513E0(c->f14E, 9, 6);
            T24DB_TIMERQ(f28, 4, 1)
            func_002513E0(c->f14E, 0xB, 6);
            T24DB_TIMERQ(f30, 0x10, 2)
            func_002513E0(c->f14E, 0xF, 6);
        }
        if (c->f14E < 2) {
            func_00352BB0(c->f14E, 0);
            func_00352BB0(c->f14E, 1);
            func_00352BB0(c->f14E, 2);
        }
        break;
    }
}
#pragma pop
