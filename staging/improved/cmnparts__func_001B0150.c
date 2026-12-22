/* func_001B0150 (cmnparts, 0x1B0150, 0x100, FPU) -- best 90.8% against the unit as it is now (8 bad,
   version "n_first"; func_001AF990 still asm there). Batch 316 Part G, with func_001AF990 as static C:
     - prototype with the scales last (..., int col, int alpha, int f, f32 sx, f32 sy):
       "n_first" is MATCH, but func_001AFF60 is 97.5% (5 bad, delay slot of its second call);
     - prototype with the scales after col (the one of staging/fixes/cmnparts__func_001AF990.c):
       "scales_mid" 96.8% (4 bad, [order]: the two mov.s of the scales come between the integer
       arguments, the original has them after all of them); func_001AFF60 is MATCH.
   So p in a0 across the call is solved by the static; only the argument order is left, and the
   prototype must serve both callers.
   Next step (not tried): keep that prototype and move the scales in this function's OWN
   parameter list (include/cmnparts.h; its caller func_001B0250 must still match), or another
   position of the scales in func_001AF990's prototype (between alpha and f, or before col).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py <src/cmnparts.c with the fix files in it>
           --variants staging/improved/cmnparts__func_001B0150.c --short */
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
