/* func_001A0580 - NON-MATCHING (batch 268): best 71.1% (orig 360 insns; `#pragma
 * opt_arithtransformation off` - without it 66.9%, 340 insns) against src/tu_0019E2E0.c
 * (a --variants file: the version below replaces the function's placeholder there).
 * What it is: give player p n experience points (f = 1: no item message, no level-up effects;
 * StatePostBattle.c 0x22B490 and ItemModel.c call it); returns 1 on a level-up.
 * Right already: the item-0x13 level switch (cases 1..4 written ascending), the message switch
 * on n (50 / 100 / 200 / 300), the three clamped 64-bit sums (pool 99999, +0x3E 5000, the
 * character's exp 99999 with n as u32), MAX((u64)x, (u64)k) - k twice, the max-level branch,
 * the level-up calls.
 * Diff class: (1) the original keeps the level copy l on the stack (`sq` at 0xA0, frame 0xB0;
 * ours keeps it in a register, frame 0xA0) - one more live value somewhere; (2) the item byte
 * fC5[0x13] is read through a fresh `D_004DEAB0 + chara * 0xEC` each time in the original
 * (4 reads, no CSE; the switch byte through c); ours shares some of these; (3) p ? 1 : 0 is
 * branchy in the original (an if / else gives it).
 * Tried (3 runs + the full pragma sweep): the item byte through GameState / the T1A0Gs view /
 * a T1A0Ch cast (16 combinations), the player fields through q or T1A0_GS->pl[p] (the latter
 * is right: the original addresses them from base + p * 0x48), p ? 1 : 0 as if / else or ?:.
 * Lead: an inline taking (chara, kind) for the item byte may stop the CSE; the extra live
 * value may be q kept to the end.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0019E2E0.c --variants nonmatching/tu_0019E2E0/func_001A0580.c --short --timeout 60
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

//@ func_001A0580 0x1A0580
//== best
#pragma push
#pragma opt_arithtransformation off
int func_001A0580(int p, int n, int f)
{
    T1A0Pl *q = &T1A0_GS->pl[p];
    T1A0Ch *c = &T1A0_GS->chara[q->chara];
    u8 lv = c->lv;
    int next;
    u8 l;
    int old;
    int r;
    int k;
    T1A0Hp *h;

    if (lv >= 0x31) {
        next = 100000;
    } else {
        next = ((T1A0Tbl *)D_00378680)->next[(u8)(lv + 1)];
    }
    l = lv;
    if (D_004E2F70[0] & 0x18) {
        return 0;
    }
    if (!f) {
        k = 6;
        if (t1a0_on(T1A0_GS->chara[q->chara].fC5[0x13])) {
            switch ((u8)(c->fC5[0x13] & ~0x80)) {
            case 1:
                k = 1;
                break;
            case 2:
                k = 3;
                break;
            case 3:
                k = 4;
                break;
            case 4:
                k = 5;
                break;
            }
        }
        switch (n) {
        case 50:
            func_002513E0((u8)p, 0x17, k);
            break;
        case 100:
            func_002513E0((u8)p, 0x18, k);
            break;
        case 200:
            func_002513E0((u8)p, 0x19, k);
            break;
        case 300:
            func_002513E0((u8)p, 0x1A, k);
            break;
        }
    }
    if (t1a0_on(T1A0_GS->chara[q->chara].fC5[0x13])) {
        n += (int)(0.1f * (n * (f32)(u32)((u8)(D_004DEAB0.chara[q->chara].fC5[0x13] & ~0x80) * D_0037A2B7[0])));
    }
    {
        u64 s = (u64)T1A0_GS->pl[p].f10 + n;
        if (s > 99999) {
            s = 99999;
        }
        T1A0_GS->pl[p].f10 = s;
    }
    {
        u64 s = (u64)T1A0_GS->pl[p].f3E + n;
        if (s > 5000) {
            s = 5000;
        }
        T1A0_GS->pl[p].f3E = s;
    }
    {
        u64 s = (u64)c->exp + (u32)n;
        if (s > 99999) {
            s = 99999;
        }
        c->exp = s;
    }
    if (lv >= 0x31) {
        int half = (((T1A0Tbl *)D_00378680)->next[0x31] - ((T1A0Tbl *)D_00378680)->next[0x30]) >> 1;
        if (T1A0_GS->pl[p].f10 < half) {
            return 0;
        }
        T1A0_GS->pl[p].f10 = MAX((u64)T1A0_GS->pl[p].f10, (u64)half) - half;
        if (!f) {
            func_001A0380(p);
        }
        return 0;
    }
    if (c->exp < next) {
        return 0;
    }
    l = (u8)(l + 1);
    r = func_0019F230(q->chara, l, 1);
    if (f) {
        return 1;
    }
    if (p) {
        k = 1;
    } else {
        k = 0;
    }
    h = T1A0_HP(k);
    old = h->f6 / T1A0_GS->pl[p].f3C;
    func_0019DA50(p, 1);
    if (old < h->f6 / T1A0_GS->pl[p].f3C) {
        func_00262740(p);
    }
    func_0019E2E0(p);
    func_001A0380(p);
    T1A0_GS->pl[p].f10 = MAX((u64)T1A0_GS->pl[p].f10, (u64)next) - next;
    k = 0;
    if ((u8)l % 3 == 0 && (u8)l < 0x13) {
        k = 1;
    }
    func_00201470(p, l, k, r);
    SPR(int, 0xD60) = 0;
    func_001CEF70(0x25, &D_00484350[p], 0, 0x204);
    return 1;
}
#pragma pop
