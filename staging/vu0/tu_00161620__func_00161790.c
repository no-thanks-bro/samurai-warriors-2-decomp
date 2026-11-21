/* func_00161790 (0x161790, tu_00161620) - MATCH with staging/vu0/vu0.h
 * Harness: func_00161790 MATCH 0 bad orig 17 comp 17 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_00161620__func_00161790.c --data)
 * VU0 helpers: vu0Micro30.
 * What must change in the unit's source: tu_00161620 is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_00161790 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
extern void func_001616B0(Vec *, void *);

//@ func_00161790 0x161790
f32 func_00161790(void *p) {
    Vec t;
    func_001616B0(&t, p);
    return vu0Micro30(t.x, t.z);
}
