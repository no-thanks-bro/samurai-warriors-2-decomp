#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec r[4]; } Mat;
#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
extern void *func_0016E9E0(void *, Vec *, Vec *, int, int, int, int);

INCLUDE_ASM("asm/nonmatchings/tu_0016E9E0", func_0016E9E0);

INCLUDE_ASM("asm/nonmatchings/tu_0016E9E0", func_0016ED30);

INCLUDE_ASM("asm/nonmatchings/tu_0016E9E0", func_0016F0D0);

INCLUDE_ASM("asm/nonmatchings/tu_0016E9E0", func_0016F120);

INCLUDE_ASM("asm/nonmatchings/tu_0016E9E0", func_0016F330);

INCLUDE_ASM("asm/nonmatchings/tu_0016E9E0", func_0016F540);

//@ func_0016F6D0 0x16f6d0
void func_0016F6D0(void *unused, Mat *m1, Mat *m2) {
    Vec a;
    Vec b;
    vu0CopyVector(&a, (Vec *)0x70000030);
    vu0CopyVector(&b, (Vec *)0x70000030);
    a.x = 16.0f;
    b.x = 14.0f;
    vu0ApplyMatrix(&a, m1, &a);
    vu0DivVector(&a, &a, a.w);
    vu0ApplyMatrix(&b, m2, &b);
    vu0DivVector(&b, &b, b.w);
    SPR(void *, 0x158) = func_0016E9E0(SPR(void *, 0x158), &a, &b, 0xBE, 0x80, 0x80, 0x42);
}
