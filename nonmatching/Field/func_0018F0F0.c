/* func_0018F0F0 (0x18F0F0, 0x1D0, Field) - PARKED, batch 29.
 * Harness: 7 bad, orig 114 / comp 113, 93.9%
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/Field/func_0018F0F0.c --short)
 * Residual (a local read twice): in fld_cell(h, c) the original re-reads c[1] from the stack
 * (`lbu a0, 0x2D(sp)`) although c[1] is still in a1 from the n[1] sum; c[0] it reuses (t0).
 * Ours reuses both (one instruction short, a1 instead of a0 after it).
 * Tests whether the step from the cell of the StageHdrEnt p (x = p[8], z = p[9]) in
 * direction d (p[0xA] bit 0: 2, else 0) is open: both cells exist, neither has 0x2000000,
 * not (both 0x40 and neither 0x1000000), then func_0018FAC0; p[0xA] bit 7 inverts the result.
 * What fixed what: opt_rebuildconditionals off + `if (!(fl & 1)) d = 0; else d = 2;` (the
 * original's `bnez; b J; li 0` / `li 2` arms), `return s ? r : !(r != 0);` (the `b end; nop`).
 * Tried for the reload (3 runs): n[1] sum operands swapped, n[1] before n[0], byte locals for
 * c[0] / c[1], an inline fld_step(n, c, d) with pointer parameters, b looked up before a. */
#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "Field.h"

typedef struct {
    u32 f0;
    u8 pad4[2];
    u16 f6;
    u8 pad8;
    u8 f9;
} FldInfo;
typedef struct {
    FldInfo *f0;        /* 0x00 */
    u8 pad04[0x10 - 0x4];
    u32 f10;            /* 0x10 flags: 0x40, 0x1000000, 0x2000000 */
    u8 pad14[0x80 - 0x14];
} FldCell;

int func_0018FAC0(StageHdr *h, u8 *c, int i, int bit);

static inline FldCell *fld_cell(StageHdr *h, u8 *c)
{
    if (c == NULL || (int)c[0] < 0 || (int)c[0] >= 0x20 || (int)c[1] < 0 || (int)c[1] >= 0x20) {
        return NULL;
    }
    return ((FldCell **)h->f4)[c[1] * 32 + c[0]];
}

#pragma push
#pragma opt_rebuildconditionals off
//@ func_0018F0F0 0x18f0f0
int func_0018F0F0(u8 *p)
{
    StageHdr *h = D_0039C4E8;
    u8 fl = p[0xA];
    int s = (fl & 0x80) != 0;
    int d;
    u8 c[2], n[2];
    FldCell *a, *b;
    int r;
    if (!(fl & 1)) {
        d = 0;
    } else {
        d = 2;
    }
    c[0] = p[8];
    c[1] = p[9];
    n[0] = c[0] + D_003772E0[d];
    n[1] = c[1] + D_00377300[d];
    a = fld_cell(h, c);
    b = fld_cell(h, n);
    if (a == NULL || b == NULL) {
        return 0;
    }
    {
        u32 x = a->f10 & b->f10;
        u32 o = a->f10 | b->f10;
        if (o & 0x2000000) {
            return 0;
        }
        if ((x & 0x40) && !(o & 0x1000000)) {
            return 0;
        }
    }
    r = func_0018FAC0(h, c, d, 0);
    return s ? r : !(r != 0);
}
#pragma pop
