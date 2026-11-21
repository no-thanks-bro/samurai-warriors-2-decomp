/* func_00148DC0 (0x148dc0, tu_00147B30) - MATCH with staging/vu0/vu0.h
 * Harness: func_00148DC0 MATCH 0 bad orig 48 comp 48 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_00147B30__func_00148DC0.c --data)
 * VU0 helpers: vu0Micro50 in a loop.
 * What must change in the unit's source: tu_00147B30 is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_00148DC0 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec r[4]; } Mat;
typedef struct { Vec v00; Vec v10; Mat m20; u8 pad60[8]; u8 f68; u8 pad69[7]; } Ent70;
typedef struct { f32 f0, f4, f8; u8 padC[0xC]; f32 f18, f1C, f20; } Src24;
typedef struct { u8 pad[0x1F0]; Ent70 *f1F0; } Own148;
typedef struct { u8 pad[0x18]; Src24 *f18; u8 pad1C[0x10]; u8 f2C; u8 f2D; } Def148;

//@ func_00148DC0 0x148dc0
void func_00148DC0(Own148 *a, Def148 *b) {
    int i;
    Ent70 *e = &a->f1F0[b->f2C];
    Src24 *s = &b->f18[b->f2C];
    for (i = 0; i < b->f2D; i++) {
        e->v10.x = s->f0;
        e->v10.y = s->f4;
        e->v10.z = s->f8;
        e->v10.w = 0.0f;
        e->v00.x = s->f18;
        e->v00.y = s->f1C;
        e->v00.z = s->f20;
        e->v00.w = 1.0f;
        vu0Micro50(&e->m20, &e->v10, &e->v00);
        e->f68 = 1;
        s++;
        e++;
    }
}
