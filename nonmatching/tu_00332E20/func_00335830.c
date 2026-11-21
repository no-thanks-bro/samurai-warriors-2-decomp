/* func_00335830 (0x335830, 0x80, tu_00332E20) - PARKED, batch 10. Class A.
 * Harness: diff 8 bad, orig 30 / comp 30, 80.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/tu_00332E20/func_00335830.c --diff)
 * u = x * (D0 + 0.5*D1*x); return atan2-like Micro30(u, sqrt(1 - u*u)) - sibling of the matched
 * func_003358B0. VU0 blocks (Sqrt, Micro30) exact. Residual (colouring): u gets f0 and the
 * msub result f1 (original: u in f1 = the dead zero of the adda, result f0). Tried statement
 * splits, a t local, zero-initialised Sqrt/Micro30 results. */
#include "common.h"
#include "vu0.h"

extern f32 D_00399150[];
//@ func_00335830 0x335830
f32 func_00335830(f32 x) {
    f32 u = x * (D_00399150[0] + 0.5f * D_00399150[1] * x);
    f32 s = vu0Sqrt(1.0f - u * u);
    return vu0Micro30(u, s);
}
