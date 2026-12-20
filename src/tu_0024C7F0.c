/* tu_0024C7F0 (0x24C7F0-0x24D360; its .rodata D_00389CA0 stays asm data, reached through the
 * extern): the level pick for a character of kind 0x3C and the guard motion -
 * func_0024C7F0 (static: the twin of tu_0024BF70's func_0024BF70 without the 0x800 test),
 * func_0024CA70 and func_0024D1D0 (both called from tu_00151020.c's act_pick). Assembled by
 * batch 281 Part C from the parked files of batch 254 / 282 and study 290 Part C.
 * func_0024C7F0 must stay static and defined above its callers: func_0024D1D0 matches only so
 * (it keeps t9 / t8 across the four calls); func_0024CA70 matches with it extern or static.
 */
#include "common.h"
#include "types.h"          /* Chara, Act, D_004DEAB0 */
#include "tu_0024A2C0.h"    /* func_0024A690 */
#include "tu_00258A10.h"    /* func_0025C020 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0CopyVector */

extern u32 D_005BD9C0[];        /* .bss [143] type bits per character (tu_00151020.c) */
extern u16 D_00389CA0[];        /* .rodata u16[3] 0x389CA0 (this row's only data, only user) */

/* the SPR LCG (tu_00151020.c's rand_sp) */
inline u32 rand_sp(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* Mov + 0x40 as an int (types.h's Mov has pad40 there) */
#define T24C_F40(mv) (*(int *)(mv)->pad40)
/* none of the four direction bits 0x4000000..0x20000000 */
#define T24C_NODIR(fl) (!((fl) & 0x4000000) && !((fl) & 0x8000000) && !((fl) & 0x10000000) && \
                        !((fl) & 0x20000000))

/* the actions 0x15 and 0xA..0xD */
inline int t24c_lr(u16 id) {
    if (id == 0x15 || (u32)(id - 0xA) < 4) {
        return 1;
    }
    return 0;
}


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
//@ func_0024C7F0 0x24c7f0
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

/* the next action of a character of kind 0x3C (tu_00151020.c's act_pick): by the action of
   the character it is linked to (mv->fAC), the c->f13C direction bits and the table
   D_00389CA0 (a random pick of three) */
//@ func_0024CA70 0x24ca70
u16 func_0024CA70(Chara *c, Atk *t) {
    Mov *mv = &c->m;
    Act *a = mv->f30;
    u16 id = a->f00;
    Chara *o = mv->fAC;

    if (o != NULL && ((o->m.f30->f18 & 0x800) || o->m.f30->f00 == 0x60)) {
        return id;
    }
    if (o != NULL && o->f14E < 2 && !(D_005BD9C0[c->f14E] & 0x80000) && func_0024A690(c)) {
        func_0025C020(0x13, c);
    }
    if (o != NULL) {
        if (o->b19C_1 && (c->f13C & 0x20000)) {
            if (a->f18 & 0x40020) {
                return id;
            }
            return id = 0x1C;
        }
        if (o->m.f30->f00 == 0x6E) {
            if (!(a->f18 & 0x20)) {
                if (a->f18 & 0x80) {
                    return 8;
                }
                if (a->f18 & 0x100) {
                    return 0;
                }
            }
            return id;
        }
    }
    if (!t24c_lr(id) && (a->f18 & 2) && (c->f13C & 0x80000)) {
        if (id == 7 || id == 0x13 || id == 0x1C) {
            id = 8;
        } else {
            id = 0x15;
        }
    }
    if ((c->f13C & 2) && (o == NULL || o->m.f30->f14 == NULL)) {
        if ((a->f18 & 4) && !(a->f18 & 0x20)) {
            if (a->f18 & 8) {
                if (T24C_F40(mv) > 0) {
                    vu0CopyVector(&mv->v20, &c->f70);
                    mv->b9C_1 = 1;
                    id = 0xF;
                    mv->f44 = 0.0f;
                    mv->f48 = 20.0f;
                } else {
                    id = 0x14;
                }
            } else {
                id = 0x14;
            }
        }
    }
    if (o != NULL) {
        if (o->m.f30->f00 == 0x55 || o->m.f30->f00 == 0x56) {
            u32 i;
            int n = 0;

            for (i = 0; i < 3; i++) {
                if (id != D_00389CA0[i]) {
                    n = 1;
                }
            }
            if (n == 0) {
                id = D_00389CA0[rand_sp() % 3];
            }
        }
        if (o->f14E >= 2 && (c->f13C & 0x1000000) && !c->b19E_2) {
            if (c->f13C & 0x8000) {
                id = func_0024C7F0(c, id, -0x41);
            }
            if (c->f13C & 1) {
                id = func_0024C7F0(c, id, 0x41);
            }
        }
    }
    if (id != mv->f30->f00) {
        return id;
    }
    switch (mv->f30->f00) {
    case 0:
    case 1:
    case 2:
        if (c->f13C & 0x4000000) {
            id = 3;
        } else if (c->f13C & 0x8000000) {
            id = 4;
        } else if (c->f13C & 0x10000000) {
            id = 5;
        } else if (c->f13C & 0x20000000) {
            id = 6;
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        if (T24C_NODIR(c->f13C)) {
            id = D_00389CA0[rand_sp() % 3];
        }
        break;
    case 7:
    case 0x13:
    case 0x1C:
        if (T24C_NODIR(c->f13C)) {
            id = 8;
        } else if (mv->f30->f00 == 0x1C && o != NULL && !o->b19C_1) {
            id = 0x13;
        }
        break;
    case 0xF:
        if (!(c->f13C & 0x10000)) {
            id = 0x10;
        }
        break;
    case 0x12:
        if (T24C_NODIR(c->f13C)) {
            id = 9;
        }
        break;
    case 0x15:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
        if (c->f13C & 0x4000000) {
            id = 0xA;
        } else if (c->f13C & 0x8000000) {
            id = 0xB;
        } else if (c->f13C & 0x10000000) {
            id = 0xC;
        } else if (c->f13C & 0x20000000) {
            id = 0xD;
        } else {
            id = 0x15;
        }
        if (!(c->f13C & 0x80000)) {
            id = D_00389CA0[rand_sp() % 3];
        }
        break;
    }
    return id;
}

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
