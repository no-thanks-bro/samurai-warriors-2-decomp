/* func_00353EC0 - NON-MATCHING (batch 270): best 91.3% (20 bad, orig 207 / compiled 205 insns),
 * standalone. STANDALONE since batch 263: the row tu_00353EC0 (0x353EC0-0x354200, this one
 * function, between src/tu_00352ED0.c and src/SceneLoading.c) stays an asm row - no unit
 * (queue item 263); the head of the former staging/tu_00353EC0.c (its types, externs and
 * helpers, written in batch 270) is part of this file now. A unit for the row is made when
 * the function matches; its row then:
 * `tu_00353EC0,c,0x353EC0-0x354200,0x39B5C0-0x39B5E0,0x370000-0x370080,` (the jump table
 * jtbl_0039B5C0, 6 entries, and the two weight rows at 0x370000, 0x30 of the 0x80 row).
 * The function: one step of a battle entry whose unit has flag 0x200 (tu_0020A1F0.c's
 * func_0020C8D0 calls it): stop the character, take the first live entry from index 4 on as
 * the target (none, or its unit flagged 2: drop the unit's flag and the target); near it
 * (closer than 600) pick an action at random from one of two weight rows (.data D_00370000,
 * by the entry's flag 0x200), else walk (func_00210220).
 * Diff class: the weight loop's pointer start. The original
 * builds it as `&w + k * 24 + i * 4 + 0x30` with i = 0 still a register (`daddu v1, zero,
 * zero; sll a2, v1, 2; addu`), two instructions more than ours, which folds the i * 4 away;
 * the rest of the random block differs only in register names (seed product t1 / ours t0,
 * the 100 in t0 / ours a3, k in t2 / ours t1). Everything else (the entry scan, the target,
 * the VU0 distance, the switch and its jump table contents apart from the 8-byte shift) is
 * the original's.
 * What it took (8 runs + the full pragma sweep, no pragma helps): the .data weight rows as a
 * word copy into a local (`T353W w = *(T353W *)D_00370000`, guide §6), tu_0020A1F0.c's
 * inlines (t20a_rand / stop / target / state), the row index k = !(fB8 & 0x200) as a local
 * BEFORE the draw (89.9% when computed in the loop: its flag load comes after the seed).
 * Tried without effect: i = 0 before the draw, for (sum = 0, i = 0; ...), the pick as an
 * inline (83-86%), a row pointer, a flat index, u32 / int k / sum / r; a separate counter j
 * for the second loop (84.5%: the counter must be the first loop's i); `w.v[k][(int)i]`
 * gives the original's length (207) but recomputes i * 4 in the loop (89.9%).
 * Lead: what keeps the IV start unfolded - an i that is not a known 0 at the loop head (the
 * first loop's i flowing in through a path the optimizer does not fold?).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/nonmatching/tu_00353EC0/func_00353EC0.c --short
 */
#include "common.h"
#include "types.h"          /* Chara, QVec */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0CopyVector, vu0Distance2XZ */

/* tu_0020A1F0.c's battle entry (its T20AE, 0xC0; D_004E5BE0.e[k]) and unit (T20AU, 0x88)
   seen from here */
typedef struct {
    u8 pad00[0x84];
    u32 f84;            /* 0x84 flags */
} T353U;
typedef struct T353E {
    u8 pad00[8];
    struct T353E *f08;  /* 0x08 the entry it targets */
    u8 pad0C[4];
    T353U *f10;         /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x7D - 0x18];
    u8 f7D;             /* 0x7D state */
    u8 pad7E[0xB8 - 0x7E];
    u32 fB8;            /* 0xB8 mode flags */
    u32 fBC;            /* 0xBC flags (bits 6..18 a field, cleared with the state) */
} T353E; /* 0xC0 */
extern T353E D_004F5940[];          /* .bss = D_004E5BE0.e (tu_0020A1F0.c's second symbol) */

/* the two weight rows, copied word by word into a local (guide §6, the lwc1 / swc1 copy) */
typedef struct {
    int v[2][6];
} T353W;
extern int D_00370000[];            /* .data 0x370000-0x370030 */

/* tu_0020A1F0.c (T20AE *) */
void func_0020D840(T353E *e, int k);
int func_0020EE40(T353E *e);
void func_00210220(T353E *e);
void func_00278750(T353E *e, int k);    /* tu_00277F50 */

/* ---- helpers (tu_0020A1F0.c's forms) ---- */

/* the game's LCG on the scratchpad seed (tu_0020A1F0.c's t20a_rand) */
static inline u32 t353_rand(void)
{
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}

/* stop the character (t20a_stop) */
static inline void t353_stop(Chara *c)
{
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
}

/* set the target entry; a new target clears fBC bit 1 (t20a_target) */
static inline void t353_target(T353E *e, T353E *t)
{
    if (e->f08 != t) {
        e->fBC &= ~2;
    }
    e->f08 = t;
}

/* clear the state field and set the state byte (t20a_state) */
static inline void t353_state(T353E *e, u8 k)
{
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* ---- functions ---- */

//@ func_00353EC0 0x353EC0
void func_00353EC0(T353E *e)
{
    T353W w = *(T353W *)D_00370000;
    T353E *p;
    u32 i;
    u32 r;
    u32 sum;

    t353_stop(e->f14);
    for (p = &D_004F5940[4], i = 4; i < 143; i++, p++) {
        if (p->fB8 & 0x8000) {
            break;
        }
    }
    if (i >= 143 || (p->f10->f84 & 2)) {
        if (e->f10) {
            e->f10->f84 &= ~0x200;
        }
        t353_target(e, NULL);
        return;
    }
    t353_target(e, p);
    func_0020EE40(e);
    if (vu0Distance2XZ(&e->f14->f40, &p->f14->f40) < 360000.0f) {
        int k = !(e->fB8 & 0x200);  /* before the draw: its flag load comes first */

        r = t353_rand() % 100;
        sum = 0;
        for (i = 0; i < 6; i++) {
            sum += w.v[k][i];
            if (r < sum) {
                break;
            }
        }
        t353_state(e, 2);
        switch (i) {
        case 0:
            func_0020D840(e, 1);
            break;
        case 1:
            func_00278750(e, 0);
            break;
        case 2:
            func_00278750(e, 1);
            break;
        case 3:
            func_00278750(e, 2);
            break;
        case 4:
            func_0020D840(e, 2);
            break;
        case 5:
            func_00278750(e, 7);
            break;
        }
    } else {
        func_00210220(e);
    }
}
