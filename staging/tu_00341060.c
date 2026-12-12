/* tu_00341060: written from scratch in staging (batch 186, harness only). The file map's four
   rows tu_00341060 (0x341060-0x3412E0, 1 function), tu_003412E0 (0x3412E0-0x341980, 3),
   tu_00341980 (0x341980-0x341D40, 2) and tu_00341D40 (0x341D40-0x342260, 3) in one file;
   boundary: docs/notes/batch186.md, "Unit boundary - tu_00341060".

   The ground and the stage-cell side of the hit system (tu_0033F050.c's side tests,
   tu_00212E40.c's object tests, SecretsScene.c / StgTexture.c's callers):
   - func_00341060: the ground height under a point (the stage grid's 500 x 500 cells, each
     split into two triangles by its slope kind, or a raised block's height);
     func_00341520 the same for a ground point record (height, texture kind, slope push and
     the triangle's normal; func_003412E0 / func_00341460 copy a grid vertex's / block's
     attributes into it).
   - func_00342130: the cells a moving point's segment can touch (its x / z box grown by
     the radius + 3, in cell units) into the list D_005F2C50 (func_00341D40 from the stage
     grid, func_00341F40 from a raised block level); func_00341980 runs tu_0033F050's side
     tests (the tables D_00399520 / D_00399540) on every listed cell's box, func_00341AD0
     tests the segment against the 5000-unit map cell it enters (func_00190890 / 0x18C7C0).

   Data: .rodata D_00399550 (the cell size vector), D_00399560 (the diagonal masks),
   D_00399570 (the eight slope normals) and .bss D_005F2C50 (the cell list) are this file's;
   they stay externs here (see the notes' promotion list). */

#include "common.h"
#include "types.h"          /* QVec, SecHit, D_004E2DC0, func_00342130 / func_00341980 */
#include "macros.h"         /* SPR */
#include "vu0.h"            /* vu0Normalize, vu0ScaleVector(XYZ), vu0AddVector, vu0CopyVector, vu0GrowBoxXZ */
#include "Stage.h"          /* func_00194690, func_00193780 */
#include "tu_00212E40.h"    /* T212Box */
#include "tu_0018C480.h"    /* func_0018C7C0 */

/* ---- types ---- */

/* a vertex of the stage grid (Stage.c's Cell, 0x14; SPR 0x7F0) as this file reads it */
typedef struct {
    void *f00;          /* 0x00 object list (ObjNode *) */
    s16 f04;            /* 0x04 height */
    u16 f06;            /* 0x06 texture entry (0xFFFF = none) */
    u8 pad08[4];
    u8 f0C : 7;         /* 0x0C */
    u8 b0C_7 : 1;
    u8 b0D_0 : 2;       /* 0x0D slope kind: bit 1 flat, bit 0 the diagonal */
    u8 : 6;
    u8 b0E_0 : 3;       /* 0x0E slope direction (0..7) */
    u8 b0E_3 : 1;       /*      slope push */
    u8 b0E_4 : 1;       /*      strong push */
    u8 : 1;
    u8 b0E_6 : 1;
    u8 : 1;
    u8 f0F;             /* 0x0F side mask 3 */
    union {
        u32 w;
        u8 b[4];        /* side masks 0..2, flags */
    } f10;              /* 0x10 */
} T341Vtx;

/* a block of a raised level (Stage.c's Blk, 0x0C; SPR 0x7F4 + 4 * i) */
typedef struct {
    void *f00;          /* 0x00 object list */
    u16 f04;            /* 0x04 texture entry (0xFFFF = none) */
    u8 f06 : 7;         /* 0x06 */
    u8 b06_7 : 1;
    u8 b07_0 : 2;       /* 0x07 used */
    u8 : 6;
    union {
        u32 w;
        u8 b[4];        /* side masks 0..2, flags */
    } f08;              /* 0x08 */
} T341Blk;

/* an entry of the texture table (func_00194910, 0x0C) */
typedef struct {
    u16 f0;             /* 0x00 */
    u8 pad2[0xA];
} T341Tex;

