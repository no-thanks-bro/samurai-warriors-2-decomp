/* tu_00190780: written from scratch in staging (batch 248). The file map's rows tu_00190780,
   tu_00190C90, tu_00190F10 and tu_00191160 (0x190780-0x191540, 23 functions) as one file:
   every function works on the current Field object (types.h StageHdr through D_0039C4E8)
   and its 32 x 32 cell grid (Field.h fld_cell), and the evidence says this is Field.c's tail
   (docs/notes/batch248.md, "Unit boundary"). The next function, 0x191540, is
   tu_00191540.c's (Field.c's timer callback).

   - func_00190780 .. func_00190B60: cell tests (in the grid, flag bits f10, bytes f14[k]) and
     the rectangle setters of those bits / bytes; func_001907E0 calls fn(cell, arg) for every
     f50 record's cell;
   - func_00190C90 / 0x190E10 / 0x190E90: the position index of a cell (its record's byte 0xC,
     else the first open neighbour's) and the h->f64 position it names;
   - func_00190F10 .. func_001910F0: the h->f64 positions, the record's bit word 0x24, the
     number of areas h->fF8 and a cell's area (record byte 9);
   - func_00191160 / 0x1912E0 / 0x191420 (static) with their wrappers 0x1914B0 / 0x1914E0 /
     0x191510: world x / z to the area's local vector and back (h->f70[area]). */

#include "common.h"
#include "types.h"          /* StageHdr, D_0039C4E8, QVec, func_001914B0 / func_00191510 */
#include "Field.h"          /* FldCell, FldInfo, fld_cell, D_003772E0 / D_00377300 */
#include "Stage.h"          /* func_00193780 */
#include "SecretsScene.h"   /* func_001FA700 */
#include "vu0.h"            /* vu0CopyVector */

/* ---- types ---- */

/* an x / z pair (func_00191510's output; tu_001D5740.c's T57XZ) */
typedef struct {
    f32 x;
    f32 z;
} T190XZ;

/* an area of the stage header (StageHdr + 0x70 + k * 0x10, k < fF8; k = the cell record's
   byte 9) */
typedef struct {
    u8 pad0[4];
    s8 f4;              /* 0x74 cell x of the area's origin */
    s8 f5;              /* 0x75 cell z */
    u8 f6;              /* 0x76 height index (func_00193780) */
    u8 pad7;
    f32 f8;             /* 0x78 world x of the origin */
    f32 fC;             /* 0x7C world z */
} T190Area; /* 0x10 */

/* the stage header (types.h StageHdr) past its named fields */
typedef struct {
    u8 pad00[0x60];
    u32 f60;            /* 0x60 number of f64 positions */
    QVec *f64;          /* 0x64 positions */
    u8 pad68[8];
    T190Area f70[3];    /* 0x70 areas */
    u8 padA0[0xF8 - 0xA0];
    u8 fF8;             /* 0xF8 number of areas */
} T190Hdr;
#define T190_H(h) ((T190Hdr *)(h))

/* the cell record's (FldInfo) bit word at 0x24 */
#define T190_F24(i) (*(u32 *)((u8 *)(i) + 0x24))

/* ---- functions of other units ---- */

int func_00193810(QVec *v);                     /* Stage.c */

/* ---- functions ---- */

//@ func_00190780 0x190780
int func_00190780(u8 *c) {
    return fld_cell(D_0039C4E8, c) != NULL;
}

//@ func_001907E0 0x1907e0
int func_001907E0(int (*fn)(u16 *, void *), void *arg) {
    StageHdr *h = D_0039C4E8;
    u32 i;
    for (i = 0; i < h->f54; i++) {
        u8 c[2];
        *(u16 *)c = ((FldCell *)h->f50)[i].f0->f4;
        if (!fn((u16 *)c, arg)) {
            return 0;
        }
    }
    return 1;
}

//@ func_00190890 0x190890
int func_00190890(u8 *c, int k) {
    FldCell *e = fld_cell(D_0039C4E8, c);
    if (e == NULL) {
        return 0;
    }
    return (k & e->f10) != 0;
}

