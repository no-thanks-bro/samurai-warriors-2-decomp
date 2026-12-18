/* func_00190B60 - NON-MATCHING (batch 248): best 82.9% (14 bad of 76) against
 * src/tu_00190780.c as it is now (batch 247; written against staging/tu_00190780.c). Sets (on) or clears the bits `bits` in byte f14[k]
 * of every cell of the rectangle a..b (the twin of func_001909B0 with the header pointer
 * loaded once).
 * Diff class: the same missing `andi t5, t6, 0xFF` on the inner loop's x before fld_cell's
 * `bltz` as func_001909B0 (parked), and from it the register numbers of the loop: ours keeps
 * &c in t2 and c[1] in t1 where the original has t1 / a3. `|= (u8)bits` (82.9%) keeps the
 * masked bits in their own register (t2) as the original; plain `|= bits` ors the raw a3
 * (80.3%).
 * Tried (2 runs): u8 / int k and bits, a u8 copy of bits, `((u8 *)e + k)[0x14]` (the form
 * that matched func_00190AE0), (u8) casts in the or / and, and the core pragma sweep.
 * Solve func_001909B0's andi first; this one should follow.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00190780.c --variants nonmatching/tu_00190780/func_00190B60.c --short
 */
//@ func_00190B60 0x190b60
//== best
void func_00190B60(u8 *a, u8 *b, u8 k, u8 bits, int on) {
    StageHdr *h = D_0039C4E8;
    u8 c[2];
    FldCell *e;
    for (c[1] = a[1]; c[1] <= b[1]; c[1]++) {
        for (c[0] = a[0]; c[0] <= b[0]; c[0]++) {
            e = fld_cell(h, c);
            if (e != NULL) {
                if (on) {
                    e->f14[(u8)k] |= (u8)bits;
                } else {
                    e->f14[k] &= ~bits;
                }
            }
        }
    }
}
