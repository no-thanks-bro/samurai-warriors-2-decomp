/* func_00349C10 (tu_003498E0, 0x349C10, 0x430) - NON-MATCHING: 7 bad of 266 (97.4%),
 * register numbering (batch 186, harness only; 10 runs + one pragma_variants run, no pragma
 * moves it).
 * Batch 187 (1 run, 48 versions): all 24 orders of the scalar locals cam / t / i / j: 97.4%
 * each; the tag inline with SPR(u64 *, 0x158) in every expression instead of the local q:
 * 91.8% (25 bad). No lead left from declaration order.
 * The rope drawn as a GS strip: transpose the camera matrix, a VIF/GIF header, then per point
 * a clip test (a point outside |x|,|y|,|z| <= w fills the rest of the packet with
 * func_00118950 and ends) and two vertices (the corner offsets D_003996B0 / D_003996D0 by
 * f2C) through cam+0x100, divided by w, FTOI4.
 * Only miss: the GIF tag store - the original has o->f1C in t0 and the packet pointer in a2
 * (`lw t0,0x1C(s1); lw a2,0x158(s2); sll t0,t0,1; or t0,t0,a0; sd t0,0(a2)`), here the two
 * are swapped. Everything else (the loop, the DMA words) matches. Writing the GIF tag in an
 * inline (as below) took it from 92.5% to 97.4%: with the tag in the function body the
 * 64-bit constant is numbered early and the whole header's registers move (23 bad).
 * Tried (no change from 97.4%): the inline taking a u64 nloop, a local u64 for the tag,
 * `n *= 2` first, the pointer as a parameter; worse: the tag through a return-value inline,
 * `*SPR(u64 *, 0x158)++ =` stores, the header as one inline, `<<` instead of `*`, the zero
 * stores of tm before / after the header (no change), q declared first / last.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/tu_003498E0/func_00349C10.c --diff
 */
#include "common.h"
#include "types.h"
#include "macros.h"
#include "vu0.h"

/* tu_001E2F60.c's E2Obj (0x30) as this file reads it */
typedef struct T349Obj {
    QVec f00;           /* 0x00 gravity (E2Obj f00..f0C) */
    QVec *f10;          /* 0x10 the points (f1C) */
    QVec *f14;          /* 0x14 their last positions */
    void (*f18)(struct T349Obj *o); /* 0x18 hook before each constraint pass */
    int f1C;            /* 0x1C number of points */
    f32 f20;            /* 0x20 distance between neighbours */
    int f24;            /* 0x24 constraint passes */
    void *f28;          /* 0x28 the link (E2Link *) */
    u8 f2C;             /* 0x2C 1 = the rope's end lies left of the camera's view */
    u8 pad2D[3];
} T349Obj;

/* a 4x4 matrix */
typedef struct {
    QVec r[4];
} T349Mat;

/* ---- variables ---- */

extern const QVec D_003996B0[2];    /* .rodata: the strip's corner offsets (f2C set) */
extern const QVec D_003996D0[2];    /* .rodata: the same (f2C clear) */

/* ---- helpers ---- */

/* DMA packet write pointer at SPR 0x158 (as tu_00348540.c) */
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)

/* sceVu0TransposeMatrix: lq t0..t3,(s); pextlw t4,t1,t0; pextuw t5,t1,t0; pextlw t6,t3,t2;
   pextuw t7,t3,t2; pcpyld t0,t6,t4; pcpyud t1,t4,t6; pcpyld t2,t7,t5; pcpyud t3,t5,t7;
   sq t0..t3,(d) (func_00349C10) */
static inline void t349TransposeMatrix(void *d, void *s)
{
    __asm__ __volatile__(VU0_NR
        "lq $8, 0x0(%1)\n"
        "lq $9, 0x10(%1)\n"
        "lq $10, 0x20(%1)\n"
        "lq $11, 0x30(%1)\n"
        "pextlw $12, $9, $8\n"
        "pextuw $13, $9, $8\n"
        "pextlw $14, $11, $10\n"
        "pextuw $15, $11, $10\n"
        "pcpyld $8, $14, $12\n"
        "pcpyud $9, $12, $14\n"
        "pcpyld $10, $15, $13\n"
        "pcpyud $11, $13, $15\n"
        "sq $8, 0x0(%0)\n"
        "sq $9, 0x10(%0)\n"
        "sq $10, 0x20(%0)\n"
        "sq $11, 0x30(%0)\n"
        VU0_RE : : "r"(d), "r"(s)
        : "memory", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15");
}

/* 1 = v lies outside the clip box |x|, |y|, |z| <= w */
static inline int t349Outside(QVec *v)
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

static inline void t349Dma(u32 w0, u32 w1)
{
    u32 *p = PKT_SP;
    p[0] = w0;
    p[1] = w1;
    PKT_SP = p + 2;
}

/* the GIF tag (NLOOP 2n, EOP, PRE, PRIM 0x4C, NREG 2: RGBAQ, XYZ2) */
static inline void t349Gif(int n)
{
    u64 *q = SPR(u64 *, 0x158);
    q[0] = n * 2 | 0x2026400000008000;
    q[1] = 0x41;
    SPR(u64 *, 0x158) = q + 2;
}

//@ func_00349C10 0x349c10
void func_00349C10(T349Obj *o) {
    u8 *cam = D_0039C4C0;
    const QVec *t;
    int i;
    int j;
    QVec c;
    T349Mat mm;
    T349Mat m;
    T349Mat tm;
    int r[4];

    if (o->f2C) {
        t = D_003996B0;
    } else {
        t = D_003996D0;
    }
    t349TransposeMatrix(&tm, cam);
    tm.r[0].w = 0.0f;
    tm.r[1].w = 0.0f;
    tm.r[2].w = 0.0f;
    t349Dma((o->f1C * 4 + 1) | 0x10000000, 0);
    PKT32(0x13000000);
    PKT32((o->f1C * 4 + 1) | 0x51000000);
    t349Gif(o->f1C);
    for (i = 0; i < o->f1C; i++) {
        vu0TransMatrix(&m, &tm, &o->f10[i]);
        vu0ApplyMatrix(&c, cam + 0xC0, &m.r[3]);
        if (t349Outside(&c)) {
            func_00118950(PKT_SP, (o->f1C - i) << 6, 0x80);
            SPR(u8 *, 0x158) += (o->f1C - i) << 6;
            return;
        }
        vu0MulMatrix(&mm, cam + 0x100, &m);
        for (j = 0; j < 2; j++) {
            vu0ApplyMatrix(&c, &mm, (void *)&t[j]);
            vu0ScaleVector(&c, &c, 1.0f / c.w);
            PKT32(0x14);
            PKT32(0xA);
            PKT32(5);
            PKT32(0x80);
            vu0FTOI4Vector(r, &c);
            PKT32(r[0]);
            PKT32(r[1]);
            PKT32(r[2]);
            PKT32(0);
        }
    }
}