//@ func_00190910 0x190910
int func_00190910(QVec *pos, int k) {
    T190XZ xz;
    u8 c[2];
    func_00191510(&xz, pos);
    c[0] = (int)xz.x / 5000;
    c[1] = (int)xz.z / 5000;
    return func_00190890(c, k);
}

/* sets (on) or clears the flag bits `mask` in f10 of every cell of the rectangle a..b; clearing
   ors the record's default flags back */
//@ func_001909B0 0x1909b0
void func_001909B0(u8 *a, u8 *b, u32 mask, int on) {
    u8 c[2];
    FldCell *e;
    for (c[1] = a[1]; c[1] <= b[1]; c[1]++) {
        for (c[0] = a[0]; c[0] <= b[0]; c[0]++) {
            e = fld_cell_u8(D_0039C4E8, c);
            if (e != NULL) {
                if (on) {
                    e->f10 |= mask;
                } else {
                    e->f10 &= ~mask;
                    e->f10 |= e->f0->f0;
                }
            }
        }
    }
}

//@ func_00190AE0 0x190ae0
int func_00190AE0(u8 *c, u8 k) {
    FldCell *e = fld_cell(D_0039C4E8, c);
    if (e == NULL) {
        return 0;
    }
    return ((u8 *)e + k)[0x14];
}

/* sets (on) or clears the bits `bits` in byte f14[k] of every cell of the rectangle a..b */
//@ func_00190B60 0x190b60
void func_00190B60(u8 *a, u8 *b, u8 k, int bits, int on) {
    StageHdr *h = D_0039C4E8;
    u8 c[2];
    FldCell *e;
    for (c[1] = a[1]; c[1] <= b[1]; c[1]++) {
        for (c[0] = a[0]; c[0] <= b[0]; c[0]++) {
            e = fld_cell_u8(h, c);
            if (e != NULL) {
                if (on) {
                    e->f14[k] |= (u8)bits;
                } else {
                    e->f14[k] &= (u8)~(u8)bits;
                }
            }
        }
    }
}

/* the unit's enum (a loop counter of this type keeps its constant-init guard) */
typedef enum { T190_K0 } T190K;

//@ func_00190C90 0x190c90
static int func_00190C90(u8 *c) {
    StageHdr *h = D_0039C4E8;
    FldCell *e = fld_cell(h, c);
    FldInfo *r;
    T190K j;
    int d;
    int k;
    u8 n[2];
    if (e == NULL) {
        return 0xF;
    }
    r = e->f0;
    k = r->padC[0];
    if (k == 0xF && r->f8 != 0xFF) {
        for (j = 0; j < 4; j++) {
            d = j * 2;
            if ((e->f18[d] & 0x11) != 0) {
                *(u16 *)n = r->f4;
                n[0] = n[0] + D_003772E0[d];
                n[1] = n[1] + D_00377300[d];
                e = fld_cell(h, n);
                if (e) {
                    k = e->f0->padC[0];
                }
                break;
            }
        }
    }
    return k;
}

//@ func_00190E10 0x190e10
static int func_00190E10(QVec *pos) {
    T190XZ xz;
    u8 c[2];
    func_00191510(&xz, pos);
    c[0] = (int)xz.x / 5000;
    c[1] = (int)xz.z / 5000;
    return func_00190C90(c);
}

//@ func_00190E90 0x190e90
int func_00190E90(QVec *out, QVec *pos) {
    StageHdr *h = D_0039C4E8;
    u32 k = func_00190E10(pos);
    if (k == 0xF) {
        return 0;
    }
    if (k < T190_H(h)->f60) {
        vu0CopyVector(out, &T190_H(h)->f64[k]);
        return 1;
    }
    return 0;
}

//@ func_00190F10 0x190f10
void func_00190F10(QVec *out, u32 k) {
    StageHdr *h = D_0039C4E8;
    if (k < T190_H(h)->f60) {
        vu0CopyVector(out, &T190_H(h)->f64[k]);
    }
}

