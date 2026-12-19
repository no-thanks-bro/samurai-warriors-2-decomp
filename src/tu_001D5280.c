/* tu_001D5280: written from scratch as a staging file (batch 268). The file map's row
   tu_001D5280 (0x1D5280-0x1D5740, 2 functions), between the staged tu_001D34B0
   (staging/tu_001D34B0.c) and src/tu_001D5740.c. Boundary: docs/notes/batch268.md,
   "Unit boundary: tu_001D5280".

   func_001D5280 draws a random voice / reaction index (0x10 rarest .. 0x17 most of the time)
   from the scratchpad LCG; func_001D5310 is its only caller. No data. */

#include "common.h"
#include "types.h"
#include "macros.h"         /* SPR */

/* ---- this unit ---- */

/* the game's LCG on the scratchpad word 0x15C (as Field.c fld_rand, PartsSugo6.c ps_rand) */
static inline u32 t1d5_rand(void)
{
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* 3 / 1000: 0x10, 10: 0xF, 50: 0xE, 270: 0xD, else 0x17 */
//@ func_001D5280 0x1D5280
static int func_001D5280(void)
{
    u32 r = t1d5_rand() % 1000;

    if (r < 3) {
        return 0x10;
    }
    if (r < 0xD) {
        return 0xF;
    }
    if (r < 0x3F) {
        return 0xE;
    }
    if (r < 0x14D) {
        return 0xD;
    }
    return 0x17;
}

/* ---- types ---- */

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_002F75C0.c's T2F7E) */
typedef struct T1D5E {
    struct T1D5E *f00;  /* 0x00 previous */
    struct T1D5E *f04;  /* 0x04 next */
    struct T1D5E *f08;  /* 0x08 the entry it targets */
    u8 pad0C[4];
    Unit88 *f10;        /* 0x10 its unit */
    u8 pad14[0x7F - 0x14];
    u8 f7F;             /* 0x7F place in its unit's list */
    u8 pad80[0xB8 - 0x80];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags */
} T1D5E; /* 0xC0 */

typedef enum { T1D5_FALSE, T1D5_TRUE } T1D5Bool;

#define T1D5_E(k) ((T1D5E *)&D_004E5BE0.e[k])

extern T1D5E D_004F5940[];      /* = D_004E5BE0.e (ItemModel.c) */
extern int D_004FC4E0[];        /* .bss: a unit index per player, 0x184 = none (tu_001D5740.c) */

/* ---- other units ---- */

void func_00165A90(Chara *o);                       /* tu_001652F0 */
Unit88 *func_001F4F70(Unit88 *u);                   /* tu_001F2180 (its T1F2U) */
void func_001DBC10(Unit88 *u);                      /* tu_001DB650 (asm) */
void func_001F9D80(u8 *c, u8 side, u8 n);           /* tu_001F6F20 */
void func_001F9E20(u8 *c, u8 side, u8 n);           /* tu_001F6F20 */

/* A character that is not a player (f14E >= 2) leaves the battle: its entry e[f178] is cut
 * out of its unit's entry list; a voice (f185, else a random one of func_001D5280) is played
 * at its position; with mode 0x180 and members left (f74) the rest of the list goes to the
 * unit func_001F4F70 picks (renumbered behind it, the member counts summed, at most 9) or,
 * when there is none, stays with the unit led by the next entry; with no members left the
 * unit is cleared. Batch 261 (6 runs: n an int, the clamp as `t > 9 ? 9 : t`, the slot
 * index an enum local). */
//@ func_001D5310 0x1d5310
void func_001D5310(Chara *o)
{
    T1D5E *e;
    T1D5E *prev;
    T1D5E *next;
    Unit88 *u;
    int n;

    if (o->f14E < 2) {
        return;
    }
    e = T1D5_E(o->f178);
    prev = e->f00;
    next = e->f04;
    e->f04 = NULL;
    e->f00 = NULL;
    u = e->f10;
    if (u == NULL) {
        func_00165A90(o);
        e->fBC = 0;
        e->fB8 = 0;
        return;
    }
    if (o->f185 < 0x17) {
        func_00255E90(o->f185, &o->fB0);
        o->f185 = 0x17;
    } else if (o->b19E_4 && !(D_004E2F70[0] & 8)) {
        int r = func_001D5280();
        if (r < 0x17) {
            func_00255E90(r, &o->fB0);
        }
    }
    o->b19E_4 = 0;
    func_00165A90(o);
    if (e->fB8 & 0x180) {
        n = u->f74;
        if (n != 0) {
            if ((u->flags & 0x200000) || (D_004E2F70[0] & 8)) {
                u->f14 = next - D_004F5940;
                next->fB8 |= 0x100;
                if (u->f74 > 0) {
                    u->f74--;
                }
            } else {
                Unit88 *v;
                T1D5E *p;
                T1D5E *q;
                u8 k;
                v = func_001F4F70(u);
                if (v != NULL) {
                    prev = T1D5_E(v->f14);
                    for (k = 1, p = next;; p = p->f04) {
                        p->f10 = v;
                        p->f7F = k++;
                        if (p->f04 == NULL) {
                            break;
                        }
                    }
                    q = prev->f04;
                    if (q != NULL) {
                        q->f00 = p;
                        p->f04 = q;
                        for (; q != NULL; q = q->f04) {
                            q->f7F = k++;
                        }
                    }
                    func_001DBC10(u);
                    func_001F5C10(u);
                    {
                        u8 t = n + v->f74;
                        v->f74 = t > 9 ? 9 : t;
                    }
                    func_001F9E20((u8 *)&v->f40, v->f79, n);
                } else {
                    u->f14 = next - D_004F5940;
                    next->fB8 |= 0x100;
                    if (u->f74 > 0) {
                        u->f74--;
                    }
                    func_001F9D80((u8 *)&u->f40, u->f79, 1);
                    func_001F5DC0(u);
                    p = next;
                    if (p != NULL) {
                        do {
                            if (p->f08 != NULL) {
                                p->fBC &= ~2;
                            }
                            p->f08 = NULL;
                            p = p->f04;
                        } while (p != NULL);
                    }
                }
            }
        } else {
            if (u->flags & 0x200000) {
                T1D5Bool i;
                if (D_004FC4E0[0] == u - D_004E5BE0.unit) {
                    i = T1D5_FALSE;
                } else {
                    i = T1D5_TRUE;
                }
                D_004FC4E0[i] = 0x184;
            }
            func_001DBC10(u);
            func_001F5C10(u);
            e->fBC = 0;
            e->fB8 = 0;
            return;
        }
    } else if (!(e->fB8 & 0x8400)) {
        if (u->f74 > 0) {
            u->f74--;
        }
        func_001F9D80((u8 *)&u->f40, u->f79, 1);
    }
    if (prev != NULL) {
        prev->f04 = next;
    }
    if (next != NULL) {
        next->f00 = prev;
    }
    e->fBC = 0;
    e->fB8 = 0;
}