/* a cell of the list D_005F2C50 (0x50; tu_00212E40.c's T212Cell) */
typedef struct {
    u8 f0;              /* 0x00 x */
    u8 f1;              /* 0x01 z */
    u8 f2;              /* 0x02 flags (bit 7: tu_00212E40) */
    u8 pad3;
    void *f4;           /* 0x04 object list */
    u8 f8[4];           /* 0x08 side masks (one per test kind) */
    u8 padC[4];
    T212Box box;        /* 0x10 the cell */
    T212Box grown;      /* 0x30 grown by the radius */
} T341Cell;

/* the ground point record (SecretsScene.c's HitObj) */
typedef struct {
    QVec *f0;           /* 0x00 the point */
    u8 f4;              /* 0x04 ground kind (func_001FC400) */
    u8 f5;              /* 0x05 (func_001FCB00) */
    u8 pad6[0xA];
    f32 f10;            /* 0x10 ground height */
    f32 f14;            /* 0x14 */
    struct {
        u8 b0 : 1;
        u8 b1 : 1;      /* slope push set */
        u8 b2 : 1;
        u8 : 5;
    } f18;              /* 0x18 */
    u8 pad19[3];
    u8 f1C;             /* 0x1C level */
    u8 f1D;             /* 0x1D */
    u8 f1E;             /* 0x1E grid x */
    u8 f1F;             /* 0x1F grid z */
    QVec f20;           /* 0x20 slope push */
    QVec f30;           /* 0x30 ground normal */
} T341Pt;

/* an x / z pair */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T341XZ;

/* ---- variables ---- */

extern const QVec D_00399550;                   /* .rodata (500, 0, 500, 0): the cell size */
extern const u8 D_00399560[];                   /* .rodata: the masks of the four diagonal tests */
extern const QVec D_00399570[8];                /* .rodata: the slope normals */
extern T341Cell D_005F2C50[16];                 /* .bss: the cell list (tu_00212E40.c) */
extern int (*const D_00399520[])(SecHit *h);    /* .rodata (tu_0033F050): the side tests */
extern int (*const D_00399540[])(SecHit *h);    /* .rodata (tu_0033F050): the diagonal tests */

/* ---- functions of other units ---- */

int func_00193770(void);                        /* Stage.c: number of raised levels */
int func_00193810(QVec *v);                     /* Stage.c */
int func_001938B0(QVec *v);                     /* Stage.c: the level under v (-1 = none) */
void func_001947A0(T341Vtx **out, int x, int z); /* Stage.c: the four vertices of a cell */
void func_00194760(QVec *v);                    /* Stage.c: clamp to the grid */
T341Vtx *func_00194800(int x, int z);           /* Stage.c */
T341Blk *func_00194830(int i, int x, int z);    /* Stage.c */
T341Tex *func_00194910(void);                   /* Stage.c (int there) */
int func_001FC400(int i);                       /* StgTexture.c */
int func_001FCB00(void *list);                  /* StgTexture.c (ObjNode *) */
int func_00190890(u8 *c, int k);                /* tu_00190890 (asm; tu_001F2180.c) */

/* ---- this file ---- */

void func_003412E0(T341Pt *h, T341Vtx *c);
void func_00341460(T341Pt *h, int i);
int func_00341AD0(SecHit *h);
u8 func_00341D40(int *r, f32 rad);
u8 func_00341F40(int *r, int i, f32 rad);

/* ---- helpers ---- */

/* box {min, max} of a and b: lqc2 vf4,(a); lqc2 vf5,(b); vmini.xyzw vf6; vmax.xyzw vf7;
   sqc2 vf6,0(d); sqc2 vf7,0x10(d) (func_00342130) */
static inline void t341MinMaxVector(void *d, void *a, void *b)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "vmini.xyzw $vf6, $vf4, $vf5\n"
        "vmax.xyzw $vf7, $vf4, $vf5\n"
        "sqc2 $vf6, 0x0(%0)\n"
        "sqc2 $vf7, 0x10(%0)\n"
        VU0_RE : : "r"(d), "r"(a), "r"(b) : "memory");
}

/* a rectangle (x0, x1, z0, z1) grown by f: mfc1 t1,f; lqc2 vf4,(s); qmtc2.ni t1,vf5;
   vsubx.xz vf4,vf4,vf5x; vaddx.yw vf4,vf4,vf5x; sqc2 vf4,(d) (func_00342130) */
