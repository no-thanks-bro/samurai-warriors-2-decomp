/* func_0014FC20 (0x14fc20, tu_00147B30) - MATCH with staging/vu0/vu0.h
 * Harness: func_0014FC20 MATCH 0 bad orig 21 comp 21 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_00147B30__func_0014FC20.c --data)
 * VU0 helpers: vu0UnitMatrix.
 * What must change in the unit's source: tu_00147B30 is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_0014FC20 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec r[4]; } Mat;
typedef struct { u8 pad[0x120]; Mat f120; } Obj14F;
extern void func_00118950(void *, int, int);

//@ func_0014FC20 0x14fc20
void func_0014FC20(Obj14F *o) {
    func_00118950(o, 0x170, 0);
    vu0UnitMatrix(&o->f120);
}
