/* tu_0024A750: written from scratch in staging (batch 334). The file map's row tu_0024A750
   (0x24A750-0x24BF70, 2 functions), between src/tu_0024A2C0.c and src/tu_0024BF70.c.

   The next action of a character kind >= 0x3C (tu_00151020.c's act_pick; tu_0024BF70.c is the same for the
   kinds < 0x3C): func_0024A750, the animation of the last motion record of a kind that fits the current
   action at a level, and its only caller func_0024AAE0 (0x1490, not decompiled yet).

   No data used by the C function (.rodata 0x389C98 belongs to func_0024AAE0). The type views are
   tu_0024BF70.c's. */

#include "common.h"
#include "types.h"          /* Chara, Mov, Act */

/* ---- types ---- */

typedef struct {
    u8 pad0[0xC];
    int f0C;            /* 0x0C number of f0C records */
} T24BHdr;
typedef struct {
    u8 pad00[2];
    u16 f02;            /* 0x02 animation */
    u8 pad04[0x20];
    s16 f24;            /* 0x24 kind */
    u16 f26;            /* 0x26 action id it follows (0 = any) */
    u32 f28;            /* 0x28 flags (0x800 = off) */
    u32 f2C;            /* 0x2C level bits 0x1000 << level */
} T24BRec;              /* 0x30 */
typedef struct {
    u8 pad0[4];
    T24BHdr *f04;       /* 0x04 */
    u8 pad08[4];
    T24BRec *f0C;       /* 0x0C */
} T24BMs;

typedef struct {
    u8 pad00[0x1C];
    u16 f1C;            /* 0x1C flags */
} T24BAtk;

/* Mov as this file reads it: the combo count at 0x40 (tu_0024A2C0.c's T24AMov) */
typedef struct {
    u8 pad00[0x40];
    int f40;            /* 0x40 */
} T24BMov;

/* the float at 0xE0 of a character (in types.h's pad0D0). Through the member's own address: a cast view of the
   whole Chara puts c + 0xE0 into a register before the loop */
#define T24B_FE0(c) (((QVec *)&(c)->pad0D0[0x10])->x)

#define T24B_A(c) ((c)->m.f30)
#define T24B_K(c) ((T24BAtk *)(c)->m.f30->f14)
#define T24B_MS(c) ((T24BMs *)(c)->f110)

/* |a| through the EE abs.s instruction (tu_00151020.c's fabsf_ee) */
inline float t24b_fabs(float a) {
    float r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(a));
    return r;
}

/* a record fits the level: no level bits, or the bit of level lv (> 0) */
inline int t24b_lv(T24BRec *r, int lv) {
    if (!(r->f2C & 0x7F000)) {
        return 1;
    }
    if (lv > 0) {
        lv += 11;
        if (r->f2C & (1 << lv)) {
            return 1;
        }
    }
    return 0;
}

/* ---- functions ---- */

/* the animation of the last record of kind `kind` that fits the current action at level lv, def if none */
//@ func_0024A750 0x24a750
u16 func_0024A750(Chara *c, u16 def, int kind, int lv) {
    T24BMov *mv = (T24BMov *)&c->m;
    Act *a = T24B_A(c);
    T24BMs *ms = T24B_MS(c);
    T24BAtk *k = T24B_K(c);
    int n = ms->f04->f0C;
    T24BRec *r;
    int i;

    if (n == 0) {
        return def;
    }
    r = &ms->f0C[n - 1];
    for (i = 0; i < n; i++, r--) {
        if (r->f24 != kind) {
            continue;
        }
        if (r->f28 & 0x800) {
            continue;
        }
        if (k) {
            if (kind == 1 && (a->f1C & 0x40)) {
                def = 0xAE;
                break;
            }
            if (t24b_lv(r, lv) && r->f26 == a->f00) {
                def = r->f02;
                break;
            }
            if ((k->f1C & 1) && r->f26 == 0 && (a->f18 & 4) && !(a->f18 & 0x10000000) && !(a->f18 & 0x20)) {
                def = r->f02;
                break;
            }
        } else {
            u16 id = r->f26;
            if (id == 0) {
                if ((a->f18 & 4) && !(a->f18 & 0x10000000) && !(a->f18 & 0x20)) {
                    def = r->f02;
                    break;
                }
            } else if (id == 5) {
                if (kind == 1 && a->f00 == 5 && mv->f40 >= 3) {
                    def = 0xAE;
                    break;
                }
            } else if (id == 11) {
                if ((a->f18 & 4) && (a->f18 & 0x20)) {
                    int air = c->m.b9C_1 ? c->m.f44 <= 0.0f : 0; /* the ?: gives the original's branches, && does not */
                    if (air && t24b_fabs(c->f40.y - T24B_FE0(c)) <= 50.0f) {
                        continue;
                    }
                    def = r->f02;
                    break;
                }
            } else if (id == 0x48) {
                if ((c->f13C & 0x40000) && (a->f18 & 4) && (a->f18 & 0x10000000) && t24b_lv(r, lv)) {
                    def = r->f02;
                    break;
                }
            } else {
                if (t24b_lv(r, lv) && id == a->f00) {
                    def = r->f02;
                    break;
                }
            }
        }
    }
    return def;
}

/* func_0024AAE0: asm */
