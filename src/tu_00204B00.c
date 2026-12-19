/* tu_00204B00: written from scratch in staging (batch 168), promoted in batch 167. The file map's row
   0x204B00-0x2081B0 (34 functions); boundary: docs/notes/batch168.md, "Unit boundary".

   The stage objects' draw code. Each stage object (Obj70, the array at SPR 0x1D0) has a
   model record (T204Mdl, from tu_00210220's func_002105D0 / func_002105F0 / func_00210610)
   whose entries are DMA blocks with a texture index. Its packet: a DMA cnt of 9 qwords
   with a VIF UNPACK of a colour / scale vector and two matrices (the object's matrix and
   the light / ambience matrix of the stage), then one DMA ref per entry. The draw list
   D_00583570[2] (one per camera side, SPR 0x88C) collects the objects drawn later in nine
   passes (func_00205000). The grid walkers at the end visit the stage grid cells around
   the camera in the order of its view direction and draw the objects of each cell once
   (bit array at SPR 0x1E0).

   Status (batch 167): 32 of 34 match; parked in nonmatching/tu_00204B00/:
   func_00204C50 98.0%; func_00205150 96.2% (batch 171: three float registers).
   func_002075F0 matches only with `#pragma opt_strength_reduction off` (the pragma sweep).

   Data: .bss D_00583570 (0xEA0, two T204List, cleared by func_00208180) is this unit's
   (extern). .rodata D_0037BB80 (float table read by func_002061D0) stays extern;
   jtbl_0037BBB0 (the switch of func_00207F70) is emitted by this C. */

#include "common.h"
#include "types.h"          /* Obj70, ObjNode, QVec, Rec2081F0, D_0039C4C0, D_0039C640, D_004E2DC0, D_004E2F70, func_002081B0 / 81F0 / 82B0, func_00196F70, func_00118BC0 */
#include "macros.h"         /* SPR */
#include "vu0.h"
#include "StgAmbient.h"     /* D_0058E1A0, func_002211D0 */
#include "tu_00204B00.h"     /* this unit's functions other units call (batch 167) */
#include "tu_002081B0.h"    /* func_00208390 (batch 181) */

/* ---- types ---- */

typedef struct { QVec r[4]; } T204Mat;

/* a texture register pair of the stage's texture table (SPR 0x760) */
typedef struct { u64 w[2]; } T204Tex;

/* a DMA block of a model (made a pointer by func_00207F70) */
typedef struct {
    u8 pad00[8];
    u32 f8;             /* 0x08 GIF tag word (bits 15..17) */
    u8 pad0C[4];
    u32 f10;            /* 0x10 flags */
} T204Blk;

/* an entry of a model: one DMA ref */
typedef struct {
    u32 f0;             /* 0x0 the block (an offset in qwords until func_00207F70) */
    s16 f4;             /* 0x4 qword count */
    s16 f6;
    u8 pad8[6];
    s16 fE;             /* 0xE texture index */
} T204Ent; /* 0x10 */

/* a stage object's model record */
typedef struct {
    u8 pad00[0x2E];
    u8 f2E;             /* 0x2E draw pass 1..9 */
    u8 f2F;             /* 0x2F flags (1: the plain light matrix) */
    u8 pad30[8];
    u32 f38;            /* 0x38 number of entries */
    T204Ent *f3C;       /* 0x3C entries (an offset in qwords until func_00207F70) */
} T204Mdl;

/* the draw list of a camera side */
typedef enum { T204_P0 } T204Pass;
typedef struct {
    T204Pass pass;      /* 0x000 the pass func_00205000 runs (0 outside) */
    u32 n;              /* 0x004 */
    Obj70 *o[200];      /* 0x008 */
    f32 f[200];         /* 0x328 */
    u32 n2;             /* 0x648 */
    Obj70 *o2[32];      /* 0x64C */
    f32 f2[32];         /* 0x6CC */
    u8 pad74C[4];
} T204List; /* 0x750 */
extern T204List D_00583570[2];

extern void (*D_0036DFA0[])(Obj70 *o, f32 f);   /* .data draw table (tu_00300360.c) */
extern QVec D_00399570[];       /* .rodata (tu_003412E0 reads it too) */
extern f32 D_0037BB80[];        /* .rodata */
extern u8 D_0058D68C[];         /* .bss (tu_001DEA00.c) */
extern u8 D_00357A10[];         /* VU1 microprogram */

/* ---- other units' functions ---- */

void *func_002210F0(int a, int i);                              /* StgAmbient, parked */
void func_001434E8(void *d, void *s, void *a, void *b);         /* libvu0_00142E30 (gcc) */
void func_001435A8(void *d, void *s, void *a, void *b, void *c); /* libvu0_00142E30 (gcc) */
T204Mat *func_001971B0(void);                                   /* tu_00196E60 */
T204Mat *func_001971E0(void);                                   /* tu_00196E60 */
f32 func_001972A0(int i);                                       /* tu_00196E60 */
u8 *func_00194650(void);                                        /* Stage.c */
u8 *func_001915C0(int i);                                       /* Stage.c (Rec1E90 *) */
int func_001915F0(u8 *bits, int x, int z);                      /* Stage.c */
void *func_00194940(int x, int z);                              /* Stage.c */
void *func_00194960(int i, int x, int z);                       /* Stage.c */
void func_001FC430(u64 *tex);                                   /* StgTexture.c */
int func_001FCA30(u32 a, u32 b);                                /* StgTexture.c */
int func_002105B0(u16 id, int k);   /* tu_002105B0 (C; not its header: int / T204Mdl views): a byte (lbu); its callers here mask it; keeps its view: the definition (tu_002105B0) returns u8; with it func_00207F70 falls to 98.4% (batch 261) */
T204Mdl *func_002105D0(u16 id);                                 /* tu_002105B0 (C; not its header: int / T204Mdl views) */
T204Mdl *func_002105F0(u16 id);                                 /* tu_002105B0 (C; not its header: int / T204Mdl views) */
T204Mdl *func_00210610(u16 id);                                 /* tu_002105B0 (C; not its header: int / T204Mdl views) */
T204Mdl *func_00210630(int k);                                  /* tu_002105B0 (C; not its header: int / T204Mdl views) */
void func_00208D60(QVec *v);                                    /* tu_00208D40 (asm) */
void func_00208F90(void *p);                                    /* tu_00208EC0 (asm) */
f32 func_00137098(f32 x, f32 y);                                /* gcclib */
f32 func_00136E30(f32 x);                                       /* gcclib */

