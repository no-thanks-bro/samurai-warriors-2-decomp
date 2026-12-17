/* tu_00208EC0: written from scratch in staging (batch 236). The file map's row
   0x208EC0-0x209B20 (7 functions; .data row 0x369150-0x369160, .rodata row
   0x37BC00-0x37BC30); boundary: docs/notes/batch236.md, "Unit boundary".

   The stage's VU1 draw passes (packets at SPR 0x158, the same shapes as tu_00204B00.c's
   func_002066F0): the fog / clip vectors (func_00208EC0 from ambience slot 7's alpha and the
   side's fade D_0039C648, func_00208F90 from the draw mode's near / far tables
   D_0037BC00 / D_0037BC18), the ground pass (func_00209000: one DMA ref per block of the
   ground model), the ground cells (func_002090C0 / func_002093D0, Stage.c's func_00194DE0:
   one 0x70-byte VU1 record per visible cell), the sky pass (func_002096E0) and the far
   pass (func_00209910). The callers are Stage.c's func_00196040 / 6080 / 6100, which also
   call tu_00209B20's GS register packets; func_00208F90 is also called by effect.c and
   tu_00204B00.c.

   Data: .data D_00369150 (the sky pass's colour vector {500, 1, 500, 1 / 255}), .rodata
   D_0037BC00 / D_0037BC18 (six floats each) are read only here; kept extern. */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* QVec, D_0039C4C0, D_0039C640, D_0039C648 */
#include "vu0.h"            /* vu0CopyVector, vu0CopyMatrix, vu0MulVector */
#include "StgAmbient.h"     /* func_002211D0 */

/* ---- types ---- */

/* the current camera (D_0039C4C0; Stage.c's Cam) as this unit reads it */
typedef struct {
    u8 pad000[0x80];
    QVec m80[4];        /* 0x080 */
    QVec mC0[4];        /* 0x0C0 */
    u8 pad100[0x238 - 0x100];
    f32 f238;           /* 0x238 the draw distance scale */
} T208ECam;

/* an entry of a model: one DMA ref (tu_00204B00.c's T204Ent) */
typedef struct {
    u32 f0;             /* 0x0 the block */
    s16 f4;             /* 0x4 qword count */
    s16 f6;
    u8 pad8[8];
} T208EEnt; /* 0x10 */

/* a model (tu_00204B00.c's T204Mdl) */
typedef struct {
    u8 pad00[0x38];
    u32 f38;            /* 0x38 number of entries */
    T208EEnt *f3C;      /* 0x3C entries */
} T208EMdl;

/* the sky pass's colour vector: its .data template is copied as this union (guide section 6,
   template double copy; batch 68) */
typedef struct { f32 x, y, z, w; } T208EV4u;
typedef union { f32 a[4]; QVec q; T208EV4u s; } T208EVU;

/* a ground piece (func_00194910's table, 12 bytes): texture, its GS word, four vertex ids */
typedef struct {
    u16 f0;             /* 0x0 texture (index into SPR 0x760) */
    u16 f2;             /* 0x2 index into func_00194920's u64 table */
    u16 f4[4];          /* 0x4 vertex ids into func_00194930's vectors */
} T208EGnd;

/* a block (Stage.c's Blk) as this unit reads it */
typedef struct {
    void *f0;
    u16 f4;             /* 0x4 ground piece id (0xFFFF: none) */
    u8 f6;              /* 0x6 low 7 bits: scale vector index */
    u8 f7;
} T208EBlk;

/* a vertex of the stage grid (Stage.c's Cell) as this unit reads it */
typedef struct {
    void *f0;
    s16 f4;             /* 0x4 height */
    u16 f6[3];          /* 0x6 ground piece id per layer (0xFFFF: none) */
    u8 fC;              /* 0xC low 7 bits: scale vector index */
    u8 b0D_0 : 2;       /* 0xD the cell's diagonal */
    u8 b0D_2 : 6;
    u8 pad0E[6];
} T208ECell; /* 0x14 */

/* a texture entry of the SPR 0x760 table (tu_00204B00.c's T204Tex) */
typedef struct { u64 w[2]; } T208ETex;

typedef struct { s16 x, y, z; } T208EPt;

