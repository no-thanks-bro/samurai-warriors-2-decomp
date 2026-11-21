/* func_00157BF0 (0x157bf0, tu_00151020) - MATCH with staging/vu0/vu0.h
 * Harness: func_00157BF0 MATCH 0 bad orig 29 comp 29 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_00151020__func_00157BF0.c --data)
 * VU0 helpers: vu0ApplyMatrix.
 * What must change in the unit's source: tu_00151020 is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_00157BF0 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec r[4]; } Mat;
typedef struct { Mat m; u8 pad[0x200]; } Rec240;
extern Rec240 D_004C4130[];
typedef struct { u8 pad[0x90]; Vec f90; u8 padA0[0xAE]; u8 f14E; } Obj157;

//@ func_00157BF0 0x157bf0
int func_00157BF0(Obj157 *o) {
    Vec t;
    vu0ApplyMatrix(&t, &D_004C4130[o->f14E], &o->f90);
    return t.x > 0.0f;
}
