#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec r[4]; } Mat;
typedef struct { Vec f00; Vec f10; } PQ301;
extern void func_00300590(Mat *, Vec *);
typedef struct { Vec f00; Vec f10; } Seg301;
typedef struct { u8 pad[0x114]; Seg301 *f114; f32 *f118; } Obj301;

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_00300B80);

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_00300C80);

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_00300CE0);

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_00300D30);

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_00300E50);

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_00300F80);

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_003013E0);

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_00301510);

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_00301530);

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_00301760);

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_00301810);

//@ func_00301A30 0x301a30
void func_00301A30(PQ301 *pq, Mat *out) {
    Mat m;
    func_00300590(&m, &pq->f10);
    vu0TransMatrix(out, &m, &pq->f00);
}

//@ func_00301AA0 0x301aa0
f32 func_00301AA0(Obj301 *o) {
    Vec t;
    Seg301 *s = o->f114;
    vu0SubVector(&t, &s->f10, &s->f00);
    return 0.5f * vu0Distance(&t, (Vec *)0x700000C0);
}

//@ func_00301B30 0x301b30
f32 func_00301B30(Obj301 *o) {
    Vec t;
    /* no local for o->f114 here (with one, as in func_00301AA0, v0/v1 swap) */
    vu0SubVector(&t, &o->f114->f10, &o->f114->f00);
    return *o->f118 * t.x * t.y * t.z;
}

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_00301B80);

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_00301C40);

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_00301D80);

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_00301E50);

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_00301EA0);

INCLUDE_ASM("asm/nonmatchings/tu_00300B80", func_00301F00);