/* a VU1 record of a ground cell (0x70); the GS word at 4 is stored unaligned (sdl / sdr), so
   the record is packed to 4 */
#pragma pack(4)
typedef struct {
    u32 f0;
    u64 f4;             /* 0x04 the piece's GS word */
    u32 fC;
    QVec v[4];          /* 0x10 the corners (vertex * scale) */
    u32 f50;
    T208EPt p[4];       /* 0x54 the corners' grid positions */
    u8 pad6C[4];
} T208ERec;
#pragma pack()

/* ---- data (extern) ---- */

extern T208EVU D_00369150;          /* .data {500, 1, 500, 1 / 255} */
extern const f32 D_0037BC00[];      /* .rodata: fog start per draw mode */
extern const f32 D_0037BC18[];      /* .rodata: fog end per draw mode */
extern u8 D_00356100[];             /* VU1 microprogram (the sky pass) */
extern u8 D_0035A680[];             /* VU1 microprogram (the far pass) */

/* ---- other units' functions ---- */

T208EMdl *func_00194640(void);      /* Stage.c (int there): the ground model */
void *func_002210F0(int a, int i);  /* StgAmbient (parked; Stage.c: void *) */
void func_00208D60(QVec *v);        /* tu_00208D40 */
void *func_00194910(void);          /* Stage.c (int there): T208EGnd table */
void *func_00194920(void);          /* Stage.c (int there): u64 GS word table */
void *func_00194930(void);          /* Stage.c (int there): vertex vectors */
void *func_001915C0(int i);         /* Stage.c (Rec1E90 *) */
int func_001915F0(void *bits, int x, int z);        /* Stage.c (u8 *bits) */
T208EBlk *func_00194830(int i, int x, int z);       /* Stage.c (Blk *) */
void func_001947A0(T208ECell **out, int x, int z);  /* Stage.c (Cell **) */
f32 func_00193780(int i);           /* Stage.c */
void func_001FC430(u64 *tex);       /* StgTexture.c */

/* ---- this unit's functions ---- */

static void func_00208EC0(QVec *v, int flag);
void func_00208F90(QVec *v);
void func_00209000(void);
int func_002090C0(int k, int r);
int func_002093D0(int k, int r);
void func_002096E0(void);
void func_00209910(int flag);

/* ---- helpers (tu_00204B00.c's packet macros) ---- */

#define T208E_SP SPR(u32 *, 0x158)
#define T208E_W(v) (*T208E_SP++ = (v))
#define T208E_DMA(w0, w1) do { u32 *_p = T208E_SP; _p[0] = (w0); _p[1] = (w1); T208E_SP = _p + 2; } while (0)
#define T208E_W64(a, b) do { u64 *_q = SPR(u64 *, 0x158); _q[0] = (a); _q[1] = (b); SPR(u64 *, 0x158) = _q + 2; } while (0)

/* a DMA tag pair with both words read before the stores (tu_00204B00.c's t204_dmb) */
static inline void t208e_dmb(u32 w0, u32 w1)
{
    u32 *p = T208E_SP;
    *p++ = w0;
    *p++ = w1;
    T208E_SP = p;
}

/* the far pass's fog vector: fixed for flag, else from ambience slot 7's alpha */
//@ func_00208EC0 0x208ec0
static void func_00208EC0(QVec *v, int flag)
{
    u8 *col;
    f32 t;
    f32 a;
    if (flag) {
        v->x = 255.0f;
        v->y = 0.0f;
        v->z = 1.0f;
        v->w = 255.0f;
        return;
    }
    col = func_002211D0(7, 0);
    t = 1.0f - D_0039C648[SPR(int, 0x88C)];
    a = col[3];
    v->x = 255.0f;
    v->y = 0.0f;
    v->z = 1.0f;
    v->w = t * (255.0f - a);
}

/* the fog vector of the draw mode: 1 / (end - start), 0, 1, end */
//@ func_00208F90 0x208f90
void func_00208F90(QVec *v)
{
    int mode = *(volatile int *)0x70000888;
    T208ECam *c = D_0039C4C0;
    f32 t = D_0037BC18[mode];
    f32 s = c->f238;
    f32 e = t * s;
    v->x = 1.0f / (e - s * D_0037BC00[mode]);
    v->y = 0.0f;
    v->z = 1.0f;
    v->w = e;
}

