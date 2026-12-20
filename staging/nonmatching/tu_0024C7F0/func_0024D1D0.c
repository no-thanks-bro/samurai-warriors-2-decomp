/* func_0024D1D0 - PARKED (batch 254): 100% MATCH here, but only with func_0024C7F0 as the
 * static C function defined above it (it keeps t9 / t8 across the four calls - the brief's
 * static-callee rule). func_0024C7F0 matches since batch 290 (func_0024C7F0.c here; the copy
 * below is that form, with the u16 return); the copy has no //@ tag (it is only the callee).
 * Found: the return type is u16 (int adds an andi at the end; tu_00151020.c declares
 * `int func_0024D1D0(Chara *o, Atk *t)` - its caller func_0015C240 returns the value on), the
 * guard kinds 0..4 are a switch with a break (an if-chain gives sltiu; `return` in the case
 * 91.9%), func_0024C7F0's def parameter is u16 (an int adds andi before every call).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/nonmatching/tu_0024C7F0/func_0024D1D0.c --diff
 */
#include "common.h"
#include "types.h"          /* Chara, Act, D_004DEAB0 */

/* ---- types (the views of staging/nonmatching/tu_0024A750/func_0024A750.c) ---- */

/* the motion set (Chara.f110; tu_00151020.c's MotSet / MotHdr / Mot30) */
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

/* the attack record of an action (Act.f14; types.h Atk) as this file reads it */
typedef struct {
    u8 pad00[0x1C];
    u16 f1C;            /* 0x1C flags */
} T24BAtk;

/* the game state through a cast view (one base register; types.h's D_004DEAB0 note) */
#define T24B_GS ((GameState *)&D_004DEAB0)

/* the current action, its attack record, the motion set's records */
#define T24B_A(c) ((c)->m.f30)
#define T24B_K(c) ((T24BAtk *)(c)->m.f30->f14)
#define T24B_MS(c) ((T24BMs *)(c)->f110)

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

/* the animation of the last record of kind `kind` that fits the current action at c's level,
   def if none */
static u16 func_0024C7F0(Chara *c, u16 def, int kind) {
    Act *a = T24B_A(c);
    T24BMs *ms = T24B_MS(c);
    T24BAtk *k = T24B_K(c);
    int n = ms->f04->f0C;
    u32 side = c->f14E;
    int i;
    T24BRec *r;
    int lv;

    if (c->f168 > 0.0001f && c->f18B == 2) {
        lv = 7;
    } else {
        if (side < 2) {
            lv = T24B_GS->chara[T24B_GS->pl[side].chara].f28;
        } else if (c->b19C_7) {
            lv = T24B_GS->chara[T24B_GS->pl[c->f15B].chara].f28;
        } else {
            lv = 0x31;
        }
        lv /= 3;
        lv = (lv < 6) ? lv : 6;
    }
    if (n == 0) {
        return def;
    }
    r = &ms->f0C[n - 1];
    for (i = 0; i < n; i++, r--) {
        if (r->f24 != kind) {
            continue;
        }
        if (k) {
            if (t24b_lv(r, lv) && r->f26 == a->f00) {
                def = r->f02;
                break;
            }
        } else {
            u16 id = r->f26;
            if (id == 0) {
                if ((a->f18 & 4) && !(a->f18 & 0x20)) {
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

/* func_0024CA70: asm */

/* the guard motion: the picks of the guard directions (c->f13C bits) for a player-less
   character, then the guard kind 0..4 by the flags when the action stays */
//@ func_0024D1D0 0x24D1D0
u16 func_0024D1D0(Chara *c, Atk *t) {
    Mov *m = &c->m;
    u16 id = c->m.f30->f00;

    if (c->f14E >= 2 && !c->b19E_2) {
        if (c->f13C & 0x8000) {
            id = func_0024C7F0(c, id, -1);
        }
        if (c->f13C & 1) {
            id = func_0024C7F0(c, id, 1);
        }
        if (c->f13C & 0x10000) {
            id = func_0024C7F0(c, id, -2);
        }
        if (c->f13C & 2) {
            id = func_0024C7F0(c, id, 2);
        }
    }
    if (id != m->f30->f00) {
        return id;
    }
    switch (m->f30->f00) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        if (c->f13C & 0x10000000) {
            id = 4;
        } else if (c->f13C & 0x20000000) {
            id = 3;
        } else if (c->f13C & 0x4000000) {
            id = 1;
        } else if (c->f13C & 0x8000000) {
            id = 2;
        } else {
            id = 0;
        }
        break;
    }
    return id;
}
