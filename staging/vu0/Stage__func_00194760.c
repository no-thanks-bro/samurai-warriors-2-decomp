/* func_00194760 (0x194760, Stage) - MATCH with staging/vu0/vu0.h
 * Harness: func_00194760 MATCH 0 bad orig 14 comp 14 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/Stage__func_00194760.c --data)
 * VU0 helpers: vu0ClampVector (second family: mfc1 first, $9, vf4..vf6).
 * What must change in the unit's source: Stage.c is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_00194760 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;

//@ func_00194760 0x194760
void func_00194760(Vec *v) {
    vu0ClampVector(v, v, (Vec *)0x70000830, 0.0001f);
}
