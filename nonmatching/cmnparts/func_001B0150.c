/* func_001B0150 (cmnparts, 0x1B0150, 0x100, FPU) -- best 96.8% against the unit as it is now (4 bad,
   [order], version "scales_mid"; func_001AF990 is static C since batch 303 Part H).
   Left: the two mov.s of the scales come between the integer arguments of the call of
   func_001AF990, the original has them after all of them. p in a0 across the call is solved by
   the static callee.
   Tried (batch 316 Part G): func_001AF990's prototype with the scales last (..., int col,
   int alpha, int f, f32 sx, f32 sy) makes this function ("n_first") a MATCH, but func_001AFF60
   then has 5 bad (97.5%, the delay slot of its second call); with the scales after col
   (the live prototype) func_001AFF60 is a MATCH. The prototype must serve both callers.
   Next step (not tried): keep that prototype and move the scales in this function's OWN
   parameter list (include/cmnparts.h; its caller func_001B0250 must still match), or another
   position of the scales in func_001AF990's prototype (between alpha and f, or before col).
   "n_first" fits only the prototype with the scales last: against the live one its arguments
   are in the wrong places.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/cmnparts.c --variants nonmatching/cmnparts/func_001B0150.c --short */
//@ func_001B0150 0x1b0150
//== n_first
f32 func_001B0150(int id, void *pos, int k, int col, int alpha, int f, f32 sx, f32 sy) {
    u64 *p;
    f32 r;
    int n = D_00361E98[0] * D_00361E9A[0];
    u64 t = D_00361E78[0];
    if (t == -1) {
        t = D_00361E70.tex;
    } else if (n != 0) {
        t = D_00361E70.tex;
    }
    p = func_00105980(t, 1);
    p[6] = 0;
    p[8] = 0;
    r = func_001AF990(p, id, pos, col, alpha, f, sx, sy);
    func_00105A20(p, k);
    return r;
}
//== scales_mid
f32 func_001B0150(int id, void *pos, int k, int col, int alpha, int f, f32 sx, f32 sy) {
    u64 *p;
    f32 r;
    int n = D_00361E98[0] * D_00361E9A[0];
    u64 t = D_00361E78[0];
    if (t == -1) {
        t = D_00361E70.tex;
    } else if (n != 0) {
        t = D_00361E70.tex;
    }
    p = func_00105980(t, 1);
    p[6] = 0;
    p[8] = 0;
    r = func_001AF990(p, id, pos, col, sx, sy, alpha, f);
    func_00105A20(p, k);
    return r;
}
