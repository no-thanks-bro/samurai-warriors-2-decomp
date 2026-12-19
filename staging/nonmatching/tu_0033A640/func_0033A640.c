/* func_0033A640 - NON-MATCHING (batch 264): best 69.0% (111 bad of 287, the same count of
 * instructions), standalone. STANDALONE since batch 255: the row tu_0033A640 (0x33A640-0x33AAC0,
 * this one function) stays an asm row - no unit (queue item 255); the head of the former
 * staging/tu_0033A640.c (its types, externs and helpers, written in batch 264) is part of this
 * file now. A unit for the row is made when the function matches. Event mode 4: the side's current
 * square of D_004CA840 moves one step sideways after an attack (fBC 0x200000; column 0
 * right, 2 left, 1 a random side) and the entry advances (fBC 4); an advancing entry takes the
 * first taken square of its row and moves a row down; then the walk to the square's point
 * (past row 15: own x, z 63750), 2000 back when blocked (func_001FB880), and at the goal the
 * attack (func_00278750 0x19, a coin and the motion flag 8) or func_0020D840(e, 1).
 * Diff class: register allocation almost only - the original keeps the side in v0 (ours a0,
 * the inline side helper moves part of it), which renames the temporaries of the whole first
 * half; plus the switch on cur % 3: the original stores each arm's value in its own delay
 * slot (case 1 reloads *p after the coin).
 * Tried (5 runs): the 24 orders of m / c / side / ok, m set before / after the side, the map
 * through m, D_004CA840 directly or a cast pointer, the side through an inline that returns
 * 0 / 1 (the best); the full pragma sweep (--set all) on both: no change.
 * Untried: a pointer local p = &m->cur[side] for the switch (case 1's reload of *p); the switch
 * written with cur = m->cur[side] and stores per arm; side as the inline's result kept in
 * the int returned by a helper that also sets m.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/nonmatching/tu_0033A640/func_0033A640.c --short
 */
#include "common.h"
#include "types.h"          /* Chara, QVec */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0CopyVector */

/* ---- types ---- */

/* an x / z pair (tu_0020A1F0.c's T20AXZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T33A6XZ;

/* a battle entry, D_004E5BE0.e[k] (types.h Obj4F5940, 0xC0; tu_0020A1F0.c's T20AE) */
typedef struct {
    u8 pad00[0x14];
    Chara *f14;         /* 0x14 its character */
    T33A6XZ f18;        /* 0x18 x / z of f20 */
    QVec f20;           /* 0x20 goal position */
    u8 pad30[0x78 - 0x30];
    u16 f78;            /* 0x78 timer */
    u8 pad7A[3];
    u8 f7D;             /* 0x7D state */
    u8 pad7E[0xB8 - 0x7E];
    u32 fB8;            /* 0xB8 mode flags (4: side 0) */
    u32 fBC;            /* 0xBC flags (4: advancing, 0x200000: attacked; bits 6..18 a field) */
} T33A6E; /* 0xC0 */

/* the two sides' square fields (D_004CA840, .bss; tu_00339C10.c's T339Map) */
typedef struct {
    u32 f00;            /* 0x00 */
    u32 cur[2];         /* 0x04 the current square of each side */
    u8 cell[2][0x30];   /* 0x0C the squares of each side (rows of 3; nonzero = taken) */
} T33A6Map;

extern T33A6Map D_004CA840;

/* the unit's boolean (tu_0020A1F0.c's T20ABool): a 0 / 1 value assigned in two arms keeps
   its branches */
typedef enum { T33A6_FALSE, T33A6_TRUE } T33A6Bool;

/* ---- functions of other units ---- */

void func_0020AA80(T33A6E *e);                      /* tu_0020A1F0.c (T20AE *) */
void func_0020D840(T33A6E *e, int k);               /* tu_0020A1F0 (asm) */
void func_0020D890(T33A6E *e);                      /* tu_0020A1F0.c */
int func_0020F9B0(T33A6E *e);                       /* tu_0020A1F0.c */
void func_0020FB70(T33A6E *e, T33A6XZ *p);          /* tu_0020A1F0.c */
void func_00278750(T33A6E *e, int k);               /* tu_00277F50.c (T20AE *) */
int func_001FB880(void *a, void *b);                /* StgTexture.c */

/* ---- helpers (tu_0020A1F0.c's forms) ---- */

/* the LCG of the scratchpad seed 0x15C */
static inline u32 t33a6_rand(void) {
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}

/* stop the character: clear its move flags, copy the zero vector of the scratchpad */
static inline void t33a6_stop(Chara *c) {
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, &SPR(QVec, 0xC0));
}

/* clear the state field (fBC bits 6..18) and set the state byte */
static inline void t33a6_state(T33A6E *e, u8 k) {
    e->fBC &= 0xFFF8003F;
    e->f7D = k;
}

/* the entry's side: 0 with the mode flag 4, else 1 */
static inline T33A6Bool t33a6_side(T33A6E *e) {
    if (e->fB8 & 4) {
        return 0;
    }
    return 1;
}

/* ---- functions ---- */

/* mode 4 (see the head comment) */
//@ func_0033A640 0x33a640
void func_0033A640(T33A6E *e) {
    T33A6XZ xz;
    T33A6Map *m;
    Chara *c;
    T33A6Bool side;
    int ok;
    u32 i;
    u32 k;
    if (e->f7D == 2) {
        func_0020AA80(e);
        return;
    }
    if (e->f78 > 0) {
        return;
    }
    m = &D_004CA840;
    side = t33a6_side(e);
    if (e->fBC & 0x200000) {
        switch (m->cur[side] % 3) {
        case 0:
            m->cur[side]++;
            break;
        case 1:
            if (t33a6_rand() & 1) {
                m->cur[side]++;
            } else {
                m->cur[side]--;
            }
            break;
        case 2:
            m->cur[side]--;
            break;
        }
        e->fBC |= 4;
    } else if (e->fBC & 4) {
        k = m->cur[side] / 3 * 3;
        for (i = 0; i < 3; i++, k++) {
            if (m->cell[side][k]) {
                m->cur[side] = k + 3;
                e->fBC &= ~4;
                break;
            }
        }
    }
    e->fBC &= ~0x200000;
    if (m->cur[side] >= 48) {
        xz.x = e->f18.x;
        xz.z = 63750.0f;
    } else {
        xz.x = 512.5f + (m->cur[side] % 3) * 10;
        if (side == 1) {
            xz.x += 150.0f;
        }
        xz.z = 519.5f + (m->cur[side] / 3) * 20;
        xz.x *= 100.0f;
        xz.z *= 100.0f;
    }
    func_0020FB70(e, &xz);
    ok = 1;
    if (!func_001FB880(&e->f14->f40, &e->f20)) {
        xz.z -= 2000.0f;
        func_0020FB70(e, &xz);
        ok = 0;
    }
    if (func_0020F9B0(e)) {
        c = e->f14;
        t33a6_stop(c);
        if (ok) {
            if (e->fBC & 4) {
                func_0020D840(e, 1);
                e->fBC &= ~4;
            } else if (!(t33a6_rand() & 1) && (c->m.f30->f18 & 8)) {
                t33a6_state(e, 2);
                func_00278750(e, 0x19);
                e->fBC |= 0x200000;
            } else {
                func_0020D840(e, 1);
                e->fBC |= 0x200000;
                e->f78 = 0x28;
            }
        }
    } else {
        func_0020D890(e);
    }
}
