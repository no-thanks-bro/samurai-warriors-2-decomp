/* func_0018F370 (0x18F370, 0xC0, Field) - PARKED, batch 24.
 * Harness: diff 8 bad, orig 48 / comp 46, 83.3%
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/Field/func_0018F370.c --short)
 * Marks the cell under c (flag 0x1000000) and, if it has flag 0x40, calls func_0018EC20 and
 * ObjAction's func_002B9E70(c). The cell lookup (fld_cell) matches exactly.
 * Residual (a field the original reads more than once): the original loads e->f10 three times
 * - the test, again for the `|=` (lw/or/sw on 0x10(a2)), and once more after the store through
 * a pointer formed early (`addiu a1, a2, 0x10` in the bnez delay slot, then `lw 0(a1)`). Plain
 * C CSEs the first two loads (46 insns). Tried: a `u32 *fl = &e->f10` local (folded back),
 * an inline taking &e->f10, an inline doing the `|=`, nested ifs, volatile casts on any one /
 * all three accesses (best 83.3%: three loads but no separate pointer), a volatile pointer. */
#include "common.h"
#include "types.h"
#include "ObjAction.h"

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
    u32 f10;            /* 0x10 flags */
    u8 pad14[0x18 - 0x14];
    u8 f18[8];
    u8 pad20[0x80 - 0x20];
} FldCell;

void func_0018EC20(void);

static inline FldCell *fld_cell(StageHdr *h, u8 *c)
{
    if (c == NULL || (int)c[0] < 0 || (int)c[0] >= 0x20 || (int)c[1] < 0 || (int)c[1] >= 0x20) {
        return NULL;
    }
    return ((FldCell **)h->f4)[c[1] * 32 + c[0]];
}

//@ func_0018F370 0x18f370
void func_0018F370(u8 *c)
{
    FldCell *e = fld_cell(D_0039C4E8, c);
    if (e != NULL && !(e->f10 & 0x1000000)) {
        e->f10 |= 0x1000000;
        if (e->f10 & 0x40) {
            func_0018EC20();
            func_002B9E70(c);
        }
    }
}
