#include "common.h"
#include "types.h"

INCLUDE_ASM("asm/nonmatchings/Field", func_0018C930);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018C9A0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018CB40);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018CBC0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018CC10);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018CCD0);

/* ---- s01: 0x18cea0, leaf, struct copy with shift */
typedef struct { u32 a; u32 b; } Src_18cea0;
typedef struct { u8 pad[0x58]; u32 x58; u32 x5c; } Dst_18cea0;
//@ func_0018CEA0 0x18cea0
void func_0018CEA0(Dst_18cea0 *d, Src_18cea0 *s) {
    d->x58 = s->b >> 4;
    d->x5c = s->a;
}

INCLUDE_ASM("asm/nonmatchings/Field", func_0018CEC0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018CEE0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018CF00);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018D1D0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018D230);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018D3F0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018D480);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018D4E0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018D520);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018D560);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018D6C0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018D840);

/* PARKED: nonmatching/Field/func_0018D8E0.c (96.6%, VU0 exact; addu operand order / colouring) */
INCLUDE_ASM("asm/nonmatchings/Field", func_0018D8E0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018DD90);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018DE30);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018E410);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018E5C0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018E700);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018EA70);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018EC20);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018EE10);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F010);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F050);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F0F0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F2C0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F370);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F430);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F570);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F590);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F8A0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018F9E0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018FA10);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018FA80);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018FAC0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018FB60);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018FB90);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018FCA0);

INCLUDE_ASM("asm/nonmatchings/Field", func_0018FF00);

INCLUDE_ASM("asm/nonmatchings/Field", func_00190220);

INCLUDE_ASM("asm/nonmatchings/Field", func_00190350);

/* ---- s02: 0x1905a0, gp-relative pointer, != 0 */
/* D_0039C4E8 (StageHdr *): include/types.h */
//@ func_001905A0 0x1905a0
int func_001905A0(void) {
    return D_0039C4E8->f56 != 0;
}

INCLUDE_ASM("asm/nonmatchings/Field", func_001905B0);

INCLUDE_ASM("asm/nonmatchings/Field", func_001905D0);