static inline void t341GrowRectXZ(void *d, void *s, f32 f)
{
    __asm__ __volatile__(VU0_NR
        "mfc1 $9, %2\n"
        "lqc2 $vf4, 0x0(%1)\n"
        "qmtc2.ni $9, $vf5\n"
        "vsubx.xz $vf4, $vf4, $vf5x\n"
        "vaddx.yw $vf4, $vf4, $vf5x\n"
        "sqc2 $vf4, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(s), "f"(f) : "memory", "$9");
}

/* lqc2 vf1,(a); vftoi0.xyzw vf2,vf1; sqc2 vf2,(d) (func_00342130) */
static inline void t341FTOI0Vector(void *d, void *a)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "vftoi0.xyzw $vf2, $vf1\n"
        "sqc2 $vf2, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a) : "memory");
}

/* the height at (fx, fz) inside a cell's triangle: the edge along z through p / q plus the
   edge along x through s / r, less their shared corner e (fz's term first, as the original
   adds them) */
#define T341_TRI(p, q, r, s, e) (fz * (q) + (1.0f - fz) * (p) + fx * (r) + (1.0f - fx) * (s) - (e))

/* ======== tu_00341060 (0x341060-0x3412E0) ======== */

/* the ground height under p: a raised level's height, else the grid triangle's */
//@ func_00341060 0x341060
f32 func_00341060(QVec *p) {
    f32 fx = 0.00199999986f * p->x;
    f32 fz = 0.00199999986f * p->z;
    int x = (int)fx;
    int z = (int)fz;
    int i;
    T341Vtx *c[4];
    int k;
    f32 a;
    f32 b;
    f32 e;

    if (func_00193770()) {
        i = func_001938B0(p);
        if (i != -1) {
            return func_00193780(i);
        }
    } else if (D_004E2DC0[0] == 2) {
        return func_00193780(0);
    }
    if (!func_00194690(x, z)) {
        return 0.0f;
    }
    func_001947A0(c, x, z);
    k = c[0]->b0D_0;
    if (k & 2) {
        return c[0]->f04;
    }
    fx -= x;
    fz -= z;
    if (k & 1) {
        b = c[3]->f04;
        a = c[0]->f04;
        if (fx < fz) {
            e = c[2]->f04;
            return T341_TRI(a, e, b, e, e);
        }
        e = c[1]->f04;
        return T341_TRI(e, b, e, a, e);
    }
    a = c[2]->f04;
    b = c[1]->f04;
    if (1.0f > fx + fz) {
        e = c[0]->f04;
        return T341_TRI(e, a, b, e, e);
    }
    e = c[3]->f04;
    return T341_TRI(b, e, e, a, e);
}

/* ======== tu_003412E0 (0x3412E0-0x341980) ======== */

/* the attributes of grid vertex c */
//@ func_003412E0 0x3412e0
void func_003412E0(T341Pt *h, T341Vtx *c) {
    int t = c->f06;
    if (t != 0xFFFF) {
        h->f4 = func_001FC400(func_00194910()[t].f0);
    }
    h->f1D = c->f0C;
    if (c->b0E_3) {
        if (c->b0E_4) {
            vu0ScaleVectorXYZ(&h->f20, (void *)&D_00399570[c->b0E_0], 2000.0f * SPR(f32, 0x878));
        } else {
            vu0ScaleVectorXYZ(&h->f20, (void *)&D_00399570[c->b0E_0], 200.0f * SPR(f32, 0x878));
        }
        h->f18.b1 = 1;
    }
    if (c->b0E_6) {
        h->f5 = func_001FCB00(c->f00);
    }
    h->f18.b2 = c->b0C_7;
}

/* the attributes of the block of level i under h */
//@ func_00341460 0x341460
void func_00341460(T341Pt *h, int i) {
    T341Blk *b = func_00194830(i, h->f1E, h->f1F);
    if (b) {
        if (b->f04 != 0xFFFF) {
            h->f4 = func_001FC400(func_00194910()[b->f04].f0);
        }
        h->f1D = b->f06;
        h->f1C = i;
        h->f18.b2 = b->b06_7;
    }
}

