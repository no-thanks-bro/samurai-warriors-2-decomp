/* func_001CE720 (0x1ce720, effect) - MATCH with staging/vu0/vu0.h
 * Harness: func_001CE720 MATCH 0 bad orig 36 comp 36 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/effect__func_001CE720.c --data)
 * VU0 helpers: vu0TransMatrix, vu0Micro50.
 * What must change in the unit's source: effect.c is still an asm unit. When it becomes a C unit: copy staging/vu0/vu0.h to
 * include/vu0.h, add #include "vu0.h" after common.h, and replace the INCLUDE_ASM line of
 * func_001CE720 with this function (types/externs below are local stand-ins; use the unit's own
 * names when they exist). No pragma and no flag change is needed.
 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec r[4]; } Mat;
extern int func_001CE5A0(void *, Mat *, int);

//@ func_001CE720 0x1ce720
int func_001CE720(void *p, Vec *pos, Vec *dir, int x) {
    Mat m;
    int r = 0;
    if (pos != NULL) {
        if (dir == NULL) {
            vu0TransMatrix(&m, (Mat *)0x70000000, pos);
        } else {
            vu0Micro50(&m, dir, pos);
        }
        r = func_001CE5A0(p, &m, x);
    }
    return r;
}
