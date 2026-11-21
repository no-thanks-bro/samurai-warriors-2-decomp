/* func_00239460 (0x239460, tu_00236970) - MATCH with staging/vu0/vu0.h
 * Harness: func_00239460 MATCH 0 bad orig 33 comp 33 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_00236970__func_00239460.c --data)
 * VU0 helpers: vu0DistanceXZ.
 * What must change in the unit's source: tu_00236970 is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_00239460 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { f32 x, y; } __attribute__((aligned(8))) XY8;   /* ld/sd copy */

//@ func_00239460 0x239460
f32 func_00239460(XY8 *a, XY8 *b) {
    XY8 c = *a;
    Vec vb;
    Vec va;
    va.x = b->x;
    va.z = b->y;
    vb.x = c.x;
    vb.z = c.y;
    return vu0DistanceXZ(&va, &vb);
}