//@ func_00190F40 0x190f40
u32 func_00190F40(void) {
    return T190_H(D_0039C4E8)->f60;
}

//@ func_00190F50 0x190f50
int func_00190F50(u8 *c, int bit) {
    FldCell *e = fld_cell(D_0039C4E8, c);
    if (e == NULL) {
        return 0;
    }
    return (T190_F24(e->f0) & (1 << bit)) != 0;
}

//@ func_00190FE0 0x190fe0
int func_00190FE0(u8 *c, u32 mask) {
    FldCell *e = fld_cell(D_0039C4E8, c);
    if (e == NULL) {
        return 0;
    }
    return (T190_F24(e->f0) & mask) != 0;
}

//@ func_00191060 0x191060
u32 func_00191060(void) {
    return T190_H(D_0039C4E8)->fF8;
}

//@ func_00191070 0x191070
int func_00191070(u8 *c) {
    FldCell *e = fld_cell(D_0039C4E8, c);
    if (e == NULL) {
        return 0;
    }
    return e->f0->f9;
}

//@ func_001910F0 0x1910f0
void func_001910F0(u8 *out, u8 *c) {
    StageHdr *h = D_0039C4E8;
    u8 *a = (u8 *)h + func_00191070(c) * 16;
    out[0] = c[0] - (s8)a[0x74];
    out[1] = c[1] - (s8)a[0x75];
}

/* the area of cell c (func_00191070 on h) */
static inline int t190_area(StageHdr *h, u8 *c)
{
    FldCell *e = fld_cell(h, c);
    if (e == NULL) {
        return 0;
    }
    return e->f0->f9;
}

//@ func_00191160 0x191160
static void func_00191160(StageHdr *h, QVec *out, T190XZ *in) {
    if (T190_H(h)->fF8 > 1) {
        u8 c[2];
        u8 k;
        T190Area *a;
        c[0] = (int)in->x / 5000;
        c[1] = (int)in->z / 5000;
        k = t190_area(h, c);
        a = &T190_H(h)->f70[k];
        out->x = in->x - a->f8;
        out->y = func_00193780(a->f6);
        out->z = in->z - a->fC;
        out->w = 1.0f;
        out->y = func_001FA700(out);
    } else {
        out->x = in->x;
        out->z = in->z;
        out->w = 1.0f;
        out->y = func_001FA700(out);
    }
}

//@ func_001912E0 0x1912e0
void func_001912E0(StageHdr *h, QVec *out, T190XZ *in) {
    if (T190_H(h)->fF8 > 1) {
        u8 c[2];
        u8 k;
        T190Area *a;
        c[0] = (int)in->x / 5000;
        c[1] = (int)in->z / 5000;
        k = t190_area(h, c);
        a = &T190_H(h)->f70[k];
        out->x = in->x - a->f8;
        out->y = 0.0f;
        out->z = in->z - a->fC;
        out->w = 1.0f;
    } else {
        out->x = in->x;
        out->y = 0.0f;
        out->z = in->z;
        out->w = 1.0f;
    }
}

//@ func_00191420 0x191420
static void func_00191420(StageHdr *h, T190XZ *out, QVec *in) {
    if (T190_H(h)->fF8 > 1) {
        u8 k = func_00193810(in);
        T190Area *a = &T190_H(h)->f70[k];
        out->x = in->x + a->f8;
        out->z = in->z + a->fC;
    } else {
        out->x = in->x;
        out->z = in->z;
    }
}

//@ func_001914B0 0x1914b0
void func_001914B0(void *out, void *pos) {
    func_00191160(D_0039C4E8, out, pos);
}

//@ func_001914E0 0x1914e0
void func_001914E0(void *out, void *pos) {
    func_001912E0(D_0039C4E8, out, pos);
}

//@ func_00191510 0x191510
void func_00191510(void *xz, void *pos) {
    func_00191420(D_0039C4E8, xz, pos);
}
