#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec a; Vec b; f32 f20; } O217;

INCLUDE_ASM("asm/nonmatchings/tu_002179F0", func_002179F0);

INCLUDE_ASM("asm/nonmatchings/tu_002179F0", func_00217AE0);

//@ func_00217B20 0x217b20
void func_00217B20(O217 *o, f32 dt) {
    o->f20 -= dt;
    o->f20 = (o->f20 > 0.0f) ? o->f20 : 0.0f;
    vu0ScaleVector(&o->a, &o->b, o->f20);
}

INCLUDE_ASM("asm/nonmatchings/tu_002179F0", func_00217B70);

INCLUDE_ASM("asm/nonmatchings/tu_002179F0", func_00217C60);
