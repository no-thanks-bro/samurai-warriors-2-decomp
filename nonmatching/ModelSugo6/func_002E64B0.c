/* 2026-11-30 batch 79 (2 runs, 12 versions): r = 1 placed after the constant through a
   two-definition `d` or r, two-definition pi / t, boolean returns (`return x < eps`, `!(..)`, ?:,
   if-return) - all 94.4% or worse; the `lui v0; ori v1, v0` split is not r's position. */
/* func_002E64B0 - A --variants file for the real unit:
 *   tools/dk.sh python3 tools/mwcc_try.py src/ModelSugo6.c --variants nonmatching/ModelSugo6/func_002E64B0.c --short
 * Score in the real unit (batch 46): best 2 bad, orig 36 / comp 36, 94.4%. Residual: constant-temp colouring (pi built in v1 not via `lui v0; ori v1, v0`).
 * Staging notes (batch 41/43):
   PARKED 94.4% (2 bad, 6 runs): constant-temp colouring. The original
   builds pi with `lui v0; ori v1, v0` (the `li v0, 1` of r is scheduled between them, then
   moved into the bc1f delay slot); every form tried keeps r = 1 live across the lui
   (`lui v1; ori v1, v1`). The abs.s helper with the matching constraint ("0") gives the
   original's `mov.s f0, f12; abs.s f0, f0` copies and the in-place `abs.s f12, f12`. */
/* (uses fabsf_m, defined at the top) */
static inline int lt_eps(f32 x) {
    int r = 1;
    if (0.0017453294f <= x) {
        r = 0;
    }
    return r;
}
//@ func_002E64B0 0x2E64B0
//== best
int func_002E64B0(f32 a) {
    f32 t;
    if (!(0.0017453294f <= fabsf_m(a))) {
        return 1;
    }
    t = fabsf_m(a);
    if (!(0.0017453294f <= fabsf_m(1.5707964f - t))) {
        return 1;
    }
    t = fabsf_m(a);
    return lt_eps(3.1415927f - t);
}
