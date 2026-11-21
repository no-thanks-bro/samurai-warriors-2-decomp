/* func_00228290 (0x228290, im_manager) - MATCH with staging/vu0/vu0.h
 * Harness: func_00228290 MATCH 0 bad orig 32 comp 32 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/im_manager__func_00228290.c --data)
 * VU0 helpers: vu0Micro00.
 * What must change in the unit's source: im_manager.c is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_00228290 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { u8 pad[0x2C]; f32 f2C; } Obj228;
extern int func_00102090(void);

//@ func_00228290 0x228290
void func_00228290(Obj228 *o) {
    int k = (u32)(func_00102090() * 4) % 314;
    f32 a = 0.01f * k;
    o->f2C = 0.5f + 0.5f * vu0Micro00(a);
}