/* the ground under h->f0: height, attributes and normal */
//@ func_00341520 0x341520
void func_00341520(T341Pt *h) {
    f32 fx = 0.00199999986f * h->f0->x;
    f32 fz = 0.00199999986f * h->f0->z;
    int x;
    int z;
    int i = -1;
    f32 a;
    f32 b;
    f32 e;
    T341Vtx *c[4];
    QVec n;
    int k;

    x = (int)fx;
    h->f1E = x;
    z = (int)fz;
    h->f1F = z;
    if (func_00193770()) {
        i = func_001938B0(h->f0);
        if (i != -1) {
            h->f10 = func_00193780(i);
            if (i > 0) {
                func_00341460(h, i);
                return;
            }
        }
    } else if (D_004E2DC0[0] == 2) {
        h->f10 = func_00193780(0);
        func_00341460(h, 0);
        return;
    }
    if (!func_00194690(x, z)) {
        return;
    }
    func_001947A0(c, x, z);
    func_003412E0(h, c[0]);
    if (i != -1) {
        return;
    }
    k = c[0]->b0D_0;
    if (k & 2) {
        h->f10 = c[0]->f04;
        return;
    }
    fx -= x;
    fz -= z;
    if (k & 1) {
        b = c[3]->f04;
        a = c[0]->f04;
        if (fx < fz) {
            e = c[2]->f04;
            h->f10 = T341_TRI(a, e, b, e, e);
            n.x = b - e;
            n.y = -500.0f;
            n.z = e - a;
            n.w = 0.0f;
            vu0Normalize(&h->f30, &n);
            return;
        }
        e = c[1]->f04;
        h->f10 = T341_TRI(e, b, e, a, e);
        n.x = e - a;
        n.y = -500.0f;
        n.z = b - e;
        n.w = 0.0f;
        vu0Normalize(&h->f30, &n);
        return;
    }
    a = c[2]->f04;
    b = c[1]->f04;
    if (1.0f > fx + fz) {
        e = c[0]->f04;
        h->f10 = T341_TRI(e, a, b, e, e);
        n.x = b - e;
        n.y = -500.0f;
        n.z = a - e;
        n.w = 0.0f;
        vu0Normalize(&h->f30, &n);
        return;
    }
    e = c[3]->f04;
    h->f10 = T341_TRI(b, e, e, a, e);
    n.x = e - a;
    n.y = -500.0f;
    n.z = e - b;
    n.w = 0.0f;
    vu0Normalize(&h->f30, &n);
}

/* ======== tu_00341980 (0x341980-0x341D40) ======== */

/* tu_0033F050's side tests on every listed cell (side masks of kind a) */
//@ func_00341980 0x341980
void func_00341980(SecHit *h, int a) {
    u8 n;
    int i;
    T341Cell *e;

    SPR(f32, 0x710) = SPR(f32, 0x714) = 500.2f;
    for (e = D_005F2C50, n = 0; n < SPR(u8, 0x709); n++, e++) {
        SPR(T212Box *, 0x718) = &e->box;
        SPR(T212Box *, 0x71C) = &e->grown;
        for (i = 0; i < 8; i++) {
            if (e->f8[a] & (1 << i)) {
                D_00399520[i](h);
            }
        }
        for (i = 0; i < 4; i++) {
            if ((D_00399560[i] & e->f8[a]) == D_00399560[i]) {
                D_00399540[i](h);
            }
        }
    }
}

/* the segment against the 5000-unit map cell its end enters (the side test of the
   direction from the start's cell) */
//@ func_00341AD0 0x341ad0
int func_00341AD0(SecHit *h) {
    QVec *q = h->f4;
    f32 x = q->x;
    f32 z = q->z;
    u8 b[2];
    u8 a[2];
    int k;
    T341XZ m;
    T212Box g;
    T212Box gg;

    if (SPR(f32, 0x6F0) > 0.0f) {
        x = x + h->fC;
    } else {
        x = x - h->fC;
    }
    if (SPR(f32, 0x6F8) > 0.0f) {
        z = z + h->fC;
    } else {
        z = z - h->fC;
    }
    a[0] = (int)x / 5000;
    a[1] = (int)z / 5000;
    if (!func_00190890(a, 2)) {
        return 0;
    }
    q = h->f0;
    x = q->x;
    z = q->z;
    b[0] = (int)x / 5000;
    b[1] = (int)z / 5000;
    if (func_00190890(b, 2)) {
        return 0;
    }
    k = func_0018C7C0(a, b);
    if (k >= 8) {
        return 0;
    }
    SPR(f32, 0x710) = SPR(f32, 0x714) = 5000.2f;
    m.x = 2500.0f + 5000.0f * (int)a[0];
    m.z = 2500.0f + 5000.0f * (int)a[1];
    g.a.x = m.x;
    g.a.y = 0.0f;
    g.a.z = m.z;
    g.a.w = 1.0f;
    vu0CopyVector(&g.b, &g.a);
    vu0GrowBoxXZ(&g, &g, 2500.0f);
    vu0GrowBoxXZ(&gg, &g, h->fC);
    SPR(T212Box *, 0x718) = &g;
    SPR(T212Box *, 0x71C) = &gg;
    return D_00399520[k](h);
}

