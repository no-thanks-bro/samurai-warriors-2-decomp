/* tu_00208B40: written from scratch in staging (batch 236). The file map's row
   0x208B40-0x208D40 (2 functions); boundary: docs/notes/batch236.md, "Unit boundary".

   The stage objects' id and record tables (the ones tu_002081B0.c reads): func_00208B50
   (tu_00196E60's func_00197A10) clears SPR 0x1C0..0x1CF, points SPR 0x1C0 at the id table
   and SPR 0x1C4 at the record offsets of the record file (a count word, then one offset
   per record, made pointers here; SPR 0x1C8 = the count), then snaps each part's angle to
   0, pi / 2, -pi / 2 or pi and stores which (the turn byte f8; 4 = none) - an angle of 0
   also sets bit 1 of the kind. func_00208B40 (tu_00196E60's func_00197980) is empty.

   No data of its own. */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* func_002081F0 / func_002082B0, func_00118BC0 */

/* ---- types ---- */

/* a part of an object record (tu_002081B0.c's T208Ent) */
typedef struct {
    u16 id;             /* 0x00 model id */
    u16 pad2;
    f32 f4;             /* 0x04 angle */
    u8 f8;              /* 0x08 turn: 0 = 0, 1 = pi / 2, 2 = pi, 3 = -pi / 2, 4 = other */
    u8 pad9[3];
    int fC;             /* 0x0C kind (bit 1 set here for an angle of 0) */
} T208BEnt;

/* an object record (tu_002081B0.c's T208Rec) */
typedef struct {
    u16 f0;             /* 0x00 */
    u16 f2;             /* 0x02 */
    u16 f4;             /* 0x04 number of parts */
    u8 pad6[0x30 - 6];
    T208BEnt e[1];      /* 0x30 the parts */
} T208BRec;

/* the record file: a count, then one offset per record (pointers after func_00208B50) */
typedef struct {
    u32 n;              /* 0x0 */
    u32 ofs[1];         /* 0x4 */
} T208BFile;

static inline f32 t208b_abs(f32 x)
{
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

//@ func_00208B40 0x208b40
void func_00208B40(void)
{
}

//@ func_00208B50 0x208b50
void func_00208B50(u8 *ids, T208BFile *f)
{
    u32 i;
    T208BRec *r;
    u32 j;
    T208BEnt *e;
    f32 a;
    func_00118BC0((void *)0x700001C0, 0x10);
    SPR(u8 *, 0x1C0) = ids;
    SPR(u32 *, 0x1C4) = f->ofs;
    SPR(u32, 0x1C8) = f->n;
    for (i = 0; i < f->n; i++) {
        f->ofs[i] += (u32)f;
    }
    for (i = 0; i < SPR(u32, 0x1C8); i++) {
        r = func_002081F0(i);
        e = r->e;
        for (j = 0; j < r->f4;) {
            e->f8 = 4;
            a = e->f4;
            if (!(0.0001f <= t208b_abs(a))) {
                e->f4 = 0.0f;
                e->f8 = 0;
                e->fC |= 2;
            } else if (!(0.0001f <= t208b_abs(a - 1.5707964f))) {
                e->f4 = 1.5707964f;
                e->f8 = 1;
            } else if (!(0.0001f <= t208b_abs(1.5707964f + a))) {
                e->f4 = -1.5707964f;
                e->f8 = 3;
            } else if (!(0.0001f <= t208b_abs(a - 3.1415927f)) || !(0.0001f <= t208b_abs(3.1415927f + a))) {
                e->f4 = 3.1415927f;
                e->f8 = 2;
            }
            j++;
            e = (T208BEnt *)func_002082B0(&e->id);
        }
    }
}
