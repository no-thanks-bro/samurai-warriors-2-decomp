/* func_00217B20 (0x217b20, tu_002179F0) - MATCH with staging/vu0/vu0.h
 * Harness: func_00217B20 MATCH 0 bad orig 19 comp 19 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_002179F0__func_00217B20.c --data)
 * VU0 helpers: vu0ScaleVector.
 * What must change in the unit's source: tu_002179F0 is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_00217B20 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec a; Vec b; f32 f20; } O217;

//@ func_00217B20 0x217b20
void func_00217B20(O217 *o, f32 dt) {
    o->f20 -= dt;
    o->f20 = (o->f20 > 0.0f) ? o->f20 : 0.0f;
    vu0ScaleVector(&o->a, &o->b, o->f20);
}
