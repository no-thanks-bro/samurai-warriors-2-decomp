/* func_001E8B70 (0x1e8b70, tu_001E2F60) - MATCH with staging/vu0/vu0.h
 * Harness: func_001E8B70 MATCH 0 bad orig 26 comp 26 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_001E2F60__func_001E8B70.c --data)
 * VU0 helpers: vu0SubVector, vu0Normalize.
 * What must change in the unit's source: tu_001E2F60 is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_001E8B70 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { u8 pad[0x10]; Vec f10; } Obj1E8;
extern Obj1E8 *D_0039C640;   /* .sbss */
extern Vec D_00582660;       /* .bss */
extern Vec D_00377170;       /* .rodata */

//@ func_001E8B70 0x1e8b70
void func_001E8B70(void) {
    vu0SubVector(&D_00582660, &D_0039C640->f10, &D_00377170);
    vu0Normalize(&D_00582660, &D_00582660);
}
