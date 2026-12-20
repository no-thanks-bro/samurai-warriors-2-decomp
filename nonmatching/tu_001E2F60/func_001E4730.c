/* func_001E4730 (0x1E4730, 0x1F0) -- PARKED, batch 130: best 95.9% since batch 133 (95.1% in batch 130).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants nonmatching/tu_001E2F60/func_001E4730.c --short
   Sets model k of the side to resource id: stores the id, func_001E39D0, then
   func_001E44D0 for both part tables (f1C = 0, 1), f1C back to 0 (1 for id 0x18).
   Decided (4 runs): the range test `(u32)(id - 0x3D) < 3` (15 -> 9 bad).
   Residual (scheduling / one register): the k-derived values (andi s7 = k, sll s1 = k * 4,
   sll s5 = k * 8) are placed later in the original; in the loop the f1C byte is loaded into
   t0 (ours v1). Tried without effect: r / t / m block locals in the loop, int j, the table
   read written out. Next: func_001E39D0's `int i = id` idea here (an int copy of k or id).
   Batch 133: func_001E44D0 takes a fifth argument, the table selector j (t0 = the f1C[k] byte
   this caller loads for the table address); passing `E2_SET->f1C[k]` gives 95.9%.
   no declaration-order sweep (regwhatif: graph differs, batch 292) - a fixed register: ours a0 at
   +0xf8 where the original has a2. */
//@ func_001E4730 0x1E4730
//== best
void func_001E4730(u16 k, u16 id, int a) {
    u8 j;
    if (id != 0x40 && (D_0051F8A0[id].f4 != 0 || (u32)(id - 0x3D) < 3)) {
        E2_SET->f18[k] = id;
        E2_SET->f00[k] = func_001E39D0(k, id);
        for (j = 0; j < 2; j++) {
            E2_SET->f1C[k] = j;
            func_001E44D0(k, e2_tbl(k), a, E2_SET->f00[k], E2_SET->f1C[k]);
        }
        E2_SET->f1C[k] = 0;
        if (id == 0x18) {
            E2_SET->f1C[k] = 1;
        }
    }
}