/* ---- this unit's functions ---- */

u8 *func_00204C50(u8 *d, void *m, int a, int b, int c);
static void func_00205970(T204Mdl *p, void *m, f32 f);
static void func_00205C10(void);
static void func_00205C40(void);
static void func_00205DE0(T204Mdl *p, void *m, u8 a, f32 f);
static void func_00206030(T204Mdl *p, void *m, u8 a, u8 b, int c, f32 f);
static void func_002061D0(T204Mdl *p, void *m, u8 a, u8 b, int c, f32 f);
static int func_00206D50(Obj70 *o);
static void func_00206E40(int i, int b);
static int func_002070E0(int i, int side);
static void func_002073E0(ObjNode *n, int b);
static void func_00207490(ObjNode *n, int side, int b);
static void func_00207700(int b);
static void func_00207AC0(int i, int b);
void func_00207F70(T204Mdl *p, int flag, u16 id);

/* ---- helpers ---- */

#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)
#define PKT64(a, b) do { u64 *_q = SPR(u64 *, 0x158); _q[0] = (a); _q[1] = (b); SPR(u64 *, 0x158) = _q + 2; } while (0)
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) ((u64)(zbp) | ((u64)(psm) << 24) | ((u64)(zmsk) << 32))
#define SCE_GS_SET_FOGCOL(r, g, b) ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16))

#define T204_SPRV ((void *)0x700000C0)
#define T204_CAMV ((QVec *)((u8 *)D_0039C640 + 0x10))
#define T204_POS(o) ((QVec *)((u8 *)(o) + 0x40))
#define T204_EYE ((QVec *)((u8 *)D_0039C4C0 + 0x1C0))
#define T204_B98 (((u8 *)0x70000B98)[SPR(int, 0x88C)])
#define T204_OBJ(i) (&SPR(Obj70 *, 0x1D0)[i])

/* vu0MinVector / vu0MulMatrix3: include/vu0.h (were t204_MinVector / t204_MulMatrix3, batch 167) */

