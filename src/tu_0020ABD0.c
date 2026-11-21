#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { u8 pad[0x40]; Vec f40; } Ent20D;
typedef struct { u8 pad[0x14]; Ent20D *f14; u8 pad18[8]; Vec f20; } Obj20D;
extern void func_00150980(Ent20D *, Vec *);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020ABD0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020AC50);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020B060);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020B260);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020B440);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020B750);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020B8A0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020BB00);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020BB90);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020BBB0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020BF40);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020C1A0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020C260);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020C2C0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020C350);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020C430);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020C590);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020C650);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020C800);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020C8D0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020CAA0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020CBF0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020CCF0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020CDB0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020CFF0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020D2C0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020D600);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020D840);

//@ func_0020D890 0x20d890
void func_0020D890(Obj20D *o) {
    Vec d;
    vu0SubVector(&d, &o->f20, &o->f14->f40);
    d.y = 0.0f;
    func_00150980(o->f14, &d);
}

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020D8D0);

//@ func_0020D930 0x20d930
void func_0020D930(Obj20D *o) {
    Vec d;
    Vec *b = &o->f20;   /* without this local: v0/v1 swapped for the two sources */
    vu0SubVector(&d, &o->f14->f40, b);
    d.y = 0.0f;
    func_00150980(o->f14, &d);
}

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020D970);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020D990);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020D9B0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020D9E0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020DA00);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020DA90);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020DB80);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020DC40);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020DE60);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020DEB0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020DFD0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020E100);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020E140);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020EC00);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020EE40);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020F030);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020F140);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020F2E0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020F690);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020F8C0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020F9B0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020FB30);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020FB70);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020FBB0);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_0020FE90);

INCLUDE_ASM("asm/nonmatchings/tu_0020ABD0", func_00210120);
