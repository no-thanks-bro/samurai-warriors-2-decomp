/* tu_00217F50: written from scratch as a staging file (batch 336). The file map's row
   0x217F50-0x218550 (2 functions, both match). Called from effect.c.

   A VU1 pass of the stage: seven strips around a point func_00342260 gives, sized and coloured
   by the stage row k = D_0039C644 (0-4). func_00217F50 fills the packets once, func_002181C0
   sends them per frame when the camera sees the point.

   Data: the tables D_00369490 / D_003696C0 / D_00369750 (.data 0x369490-0x3697E0, read only
   here) and the packets D_0058D690-0x58DBA0 (.bss) stay extern. */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* QVec, D_004E2DC0, D_004E2F70 */
#include "StgAmbient.h"     /* D_0039C644 (the stage variant) */
#include "effect.h"         /* D_0039C568 */
#include "tu_00342260.h"    /* func_00342260 */
#include "vu0.h"

/* ---- types ---- */

/* an A+D word pair, or a GIF tag */
typedef struct {
    u64 a;
    u64 b;
} T217FAd;

/* a pass header (one per frame buffer), 0xE0 */
typedef struct {
    u32 w[4];           /* 0x00 DMA / VIF words */
    u8 pad10[0xB4];
    f32 fC4[7];         /* 0xC4 the stage's seven pass values */
} T217FPass;

typedef struct { u32 w[4]; } T217FW4;

/* a strip record: GIF tag (PACKED ST / RGBA / XYZ2, two loops) and two vertices, 0x70 */
typedef struct {
    u64 tag;            /* 0x00 */
    u64 regs;           /* 0x08 */
    u32 st0[4];         /* 0x10 */
    u32 col0[4];        /* 0x20 */
    u32 xyz0[4];        /* 0x30 */
    u32 st1[4];         /* 0x40 */
    u32 col1[4];        /* 0x50 */
    u32 xyz1[4];        /* 0x60 */
} T217FRec;

typedef struct {
    u32 w[4];           /* 0x00 DMA / VIF words */
    T217FRec r[7];      /* 0x10 */
} T217FStrip;

typedef struct { QVec r[4]; } T217FMat;

/* ---- data ---- */
extern T217FPass D_0058D690[2];     /* .bss */
extern u64 D_0058D850[2];           /* .bss GIF tag */
extern u64 D_0058D860[2];           /* .bss ALPHA_1 */
extern u64 D_0058D870[2];           /* .bss TEX0_1 */
extern T217FStrip D_0058D880;       /* .bss */
extern u64 D_003689F0[];            /* .data TEX0 per texture id (effect.c) */
extern u8 D_0035A1F0[];             /* .vudata the VU1 program */
extern T217FW4 D_00369490[5][7];    /* .data strip colours per stage row */
extern f32 D_003696C0[5][7];        /* .data strip half widths per stage row */
extern f32 D_00369750[5][7];        /* .data pass values per stage row */

/* ---- other units ---- */
int func_00190910(QVec *pos, int bit);
void func_00342260(int side, QVec *out);

/* ---- this unit ---- */
void func_00217F50(void);
void func_002181C0(void);

/* set-up at the stage's start: the packet head, the two pass headers and the seven strips of
   the stage's row. The strip loop has a counter of its own (with one counter for both loops the
   registers rotate: 39.9%). s1 / t1 / a / b are floats written as words through their address:
   the read-back is what sign-extends the constant 1.0f. */
//@ func_00217F50 0x217F50
void func_00217F50(void)
{
    f32 s1 = 1.0f;
    f32 t1 = 1.0f;
    f32 a;
    f32 b;
    int k;
    u32 i;
    T217FPass *p;
    u32 j;
    T217FRec *r;

    k = D_0039C644;
    if (k >= 5) {
        k = 0;
    }
    {
        T217FAd *t = (T217FAd *)&D_0058D850;
        t->a = 0x1000000000008002;
        t->b = 0xE;
        t = (T217FAd *)&D_0058D860;
        t->a = 0x8000000048;
        t->b = 0x42;
        t = (T217FAd *)&D_0058D870;
        t->a = D_003689F0[0];
        t->b = 6;
    }
    for (i = 0, p = D_0058D690; i < 2; i++, p++) {
        p->w[0] = 0;
        p->w[1] = 0;
        p->w[2] = 0x13000000;
        p->w[3] = 0x6C0D0000;
        p->fC4[0] = D_00369750[k][0];
        p->fC4[1] = D_00369750[k][1];
        p->fC4[2] = D_00369750[k][2];
        p->fC4[3] = D_00369750[k][3];
        p->fC4[4] = D_00369750[k][4];
        p->fC4[5] = D_00369750[k][5];
        p->fC4[6] = D_00369750[k][6];
    }
    D_0058D880.w[0] = 0;
    D_0058D880.w[1] = 0;
    D_0058D880.w[2] = 0x13000000;
    D_0058D880.w[3] = 0x6C318000;
    for (j = 0; j < 7; j++) {
        r = &D_0058D880.r[j];
        r->tag = 0x302F400000008002;
        r->regs = 0x412;
        a = -1.0f * D_003696C0[k][j];
        b = a / 2.0f;
        r->xyz0[0] = *(u32 *)&a;
        r->xyz0[1] = *(u32 *)&b;
        r->xyz0[2] = 0xFFF50;
        r->xyz0[3] = 0;
        a = D_003696C0[k][j];
        b = D_003696C0[k][j] / 2.0f;
        r->xyz1[0] = *(u32 *)&a;
        r->xyz1[1] = *(u32 *)&b;
        r->xyz1[2] = 0xFFF50;
        r->xyz1[3] = 0;
        r->st0[0] = 0;
        r->st0[1] = 0;
        r->st0[2] = 0x3F800000;
        r->st0[3] = 0;
        r->st1[0] = *(u32 *)&s1;
        r->st1[1] = *(u32 *)&t1;
        r->st1[2] = 0x3F800000;
        r->st1[3] = 0;
        r->col0[0] = D_00369490[k][j].w[0];
        r->col0[1] = D_00369490[k][j].w[1];
        r->col0[2] = D_00369490[k][j].w[2];
        r->col0[3] = D_00369490[k][j].w[3];
        r->col1[0] = D_00369490[k][j].w[0];
        r->col1[1] = D_00369490[k][j].w[1];
        r->col1[2] = D_00369490[k][j].w[2];
        r->col1[3] = D_00369490[k][j].w[3];
    }
}

