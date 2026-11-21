#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec r[4]; } Mat;

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00300360);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003003E0);

//@ func_003004E0 0x3004e0
void func_003004E0(Vec *d, Vec *a, Vec *b) {
    Vec s1;     /* declared first = highest stack slot (sp+0x20) */
    Vec s2;
    Vec c;
    f32 w;
    vu0ScaleVectorXYZ(&s1, b, a->w);
    vu0ScaleVectorXYZ(&s2, a, b->w);
    vu0OuterProduct(&c, a, b);
    w = a->w * b->w - vu0InnerProduct(a, b);
    vu0AddVector(d, &s1, &s2);
    vu0AddVector(d, d, &c);
    d->w = w;
}

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00300590);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003006E0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_003008A0);

INCLUDE_ASM("asm/nonmatchings/tu_00300360", func_00300980);

//@ func_00300B40 0x300b40
void func_00300B40(Mat *m, Vec *v, Vec *out) {
    Vec t;
    vu0OuterProduct(&t, &m->r[3], v);
    vu0AddVector(out, &m->r[2], &t);
}
