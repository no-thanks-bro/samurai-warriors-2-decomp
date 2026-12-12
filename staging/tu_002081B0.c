/* tu_002081B0: written from scratch in staging (batch 182, harness only). The file map's row
   0x2081B0-0x208760 (11 functions); boundary: docs/notes/batch182.md, "Unit boundary".

   The stage objects' id tables and part records (after tu_00204B00.c, the objects' draw
   code): SPR 0x1C0 points to a table of 16-byte records per object id (func_002081B0 reads
   byte k, func_002081D0 the u16 key at 0xE), SPR 0x1C4 to the record pointers
   (func_002081F0): a record has its part count at 0x4 and its parts from 0x30 on, each part
   0x10 or 0x20 bytes (func_002082B0 = next part) with a model id, an angle, a kind and a
   translation. func_00208390 makes a part's matrix from the object's base matrix at
   SPR 0x0, func_002084D0 draws every part of an object (tu_00204B00.c's func_002065B0) and
   then its lights (tu_002F3C20.c's func_002F50B0). The rest are small id tests.

   No data of its own (SPR only). */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* Obj70, func_002081B0 / 81D0 / 81F0 / 82B0 */
#include "tu_00204B00.h"    /* func_002065B0 */
#include "tu_002F3C20.h"    /* func_002F50B0 */
#include "vu0.h"

/* ---- types ---- */

/* an object id's record in the SPR 0x1C0 table (0x10): bytes read by func_002081B0 (k = 2, 3,
   7, 10, 11, 13 ...), the u16 key at 0xE (func_002081D0 reads it through the byte array: a u16
   member gives the addu operands swapped) */
typedef struct {
    u8 b[0x10];
} T208Id;

/* a part of an object record (0x10 when kind & 1, else 0x20 with the translation) */
typedef struct {
    u16 id;             /* 0x00 model id */
    u16 pad2;
    f32 f4;             /* 0x04 angle (kinds 0, 1) */
    u8 f8;              /* 0x08 turn of the shape boxes (tu_00212E40.h T212Ent) */
    u8 pad9[3];
    int fC;             /* 0x0C kind: 0 = turn + move, 1 = turn, 2 = move, 3 = base matrix */
    QVec v10;           /* 0x10 translation (kinds 0, 2) */
} T208Ent;

/* an object record (SPR 0x1C4 table) */
typedef struct {
    u16 f0;             /* 0x00 */
    u16 f2;             /* 0x02 number of lights */
    u16 f4;             /* 0x04 number of parts */
    u8 pad6[0x30 - 6];
    T208Ent e[1];       /* 0x30 the parts */
} T208Rec;

typedef struct {
    QVec r[4];
} T208Mat;

/* ---- callees ---- */

int func_002105B0(u16 id, int k);       /* tu_00210220 (asm): a byte of the model's info */
void *func_002105D0(u16 id);            /* tu_00210220 (asm): the model (tu_00204B00.c: T204Mdl *) */

/* ---- this unit ---- */

int func_00208210(int id);
int func_00208260(int id);
u8 func_002082E0(u16 *e, u8 v);
u8 func_00208310(u16 *e, u8 v);
u8 func_00208340(u16 *e, u8 v);
void func_00208390(void *m, u16 *e);
void func_002084D0(Obj70 *o, f32 f);

/* `int id` with a (u16) index: the andi 0xFFFF is the callee's, and this unit's callers pass
   an int unmasked (types.h's prototype) */
//@ func_002081B0 0x2081b0
u8 func_002081B0(int id, int k) {
    return SPR(T208Id *, 0x1C0)[(u16)id].b[k];
}

//@ func_002081D0 0x2081d0
int func_002081D0(u16 id) {
    return *(u16 *)&SPR(T208Id *, 0x1C0)[id].b[0xE];
}

//@ func_002081F0 0x2081f0
void *func_002081F0(u16 id) {
    return SPR(T208Rec **, 0x1C4)[id];
}

