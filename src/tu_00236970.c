#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { f32 x, y; } __attribute__((aligned(8))) XY8;   /* ld/sd copy */

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00236970);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00236A80);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00236AC0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00236AE0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00236B20);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00236B30);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00236C00);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00236C40);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00236D10);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00236D20);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00236FA0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00237100);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_002371D0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_002372A0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00237420);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_002374F0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00237A90);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00237EE0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00238320);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00238340);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_002383B0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00238470);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_002384D0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00238780);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00238A50);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00238E80);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_002391A0);

//@ func_00239460 0x239460
f32 func_00239460(XY8 *a, XY8 *b) {
    XY8 c = *a;
    Vec vb;
    Vec va;
    va.x = b->x;
    va.z = b->y;
    vb.x = c.x;
    vb.z = c.y;
    return vu0DistanceXZ(&va, &vb);
}

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_002394F0);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00239710);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00239720);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00239770);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00239830);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00239860);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00239890);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00239920);

INCLUDE_ASM("asm/nonmatchings/tu_00236970", func_00239DD0);
