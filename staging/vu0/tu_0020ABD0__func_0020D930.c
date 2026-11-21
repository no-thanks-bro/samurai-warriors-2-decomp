/* func_0020D930 (0x20d930, tu_0020ABD0) - MATCH with staging/vu0/vu0.h
 * Harness: func_0020D930 MATCH 0 bad orig 16 comp 16 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_0020ABD0__func_0020D930.c --data)
 * VU0 helpers: vu0SubVector (operand registers steered by a local pointer).
 * What must change in the unit's source: tu_0020ABD0 is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_0020D930 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { u8 pad[0x40]; Vec f40; } Ent20D;
typedef struct { u8 pad[0x14]; Ent20D *f14; u8 pad18[8]; Vec f20; } Obj20D;
extern void func_00150980(Ent20D *, Vec *);

//@ func_0020D930 0x20d930
void func_0020D930(Obj20D *o) {
    Vec d;
    Vec *b = &o->f20;   /* without this local: v0/v1 swapped for the two sources */
    vu0SubVector(&d, &o->f14->f40, b);
    d.y = 0.0f;
    func_00150980(o->f14, &d);
}
