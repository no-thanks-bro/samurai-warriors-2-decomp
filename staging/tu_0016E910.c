/* tu_0016E910: written from scratch as a staging file (batch 266). The file map's row
   tu_0016E910 (0x16E910-0x16E9E0, 1 function), between src/Weapon.c (0x16BDA0-0x16E910) and
   src/tu_0016E9E0.c. Boundary: docs/notes/batch266.md, "Unit boundary: tu_0016E910".

   Start the trail of a blade record (Weapon.c WpRec): two points on the x axis from the blade's
   start point, length scaled by the record's f64 and widened by f.

   Data used: none of its own. */

#include "common.h"
#include "types.h"
#include "vu0.h"            /* vu0CopyVector */

/* ---- types ---- */

typedef struct T16ETrail T16ETrail;    /* the trail object (tu_00210B60, asm) */

/* a blade record (Weapon.c WpRec, 0xB0) */
typedef struct {
    QVec p;             /* 0x00 start point */
    QVec d;             /* 0x10 offset to the tip */
    u8 pad20[0x44];
    f32 f64;            /* 0x64 length scale */
    T16ETrail *f68;     /* 0x68 */
    u8 pad6C[0x44];
} T16ERec;

/* ---- functions of other units ---- */

T16ETrail *func_00211090(void);                 /* tu_00210B60 (asm) */
void func_00211110(T16ETrail *t, QVec *a, QVec *b, u8 k);

/* ---- functions ---- */

/* start r's trail for side `side`; 1 = started */
//@ func_0016E910 0x16E910
int func_0016E910(T16ERec *r, u8 side, f32 f)
{
    QVec a;
    QVec b;
    T16ETrail *t;

    if (r == NULL) {
        return 0;
    }
    vu0CopyVector(&a, (void *)0x70000030);
    vu0CopyVector(&b, (void *)0x70000030);
    a.x = r->d.x;
    if (a.x < 0.0f) {
        a.x -= f;
    } else {
        a.x += f;
    }
    a.x *= r->f64;
    a.x += r->p.x;
    b.x = r->p.x;
    t = func_00211090();
    r->f68 = t;
    if (t != NULL) {
        func_00211110(t, &a, &b, side);
        return 1;
    }
    return 0;
}
