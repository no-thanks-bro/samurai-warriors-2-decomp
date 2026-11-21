/* func_003358B0 (0x3358b0, tu_00332E20) - MATCH with staging/vu0/vu0.h
 * Harness: func_003358B0 MATCH 0 bad orig 26 comp 26 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_00332E20__func_003358B0.c --data)
 * VU0 helpers: vu0Sqrt, vu0Micro30 (asin via atan2).
 * What must change in the unit's source: src/tu_00332E20.c: with vu0.h included, replace INCLUDE_ASM(..., func_003358B0) by the
 * function below (+ the D_00399150 extern). Checked in place: 3/3 MATCH.
 */
#include "common.h"
#include "vu0.h"

extern f32 D_00399150[];   /* two floats, each reached with its own lui */

//@ func_003358B0 0x3358b0
f32 func_003358B0(f32 x) {
    f32 t = D_00399150[0] + D_00399150[1] * x;
    f32 s = vu0Sqrt(1.0f - t * t);   /* separate statement: a helper call used as an
                                        argument of another helper is NOT inlined */
    return vu0Micro30(t, s);
}
