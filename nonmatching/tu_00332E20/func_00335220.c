/* Score (batch 165, tools/check_parked.sh): best 94.0% today, standalone (5 bad; the 91.7% below is from before batch 42). */
/* 2026-11-28 batch 42 (reread study R5): the p->f04 re-read is solved - the add reads it through *(volatile f32 *)&p->f04 written FIRST, the int read plain after it (volatile field = wrong order / FPR). 91.7% -> 94.0% (5 bad, 84/84). Left: k / q swapped in s0 / s2 (k = func_002081D0() must share s0 with id) - GPR colouring. */
/* func_00335220 (0x335220, 0x150, tu_00332E20) - PARKED, batch 13. VU0 (InterVector, ApplyMatrix).
 * Harness: diff 8 bad, orig 84 / comp 84, 91.7%
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/tu_00332E20/func_00335220.c --diff)
 * Timer step: t = p->f04 + dt; a sound (0x70A) when (int)(4 * t) changes; at t >= 2.3 sets
 * o->f69 |= 7, calls func_003355B0 / func_0024F9B0 and places a point between the record's
 * two vectors. VU0 blocks exact. Residual: the original reads p->f04 TWICE (lwc1 f0 for the
 * int, then lwc1 f2 for the add) - plain C CSEs it to one load (7 bad, 83 insns); with a
 * volatile field (this file) the two loads come out in the other order or the 4.0f constant
 * moves to another FPR (8 / 12 bad). Fixed on the way: if (!(t < 2.3f)) {...; return 1;}
 * return 0; (return-0 block at the end), u16 id passed unmasked, q declared before k
 * (s2/s0), func_0024F9B0 takes u16. 8 runs. */
#include "common.h"
#include "types.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) T33Vec;
typedef struct { u8 pad[0x54]; u16 f54; u8 pad56[0x69 - 0x56]; u8 f69; } O33;
/* timer record: f04 is read twice (the first read in the source volatile, the second plain) */
typedef struct { u8 pad[4]; f32 f04; } T33Tm;   /* f04 NOT volatile: one read is (2026-11-28) */
typedef struct { u8 pad[0x10]; T33Tm *f10; O33 *f14; } T33Own2;
int func_003355B0(O33 *o, int k);
void func_0024F9B0(u16 k);

//@ func_00335220 0x335220
int func_00335220(T33Own2 *w, f32 dt) {
    T33Vec v;
    T33Tm *p = w->f10;
    int a;
    f32 t;
    t = *(volatile f32 *)&p->f04 + dt;
    a = 4.0f * p->f04;
    p->f04 = t;
    if (a != (int)(4.0f * t)) {
        func_002EACD0(0x70A, 0, (u8 *)w->f14 + 0x40);
    }
    if (!(t < 2.3f)) {
        u8 *q;
        u16 k;
        O33 *o = w->f14;
        u16 id = o->f54;
        k = func_002081D0(id);
        q = func_002081F0(id);
        o->f69 |= 7;
        func_003355B0(o, 0x7D);
        vu0InterVector(&v, q + 0x20, q + 0x10, 0.5f);
        vu0ApplyMatrix(&v, o, &v);
        func_0024F9B0(k);
        return 1;
    }
    return 0;
}
