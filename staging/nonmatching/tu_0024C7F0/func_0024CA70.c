/* func_0024CA70 - batch 282: best 100% (MATCH, orig 472 insns, 3 runs) - a standalone file like
 * the other two of this row (no staging/tu_0024C7F0.c yet). Unlike func_0024D1D0 it does NOT
 * need func_0024C7F0 as C: it matches with func_0024C7F0 as an extern (= an INCLUDE_ASM
 * function of the same file, as here) and with the parked copy as the static C function above
 * it. So the row can be promoted with this function as C and the other two as INCLUDE_ASM.
 * What mattered: `(u32)(id - 0xA) < 4` in an inline bool (`id >= 0xA && id <= 0xD` gives two slti, the == chain two addiu fewer: 96.6%);
 * the lq / sq a2 copy of c->f70 is vu0CopyVector (a struct assignment folds the offsets);
 * `if (a->f18 & 0x40020) return id; return id = 0x1C;` (the addiu + daddu v0 pair and the own
 * jump to the epilogue; `if (!..) id = 0x1C; return id;` 96.2%); the switch with no default
 * on mv->f30->f00 (re-read, CSE'd with the test above it), its cases in the reverse order of
 * the original's compare chain; the u16 return (as func_0024D1D0's).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/nonmatching/tu_0024C7F0/func_0024CA70.c --diff
 */
#include "common.h"
#include "types.h"          /* Chara, Mov, Act, Atk */
#include "tu_0024A2C0.h"    /* func_0024A690 */
#include "tu_00258A10.h"    /* func_0025C020 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0CopyVector */

extern u32 D_005BD9C0[];        /* .bss [143] type bits per character (tu_00151020.c) */
extern u16 D_00389CA0[];        /* .rodata u16[3] 0x389CA0 (this row's only data, only user) */

/* the helper above it (staging/nonmatching/tu_0024C7F0/func_0024C7F0.c, MATCH since batch
   290, u16 return): this function matches with it as an extern (int or u16 return) and as the
   static C function above it */
u16 func_0024C7F0(Chara *c, u16 def, int kind);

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
