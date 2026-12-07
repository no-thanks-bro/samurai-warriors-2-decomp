/* func_002384D0 (tu_00236970, 0x2B0) - PARKED, batch 107: 6 bad, orig 172 / comp 172, 97.1%
 * (5 runs, ~30 versions). A --variants file for the real unit:
 *   tools/dk.sh python3 tools/mwcc_try.py src/tu_00236970.c --variants nonmatching/tu_00236970/func_002384D0.c --short
 * What it is: (called by Field.c) set the bit of every stage record whose cell lies in the box
 * around the cells a .. b (one cell of margin, clamped to 0 .. 0x1F) in h->fA0, then flag
 * h->f56 bit 7 when any bit is set (func_00238340 also stores the first one in h->fF0).
 * Exact: the frame, the lo bounds (MAX(MAX(a, b) - 1, 0)), the hi bounds spelled
 * `MIN(b[i], a[i]) + 1 > 0x1F ? 0x1F : MIN(b[i], a[i]) + 1` (the `< 0x20 ? .. : 0x1F` form
 * swaps the slt operands: 86.6%; `>=` in either bound: 94-96%), `u32 r = (u8)(...)` for the srl.
 * Left: inside the fld_cell inline the original zero-extends pos[0] again (`andi t1, t1, 0xFF`
 * before `bltz t1`) where ours reuses the loop test's lbu and gets one nop more later.
 * Declaration order, `x1 >= pos[0]`, `&pos[0]`, `if (c)`, fld_rec(h, 0) as the base: no gain.
 * Next idea: a fld_cell spelling with the byte tests on locals, or the loop on separate u8
 * counters copied into pos. */
//@ func_002384D0 0x2384D0
//== best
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
            FldCell *c = fld_cell(h, pos);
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
