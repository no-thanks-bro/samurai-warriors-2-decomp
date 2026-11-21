/* func_001557E0 (0x1557e0, tu_00151020) - MATCH with staging/vu0/vu0.h
 * Harness: func_001557E0 MATCH 0 bad orig 18 comp 18 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_00151020__func_001557E0.c --data)
 * VU0 helpers: vu0ScaleVector, vu0AddVector.
 * What must change in the unit's source: tu_00151020 is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_001557E0 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { u8 pad[0x40]; Vec f40; u8 pad50[0x20]; Vec f70; u8 pad80[0x1A8]; f32 f228; } Obj155;

//@ func_001557E0 0x1557e0
int func_001557E0(Obj155 *o, f32 a, f32 b) {
    Vec t;
    o->f228 = b * a;
    vu0ScaleVector(&t, &o->f70, o->f228);
    vu0AddVector(&o->f40, &o->f40, &t);
    return 0;
}
