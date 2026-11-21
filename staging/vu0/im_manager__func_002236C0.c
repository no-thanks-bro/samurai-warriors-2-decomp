/* func_002236C0 (0x2236c0, im_manager) - MATCH with staging/vu0/vu0.h
 * Harness: func_002236C0 MATCH 0 bad orig 39 comp 39 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/im_manager__func_002236C0.c --data)
 * VU0 helpers: vu0Micro10 x2, vu0Micro00 x2 (rotation about a centre).
 * What must change in the unit's source: im_manager.c is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_002236C0 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

//@ func_002236C0 0x2236c0
void func_002236C0(f32 *x, f32 *y, f32 cx, f32 cy, f32 a) {
    f32 dx = *x - cx;
    f32 dy = *y - cy;
    *x = dx * vu0Micro10(a) + dy * vu0Micro00(a);
    *y = dy * vu0Micro10(a) - dx * vu0Micro00(a);
    *x += cx;
    *y += cy;
}