/* the ground pass: one DMA ref per block of the ground model */
//@ func_00209000 0x209000
void func_00209000(void)
{
    T208EMdl *md = func_00194640();
    T208EEnt *e = md->f3C;
    u32 i;
    T208E_DMA(0x10000000, 0);
    T208E_W(0x11000000);
    T208E_W(0);
    for (i = 0; i < md->f38; i++, e++) {
        t208e_dmb(e->f4 | 0x30000000, e->f0);
        T208E_W(0);
        T208E_W(0);
    }
}

/* the visible blocks of height layer k: one 0x70-byte VU1 record each at r (the next record
   returned) */
//@ func_002090C0 0x2090c0
int func_002090C0(int k, int r)
{
    u64 *tex = func_00194920();
    QVec *vec = func_00194930();
    u8 *rc = (u8 *)0x70000B90 + SPR(int, 0x88C) * 4;
    void *bits = func_001915C0(k);
    T208EGnd *gnd = func_00194910();
    int side = SPR(int, 0x88C);
    QVec *sc = (QVec *)((u8 *)0x70000A10 + side * 0xA0);
    s16 h = func_00193780(k) - 0.0001f;
    int x;
    int z;
    int i;
    T208EBlk *b;
    T208EGnd *g;
    int t;
    QVec *d;
    int m;
    QVec *a;
    for (z = rc[1]; z < rc[3]; z++) {
        for (x = rc[0]; x < rc[2]; x++) {
            if ((1 << (x - rc[0])) & ((u32 *)0x70000BA0)[(z - rc[1]) + side * 24]) {
                if (func_001915F0(bits, x, z)) {
                    b = func_00194830(k, x, z);
                    if (b && b->f4 != 0xFFFF) {
                        g = &gnd[b->f4];
                        ((T208ERec *)r)->f4 = tex[g->f2];
                        for (i = 0; i < 4; i++) {
                            d = &((T208ERec *)r)->v[i];
                            m = b->f6 & 0x7F;
                            a = &vec[g->f4[i]];
                            vu0MulVector(d, a, &sc[m]);
                            ((T208ERec *)r)->p[i].x = x + (~i & 1);
                            ((T208ERec *)r)->p[i].y = h;
                            ((T208ERec *)r)->p[i].z = z + ((~i & 2) >> 1);
                        }
                        t = g->f0;
                        if (SPR(int, 0x768) != t) {
                            func_001FC430(SPR(T208ETex *, 0x760)[t].w);
                            SPR(int, 0x768) = t;
                        }
                        t = r;
                        r += 0x70;
                        T208E_DMA(0x30000007, t);
                        T208E_W(0);
                        T208E_W(0);
                    }
                }
            }
        }
    }
    return r;
}

/* the visible cells of the grid's layer k (0..2): one 0x70-byte VU1 record each at r, the corner
   heights and scales from the four grid vertices (the cell's diagonal picks the corner order) */
//@ func_002093D0 0x2093d0
int func_002093D0(int k, int r)
{
    T208EGnd *gnd = func_00194910();
    u64 *tex = func_00194920();
    QVec *vec = func_00194930();
    u8 *rc = (u8 *)0x70000B90 + SPR(int, 0x88C) * 4;
    void *bits = func_001915C0(0);
    int side = SPR(int, 0x88C);
    QVec *sc = (QVec *)((u8 *)0x70000A10 + side * 0xA0);
    int x;
    int z;
    int i;
    T208ECell *c[4];
    T208EGnd *g;
    int t;
    QVec *d;
    QVec *a;
    int m;
    u8 dz;
    u8 dzh;
    int dx;
    int n;
    for (z = rc[1]; z < rc[3]; z++) {
        for (x = rc[0]; x < rc[2]; x++) {
            if ((1 << (x - rc[0])) & ((u32 *)0x70000BA0)[(z - rc[1]) + side * 24]) {
                if (func_001915F0(bits, x, z)) {
                    func_001947A0(c, x, z);
                    t = c[0]->f6[k];
                    if (t != 0xFFFF) {
                        g = &gnd[t];
                        ((T208ERec *)r)->f4 = tex[g->f2];
                        for (i = 0; i < 4; i++) {
                            d = &((T208ERec *)r)->v[i];
                            dx = ~(c[0]->b0D_0 ^ i) & 1;
                            dz = ~i & 2;
                            dzh = (u32)dz >> 1;
                            n = dz | dx;
                            a = &vec[g->f4[i]];
                            m = c[n]->fC & 0x7F;
                            vu0MulVector(d, a, &sc[m]);
                            ((T208ERec *)r)->p[i].x = x + dx;
                            ((T208ERec *)r)->p[i].y = c[n]->f4;
                            ((T208ERec *)r)->p[i].z = z + dzh;
                        }
                        t = g->f0;
                        if (SPR(int, 0x768) != t) {
                            func_001FC430(SPR(T208ETex *, 0x760)[t].w);
                            SPR(int, 0x768) = t;
                        }
                        t = r;
                        r += 0x70;
                        T208E_DMA(0x30000007, t);
                        T208E_W(0);
                        T208E_W(0);
                    }
                }
            }
        }
    }
    return r;
}

