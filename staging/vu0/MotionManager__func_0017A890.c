/* func_0017A890 (0x17a890, MotionManager) - MATCH with staging/vu0/vu0.h
 * Harness: func_0017A890 MATCH 0 bad orig 48 comp 48 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/MotionManager__func_0017A890.c --data)
 * VU0 helpers: vu0ScaleVector x2, vu0AddVector, vu0Distance2.
 * What must change in the unit's source: src/MotionManager.c: add #include "vu0.h", replace INCLUDE_ASM(..., func_0017A890) by the
 * function below (a vector typedef with aligned(16) and `extern void func_0017A530();` before it).
 * Checked in place: unit copy 2/2 MATCH.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
extern void func_0017A530();   /* called with a0/a1 untouched: no prototype args */

//@ func_0017A890 0x17a890
void func_0017A890(Vec *a, Vec *p, f32 s, f32 t) {
    Vec tmp;
    vu0ScaleVector(&tmp, a, s * t);
    vu0AddVector(p, p, &tmp);
    vu0ScaleVector(p, p, t);
    if (vu0Distance2(p, (void *)0x700000C0) > 25.0f) {
        func_0017A530();
    }
}
