/* func_002210F0 (0x2210F0, 0xE0) -- PARKED, batch 88: best 96.2% (2 bad, 53 = 53 insns).
   Returns the published vector D_0058E3F0[a][slot] of vector a (0..5) and slot b (0..9), the
   slot mapped per camera by amb_map (staging/StgAmbient.c); out of range: D_0058EF30[0].
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/StgAmbient.c --variants staging/nonmatching/StgAmbient/func_002210F0.c --short
   Exact: everything but one delay slot: the camera-2 path's `b` - the original copies the
   join's first instruction `sll v1, a0, 4` into the delay slot and branches to join + 4; ours
   leaves a nop. Its sibling func_002211D0 (same body, the join starts with a lui) has the nop in
   the original too and matches with the same source.
   Tried (8 runs): if / else-if / switch / goto / ternary / early-return forms of the map (amb_map
   with the camera-2 early return gives the branch shape), returns `D_0058E3F0[a] + b`, a result
   local, the range test as early return, `opt_rebuildconditionals off`. */
//@ func_002210F0 0x2210F0
//== m4
QVec *func_002210F0(int a, int b) {
    if (a >= 0 && a < 6 && b < 10) {
        if (!(D_004E2F70[0] & 0x100000)) {
            b = amb_map(b);
        }
        return &D_0058E3F0[a][b];
    }
    return D_0058EF30[0];
}
