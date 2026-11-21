#include "common.h"
#include "types.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec r[4]; } Mat;
typedef struct { Vec v00; Vec v10; Mat m20; u8 pad60[8]; u8 f68; u8 pad69[7]; } Ent70;
typedef struct { f32 f0, f4, f8; u8 padC[0xC]; f32 f18, f1C, f20; } Src24;
typedef struct { u8 pad[0x1F0]; Ent70 *f1F0; } Own148;
typedef struct { u8 pad[0x18]; Src24 *f18; u8 pad1C[0x10]; u8 f2C; u8 f2D; } Def148;
typedef struct { u8 pad[0x120]; Mat f120; } Obj14F;

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00147B30);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00147B50);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00147B70);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00147B90);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00147D30);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00147D70);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00147D80);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00147F60);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00147F80);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00147FA0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00147FB0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148000);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148080);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_001480D0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_001480E0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_001482F0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148320);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148340);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148440);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148500);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148520);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_001486C0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148740);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148780);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_001487C0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_001487F0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148830);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_001488B0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148970);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148990);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148A30);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148A70);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148AD0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148B60);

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

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148E80);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00148F30);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00149580);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00149670);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00149780);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_001498C0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00149960);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_001499F0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00149AF0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_00149B00);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014D760);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014D780);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014D930);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014DA90);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014DBB0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014DD70);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014DDB0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014E390);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014E750);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014EAC0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014F490);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014F4B0);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014F720);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014F880);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014FBE0);

//@ func_0014FC20 0x14fc20
void func_0014FC20(Obj14F *o) {
    func_00118950(o, 0x170, 0);
    vu0UnitMatrix(&o->f120);
}

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014FC80);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014FD20);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014FD40);

INCLUDE_ASM("asm/nonmatchings/tu_00147B30", func_0014FE20);
