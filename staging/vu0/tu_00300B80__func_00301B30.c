/* func_00301B30 (0x301b30, tu_00300B80) - MATCH with staging/vu0/vu0.h
 * Harness: func_00301B30 MATCH 0 bad orig 18 comp 18 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_00300B80__func_00301B30.c --data)
 * VU0 helpers: vu0SubVector.
 * What must change in the unit's source: tu_00300B80 is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_00301B30 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec f00; Vec f10; } Seg301;
typedef struct { u8 pad[0x114]; Seg301 *f114; f32 *f118; } Obj301;

//@ func_00301B30 0x301b30
f32 func_00301B30(Obj301 *o) {
    Vec t;
    /* no local for o->f114 here (with one, as in func_00301AA0, v0/v1 swap) */
    vu0SubVector(&t, &o->f114->f10, &o->f114->f00);
    return *o->f118 * t.x * t.y * t.z;
}
