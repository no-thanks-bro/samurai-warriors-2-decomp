/* func_0016F6D0 (0x16f6d0, tu_0016E9E0) - MATCH with staging/vu0/vu0.h
 * Harness: func_0016F6D0 MATCH 0 bad orig 64 comp 64 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_0016E9E0__func_0016F6D0.c --data)
 * VU0 helpers: vu0CopyVector x2, vu0ApplyMatrix x2, vu0DivVector x2.
 * What must change in the unit's source: tu_0016E9E0 is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_0016F6D0 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec r[4]; } Mat;
#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
extern void *func_0016E9E0(void *, Vec *, Vec *, int, int, int, int);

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
