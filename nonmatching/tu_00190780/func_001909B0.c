/* func_001909B0 - NON-MATCHING (batch 248): best 90.5% (8 bad of 74) against
 * src/tu_00190780.c as it is now (batch 247; written against staging/tu_00190780.c). Sets (on) or clears the flag bits `mask` in f10 of
 * every cell of the rectangle a..b (clearing ors the record's default flags f0->f0 back).
 * Diff class: one missing instruction - the original zero-extends the inner loop's x again
 * (`andi t4, t5, 0xFF` before fld_cell's `bltz`) where ours tests the lbu value t5 directly;
 * the shifts of every later register follow from it. z (the outer loop's c[1]) has no andi
 * in either (its tests are hoisted out of the inner loop). Everything else is exact.
 * Tried (5 runs): ++ / += / while loops, int compares, an inline with int / u8 locals for x
 * and z (x as a u8 local adds 2 instructions and no andi), an `s8 *` view in the inline
 * (loses the load CSE: 33.8%), the cell as a struct { u8 x, z; }, as a u16 with byte
 * views, as a union, s8 a / b, and the full pragma sweep (--set all): no change.
 * The sibling func_00190B60 has the same andi (parked too).
 * Untried: the cell passed to the lookup as two u8 arguments plus the pointer; an inline
 * that reads c[0] through a second pointer local.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00190780.c --variants nonmatching/tu_00190780/func_001909B0.c --short
 */
//@ func_001909B0 0x1909b0
//== best
void func_001909B0(u8 *a, u8 *b, u32 mask, int on) {
    u8 c[2];
    FldCell *e;
    for (c[1] = a[1]; c[1] <= b[1]; c[1]++) {
        for (c[0] = a[0]; c[0] <= b[0]; c[0]++) {
            e = fld_cell(D_0039C4E8, c);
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
