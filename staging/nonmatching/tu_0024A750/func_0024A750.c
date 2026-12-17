/* func_0024A750 - NON-MATCHING (batch 242): best 44.3% (136 bad, orig 228 / compiled 224 insns)
 * standalone (no staging/tu_0024A750.c yet: its two functions are asm); diff class: register allocation plus two hoisted
 * addresses - the control flow, the inline t24b_lv (with its stray nops) and the constants are
 * the original's. The original keeps &c->m in t9, the action in t8, its attack record in t7, the
 * record count in t6, i / r in s0 / s1 and its temporaries in s2..s4, and reads c->fE0 and
 * c->m.f44 as lwc1 0xE0(a0) / 0x224(a0) in the loop; ours hoists a0 + 0xE0 (the T24BCh cast
 * view) and a0 + 0x220 (the Mov cast view's f40) into registers, which shifts every register.
 * Also `daddiu a1, zero, 0xAE` (ours addiu: a 64-bit def or return type?).
 * Tried (3 runs + the core pragma sweep): locals for the action / attack / Mov / count in all
 * 24 declaration orders (no change: 39.9%), no locals (macros; 44.3%).
 * Untried: m = &c->m as a local Mov * with f40 through it, fE0 through a QVec view at 0xD0 /
 * 0xE0, def as s64 / u64 (the daddiu).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/nonmatching/tu_0024A750/func_0024A750.c --diff
 */
#include "common.h"
#include "types.h"          /* Chara, Mov, Act */

/* ---- types ---- */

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

/* Mov as this file reads it: the combo count at 0x40 (tu_0024A2C0.c's T24AMov) */
typedef struct {
    u8 pad00[0x40];
    int f40;            /* 0x40 */
} T24BMov;

/* Chara as this file reads it: the float at 0xE0 (in types.h's pad0D0) */
typedef struct {
    u8 pad000[0xE0];
    f32 fE0;            /* 0x0E0 */
} T24BCh;
#define T24B_FE0(c) (((T24BCh *)(c))->fE0)

/* the current action, its attack record, the motion set's records */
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
    if (lv > 0 && (r->f2C & (1 << (lv + 11)))) {
        return 1;
    }
    return 0;
}

/* ---- functions ---- */

//@ func_0024A750 0x24A750
static int func_0024A750(Chara *c, int def, int kind, int lv) {
    T24BRec *r;
    int i;
    if (T24B_MS(c)->f04->f0C == 0) {
        return def;
    }
    r = &T24B_MS(c)->f0C[T24B_MS(c)->f04->f0C - 1];
    for (i = 0; i < T24B_MS(c)->f04->f0C; i++, r--) {
        if (r->f24 != kind) {
            continue;
        }
        if (r->f28 & 0x800) {
            continue;
        }
        if (T24B_K(c)) {
            if (kind == 1 && (T24B_A(c)->f1C & 0x40)) {
                def = 0xAE;
                break;
            }
            if (t24b_lv(r, lv) && r->f26 == T24B_A(c)->f00) {
                def = r->f02;
                break;
            }
            if ((T24B_K(c)->f1C & 1) && r->f26 == 0 && (T24B_A(c)->f18 & 4) &&
                !(T24B_A(c)->f18 & 0x10000000) && !(T24B_A(c)->f18 & 0x20)) {
                def = r->f02;
                break;
            }
        } else {
            u16 id = r->f26;
            if (id == 0) {
                if ((T24B_A(c)->f18 & 4) && !(T24B_A(c)->f18 & 0x10000000) && !(T24B_A(c)->f18 & 0x20)) {
                    def = r->f02;
                    break;
                }
            } else if (id == 5) {
                if (kind == 1 && T24B_A(c)->f00 == 5 && ((T24BMov *)&c->m)->f40 >= 3) {
                    def = 0xAE;
                    break;
                }
            } else if (id == 11) {
                if ((T24B_A(c)->f18 & 4) && (T24B_A(c)->f18 & 0x20)) {
                    if (c->m.b9C_1 && c->m.f44 <= 0.0f && t24b_fabs(c->f40.y - T24B_FE0(c)) <= 50.0f) {
                        continue;
                    }
                    def = r->f02;
                    break;
                }
            } else if (id == 0x48) {
                if ((c->f13C & 0x40000) && (T24B_A(c)->f18 & 4) && (T24B_A(c)->f18 & 0x10000000) &&
                    t24b_lv(r, lv)) {
                    def = r->f02;
                    break;
                }
            } else {
                if (t24b_lv(r, lv) && id == T24B_A(c)->f00) {
                    def = r->f02;
                    break;
                }
            }
        }
    }
    return def;
}
