/* What it is: sets (on) or clears the bits `bits` in byte f14[k] of every cell of the rectangle a..b.
 * func_00190B60 (0x190B60, 0x130, tu_00190780) - MATCH, batch 334 Part I (was 82.9%). Stays global (sc_ctrl.c calls it).
 * What matched it: fld_cell_u8, `bits` as an int (as sc_ctrl.c declares it) and the clear mask as (u8)~(u8)bits.
 * Edits outside the function: goes in together with func_001909B0's fix file (same unit), which defines fld_cell_u8. */
//@ func_00190B60 0x190b60
//== fix
void func_00190B60(u8 *a, u8 *b, u8 k, int bits, int on) {
    StageHdr *h = D_0039C4E8;
    u8 c[2];
    FldCell *e;
    for (c[1] = a[1]; c[1] <= b[1]; c[1]++) {
        for (c[0] = a[0]; c[0] <= b[0]; c[0]++) {
            e = fld_cell_u8(h, c);
            if (e != NULL) {
                if (on) {
                    e->f14[k] |= (u8)bits;
                } else {
                    e->f14[k] &= (u8)~(u8)bits;
                }
            }
        }
    }
}
