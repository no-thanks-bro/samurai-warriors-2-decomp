#include "common.h"
#include "vu0.h"

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_001713B0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00171540);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00171650);

//@ func_00171860 0x171860
f32 func_00171860(f32 a) {
    f32 s, c;
    vu0Micro20(a, &s, &c);
    s *= 45.0f;
    c *= 140.0f;
    return vu0Sqrt(c * c + s * s);
}

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_001718D0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00172790);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00172CD0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00172DD0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00173380);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00173C10);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00173DA0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00173EB0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00174150);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00174ED0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_001769A0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_001776A0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00177750);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00177990);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00177A20);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00177C30);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00177CB0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00178240);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00178440);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00178AA0);

/* ---- s07: 0x178ca0, non-leaf wrapper */
extern void func_00178CC0(int);
//@ func_00178CA0 0x178ca0
void func_00178CA0(void) {
    func_00178CC0(0);
}

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00178CC0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_001798F0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_001799A0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00179AD0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00179BE0);

typedef struct { f32 m[4][4]; } __attribute__((aligned(16))) MmMat;
//@ func_00179C60 0x179C60
void func_00179C60(MmMat *m, f32 a, f32 b, f32 c, f32 d, f32 e) {
    vu0UnitMatrix(m);
    m->m[0][0] = c / a;
    m->m[1][1] = c / b;
    m->m[2][2] = (e + d) / (e - d);
    m->m[3][2] = (-2.0f * (e * d)) / (e - d);
    m->m[2][3] = 1.0f;
    m->m[3][3] = 0.0f;
}

//@ func_00179CE0 0x179CE0
void func_00179CE0(MmMat *m, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h) {
    vu0UnitMatrix(m);
    m->m[0][0] = a * c;
    m->m[1][1] = b * d;
    m->m[2][2] = 0.5f * (-h + g);
    m->m[3][2] = 0.5f * (h + g);
    m->m[3][0] = e;
    m->m[3][1] = f;
}

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00179D50);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00179EC0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017A020);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017A1F0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017A530);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017A7F0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017A840);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) MmVec;
extern void func_0017A530();
//@ func_0017A890 0x17a890
void func_0017A890(MmVec *a, MmVec *p, f32 s, f32 t) {
    MmVec tmp;
    vu0ScaleVector(&tmp, a, s * t);
    vu0AddVector(p, p, &tmp);
    vu0ScaleVector(p, p, t);
    if (vu0Distance2(p, (void *)0x700000C0) > 25.0f) {
        func_0017A530();
    }
}

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017A950);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017AA40);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017AB00);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017ABC0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017ACE0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017AD60);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017ADF0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017AEF0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017B090);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017B140);
