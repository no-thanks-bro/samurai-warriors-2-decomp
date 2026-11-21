/* func_003004E0 (0x3004e0, tu_00300360) - MATCH with staging/vu0/vu0.h
 * Harness: func_003004E0 MATCH 0 bad orig 42 comp 42 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_00300360__func_003004E0.c --data)
 * VU0 helpers: vu0ScaleVectorXYZ x2, vu0OuterProduct, vu0InnerProduct, vu0AddVector x2 (quaternion product).
 * What must change in the unit's source: tu_00300360 is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_003004E0 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 * Note: Matches only with b198/b205/b210 (b103..b151: 7 bad).
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;

//@ func_003004E0 0x3004e0
void func_003004E0(Vec *d, Vec *a, Vec *b) {
    Vec s1;     /* declared first = highest stack slot (sp+0x20) */
    Vec s2;
    Vec c;
    f32 w;
    vu0ScaleVectorXYZ(&s1, b, a->w);
    vu0ScaleVectorXYZ(&s2, a, b->w);
    vu0OuterProduct(&c, a, b);
    w = a->w * b->w - vu0InnerProduct(a, b);
    vu0AddVector(d, &s1, &s2);
    vu0AddVector(d, d, &c);
    d->w = w;
}
