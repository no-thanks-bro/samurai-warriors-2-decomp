/* func_002384D0 (0x2384D0, 0x2B0) - batch 328 Part A: MATCH (was 97.1%).
 * What it is: sets the bit of every stage record whose cell lies in the box around the cells a .. b (one cell of margin) in h->fA0, then flags h->f56 bit 7 when any bit is set.
 *
 * Matched with a second form of Field.h's fld_cell whose bytes go through (int) and back to u8,
 * (u8)(int)c[0]: that keeps the `andi t1, t1, 0xFF` of the original in the inner loop, where the
 * byte's lbu is in the loop test's block (in one block MWCC drops the andi again).
 * The cast is needed on c[0] in the tests and in the index. fld_cell itself cannot get it:
 * func_0018F0F0 and func_00190220 of Field.c then stop matching (every other user stays).
 * The hi bounds are spelled `MIN(b[i], a[i]) + 1 > 0x1F ? 0x1F : MIN(b[i], a[i]) + 1`.
 * No edit outside the function and its inline. Stays global (Field.c calls it). */
/* fld_cell (Field.h) with the bytes cast from int */
static inline FldCell *fld_cell_u8(StageHdr *h, u8 *c)
{
    if (c == NULL || (int)(u8)(int)c[0] < 0 || (int)(u8)(int)c[0] >= 0x20 ||
        (int)(u8)(int)c[1] < 0 || (int)(u8)(int)c[1] >= 0x20) {
        return NULL;
    }
    return ((FldCell **)h->f4)[(u8)(int)c[1] * 32 + (u8)(int)c[0]];
}

//@ func_002384D0 0x2384D0
//== fix
void func_002384D0(StageHdr *h, u8 *a, u8 *b)
{
    u8 x0, z0, x1, z1;
    u8 pos[2];

    x0 = MAX(MAX(a[0], b[0]) - 1, 0);
    z0 = MAX(MAX(a[1], b[1]) - 1, 0);
    x1 = MIN(b[0], a[0]) + 1 > 0x1F ? 0x1F : MIN(b[0], a[0]) + 1;
    z1 = MIN(b[1], a[1]) + 1 > 0x1F ? 0x1F : MIN(b[1], a[1]) + 1;
    for (pos[1] = z0; pos[1] <= z1; pos[1]++) {
        for (pos[0] = x0; pos[0] <= x1; pos[0]++) {
            FldCell *c = fld_cell_u8(h, pos);
            if (c != NULL) {
                u32 r = (u8)(c - (FldCell *)h->f50);
                h->fA0[r >> 3] |= 1 << (r & 7);
            }
        }
    }
    if (func_00238340(h->fA0, &h->fF0)) {
        h->f56 |= 0x80;
    }
}
