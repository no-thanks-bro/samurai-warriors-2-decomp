/* func_00156350 (0x156350, tu_00151020) - MATCH with staging/vu0/vu0.h
 * Harness: func_00156350 MATCH 0 bad orig 21 comp 21 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_00151020__func_00156350.c --data)
 * VU0 helpers: vu0ScaleVector, vu0CopyVector (a2).
 * What must change in the unit's source: tu_00151020 is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_00156350 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { u8 pad[0x40]; Vec f40; u8 pad50[0x10]; f32 f60; u8 pad64[0x1C]; Vec f80; } Obj156;

//@ func_00156350 0x156350
void func_00156350(Obj156 *o, Vec *out) {
    vu0ScaleVector(out, &o->f80, o->f60);
    o->f40.x += out->x;
    o->f40.z += out->z;
    vu0CopyVector(&o->f80, (Vec *)0x700000C0);
}