//@ func_00208210 0x208210
int func_00208210(int id) {
    u8 c = func_002081B0(id, 10);
    if (c == 0x1C) {
        return 1;
    }
    if (c == 0x23) {
        return 1;
    }
    return c == 0x40;
}

//@ func_00208260 0x208260
int func_00208260(int id) {
    if (func_00208210(id)) {
        return 1;
    }
    return func_002081B0(id, 10) == 0x36;
}

//@ func_002082B0 0x2082b0
u16 *func_002082B0(u16 *e) {
    if (((T208Ent *)e)->fC & 1) {
        return e + 8;
    }
    return e + 16;
}

/* the three byte tests keep the result in its own u8 local preset with v (v0 from the start;
   assigning v itself gives a1 / v1 and a move) */
//@ func_002082E0 0x2082e0
u8 func_002082E0(u16 *e, u8 v) {
    u8 r = v;
    if (v == 3) {
        r = func_002105B0(*e, 1);
    }
    return r;
}

//@ func_00208310 0x208310
u8 func_00208310(u16 *e, u8 v) {
    u8 r = v;
    if (v == 3) {
        r = func_002105B0(*e, 0);
    }
    return r;
}

//@ func_00208340 0x208340
u8 func_00208340(u16 *e, u8 v) {
    u8 r = v;
    if (v == 6) {
        r = func_002105B0(*e, 1);
        r = func_002105B0(*e, 3);
    }
    return r;
}

//@ func_00208390 0x208390
void func_00208390(void *m, u16 *e) {
    T208Ent *p = (T208Ent *)e;
    if (p->fC == 3) {
        vu0CopyMatrix(m, (void *)0x70000000);
    } else if (p->fC == 1) {
        vu0Micro70(m, (void *)0x70000000, p->f4);
    } else if (p->fC == 2) {
        vu0TransMatrix(m, (void *)0x70000000, &p->v10);
    } else {
        vu0Micro70(m, (void *)0x70000000, p->f4);
        vu0TransMatrix(m, m, &p->v10);
    }
}

/* every part of object o drawn with its matrix (func_00208390's body written out, without its
   kind 3 copy: kind 3 draws with o's own matrix), then o's lights. Matched by: declaration order
   r, n, e, i, id (s1 / s0 / s4 / s3 / s2); a while loop with `i++` before the next-part call
   (the increment fills the call's delay slot); b a u32 (no andi on b + i); the two tests of the
   light part as separate early returns (an if block or one `||` gives another restore order
   in the epilogue, guide section 6 func_0021BF60) */
//@ func_002084D0 0x2084d0
void func_002084D0(Obj70 *o, f32 f) {
    T208Rec *r;
    u32 n;
    T208Ent *e;
    u32 i;
    u16 id;
    T208Mat m;
    u32 b;
    int k;
    r = func_002081F0(o->f54);
    n = r->f4;
    e = r->e;
    i = 0;
    while (i < n) {
        id = e->id;
        if (func_002105D0(id)) {
            if (e->fC == 3) {
                func_002065B0(o, id, o, f);
            } else {
                if (e->fC == 1) {
                    vu0Micro70(&m, (void *)0x70000000, e->f4);
                } else if (e->fC == 2) {
                    vu0TransMatrix(&m, (void *)0x70000000, &e->v10);
                } else {
                    vu0Micro70(&m, (void *)0x70000000, e->f4);
                    vu0TransMatrix(&m, &m, &e->v10);
                }
                vu0MulMatrix(&m, o, &m);
                func_002065B0(o, id, &m, f);
            }
        }
        i++;
        e = (T208Ent *)func_002082B0(&e->id);
    }
    if (o->f69 & 0x10) {
        return;
    }
    b = o->f5A;
    if (b == 0xFF) {
        return;
    }
    k = (o->f69 & 0x20) ? 1 : 2;
    for (i = 0; i < r->f2; i++) {
        func_002F50B0(b + i, k, f);
    }
}
