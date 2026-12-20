/* func_0024BF70 - batch 290 (study, Part C): best 100% (MATCH, orig 177 insns, 3 forms);
 * batch 254: 90.4%. Standalone (no staging/tu_0024BF70.c yet). With it the row tu_0024BF70 is
 * complete in C: func_0024C240.c here matches with this function as the static C function above
 * it (that file's copy is this form). def and the return are u16 (batch 282).
 * What made it match - two separate misses:
 * - The first block: declare and load `Act *a` before `T24BMs *ms` (a = c->m.f30 first). With
 *   ms first, the scheduler that runs before register allocation puts the ms->f04 load between
 *   the ori and the mtc1 of the 0.0001f constant, so ms->f04 cannot share v1 with the constant
 *   (regwhatif: "the interference graph differs", r57 / r61). 48 of the 120 orders of the five
 *   initialised locals match - none with ms first.
 * - The loop preheader: t24b_lv does `lv += 11;` on its own parameter and shifts by it
 *   (`1 << lv`). With `1 << (lv + 11)` the front end hoists the level bit out of the loop itself
 *   (a temporary numbered before the 0x7F000 mask, which only the back end hoists); with the
 *   parameter written inside the inline the front end leaves it, the back end hoists the mask,
 *   lv + 11, the 1 and the shift in loop order, and the registers are the original's (regwhatif:
 *   "number r127 (the mask) before r120 (the 1)").
 * Batch 254 tried: side as u8 / int, the 6 orders of r / i / lv, hd = ms->f04 as a local,
 * t24b_lv nested / with an ok flag / with (lv, r) parameters / on the flags word, the pragmas.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/nonmatching/tu_0024BF70/func_0024BF70.c --diff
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

/* the animation of the last record of kind `kind` (flag 0x800) that fits the current action
   at c's level, def if none */
//@ func_0024BF70 0x24BF70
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

