#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
extern void func_001616B0(Vec *, void *);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_00161620);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_001616B0);

//@ func_00161790 0x161790
f32 func_00161790(void *p) {
    Vec t;
    func_001616B0(&t, p);
    return vu0Micro30(t.x, t.z);
}

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_001617E0);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_00161920);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_00161F20);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_00161FA0);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_001622C0);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_001623E0);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_00162870);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_001629D0);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_00162C90);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_00162DC0);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_001631E0);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_00163510);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_00163780);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_00163940);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_00163BB0);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_00163D30);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_00164090);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_00164400);

INCLUDE_ASM("asm/nonmatchings/tu_00161620", func_001645D0);
