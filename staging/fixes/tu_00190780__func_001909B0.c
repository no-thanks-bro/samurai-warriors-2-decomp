/* What it is: sets (on) or clears the flag bits `mask` in f10 of every cell of the rectangle a..b; clearing ors the record's default flags back.
 * func_001909B0 (0x1909B0, 0x130, tu_00190780) - MATCH, batch 334 Part I (was 90.5%). Stays global (sc_ctrl.c calls it).
 * What matched it: the inline fld_cell_u8 of batch 328 (src/tu_00236970.c) in place of Field.h's fld_cell.
 * Edits outside the function: none needed; func_00190B60's fix file uses the inline defined here. */
/* fld_cell (Field.h) with the bytes cast from int (tu_00236970.c has the same inline) */
static inline FldCell *fld_cell_u8(StageHdr *h, u8 *c)
{
    if (c == NULL || (int)(u8)(int)c[0] < 0 || (int)(u8)(int)c[0] >= 0x20 ||
        (int)(u8)(int)c[1] < 0 || (int)(u8)(int)c[1] >= 0x20) {
        return NULL;
    }
    return ((FldCell **)h->f4)[(u8)(int)c[1] * 32 + (u8)(int)c[0]];
}

//@ func_001909B0 0x1909b0
//== fix
void func_001909B0(u8 *a, u8 *b, u32 mask, int on) {
    u8 c[2];
    FldCell *e;
    for (c[1] = a[1]; c[1] <= b[1]; c[1]++) {
        for (c[0] = a[0]; c[0] <= b[0]; c[0]++) {
            e = fld_cell_u8(D_0039C4E8, c);
            if (e != NULL) {
                if (on) {
                    e->f10 |= mask;
                } else {
                    e->f10 &= ~mask;
                    e->f10 |= e->f0->f0;
                }
            }
        }
    }
}