/* ======== tu_00341D40 (0x341D40-0x342260) ======== */

/* the grid cells of rectangle r (x0, x1, z0, z1) that have sides into D_005F2C50 (16 at
   most) */
//@ func_00341D40 0x341d40
u8 func_00341D40(int *r, f32 rad) {
    int x;
    int z;
    u8 n = 0;
    T341Vtx *c;
    T341Cell *e;
    QVec v;

    for (z = r[2]; z <= r[3]; z++) {
        for (x = r[0]; x <= r[1]; x++) {
            if (func_00194690(x, z)) {
                c = func_00194800(x, z);
                if (c->f10.w != 0 || c->f0F != 0) {
                    if (n == 16) {
                        return 16;
                    }
                    e = &D_005F2C50[n];
                    e->f0 = x;
                    e->f1 = z;
                    n++;
                    e->f8[0] = c->f10.b[0];
                    e->f8[1] = c->f10.b[1];
                    e->f8[2] = c->f10.b[2];
                    e->f8[3] = c->f0F;
                    e->f4 = c->f00;
                    e->f2 = c->f10.b[3];
                    v.x = x;
                    v.y = 0.0f;
                    v.z = z;
                    v.w = 1.0f;
                    vu0ScaleVector(&e->box.a, &v, 500.0f);
                    vu0AddVector(&e->box.b, &e->box.a, (void *)&D_00399550);
                    vu0GrowBoxXZ(&e->grown, &e->box, rad);
                }
            }
        }
    }
    return n;
}

/* the same for the blocks of level i */
//@ func_00341F40 0x341f40
u8 func_00341F40(int *r, int i, f32 rad) {
    int x;
    int z;
    u8 n = 0;
    T341Blk *c;
    T341Cell *e;
    QVec v;

    for (z = r[2]; z <= r[3]; z++) {
        for (x = r[0]; x <= r[1]; x++) {
            c = func_00194830(i, x, z);
            if (c != NULL && c->f08.w != 0) {
                if (n == 16) {
                    return 16;
                }
                e = &D_005F2C50[n];
                e->f0 = x;
                e->f1 = z;
                n++;
                e->f8[0] = c->f08.b[0];
                e->f8[1] = c->f08.b[1];
                e->f8[2] = c->f08.b[2];
                e->f8[3] = 0;
                e->f4 = c->f00;
                e->f2 = c->f08.b[3];
                v.x = x;
                v.y = 0.0f;
                v.z = z;
                v.w = 1.0f;
                vu0ScaleVector(&e->box.a, &v, 500.0f);
                vu0AddVector(&e->box.b, &e->box.a, (void *)&D_00399550);
                vu0GrowBoxXZ(&e->grown, &e->box, rad);
            }
        }
    }
    return n;
}

/* the cells the segment h->f0 .. h->f4 can touch (grown by the radius + 3) into D_005F2C50;
   returns their number */
//@ func_00342130 0x342130
u8 func_00342130(SecHit *h) {
    T212Box g;
    int r[4];
    int i;

    t341MinMaxVector(&g, h->f0, h->f4);
    g.a.y = g.b.x;
    g.a.w = g.b.z;
    t341GrowRectXZ(&g.a, &g.a, 3.0f + h->fC);
    vu0ScaleVector(&g.a, &g.a, 0.00199999986f);
    func_00194760(&g.a);
    t341FTOI0Vector(r, &g.a);
    if (func_00193770()) {
        i = func_00193810(h->f0);
        if (i) {
            return func_00341F40(r, i, h->fC);
        }
    } else if (D_004E2DC0[0] == 2) {
        return func_00341F40(r, 0, h->fC);
    }
    return func_00341D40(r, h->fC);
}
