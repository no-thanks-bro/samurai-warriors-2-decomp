/* 2026-11-30 batch 79 (1 run, 5 versions): a do-while under the guard with id++ in the
   condition, `id = (u8)(n, id + 1)`, a two-definition increment, id pre-incremented at the top,
   for (;;) with a break - none better than the 86.8% below (they gave 77.5-81.6); not batch
   76's chain-order class. */
/* 2026-11-28 batch 39: pragma sweep on top of opt_propagation off (opt_strength_reduction / opt_loop_invariants / both / opt_lifetimes / opt_common_subs off; 1 run) - no change (7 bad; common_subs off 25 bad). */
/* func_0018D840 (0x18D840, 0xA0, Field) - PARKED, batch 24.
 * Harness: diff 7 bad, orig 38 / comp 38, 86.8%
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/Field/func_0018D840.c --short)
 * Resets the node list of the Field object: clears h->f100 (0x40 nodes of 0x20 bytes), fills
 * h->f104 with 0xFF, links node i -> i + 1 (fD), each node's f4 = the byte that refers to it.
 * What fixed what: opt_propagation off + `n = 0x40; while (--n > 0)` gives the original's
 * unfolded count (daddiu 0x40; addiu -1; andi 0xFF; blez) and the rolled loop (every
 * constant-bound for form is unrolled 8x, also with opt_unroll_loops off it differs);
 * `u8 id, n; FldNode *p;` (id declared first) gives the original a2/a3/t0 colouring.
 * Residual (scheduling only): the original increments id (addiu a0,t0,1; andi t0) after the
 * n decrement at the loop bottom; every source order tried (id++ last, in the for increment,
 * `p->fD = id++`, `++id`, q temp before/after) schedules it right after `sb t0, 0xD(a2)`.
 * Tried also: index forms `nd[i - 1].fD = i` / `i < n - 1` with a `u8 n = 0x40` local. */
#include "common.h"
#include "types.h"

typedef struct {
    u8 pad00[4];
    u8 *f4;             /* 0x04 */
    u8 pad08[0xD - 0x8];
    u8 fD;              /* 0x0D next node index, 0xFF = end */
    u8 pad0E[0x20 - 0xE];
} FldNode;

#pragma push
#pragma opt_propagation off
//@ func_0018D840 0x18d840
void func_0018D840(StageHdr *h)
{
    u8 id, n;
    FldNode *p;
    func_00118BC0(h->f100, 0x800);
    func_00118950(h->f104, 0x57, 0xFF);
    h->f108 = 0;
    h->f109 = 0x3F;
    p = h->f100;
    p->f4 = &h->f108;
    n = 0x40;
    id = 1;
    while (--n > 0) {
        FldNode *q = p + 1;
        p->fD = id;
        q->f4 = &p->fD;
        p = q;
        id++;
    }
    p->fD = 0xFF;
}
#pragma pop