static inline f32 t204_fmin(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* is ambience slot i on (StgAmbient's D_0058E1A0) */
static inline u8 t204_on(int i)
{
    u8 r = 0;
    if (i < 10) {
        r = D_0058E1A0[i];
    }
    return r;
}

/* the packet head: DMA cnt of 9 qwords, UNPACK of the vector and the two matrices */
#define T204_HEAD()                                     \
    do {                                                \
        PKTDMA(0x10000009, 0);                          \
        PKT32(0x11000000);                              \
        PKT32(0x6C09000B);                              \
    } while (0)

/* a DMA tag through an inline: its words are read before the packet pointer */
static inline void t204_dma(u32 w0, u32 w1)
{
    u32 *p = PKT_SP;
    p[0] = w0;
    p[1] = w1;
    PKT_SP = p + 2;
}

/* one DMA ref per entry, with the texture registers when the texture changes */
static inline void t204_ent(T204Ent *e)
{
    int k = e->fE;
    if (SPR(int, 0x768) != k) {
        func_001FC430(SPR(T204Tex *, 0x760)[k].w);
        SPR(int, 0x768) = k;
    }
    t204_dma(e->f4 | 0x30000000, e->f0);
    PKT32(0x11000000);
    PKT32(0);
}

/* the same two with the words written through a moving pointer (func_002061D0: the packet
   pointer is formed as p + 4 + 4, not p + 8) */
static inline void t204_dmb(u32 w0, u32 w1)
{
    u32 *p = PKT_SP;
    *p++ = w0;
    *p++ = w1;
    PKT_SP = p;
}

static inline void t204_entb(T204Ent *e)
{
    int k = e->fE;
    if (SPR(int, 0x768) != k) {
        func_001FC430(SPR(T204Tex *, 0x760)[k].w);
        SPR(int, 0x768) = k;
    }
    t204_dmb(e->f4 | 0x30000000, e->f0);
    PKT32(0x11000000);
    PKT32(0);
}

/* ---- functions ---- */

/* the two blend vectors of a light pair: a (from the points q) and b (from the points p),
   weighted by the inverse square distance of p[0] / p[1] */
//@ func_00204B00 0x204b00
static void func_00204B00(QVec *a, QVec *b, QVec **q, QVec **p)
{
    f32 d = vu0Distance2(p[0], p[1]);
    f32 t;
    d = d * d;
    if (!(0.0001f <= d)) {
        vu0CopyVector(a, q[0]);
        vu0CopyVector(b, p[0]);
        return;
    }
    t = t204_fmin(1.0f, 1.0f / d);
    vu0InterVector(a, q[0], q[1], t);
    if (!(0.0001f <= a->y)) {
        a->y = 0.0001f;
    }
    vu0Normalize(a, a);
    vu0InterVector(b, p[0], p[1], t);
}

/* the light matrix of ambience slots a / b (direction table index c) times m, into the
   packet at d; returns the end */
/* func_00204C50: NON-MATCHING (argument register reuse after the static call), best attempt in nonmatching/tu_00204B00/func_00204C50.c */
INCLUDE_ASM("asm/nonmatchings/tu_00204B00", func_00204C50);

/* put o into this side's draw list (200 places) */
//@ func_00204F90 0x204f90
int func_00204F90(Obj70 *o, f32 f)
{
    T204List *l = &D_00583570[SPR(int, 0x88C)];
    if (l->n < 200) {
        l->o[l->n] = o;
        l->f[l->n++] = f;
        return 1;
    }
    return 0;
}

/* draw the list in passes 1..9 */
//@ func_00205000 0x205000
void func_00205000(void)
{
    T204List *l = &D_00583570[SPR(int, 0x88C)];
    u32 n = l->n;
    f32 *fp;
    u32 i;
    Obj70 **op;
    for (l->pass = 1; l->pass < 10; l->pass++) {
        op = l->o;
        fp = l->f;
        for (i = 0; i < n; i++) {
            Obj70 *o = *op++;
            D_0036DFA0[o->f68](o, *fp++);
        }
    }
    l->pass = 0;
}

/* put o into the second list (32 places) */
//@ func_002050E0 0x2050e0
int func_002050E0(Obj70 *o, f32 f)
{
    T204List *l = &D_00583570[SPR(int, 0x88C)];
    if (l->n2 < 0x20) {
        l->o2[l->n2] = o;
        l->f2[l->n2++] = 128.0f * f;
        return 1;
    }
    return 0;
}

/* func_00205150: NON-MATCHING (96.2%, three float registers numbered in another order), best attempt in nonmatching/tu_00204B00/func_00205150.c */
/* func_00205150 (tu_00204B00, 0x7E0) - MATCH, batch 288 (study): the parked file's best version with the 0.0 of the loop test as a declared local (`f32 zero;` after lim), assigned as the first statement of the outer loop body (`zero = 0.0f; if (zero < *fp)`; the loop-invariant assignment is hoisted to the preheader after the guard like the other constants) and passed to the clamp (`t204_clamp(col, zero, lim)`): the 0.0 is numbered among the declared locals, before vu0InterVector's 0.5 (tools/regwhatif.py: number r43 after r32 and before r37). Declared after lim, d or col all match; `if ((zero = 0.0f) < *fp)` matches too; zero assigned before the loop or in the for-init puts its mtc1 before the n == 0 guard ([order], 96.2%); the clamp with a literal 0.0f keeps the old registers. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00204B00.c --variants staging/fixes/tu_00204B00__func_00205150.c */
/* func_00205150 (0x205150, 0x7E0, tu_00204B00) - PARKED, batch 171. 96.2% (19 bad, 503 / 503).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00204B00.c --variants nonmatching/tu_00204B00/func_00205150.c
 * 8 runs. Every instruction and the whole stack frame are exact; the only miss is the
 * numbering of three float registers: the original has d (the xz length) in $f27, 0.5 in
 * $f28 and 0.0 in $f29, this C gives 0.0 $f27, d $f28, 0.5 $f29. Tried without effect: the
 * place / scope of d's declaration (top, after col, block-local), `*fp > 0.0f`, a `zero`
 * local, the clamp as two inlines or with 0.0f inside, the order of the v.y and colour
 * statements; the shadow as a static inline function (70%: worse).
 * What made the rest exact: the packet block of ItemModel.c func_002558C0 (twin) as a macro
 * T204_SHADOW for the two branches (ground normal g.nrm for kind 0x36, the scratchpad's up
 * vector 0x70000130 otherwise); fp / i / j / op declared in that order (op gets s1); the
 * colour as `col = t.z - cam.y; col = col * cam.x; col = 255.0f - clamp(col, 0.0f, lim);`
 * (one expression gives the swapped mul.s); `tp = &t;` for the camera ApplyMatrix (with `&t`
 * MWCC forms the matrix pointer in a0 and &t in v1, swapped); max.s + min.s in one asm.
 * Batch 177 (3 runs, 168 forms, none better than 96.2%): the two-definition local of batch 165
 * for d (`d = cam.z - cam.w; lim = cam.x * d;`, also through col), a `zero` / `half` local
 * assigned once, twice or three times in a row (declared first / after lim / last; used in the
 * loop test, the clamp and InterVector), the declaration orders of lim / d / col / zero. What
 * the diff says: the original numbers 0.0 first (its loop-test use), then 0.5, then d (d $f27,
 * 0.5 $f28, 0.0 $f29); this C numbers 0.0 after d (0.0 $f27, d $f28, 0.5 $f29) - the open point
 * is why the loop-invariant 0.0 is numbered at a late use here.
 * To promote: the block below the `//== best` line up to the function goes to file scope. */

typedef struct {
    QVec *pos;          /* 0x00 the point to probe */
    u8 pad04[0xC];
    QVec hit;           /* 0x10 .x = the ground height */
    QVec f20;           /* 0x20 */
    QVec nrm;           /* 0x30 the ground normal */
} T204Gnd;              /* 0x40 */
void func_001FA780(T204Gnd *g);                 /* SecretsScene.c: ground probe */
QVec *func_002106B0(u16 id);                    /* tu_00210220 (asm): a vector pair */
static inline int t204_clip_out(QVec *v)
{
    if (v->x < -v->w || v->x > v->w) {
        return 1;
    }
    if (v->y < -v->w || v->y > v->w) {
        return 1;
    }
    if (v->z < -v->w || v->z > v->w) {
        return 1;
    }
    return 0;
}
static inline f32 t204_clamp0(f32 x, f32 hi)
{
    f32 r;
    __asm__("max.s %0, %1, %2
"
            "min.s %0, %0, %3
" : "=f"(r) : "f"(x), "f"(0.0f), "f"(hi));
    return r;
}
static inline f32 t204_fmax(f32 a, f32 b)
{
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline int t204_out(QVec *v)
{
    QVec t;
    vu0ApplyMatrix(&t, (u8 *)D_0039C4C0 + 0x140, v);
    return t204_clip_out(&t);
}
static inline f32 t204_clamp(f32 x, f32 lo, f32 hi)
{
    f32 r;
    __asm__("max.s %0, %1, %2\n"
            "min.s %0, %0, %3\n" : "=f"(r) : "f"(x), "f"(lo), "f"(hi));
    return r;
}
static inline void t204_shadow(QVec *pos, QVec *nrm, f32 d, f32 c, f32 col)
{
    f32 a;
    QVec x;
    QVec z;
    QVec s[4];
    QVec m[4];
    u32 *q;
    u32 *nx;
    vu0UnitMatrix(s);
    s[0].x = s[1].y = s[2].z = 0.75f * (0.35355338f * d);
    vu0OuterProduct(&x, nrm, (void *)0x70000000);
    vu0OuterProduct(&z, &x, nrm);
    z.w = 0.0f;
    x.w = 0.0f;
    vu0CopyVector(&m[0], &x);
    vu0CopyVector(&m[1], nrm);
    vu0CopyVector(&m[2], &z);
    m[3].x = 0.0f;
    m[3].y = 0.0f;
    m[3].z = 0.0f;
    m[3].w = 1.0f;
    vu0MulMatrix(m, s, m);
    vu0TransMatrix(m, m, pos);
    q = PKT_SP;
    *q++ = 0x10000005;
    *q++ = 0;
    PKT_SP = q;
    PKT32(0x13000000);
    PKT32(0x6C058000);
    q = PKT_SP;
    nx = q + 16;
    vu0CopyMatrix(q, m);
    PKT_SP = nx;
    D_00484300.w = col;
    vu0FTOI4Vector(PKT_SP, &D_00484300);
    a = c / 128.0f;
    PKT_SP[2] = *(u32 *)&a;
    PKT_SP += 4;
    q = PKT_SP;
    *q++ = 0x10000000;
    *q++ = 0;
    PKT_SP = q;
    PKT32(0);
    PKT32(0x14000000);
}
#define T204_SHADOW(NRM)                                        \
    {                                                           \
        f32 a;                                                  \
        f32 c;                                                  \
        QVec x;                                                 \
        QVec z;                                                 \
        QVec s[4];                                              \
        QVec m[4];                                              \
        u32 *q;                                                 \
        u32 *nx;                                                \
        c = *fp;                                                \
        vu0UnitMatrix(s);                                       \
        s[0].x = s[1].y = s[2].z = 0.75f * (0.35355338f * d);   \
        vu0OuterProduct(&x, NRM, (void *)0x70000000);           \
        vu0OuterProduct(&z, &x, NRM);                           \
        z.w = 0.0f;                                             \
        x.w = 0.0f;                                             \
        vu0CopyVector(&m[0], &x);                               \
        vu0CopyVector(&m[1], NRM);                              \
        vu0CopyVector(&m[2], &z);                               \
        m[3].x = 0.0f;                                          \
        m[3].y = 0.0f;                                          \
        m[3].z = 0.0f;                                          \
        m[3].w = 1.0f;                                          \
        vu0MulMatrix(m, s, m);                                  \
        vu0TransMatrix(m, m, &v);                               \
        q = PKT_SP;                                             \
        *q++ = 0x10000005;                                      \
        *q++ = 0;                                               \
        PKT_SP = q;                                             \
        PKT32(0x13000000);                                      \
        PKT32(0x6C058000);                                      \
        q = PKT_SP;                                             \
        nx = q + 16;                                            \
        vu0CopyMatrix(q, m);                                    \
        PKT_SP = nx;                                            \
        D_00484300.w = col;                                     \
        vu0FTOI4Vector(PKT_SP, &D_00484300);                    \
        a = c / 128.0f;                                         \
        PKT_SP[2] = *(u32 *)&a;                                 \
        PKT_SP += 4;                                            \
        q = PKT_SP;                                             \
        *q++ = 0x10000000;                                      \
        *q++ = 0;                                               \
        PKT_SP = q;                                             \
        PKT32(0);                                               \
        PKT32(0x14000000);                                      \
    }
/* the second list (o2 / f2): a shadow under each record entry of each object, turned to the
   ground normal (records of kind 0x36) or to the scratchpad's up vector */
//@ func_00205150 0x205150
void func_00205150(void)
{
    T204List *l = &D_00583570[SPR(int, 0x88C)];
    u32 n = l->n2;
    f32 *fp;
    u32 i;
    u32 j;
    Obj70 **op;
    u16 *e;
    Rec2081F0 *r;
    QVec *b;
    f32 lim;
    f32 zero;
    f32 d;
    f32 col;
    T204Gnd g;
    QVec v;
    QVec cam;
    QVec t;
    QVec *tp;
    func_00208D60(&cam);
    lim = cam.x * (cam.z - cam.w);
    op = l->o2;
    fp = l->f2;
    for (i = 0; i < n; i++, op++, fp++) {
        zero = 0.0f;
        if (zero < *fp) {
            r = func_002081F0((*op)->f54);
            for (j = 0, e = r->e; j < r->f4; j++, e = func_002082B0(e)) {
                b = func_002106B0(*e);
                if (b != NULL) {
                    vu0InterVector(&v, b, &b[1], 0.5f);
                    vu0ApplyMatrix(&v, *op, &v);
                    g.pos = &v;
                    func_001FA780(&g);
                    v.y = g.hit.x;
                    tp = &t;
                    vu0ApplyMatrix(tp, (u8 *)D_0039C4C0 + 0x140, &v);
                    if (!t204_clip_out(tp)) {
                        d = vu0DistanceXZ(b, &b[1]);
                        v.y = v.y - d / 20.0f;
                        col = t.z - cam.y;
                        col = col * cam.x;
                        col = 255.0f - t204_clamp(col, zero, lim);
                        if ((u8)func_002081B0((*op)->f54, 10) == 0x36) {
                            T204_SHADOW(&g.nrm)
                        } else {
                            T204_SHADOW((QVec *)0x70000130)
                        }
                    }
                }
            }
        }
    }
}

//@ func_00205930 0x205930
void func_00205930(void)
{
    D_00583570[0].pass = 0;
    D_00583570[0].n = 0;
    D_00583570[0].n2 = 0;
    D_00583570[1].pass = 0;
    D_00583570[1].n = 0;
    D_00583570[1].n2 = 0;
}

/* draw model p with matrix m (the stage light) */
//@ func_00205970 0x205970
static void func_00205970(T204Mdl *p, void *m, f32 f)
{
    T204Ent *e = p->f3C;
    T204Mat v;
    T204Mat w;
    u8 *q;
    u32 i;
    func_001434E8(&v, T204_CAMV, T204_SPRV, T204_SPRV);
    func_001435A8(&w, (void *)0x70000140, T204_SPRV, T204_SPRV, (u8 *)D_0039C640 + 0x30);
    vu0MulMatrix(&v, &w, &v);
    T204_HEAD();
    vu0ScaleVector(SPR(void *, 0x158), (void *)0x70000030, f);
    SPR(u8 *, 0x158) += 0x10;
    vu0CopyMatrix(SPR(void *, 0x158), m);
    SPR(u8 *, 0x158) += 0x40;
    q = SPR(u8 *, 0x158);
    vu0MulMatrix3(q, &v, m);
    SPR(u8 *, 0x158) = q + 0x40;
    for (i = 0; i < p->f38; i++, e++) {
        t204_ent(e);
    }
}

//@ func_00205BD0 0x205bd0
void func_00205BD0(int k, void *m)
{
    func_00205970(func_00210630(k), m, 1.0f);
}

//@ func_00205C10 0x205c10
static void func_00205C10(void)
{
    func_00205970((T204Mdl *)func_00194650(), (void *)0x70000000, 1.0f);
}

/* draw the models of every stage object's record entries */
//@ func_00205C40 0x205c40
static void func_00205C40(void)
{
    u32 j;
    u32 i;
    u16 *e;
    Obj70 *o;
    u32 n;
    u32 c;
    T204Mat m;
    n = func_00196F70();
    o = SPR(Obj70 *, 0x1D0);
    for (i = 0; i < n; i++, o++) {
        if (!(o->f69 & 0x40)) {
            Rec2081F0 *r = func_002081F0(o->f54);
            c = r->f4;
            e = r->e;
            for (j = 0; j < c; j++, e = func_002082B0(e)) {
                T204Mdl *md;
                func_00208390(&m, e);
                vu0MulMatrix(&m, o, &m);
                md = func_00210610(e[0]);
                if (md) {
                    func_00205970(md, &m, 1.0f);
                }
            }
        }
    }
}

//@ func_00205D80 0x205d80
void func_00205D80(void)
{
    SPR(int, 0x768) = 0;
    func_00206AA0(1, 1);
    func_002066F0(1);
    func_00205C10();
    func_00205C40();
}

//@ func_00205DC0 0x205dc0
void func_00205DC0(void)
{
    func_00206C70();
}

//@ func_00205DE0 0x205de0
static void func_00205DE0(T204Mdl *p, void *m, u8 a, f32 f)
{
    T204Mat *t;
    u8 *q;
    T204Ent *e;
    u32 i;
    T204_HEAD();
    vu0ScaleVector(SPR(void *, 0x158), (void *)0x70000030, f);
    SPR(u8 *, 0x158) += 0x10;
    vu0CopyMatrix(SPR(void *, 0x158), m);
    SPR(u8 *, 0x158) += 0x40;
    if (p->f2F & 1) {
        t = func_001971B0();
        vu0CopyMatrix(SPR(void *, 0x158), &t[a]);
        SPR(u8 *, 0x158) += 0x40;
    } else {
        t = func_001971E0();
        q = SPR(u8 *, 0x158);
        vu0MulMatrix3(q, &t[a], m);
        SPR(u8 *, 0x158) = q + 0x40;
    }
    e = p->f3C;
    for (i = 0; i < p->f38; i++, e++) {
        t204_ent(e);
    }
}

//@ func_00206030 0x206030
static void func_00206030(T204Mdl *p, void *m, u8 a, u8 b, int c, f32 f)
{
    T204Ent *e;
    u32 i;
    T204_HEAD();
    vu0ScaleVector(SPR(void *, 0x158), (void *)0x70000030, f);
    SPR(u8 *, 0x158) += 0x10;
    vu0CopyMatrix(SPR(void *, 0x158), m);
    SPR(u8 *, 0x158) += 0x40;
    SPR(u8 *, 0x158) = func_00204C50(SPR(u8 *, 0x158), m, a, b, c);
    e = p->f3C;
    for (i = 0; i < p->f38; i++, e++) {
        t204_ent(e);
    }
}

/* the same in the draw pass of the model (the scroll / wave vector instead of the scale) */
//@ func_002061D0 0x2061d0
static void func_002061D0(T204Mdl *p, void *m, u8 a, u8 b, int c, f32 f)
{
    QVec v;
    f32 g;
    T204Mat *t;
    u8 *q;
    T204Ent *e;
    u32 i;
    f32 tm;
    T204List *l;
    l = &D_00583570[SPR(int, 0x88C)];
    if (p->f2E != l->pass) {
        return;
    }
    if (p->f2E == 1) {
        f32 r;
        tm = SPR(f32, 0x870);
        r = func_00137098(1.8f * tm, 6.2831855f) - 3.1415927f;
        v.x = 0.05f * vu0Micro10(r);
        v.y = 0.05f * vu0Micro00(r);
        v.z = 0.0f;
        v.w = f;
    } else if (p->f2E == 9) {
        v.w = f;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
    } else {
        tm = SPR(f32, 0x870);
        g = D_0037BB80[p->f2E];
        g *= tm;
        if ((D_004E2F70[0] & 0x100000) && D_0058D68C[0]) {
            g *= 2.0f;
        }
        v.x = 0.0f;
        v.y = g - func_00136E30(g);
        v.z = 0.0f;
        v.w = f;
    }
    t204_dmb(0x10000009, 0);
    PKT32(0x11000000);
    PKT32(0x6C09000B);
    vu0CopyVector(SPR(void *, 0x158), &v);
    SPR(u8 *, 0x158) += 0x10;
    vu0CopyMatrix(SPR(void *, 0x158), m);
    SPR(u8 *, 0x158) += 0x40;
    if (p->f2F & 1) {
        t = func_001971B0();
        vu0CopyMatrix(SPR(void *, 0x158), &t[a]);
        SPR(u8 *, 0x158) += 0x40;
    } else if (c != 8) {
        SPR(u8 *, 0x158) = func_00204C50(SPR(u8 *, 0x158), m, a, b, c);
    } else {
        t = func_001971E0();
        q = SPR(u8 *, 0x158);
        vu0MulMatrix3(q, &t[a], m);
        SPR(u8 *, 0x158) = q + 0x40;
    }
    e = p->f3C;
    for (i = 0; i < p->f38; i++, e++) {
        t204_entb(e);
    }
}

/* draw the model id of object o with matrix m */
//@ func_002065B0 0x2065b0
void func_002065B0(Obj70 *o, u16 id, void *m, f32 f)
{
    int a;
    int c;
    T204List *l;
    T204Mdl *md;
    l = &D_00583570[SPR(int, 0x88C)];
    a = o->f61;
    c = o->f62;
    if (o->f69 & 0x20) {
        md = func_002105F0(id);
        if (!md) {
            md = func_002105D0(id);
        }
    } else {
        md = func_002105D0(id);
    }
    if (!md) {
        return;
    }
    if (l->pass) {
        func_002061D0(md, m, a, o->f63, c, f);
        return;
    }
    if (c == 8 || (md->f2F & 1)) {
        func_00205DE0(md, m, a, f);
    } else {
        func_00206030(md, m, a, o->f63, c, f);
    }
}

/* the VU1 program, the view matrices and the fog / clip vectors */
//@ func_002066F0 0x2066f0
void func_002066F0(int flag)
{
    QVec v;
    QVec u;
    func_00208D60(&u);
    if (flag) {
        v.x = 1.0f;
        v.y = 0.0f;
        v.z = 1.0f;
        v.w = 1000000.0f;
    } else {
        func_00208F90(&v);
    }
    PKTDMA(0x50000000, (u32)D_00357A10);
    PKT32(0x11000000);
    PKT32(0);
    PKTDMA(0x1000000B, 0);
    PKT32(0);
    PKT32(0x6C0B0000);
    vu0CopyVector(SPR(void *, 0x158), &v);
    SPR(u8 *, 0x158) += 0x10;
    vu0CopyMatrix(SPR(void *, 0x158), (u8 *)D_0039C4C0 + 0xC0);
    SPR(u8 *, 0x158) += 0x40;
    vu0CopyMatrix(SPR(void *, 0x158), (u8 *)D_0039C4C0 + 0x80);
    SPR(u8 *, 0x158) += 0x40;
    vu0CopyVector(SPR(void *, 0x158), &u);
    SPR(u8 *, 0x158) += 0x10;
    PKT64(0x303EC000ULL << 32, 0x412);
    PKTDMA(0x10000000, 0);
    PKT32(0x11000000);
    PKT32(0x14000000);
}

//@ func_002068C0 0x2068c0
void func_002068C0(void)
{
    QVec v;
    func_00208F90(&v);
    PKTDMA(0x10000002, 0);
    PKT32(0x11000000);
    PKT32(0x50000002);
    PKT64(0x1000000000008001ULL, 0xE);
    PKT64(0x5168B, 0x47);
    PKTDMA(0x10000001, 0);
    PKT32(0x11000000);
    PKT32(0x6C010000);
    vu0CopyVector(SPR(void *, 0x158), &v);
    SPR(u8 *, 0x158) += 0x10;
    PKTDMA(0x10000000, 0);
    PKT32(0x11000000);
    PKT32(0x14000000);
}

//@ func_002069F0 0x2069f0
void func_002069F0(void)
{
    QVec v;
    func_00208F90(&v);
    PKTDMA(0x10000001, 0);
    PKT32(0x11000000);
    PKT32(0x6C010000);
    vu0CopyVector(SPR(void *, 0x158), &v);
    SPR(u8 *, 0x158) += 0x10;
    PKTDMA(0x10000000, 0);
    PKT32(0x11000000);
    PKT32(0x14000000);
}

/* the GS registers of the stage draw (fog colour of ambience slot 7; z writes on / off) */
//@ func_00206AA0 0x206aa0
void func_00206AA0(int a, int b)
{
    u8 *c = func_002211D0(7, 0);
    u64 z;
    if (a) {
        z = SCE_GS_SET_ZBUF(func_00100FB0(), 0x3A, 0);
    } else {
        z = SCE_GS_SET_ZBUF(func_00100FB0(), 0x3A, 1);
    }
    PKTDMA(0x10000009, 0);
    PKT32(0x11000000);
    PKT32(0x50000009);
    PKT64(0x1000000000008008ULL, 0xE);
    PKT64(0, 0x3F);
    PKT64(0x100000061ULL, 0x14);
    PKT64(0, 0x08);
    PKT64(0x44, 0x42);
    PKT64(0x4000008040ULL, 0x3B);
    PKT64(0x5000D, 0x47);
    PKT64(SCE_GS_SET_FOGCOL(c[0], c[1], c[2]), 0x3D);
    PKT64(z, 0x4E);
}

//@ func_00206C70 0x206c70
void func_00206C70(void)
{
    u64 z;
    PKTDMA(0x10000004, 0);
    PKT32(0x11000000);
    PKT32(0x50000004);
    PKT64(0x1000000000008003ULL, 0xE);
    PKT64(0x60, 0x14);
    PKT64(0x80, 0x3B);
    z = SCE_GS_SET_ZBUF(func_00100FB0(), 0x3A, 0);
    PKT64(z, 0x4E);
}

/* how object o is drawn in the current mode (SPR 0x888): 0 not, 1, 2 */
//@ func_00206D50 0x206d50
static int func_00206D50(Obj70 *o)
{
    int mode = SPR(int, 0x888);
    u8 k = func_002081B0(o->f54, 4);
    if (mode == 1) {
        if (k == 1) {
            return 0;
        }
        if (k == 2) {
            return 1;
        }
    } else if (mode == 4) {
        if (k != 3 || (o->f69 & 1)) {
            return 0;
        }
        return 2;
    } else if (k == 2) {
        return 0;
    }
    if (o->f69 & 1) {
        return 0;
    }
    return 1;
}

/* draw stage object i when it is near enough (b: fade in from any distance class) */
//@ func_00206E40 0x206e40
static void func_00206E40(int i, int b)
{
    Obj70 *o = T204_OBJ(i);
    int r = func_00206D50(o);
    int k;
    f32 lim;
    f32 d;
    f32 a;
    if (!r) {
        return;
    }
    k = o->f54;
    if (func_002081B0(k, 2) == 3) {
        o->f69 &= ~0x20;
        func_00204F90(o, 1.0f);
        return;
    }
    k = func_002081B0(k, 3);
    if (k == 0) {
        lim = func_001972A0(0);
        d = vu0Distance2XZ(T204_POS(o), T204_EYE);
        a = 1.0f;
    } else {
        if (k == 0xFF) {
            if (!(T204_B98 & 0x40)) {
                return;
            }
            lim = func_001972A0(2);
        } else {
            lim = func_001972A0(1);
            lim = lim * (f32)(k * k);
        }
        d = vu0Distance2XZ(T204_POS(o), T204_EYE);
        if (!(d < lim)) {
            return;
        }
        if (k >= 10 && !b) {
            a = 1.0f;
        } else {
            a = d / lim;      /* one local through the whole fade: the original's nop; nop before div.s (batch 167) */
            a = 1.0f - a;
            a = t204_fmin(1.0f, 4.0f * a);
        }
    }
    if (r == 2) {
        o->f69 |= 0x20;
    } else if (!(4.0f * d <= lim)) {
        o->f69 |= 0x20;
    } else {
        o->f69 &= ~0x20;
    }
    D_0036DFA0[o->f68](o, a);
}

/* the same for the cells of side `side`; 0 when the object is hidden in its cell */
//@ func_002070E0 0x2070e0
static int func_002070E0(int i, int side)
{
    Obj70 *o = T204_OBJ(i);
    int r = func_00206D50(o);
    u16 id;
    u8 k;
    QVec *pos;
    f32 d;
    f32 lim;
    f32 a;
    if (!r) {
        return 1;
    }
    id = o->f54;
    if (func_002081B0(id, 2) == 3) {
        o->f69 &= ~0x20;
        func_00204F90(o, 1.0f);
        return 1;
    }
    k = func_002081B0(id, 3);
    pos = T204_POS(o);
    if (k == 0xFF) {
        if (!(T204_B98 & 0x40)) {
            return 1;
        }
        d = vu0Distance2XZ(pos, T204_EYE);
        lim = func_001972A0(2);
    } else {
        if (!func_001915F0(func_001915C0(side), (int)(0.0019999998f * pos->x), (int)(0.0019999998f * pos->z))) {
            return 0;
        }
        d = vu0Distance2XZ(pos, T204_EYE);
        lim = func_001972A0(1);
        if (k != 10) {
            f32 s = (f32)(19 - k);
            if (d < s * (lim * s)) {
                return 0;
            }
        }
        lim = lim * (f32)(k * k);
    }
    if (!(d < lim)) {
        return 1;
    }
    a = d / lim;          /* one local through the whole fade: the original's nop; nop before div.s (batch 167) */
    a = 1.0f - a;
    a = t204_fmin(1.0f, 4.0f * a);
    if (r == 2) {
        o->f69 |= 0x20;
    } else if (!(4.0f * d <= lim)) {
        o->f69 |= 0x20;
    } else {
        o->f69 &= ~0x20;
    }
    D_0036DFA0[o->f68](o, a);
    return 1;
}

/* draw the objects of a cell list once (bit array at SPR 0x1E0) */
//@ func_002073E0 0x2073e0
static void func_002073E0(ObjNode *n, int b)
{
    ObjNode *p;
    for (p = n; p; p = p->next) {
        u32 id = p->id;
        u8 *bits = &((u8 *)0x700001E0)[id >> 3];
        u8 m = 1 << (id & 7);
        if (!(m & *bits)) {
            *bits |= m;
            if (!func_001FCA30(id, SPR(u32, 0x88C))) {   /* u32 as the parameter: SPR(int) put the bit-set value in v1 */
                func_00206E40(id, b);
            }
        }
    }
}

//@ func_00207490 0x207490
static void func_00207490(ObjNode *n, int side, int b)
{
    ObjNode *p;
    for (p = n; p; p = p->next) {
        u32 id = p->id;
        u8 *bits = &((u8 *)0x700001E0)[id >> 3];
        int m = 1 << (id & 7);
        if (!((u8)m & *bits)) {
            if (b || func_002081B0(T204_OBJ(id)->f54, 3) == 0xFF) {
                if (side == T204_OBJ(id)->f60) {
                    if (!func_001FCA30(id, SPR(int, 0x88C))) {
                        if (b) {
                            if (!func_002070E0(id, side)) {
                                continue;
                            }
                        } else {
                            func_00206E40(id, 1);
                        }
                    }
                    *bits |= (u8)m;
                }
            }
        }
    }
}

/* the far objects of the visible sides: 25 x 25 cell bits per side.
   `opt_strength_reduction off`: the original recomputes the row pointer rows + j per row;
   only this pragma matched (batch 168's sweep; accepted by the main session, batch 167). */
//@ func_002075F0 0x2075f0
#pragma push
#pragma opt_strength_reduction off
void func_002075F0(int b)
{
    int x;
    int j;
    int s;
    ObjNode **l;
    u32 *rows = (u32 *)((u8 *)0x70000C80 + SPR(int, 0x88C) * 0x70);
    for (s = 0; s < 5; s++) {
        if ((u8)(1 << s) & T204_B98) {
            l = SPR(ObjNode **, 0x1DC);
            for (j = 0; j < 25; j++) {
                for (x = 0; x < 25; x++, l++) {
                    if ((1 << x) & rows[j]) {
                        func_00207490(*l, s, b);
                    }
                }
            }
        }
    }
}
#pragma pop

/* the stage grid cells of side 0 inside the view box (SPR 0xB90: x0, z0, x1, z1), in the
   order of the camera's view direction (0x1E0 / 0x1E8); a cell is visited when its bit is set in
   the row masks (SPR 0xBA0) and in the side's cell bits */
#define T204_ROWS(k) ((u32 *)((u8 *)0x70000BA0 + (k) * 0x60))
#define T204_CELL(x, z)                                                             do {                                                                                if (((1 << ((x) - bd[0])) & T204_ROWS(k)[(z) - bd[1]])                              && func_001915F0(r, (x), (z))) {                                                func_002073E0((ObjNode *)func_00194940((x), (z)), b);                       }                                                                           } while (0)

//@ func_00207700 0x207700
static void func_00207700(int b)
{
    u8 *bd = &((u8 *)0x70000B90)[SPR(int, 0x88C) * 4];
    u8 *r = func_001915C0(0);
    u8 *cam = D_0039C4C0;
    int x0 = bd[0];
    int z0 = bd[1];
    int x1 = bd[2];
    int z1 = bd[3];
    int k = SPR(int, 0x88C);
    int x;
    int z;
    if (!(0.0f <= *(f32 *)(cam + 0x1E8))) {
        if (!(0.0f <= *(f32 *)(cam + 0x1E0))) {
            for (z = z0; z < z1; z++) {
                for (x = x0; x < x1; x++) {
                    T204_CELL(x, z);
                }
            }
        } else {
            for (z = z0; z < z1; z++) {
                for (x = x1 - 1; x >= x0; x--) {
                    T204_CELL(x, z);
                }
            }
        }
    } else {
        if (!(0.0f <= *(f32 *)(cam + 0x1E0))) {
            for (z = z1 - 1; z >= z0; z--) {
                for (x = x0; x < x1; x++) {
                    T204_CELL(x, z);
                }
            }
        } else {
            for (z = z1 - 1; z >= z0; z--) {
                for (x = x1 - 1; x >= x0; x--) {
                    T204_CELL(x, z);
                }
            }
        }
    }
}

/* the same for side i (its own cell lists, func_00194960) */
#define T204_CELLI(x, z)                                                            do {                                                                                if (((1 << ((x) - bd[0])) & T204_ROWS(k)[(z) - bd[1]])                              && func_001915F0(r, (x), (z))) {                                                func_002073E0((ObjNode *)func_00194960(i, (x), (z)), b);                    }                                                                           } while (0)

//@ func_00207AC0 0x207ac0
static void func_00207AC0(int i, int b)
{
    u8 *bd = &((u8 *)0x70000B90)[SPR(int, 0x88C) * 4];
    u8 *r = func_001915C0(i);
    u8 *cam = D_0039C4C0;
    int x0 = bd[0];
    int z0 = bd[1];
    int x1 = bd[2];
    int z1 = bd[3];
    int k = SPR(int, 0x88C);
    int x;
    int z;
    if (!(0.0f <= *(f32 *)(cam + 0x1E8))) {
        if (!(0.0f <= *(f32 *)(cam + 0x1E0))) {
            for (z = z0; z < z1; z++) {
                for (x = x0; x < x1; x++) {
                    T204_CELLI(x, z);
                }
            }
        } else {
            for (z = z0; z < z1; z++) {
                for (x = x1 - 1; x >= x0; x--) {
                    T204_CELLI(x, z);
                }
            }
        }
    } else {
        if (!(0.0f <= *(f32 *)(cam + 0x1E0))) {
            for (z = z1 - 1; z >= z0; z--) {
                for (x = x0; x < x1; x++) {
                    T204_CELLI(x, z);
                }
            }
        } else {
            for (z = z1 - 1; z >= z0; z--) {
                for (x = x1 - 1; x >= x0; x--) {
                    T204_CELLI(x, z);
                }
            }
        }
    }
}

//@ func_00207EB0 0x207eb0
void func_00207EB0(int b)
{
    int i;
    if (T204_B98 & 0x41) {
        if (D_004E2DC0[0] == 2) {
            func_00207AC0(0, b);
            return;
        }
        func_00207700(b);
    }
    for (i = 1; i < 5; i++) {
        if ((u8)(1 << i) & T204_B98) {
            func_00207AC0(i, b);
        }
    }
}

/* set up a loaded model record: draw pass, flags, entry pointers */
//@ func_00207F70 0x207f70
void func_00207F70(T204Mdl *p, int flag, u16 id)
{
    u8 fl = 0;
    T204Ent *e;
    u32 i;
    if (!(u8)func_002105B0(id, 2)) {
        fl |= 1;
    }
    if (!(u8)func_002105B0(id, 4)) {
        fl |= 2;
    }
    if (flag) {
        fl |= 4;
    }
    p->f2E = 9;
    switch ((u8)func_002105B0(id, 5)) {   /* jump table: value 7 -> pass 1, 1..6 -> 2..7, 9 -> 8 */
    case 7:
        p->f2E = 1;
        fl |= 0x10;
        break;
    case 1:
        p->f2E = 2;
        fl |= 0x20;
        break;
    case 2:
        p->f2E = 3;
        fl |= 0x20;
        break;
    case 3:
        p->f2E = 4;
        fl |= 0x20;
        break;
    case 4:
        p->f2E = 5;
        fl |= 0x20;
        break;
    case 5:
        p->f2E = 6;
        fl |= 0x20;
        break;
    case 6:
        p->f2E = 7;
        fl |= 0x20;
        break;
    case 9:
        p->f2E = 8;
        fl |= 0x20;
        break;
    }
    p->f3C = (T204Ent *)((u8 *)p + ((u32)p->f3C << 4));
    p->f2F = fl;
    e = p->f3C;
    for (i = 0; i < p->f38; i++, e++) {
        T204Blk *k = (T204Blk *)((u8 *)p + (e->f0 << 4));
        e->f0 = (u32)k;
        if ((u8)((k->f8 & 0x38000) >> 15) == 3) {
            k->f10 = 1;
        }
        k->f10 |= fl << 1;
    }
}

//@ func_00208170 0x208170
void func_00208170(void)
{
}

//@ func_00208180 0x208180
void func_00208180(void)
{
    func_00118BC0(D_00583570, sizeof(D_00583570));
}