/* the sky pass */
//@ func_002096E0 0x2096e0
void func_002096E0(void)
{
    T208EVU w = D_00369150;
    QVec v;
    QVec u;
    func_00208D60(&u);
    u.y = u.w + u.y * u.x;
    func_00208F90(&v);
    T208E_DMA(0x50000000, (u32)D_00356100);
    T208E_W(0x11000000);
    T208E_W(0);
    T208E_DMA(0x1000000D, 0);
    T208E_W(0);
    T208E_W(0x6C0D0000);
    vu0CopyMatrix(SPR(void *, 0x158), ((T208ECam *)D_0039C4C0)->mC0);
    SPR(u8 *, 0x158) += 0x40;
    vu0CopyMatrix(SPR(void *, 0x158), ((T208ECam *)D_0039C4C0)->m80);
    SPR(u8 *, 0x158) += 0x40;
    vu0CopyVector(SPR(void *, 0x158), &u);
    SPR(u8 *, 0x158) += 0x10;
    vu0CopyVector(SPR(void *, 0x158), &v);
    SPR(u8 *, 0x158) += 0x10;
    T208E_W64(0x303EC000ULL << 32, 0x412);
    T208E_W64((0x303E4000ULL << 32) | 0x8004, 0x412);
    vu0CopyVector(SPR(void *, 0x158), &w);
    SPR(u8 *, 0x158) += 0x10;
    T208E_DMA(0x10000000, 0);
    T208E_W(0);
    T208E_W(0x14000000);
}

/* the far pass (flag: the camera's own matrix, else the side's ambience matrix) */
//@ func_00209910 0x209910
void func_00209910(int flag)
{
    void *m;
    QVec *q;
    QVec v;
    if (flag) {
        m = ((T208ECam *)D_0039C4C0)->mC0;
        q = (QVec *)((u8 *)D_0039C640 + 0x30);
    } else {
        m = (u8 *)0x70000910 + SPR(int, 0x88C) * 0x40;
        q = func_002210F0(0, 0);
    }
    func_00208EC0(&v, flag);
    T208E_DMA(0x50000000, (u32)D_0035A680);
    T208E_W(0x11000000);
    T208E_W(0);
    T208E_DMA(0x1000000C, 0);
    T208E_W(0);
    T208E_W(0x6C0C0000);
    vu0CopyMatrix(SPR(void *, 0x158), m);
    SPR(u8 *, 0x158) += 0x40;
    vu0CopyMatrix(SPR(void *, 0x158), ((T208ECam *)D_0039C4C0)->m80);
    SPR(u8 *, 0x158) += 0x40;
    vu0CopyVector(SPR(void *, 0x158), q);
    SPR(u8 *, 0x158) += 0x10;
    vu0CopyVector(SPR(void *, 0x158), &v);
    SPR(u8 *, 0x158) += 0x10;
    T208E_W64(0x303EC000ULL << 32, 0x412);
    T208E_W64((0x30004000ULL << 32) | 0x8000, 0xF);
    T208E_DMA(0x10000000, 0);
    T208E_W(0);
    T208E_W(0x14000000);
}
