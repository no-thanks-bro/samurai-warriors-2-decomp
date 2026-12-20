/* func_0024C240 - PARKED (batch 282): best 100% here (MATCH, orig 361 insns, 3 runs), but only
 * with func_0024BF70 as the static C function defined above it: it keeps the func_001C5E80
 * result in t9 across the eight calls of func_0024BF70 (with func_0024BF70 as an extern / asm
 * function: 97.8%, one more saved register and a bigger frame). func_0024BF70 matches since
 * batch 290 (func_0024BF70.c here; the copy below is that form), so the row is complete in C.
 * The copy of func_0024BF70 below has no //@ tag (it is only the callee); its def parameter is
 * u16 (an int def adds an andi before every call: 87.3%) and so is its return (90.4% for the
 * helper itself; an int return with the u16 def 89.3%; this function matches with either).
 * What mattered: `Mov *mv = &c->m;` first and `a = mv->f30` (a = c->m.f30 first: 95.8%, a / t /
 * mv in the wrong s-registers; regwhatif: number mv after id, before a); no `default:` in the
 * switch (`default: return id;` puts the case constants into v0); the u16 return (int 38-50%);
 * the 0x6E re-pick as `if (func_00278060(c) || !(c->f13C & 0x20000)) id = ..; else return id;`;
 * the 0x5D test on mv->f30->f00 re-read (CSE'd with the compare above it); the switch's cases in
 * the reverse order of the original's compare chain.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/nonmatching/tu_0024BF70/func_0024C240.c --diff
 */
#include "common.h"
#include "types.h"          /* Chara, Mov, Act, D_004DEAB0 */
#include "tu_0024A2C0.h"    /* func_0024A500 */

/* ---- types (the views of staging/nonmatching/tu_0024BF70/func_0024BF70.c) ---- */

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
    u8 pad10[0xC];
    u8 f1C;             /* 0x1C (func_001C5E80's argument) */
} T24BMs;

typedef struct {
    u8 pad00[0x1C];
    u16 f1C;            /* 0x1C flags */
} T24BAtk;

#define T24B_GS ((GameState *)&D_004DEAB0)
#define T24B_A(c) ((c)->m.f30)
#define T24B_K(c) ((T24BAtk *)(c)->m.f30->f14)
#define T24B_MS(c) ((T24BMs *)(c)->f110)

int func_001C5E80(int i);               /* tu_001C5DE0.c */
void func_00151C00(Chara *o);           /* tu_00151020.c */
int func_00278060(Chara *c);            /* tu_00277F50.c */
u16 func_00278190(Chara *c);            /* tu_00277F50.c */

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

/* func_0024BF70 (staging/nonmatching/tu_0024BF70/func_0024BF70.c, MATCH since batch 290) as
   the static callee above it - no tag here; def and the return are u16 */
static u16 func_0024BF70(Chara *c, u16 def, int kind) {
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
        if (!(r->f28 & 0x800)) {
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
            } else if (id == 11) {
                if ((a->f18 & 4) && (a->f18 & 0x20)) {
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

/* the next action of a character kind < 0x3C whose action has flag 0x8000000 (tu_00151020.c's
   act_pick): the guard directions by the c->f13C bits (m == 0), the special guards, the
   lock-on / charge pick 0x6E, then the stagger action by the other character's action */
//@ func_0024C240 0x24c240
u16 func_0024C240(Chara *c, int *f, int m) {
    Mov *mv = &c->m;
    Act *a = mv->f30;
    u16 id = a->f00;
    Atk *t = a->f14;
    int k = func_001C5E80(T24B_MS(c)->f1C);
    Act *b;

    *f = 0;
    b = mv->fA8->m.f30;
    if (id == 0x60) {
        return id;
    }
    if ((c->f13C & 0x20) && (a->f18 & 2)) {
        id = 0x60;
    }
    if (m == 0 && (!(c->f13C & 0x1000000) || c->f14E < 2)) {
        if (c->f13C & 0x8000) {
            id = func_0024BF70(c, id, -1);
        }
        if (c->f13C & 1) {
            id = func_0024BF70(c, id, 1);
        }
        if (c->f13C & 0x10000) {
            id = func_0024BF70(c, id, -2);
        }
        if (c->f13C & 2) {
            id = func_0024BF70(c, id, 2);
        }
        if (c->f13C & 0x100000) {
            id = func_0024BF70(c, id, -0x20);
        }
        if (c->f13C & 0x20) {
            id = func_0024BF70(c, id, 0x20);
        }
    }
    if (k) {
        if (c->f13C & 0x20000) {
            id = func_0024BF70(c, id, -4);
        }
        if (func_0024A500(c)) {
            id = func_0024BF70(c, id, 4);
            c->f182 = 0;
        }
    } else if (c->b19C_1) {
        if (c->f13C & 0x20000) {
            id = func_0024BF70(c, id, -4);
        }
    } else if (func_0024A500(c)) {
        c->b19C_1 = 1;
        mv->f64 = 0.0f;
        *f = 1;
        func_00151C00(c);
        id = func_00278190(c);
    } else if (t == NULL && !func_00278060(c) && (a->f18 & 4) && !(b->f18 & 0x20) &&
               (c->f13C & 0x20000)) {
        id = 0x6E;
    }
    if (id != mv->f30->f00) {
        mv->f48 = 0.0f;
    }
    if (id == 0x6E) {
        if (func_00278060(c) || !(c->f13C & 0x20000)) {
            id = mv->f30->f00;
        } else {
            return id;
        }
    }
    if (id != mv->f30->f00) {
        return id;
    }
    if (t != NULL) {
        return id;
    }
    if ((a->f18 & 0x800) || mv->f30->f00 == 0x5D) {
        return id;
    }
    switch (b->f00) {
    case 0:
    case 1:
    case 2:
    case 0x14:
        id = 0x57;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x1D:
    case 0x13:
    case 0x1C:
        id = 0x58;
        break;
    case 8:
        id = 0x57;
        break;
    case 9:
    case 0xE:
        id = 0x5C;
        break;
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
        id = 0x5A;
        break;
    case 0x15:
        id = 0x59;
        break;
    case 0x16:
        id = 0x5E;
        break;
    case 0x17:
        id = 0x5F;
        break;
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
        id = 0x57;
        break;
    case 0x97:
        id = 0x5C;
        break;
    case 0x98:
    case 0x99:
    case 0x9A:
        id = 0x58;
        break;
    }
    return id;
}
