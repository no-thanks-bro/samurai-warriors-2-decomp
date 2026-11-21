/* func_00301A30 (0x301a30, tu_00300B80) - MATCH with staging/vu0/vu0.h
 * Harness: func_00301A30 MATCH 0 bad orig 25 comp 25 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/tu_00300B80__func_00301A30.c --data)
 * VU0 helpers: vu0TransMatrix.
 * What must change in the unit's source: tu_00300B80 is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_00301A30 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec r[4]; } Mat;
typedef struct { Vec f00; Vec f10; } PQ301;
extern void func_00300590(Mat *, Vec *);

//@ func_00301A30 0x301a30
void func_00301A30(PQ301 *pq, Mat *out) {
    Mat m;
    func_00300590(&m, &pq->f10);
    vu0TransMatrix(out, &m, &pq->f00);
}
