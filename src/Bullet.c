#include "common.h"
#include "linkdata.h"

INCLUDE_ASM("asm/nonmatchings/Bullet", func_001B4A30);

INCLUDE_ASM("asm/nonmatchings/Bullet", func_001B4B40);

INCLUDE_ASM("asm/nonmatchings/Bullet", func_001B4B70);

INCLUDE_ASM("asm/nonmatchings/Bullet", func_001B4BD0);

INCLUDE_ASM("asm/nonmatchings/Bullet", func_001B4D70);

/* ---- 0x1b4e90: string literal (__FILE__ of Bullet.c) owned by this function:
   the unit's rodata range in config/units.csv makes the C object provide it */
extern void *D_0039C4F0;
//@ func_001B4E90 0x1b4e90
void func_001B4E90(void) {
    D_0039C4F0 = func_001026A0(1, 0x152, 0, 1, 0, 0, "Bullet.c", 0x2DF);
}

INCLUDE_ASM("asm/nonmatchings/Bullet", func_001B4ED0);

INCLUDE_ASM("asm/nonmatchings/Bullet", func_001B4EF0);