/* two packet words (effect.c pk_w2) */
static inline u32 *t217_w2(u32 *p, u32 a, u32 b)
{
    p[0] = a;
    p[1] = b;
    return p + 2;
}

static inline u32 *t217_w4(u32 *p, u32 a, u32 b, u32 c, u32 d)
{
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    return p + 4;
}

/* the point outside the view on x or y */
static inline int t217_out(QVec *v)
{
    f32 w = v->w;

    if (v->x < -w || !(v->x <= w)) {
        return 1;
    }
    if (v->y < -w || !(v->y <= w)) {
        return 1;
    }
    return 0;
}

/* the game mode word equals k (as an if / return: `D_004E2DC0[0] == 2 || ... == 3` written out is
   merged into one range test) */
static inline int t217_mode(int k)
{
    if (D_004E2DC0[0] == k) {
        return 1;
    }
    return 0;
}

/* per frame: when the point func_00342260 gives lies inside the camera's view (its projection
   scaled by 4 and 7) and func_00190910 accepts the eye, append the draw packet at SPR 0x158 */
//@ func_002181C0 0x2181C0
void func_002181C0(void)
{
    u32 *p = SPR(u32 *, 0x158);
    T217FPass *h = &D_0058D690[SPR(int, 0x150)];   /* this frame's pass header */
    QVec v;
    f32 m[4][4] __attribute__((aligned(16)));
    QVec pos;

    if (t217_mode(2) || t217_mode(3)) {
        return;
    }
    if (D_004E2F70[0] & 2) {
        return;
    }
    if (D_0039C568 == 1) {
        func_00342260(1, &pos);
    } else {
        func_00342260(0, &pos);
    }
    vu0CopyMatrix(m, (u8 *)D_0039C4C0 + 0x40);
    m[0][0] *= 4.0f;
    m[1][1] *= 7.0f;
    vu0MulMatrix(m, m, D_0039C4C0);
    vu0ApplyMatrix(&v, m, &pos);
    if (!t217_out(&v) && D_0039C644 < 5 &&
        func_00190910((QVec *)((u8 *)D_0039C4C0 + 0x1C0), 0x2000)) {
        T217FMat *mm;
        QVec *q;
        f32 *f;

        p = t217_w2(p, 0x30000003, (u32)D_0058D850);
        p = t217_w2(p, 0x13000000, 0x51000003);
        p = t217_w2(p, 0x50000000, (u32)D_0035A1F0);
        p = t217_w2(p, 0x13000000, 0);
        p = t217_w2(p, 0x1000000D, 0);
        p = t217_w2(p, 0x13000000, 0x6C0D0000);
        mm = (T217FMat *)p;
        vu0CopyMatrix(mm++, (u8 *)D_0039C4C0 + 0x100);
        vu0CopyMatrix(mm++, (u8 *)D_0039C4C0 + 0xC0);
        q = (QVec *)mm;
        vu0CopyVector(q++, &pos);
        vu0CopyVector(q++, (u8 *)D_0039C4C0 + 0x1C0);
        vu0CopyVector(q++, (u8 *)D_0039C4C0 + 0x1D0);
        f = (f32 *)q;
        f[0] = *(f32 *)((u8 *)D_0039C4C0 + 0x210);
        f[1] = h->fC4[0];
        f[2] = h->fC4[1];
        f[3] = h->fC4[2];
        f[4] = h->fC4[3];
        f[5] = h->fC4[4];
        f[6] = h->fC4[5];
        f[7] = h->fC4[6];
        p = (u32 *)(f + 8);
        p = t217_w4(p, 0x30000032, (u32)&D_0058D880, 0, 0);
        p = t217_w2(p, 0x10000000, 0);
        p = t217_w2(p, 0, 0x14000000);
    }
    SPR(u32 *, 0x158) = p;
}
