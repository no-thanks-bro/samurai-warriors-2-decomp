/* tu_001A1CA0: written from scratch as a staging file (batch 268). The file map's row
   tu_001A1CA0 (0x1A1CA0-0x1A1EB0, 2 functions), right before src/tu_001A1EB0.c (after the
   asm rows tu_001A0380 and tu_001A0B20). Boundary: docs/notes/batch268.md, "Unit boundary:
   tu_001A1CA0".

   A player's target officer (the game state's player record + 0x34, -1 = none):
   func_001A1CA0 makes the officer of battle entry k player pl's target when the entry still
   has at least 80% of its strength and the player's character lacks one of the officer's
   three required item levels; func_001A1E00 adds n to the player's count (+ 0x3A) when entry
   k is that target. Nothing happens in the modes D_004E2F70 & 0x1C. No data. */

#include "common.h"
#include "types.h"          /* GameState D_004DEAB0, Big4E5BE0 D_004E5BE0, D_004E2F70 */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */

/* ---- types ---- */

/* an officer record (sc_ubase.h UBaseRec, 0x2C) as this unit reads it */
typedef struct {
    u8 pad00[0x22];
    u8 f22[3];          /* 0x22 item kinds (< 0x28) */
    u8 f25[3];          /* 0x25 the item level each needs (0 = none) */
    u8 pad28[4];
} T1A1Rec; /* 0x2C */

/* a battle entry (types.h Obj4F5940, 0xC0) */
typedef struct {
    u8 pad00[0x68];
    T1A1Rec *f68;       /* 0x68 the officer record */
    u8 pad6C[0x14];
    s16 f80;            /* 0x80 maximum strength */
    u8 pad82[2];
    s16 f84;            /* 0x84 strength */
    u8 pad86[0xC0 - 0x86];
} T1A1E; /* 0xC0 */

/* a player record of the game state (types.h GsPlayer, 0x48) */
typedef struct {
    int chara;          /* 0x00 */
    u8 pad04[0x30];
    int f34;            /* 0x34 the target officer's record index, -1 = none */
    u16 f38;            /* 0x38 */
    u16 f3A;            /* 0x3A count */
    u8 pad3C[0xC];
} T1A1Pl; /* 0x48 */

/* the game state as this unit reads it (a cast view; types.h GameState) */
typedef struct {
    u8 pad0000[0x4340];
    T1A1Pl pl[2];       /* 0x4340 */
} T1A1Gs;
#define T1A1_GS ((T1A1Gs *)&D_004DEAB0)

#define T1A1_E(k) ((T1A1E *)&D_004E5BE0.e[k])

/* ---- this unit ---- */

/* func_001A1CA0 (0x160) - MATCH, batch 290 Part A (study; put in by batch 267): the chara
   index read into the reused parameter k (dead after e = T1A1_E(k)) right before the test,
   and the byte addressed in place as ((u8 (*)[0xEC])((u8 *)&D_004DEAB0 + kind))[k][0xC5] -
   the load is numbered before base + kind, as tools/regwhatif.py asked. A two-definition
   local b, a fresh chara local or the read in an inline give 92.0-98.9%
   (docs/notes/batch290.md). */
typedef struct { s16 max; s16 pad; s16 cur; } T1A1Hp;

//@ func_001A1CA0 0x1a1ca0
void func_001A1CA0(int pl, int k)
{
    T1A1E *e = T1A1_E(k);
    T1A1Hp *h = (T1A1Hp *)&e->f80;
    T1A1Rec *r;
    int idx;
    int i;
    int need;
    int kind;

    if (D_004E2F70[0] & 0x1C) {
        return;
    }
    if (h->max * 80 / 100 > h->cur) {
        return;
    }
    r = e->f68;
    idx = r - (T1A1Rec *)D_004C7850[0];
    if (idx == T1A1_GS->pl[pl].f34) {
        return;
    }
    for (i = 0; i < 3; i++) {
        kind = r->f22[i];
        need = r->f25[i];
        if (need && kind < 0x28) {
            k = T1A1_GS->pl[pl].chara;
            if ((u8)(((u8 (*)[0xEC])((u8 *)&D_004DEAB0 + kind))[k][0xC5] & ~0x80) < need) {
                break;
            }
        }
    }
    if (i < 3) {
        T1A1_GS->pl[pl].f34 = idx;
        T1A1_GS->pl[pl].f38 = 0;
        T1A1_GS->pl[pl].f3A = 0;
    }
}

//@ func_001A1E00 0x1A1E00
void func_001A1E00(int pl, int k, int n)
{
    if (D_004E2F70[0] & 0x1C) {
        return;
    }
    if (T1A1_GS->pl[pl].f34 == -1) {
        return;
    }
    if (T1A1_GS->pl[pl].f34 != T1A1_E(k)->f68 - (T1A1Rec *)D_004C7850[0]) {
        return;
    }
    T1A1_GS->pl[pl].f3A += (u16)n;
}
