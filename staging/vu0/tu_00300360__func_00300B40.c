/* func_00300B40 (0x300b40, tu_00300360) - MATCH with staging/vu0/vu0.h
 * Harness: func_00300B40 MATCH 0 bad orig 16 comp 16 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_00300360__func_00300B40.c --data)
 * VU0 helpers: vu0OuterProduct, vu0AddVector.
 * What must change in the unit's source: tu_00300360 is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_00300B40 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec r[4]; } Mat;

//@ func_00300B40 0x300b40
void func_00300B40(Mat *m, Vec *v, Vec *out) {
    Vec t;
    vu0OuterProduct(&t, &m->r[3], v);
    vu0AddVector(out, &m->r[2], &t);
}
