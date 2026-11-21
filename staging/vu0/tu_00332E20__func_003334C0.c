/* func_003334C0 (0x3334c0, tu_00332E20) - MATCH with staging/vu0/vu0.h
 * Harness: func_003334C0 MATCH 0 bad orig 39 comp 39 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_00332E20__func_003334C0.c --data)
 * VU0 helpers: vu0MulMatrix (Sony loop, d == b).
 * What must change in the unit's source: src/tu_00332E20.c: add #include "vu0.h", replace INCLUDE_ASM(..., func_003334C0) by the
 * function below with its typedefs/externs. Checked in place (with func_003358B0): 3/3 MATCH.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec r[4]; } Mat;
typedef struct { u16 f0; } T33Y;
typedef struct { u8 pad[0x14]; Mat *f14; T33Y *f18; f32 f1C; } T33O;
extern void func_00332F90(T33O *, Mat *);
extern void func_002065B0(Mat *, int, Mat *, f32);

//@ func_003334C0 0x3334c0
void func_003334C0(T33O *o) {
    Mat m;
    Mat *a = o->f14;
    T33Y *y = o->f18;
    func_00332F90(o, &m);
    vu0MulMatrix(&m, a, &m);
    func_002065B0(a, y->f0, &m, o->f1C);
}
