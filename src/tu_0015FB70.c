/* tu_0015FB70: written from scratch as a staging file (batch 266). The file map's row
   tu_0015FB70 (0x15FB70-0x15FE20, 4 functions), between src/tu_00151020.c (0x151020-0x15FB70)
   and the asm row tu_0015FE20. Boundary: docs/notes/batch266.md, "Unit boundary: tu_0015FB70".

   Character helpers on tu_00151020.c's types: the action setter's outside entry
   (func_0015FB70), the lock-on target choice (func_0015FB90: the nearer of two targets by the
   angle from the facing direction) and the motion set's clear / set-up (func_0015FD30 /
   func_0015FD50; MotionManager.c passes its records' 0x40 block - tu_00151020.c MotSet).

   Data used: none of its own (the float constants are immediates). */

#include "common.h"
#include "types.h"
#include "vu0.h"
#include "tu_0015FB70.h"   /* this unit's functions other units call (batch 259) */

/* ---- types ---- */

/* the motion set's file block (tu_00151020.c MotHdr / Mot20 / Mot30) */
typedef struct T15FMot30 T15FMot30;
typedef struct {
    u32 f00;            /* 0x00 nonzero: not set up here */
    u8 pad04[4];
    u32 f08;            /* 0x08 number of 0x20 records */
    u32 f0C;            /* 0x0C number of 0x30 records */
} T15FHdr;
typedef struct {
    u8 pad00[0x14];
    T15FMot30 *f14;     /* 0x14 the 0x30 record of this action, NULL = none */
    u8 pad18[8];
} T15FMot20;
struct T15FMot30 {
    u8 pad00[2];
    u16 f02;            /* 0x02 the action it belongs to */
    u8 pad04[0x2C];
};
/* the motion set (Chara.f110; tu_00151020.c MotSet, 0x20; MotionManager.c MmRec + 0x40) */
struct MotSet {
    T15FHdr *f00;       /* 0x00 */
    T15FHdr *f04;       /* 0x04 */
    T15FMot20 *f08;     /* 0x08 the 0x20 records (after the header) */
    T15FMot30 *f0C;     /* 0x0C the 0x30 records (after the 0x20 records) */
    s8 b10_0 : 1;       /* 0x10 set up (MotionManager.c MmRec.b50_0) */
    u8 pad11[0xB];
    u8 f1C;             /* 0x1C character id */
    u8 pad1D[3];
};

/* ---- functions of other units ---- */

void func_00156EB0(Chara *o, u16 id);   /* tu_00151020.c (asm): the action setter */

/* ---- helpers ---- */

/* |a| through abs.s (tu_00151020.c / MotionManager.c fabsf_ee) */
static inline f32 t15f_fabs(f32 a) {
    f32 r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(a));
    return r;
}

/* ---- functions ---- */

//@ func_0015FB70 0x15FB70
void func_0015FB70(Chara *o, u16 id) {
    func_00156EB0(o, id);
}

/* make p o's lock-on target when o has none or p lies nearer to o's facing direction */
//@ func_0015FB90 0x15FB90
void func_0015FB90(Chara *o, Chara *p) {
    Mov *m = &o->m;
    QVec a, b;
    f32 da, db;
    if (o->m.f30->f1C & 0x20) {
        return;
    }
    if (m->f90 != NULL) {
        vu0SubVector(&a, &m->f90->f40, &o->f40);
        vu0SubVector(&b, &p->f40, &o->f40);
        da = vu0Micro30(a.x, a.z) - o->f50.y;
        if (da > 3.1415927f) {
            da -= 6.2831855f;
        } else if (da < -3.1415927f) {
            da += 6.2831855f;
        }
        db = vu0Micro30(b.x, b.z) - o->f50.y;
        if (db > 3.1415927f) {
            db -= 6.2831855f;
        } else if (db < -3.1415927f) {
            db += 6.2831855f;
        }
        if (t15f_fabs(da) > t15f_fabs(db)) {
            m->f90 = p;
            p->m.f90 = p;
        }
    } else {
        m->f90 = p;
        p->m.f90 = p;
    }
}

//@ func_0015FD30 0x15FD30
void func_0015FD30(struct MotSet *s) {
    func_00118950(s, 0x20, 0);
}

/* set up motion set s from its file block h (k = the character id): the 0x20 records follow
   the header, the 0x30 records follow them; each 0x30 record is linked into its action's */
//@ func_0015FD50 0x15FD50
int func_0015FD50(T15FHdr *h, struct MotSet *s, u8 k) {
    T15FMot20 *e;       /* declared before i: the counter takes the lowest register */
    T15FMot30 *r;
    u32 i;
    s->f00 = h;
    s->f04 = h;
    if (h->f00 != 0) {
        return 0;
    }
    e = (T15FMot20 *)(h + 1);
    s->f08 = e;
    r = (T15FMot30 *)((u8 *)e + ((s->f04->f08 << 5) & ~3));
    for (i = 0; i < s->f04->f08; i++, e++) {
        e->f14 = NULL;
    }
    s->f0C = r;
    for (i = 0; i < s->f04->f0C; i++, r++) {
        s->f08[r->f02].f14 = r;
    }
    s->b10_0 = 1;
    s->f1C = k;
    return 1;
}
