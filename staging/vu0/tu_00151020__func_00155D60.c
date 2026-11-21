/* func_00155D60 (0x155d60, tu_00151020) - MATCH with staging/vu0/vu0.h
 * Harness: func_00155D60 MATCH 0 bad orig 64 comp 64 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_00151020__func_00155D60.c --data)
 * VU0 helpers: vu0ScaleVector x2, vu0Distance2XZ, vu0AddVector x2.
 * What must change in the unit's source: tu_00151020 is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_00155D60 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec v00; Vec v10; Vec v20; } Mov155;
typedef struct { u8 pad[0x40]; Vec f40; u8 pad50[0x190]; Mov155 f1E0; u8 pad210[0x18]; f32 f228; } O155;

//@ func_00155D60 0x155d60
int func_00155D60(O155 *o, f32 dt) {
    Vec t;
    Vec u;
    Mov155 *mv = &o->f1E0;   /* kept in a1; &mv->v20 = a1 + 0x20 */
    if (o->f228 > 0.0001f) {
        vu0ScaleVector(&t, &mv->v20, o->f228 * dt);
    } else {
        t.x = 0.0f;
        t.y = 0.0f;
        t.z = 0.0f;
        t.w = 0.0f;
    }
    if (vu0Distance2XZ(mv, (Vec *)0x700000C0) > 0.0001f) {
        vu0ScaleVector(&u, mv, dt);
        vu0AddVector(&t, &t, &u);
    }
    vu0AddVector(&o->f40, &o->f40, &t);
    return 1;
}
