/* im_manager.c -- 0x223470-0x22AB40 (81 functions, 0x76D0 bytes). All 81 match
   (batches 11, 12, 14, 16, 18; promoted from staging/ in batch 18; 0x223EB0 in batch 303,
   study 314 Part A). A manager of 0xC8-byte records
   (Rec, table at Mgr.f88, count Mgr.f8C) driven by small byte-code scripts (Scr: f08 =
   current command, f18/f1C = argument byte streams, command tables D_00369F60 /
   D_0039C100). The manager type Im is in include/im_manager.h (im_main.c uses it).
   Functions are in address order; the static ones are defined before their C callers.
   See docs/notes/batch11.md, batch12.md, batch14.md, batch16.md, batch18.md. */

#include "common.h"
#include "types.h"
#include "linkdata.h"
#include "tu_0017BFE0.h"
#include "SeManager.h"
#include "vu0.h"
#include "macros.h"
#include "tu_00104290.h"  /* the packet functions (batch 257) */
#include "im_manager.h"
#include "tu_00143B80.h"   /* func_00143F80 / 0x144020 / 0x144060 (batch 251) */

#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)

/* 0xC8-byte record of the manager */
typedef struct ImRec {
    f32 f00;            /* 0x00 x */
    f32 f04;            /* 0x04 y */
    f32 f08;            /* 0x08 x/y rates of the three phases (func_00227010) */
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;            /* 0x20 value, rates f24/f28/f2C, clamped >= 0 (func_00226C10) */
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;            /* 0x30 value, rates f34/f38/f3C, clamped >= 0 */
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;            /* 0x40 value in [0, 1], rates f44/f48/f4C (func_00226850) */
    f32 f44;            /* 0x44 */
    f32 f48;            /* 0x48 */
    f32 f4C;            /* 0x4C */
    f32 f50;            /* 0x50 angles (degrees in the file, radians after func_002281B0) */
    f32 f54;
    f32 f58;
    f32 f5C;
    f32 f60;            /* 0x60 (-1.0 = unset) */
    f32 f64;            /* 0x64 */
    f32 f68;            /* 0x68 */
    f32 f6C;            /* 0x6C */
    f32 f70;            /* 0x70 rectangle x0 */
    f32 f74;            /* 0x74 y0 */
    f32 f78;            /* 0x78 corner 2 (x1, y0), rotated (func_00223EB0) */
    f32 f7C;
    f32 f80;            /* 0x80 corner 3 (x0, y1) */
    f32 f84;
    f32 f88;            /* 0x88 x1 (corner 4) */
    f32 f8C;            /* 0x8C y1 */
    f32 f90;            /* 0x90 1 / texture width (func_00223540) */
    f32 f94;            /* 0x94 1 / texture height */
    f32 f98;            /* 0x98 (w - 1) / pow2(w) */
    f32 f9C;            /* 0x9C (h - 1) / pow2(h) */
    u32 fA0;            /* 0xA0 flags, bit 0 = used, bit 1 */
    int fA4;            /* 0xA4 */
    f32 fA8;            /* 0xA8 */
    int fAC;            /* 0xAC id (-1 = none) */
    int fB0;            /* 0xB0 (-1) */
    int fB4;            /* 0xB4 alpha 0..0x80 (func_00223EB0) */
    u8 *fB8;            /* 0xB8 texture (func_00223540) */
    int fBC;            /* 0xBC 0x80 */
    int fC0;            /* 0xC0 0x80 */
    int fC4;            /* 0xC4 0x80 */
} Rec; /* 0xC8 */

/* draw-order key (Im.f90, sorted by func_00118740) */
typedef struct ImKey {
    f32 key;            /* 0x00 -fA4 (draw priority) */
    int idx;            /* 0x04 record index */
    int pad[2];
} ImKey; /* 0x10 */

/* the manager object Im: include/im_manager.h */
typedef Im Mgr;
typedef Im Scr;

/* animated texture of the 0x143F80 unit (Im.f94 / f9C; func_00144020 / func_00144060) [I] */
typedef struct {
    u8 pad00[8];
    u16 f08;            /* 0x08 width */
    u16 f0A;            /* 0x0A height */
    u32 f0C;            /* 0x0C number of frames */
} ImAnimHdr;

typedef struct {
    u8 pad00[8];
    ImAnimHdr *f08;     /* 0x08 */
    u8 pad0C[4];
    void *f10;          /* 0x10 texture data (func_00107080) */
} ImAnim;

/* func_00143F80: tu_00143B80.h (batch 251; this file casts its ImAnim view at the call) */
u64 func_00107080(void *tex, int a, int b, int c, int w, int h);


extern void (*D_00369F60[])(Scr *s);    /* .data, 27 command handlers (opcode [5]) */
extern void (*D_0039C100[1])(Scr *s);   /* .sdata, handler for opcode [4] == 0 */
extern int D_0039C0F8[2];               /* .sdata, two sound ids */
extern u8 D_0039C0F0[8];                /* .sdata */
extern u64 *D_00597BC0[];             /* .bss, 9 handles */
extern void *D_00597BF0[];            /* .bss, 5 + 4 handles */

/* func_00102090: types.h (batch 46) */
u8 *func_001DE8F0(void *dst, u8 *p, u8 a, u8 b);   /* tu_001DE8B0.c (u8 kind / size: batch 259) */
static void func_00228D40(Scr *s);
static void func_00226660(Scr *s);
static void func_00223EB0(Im *m, Rec *r);
static void func_00227E80(Mgr *m, Rec *r);

static void func_00228140(Mgr *m);
static void func_00228310(int z, u32 r, u32 g, u32 b, u32 a, int k);
static void func_002281B0(Rec *r, void *src);
static void func_00228730(Im *m);
static void func_00223B90(Mgr *m, int n);
static void func_00223540(Rec *r, u8 *src);
static void func_00224AC0(Im *m, Rec *r, u64 **t, f32 *b);
static void func_00225BF0(Im *m, Rec *r, void **t, f32 x);
static void func_002241A0(Im *m, Rec *r, u64 *h);
void func_00118740(int n, ImKey *k);                        /* sort the keys */

/* read one argument of the current command into dst (streams f18 / f1C, values f14) */
static inline void scr_arg(Scr *s, void *dst) {
    u8 *a = s->f18++;
    u8 *b = s->f1C++;
    s->f14 = func_001DE8F0(dst, s->f14, *a, *b);
}

/* static: func_00223540 keeps a2 across its calls */
//@ func_00223470 0x223470
static u32 func_00223470(u16 n) {
    u32 v = 1;
    do {
        v <<= 1;
    } while (v < n && v < 0x1FFFE);
    return v;
}

/* LCG at SPR 0x15C (as tu_00151020) */
static inline u32 rnd(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

static inline u32 rnd_n(int n) {
    if (n) {
        return rnd() % n;
    }
    return 0;
}

//@ func_002234B0 0x2234b0
static void func_002234B0(int *a, int n) {
    int i;
    for (i = 0; i < n; i++) {
        int j = rnd_n(n);
        int t = a[i];
        a[i] = a[j];
        a[j] = t;
    }
}

/* texture of a record: reciprocal size and the used fraction of the power-of-two size */
//@ func_00223540 0x223540
static void func_00223540(Rec *r, u8 *src) {
    TexInfo *t = func_001072C0(src);
    r->fB8 = src;
    r->f90 = 1.0f / (u32)t->w;
    r->f94 = 1.0f / (u32)t->h;
    r->f98 = (f32)(t->w - 1) / func_00223470(t->w);
    r->f9C = (f32)(t->h - 1) / func_00223470(t->h);
}

/* static: func_002254F0 and func_00223EB0 keep f5 / f12 / f13 / v0 / v1 / t2
   (func_00223EB0: f5-f8 / f12 / f13 / v1) across its calls */
//@ func_002236C0 0x2236c0
static void func_002236C0(f32 *x, f32 *y, f32 cx, f32 cy, f32 a) {
    f32 dx = *x - cx;
    f32 dy = *y - cy;
    *x = dx * vu0Micro10(a) + dy * vu0Micro00(a);
    *y = dy * vu0Micro10(a) - dx * vu0Micro00(a);
    *x += cx;
    *y += cy;
}

typedef struct { int x, y, z, w; } __attribute__((aligned(16))) ImIVec;

/* GS XYZ of screen point (x, y) (12.4 fixed point via vftoi4; y scaled 640/480 * 448/512
   and divided by SPR 0x154 around 0x8000) at depth 0xFFFE - z; v / iv are the caller's (an
   inline's own locals get a stack slot pair per call; a macro version was 83 %) */
static inline u64 im_xyz(QVec *v, ImIVec *iv, f32 x, f32 y, int z) {
    v->x = x;
    v->y = y;
    v->z = 0.0f;
    v->w = 0.0f;
    vu0FTOI4Vector(iv, v);
    return SCE_GS_SET_XYZ(iv->x + 0x7000, (iv->y * 640 / 480 * 448 / 512 - 0xE00) / SPR(int, 0x154) + 0x8000, 0xFFFE - z);
}

/* the same for the point (*x, *y) at depth 0xFFFE - *z, all read in the body (x / y before the
   VU0 block, z after it) and the result through a local (func_002241A0; returning the
   expression directly or passing values instead of pointers did not match) */
static inline u64 im_xyzp(QVec *v, ImIVec *iv, f32 *x, f32 *y, int *z) {
    int zz;
    u64 d;
    v->x = *x;
    v->y = *y;
    v->z = 0.0f;
    v->w = 0.0f;
    vu0FTOI4Vector(iv, v);
    zz = *z;
    d = SCE_GS_SET_XYZ(iv->x + 0x7000, (iv->y * 640 / 480 * 448 / 512 - 0xE00) / SPR(int, 0x154) + 0x8000, 0xFFFE - zz);
    return d;
}

/* the same for a point in two stack locals, read in the body (*x first; value arguments
   are evaluated right to left: func_002254F0) */
static inline u64 im_xyz2(QVec *v, ImIVec *iv, f32 *x, f32 *y, int z) {
    v->x = *x;
    v->y = *y;
    v->z = 0.0f;
    v->w = 0.0f;
    vu0FTOI4Vector(iv, v);
    return SCE_GS_SET_XYZ(iv->x + 0x7000, (iv->y * 640 / 480 * 448 / 512 - 0xE00) / SPR(int, 0x154) + 0x8000, 0xFFFE - z);
}

/* the four XYZ words (p[6], p[9], p[12], p[15]) of a textured quad */
//@ func_00223760 0x223760
static void func_00223760(u64 *p, int z, f32 x0, f32 y0, f32 x1, f32 y1) {
    ImIVec iv;
    QVec v;
    p[6] = im_xyz(&v, &iv, x0, y0, z);
    p[9] = im_xyz(&v, &iv, x1, y0, z);
    p[12] = im_xyz(&v, &iv, x0, y1, z);
    p[15] = im_xyz(&v, &iv, x1, y1, z);
}

//@ func_00223AB0 0x223ab0
static Rec *func_00223AB0(Mgr *m, int id) {
    int i;
    for (i = 0; i < m->f8C; i++) {
        Rec *r = &m->f88[i];
        if (r->fAC == id) {
            return r;
        }
    }
    return 0;
}

//@ func_00223B00 0x223b00
static Rec *func_00223B00(Mgr *m) {
    int i;
    for (i = 0; i < m->f8C; i++) {
        Rec *r = &m->f88[i];
        if (!(r->fA0 & 1)) {
            return r;
        }
    }
    return 0;
}

//@ func_00223B50 0x223b50
static void func_00223B50(Rec *r) {
    func_00118BC0(r, sizeof(Rec));
    r->f60 = -1.0f;
    r->fAC = -1;
    r->fB0 = -1;
}

//@ func_00223B90 0x223b90
static void func_00223B90(Mgr *m, int n) {
    int i;
    m->f88 = func_00102D00(n * sizeof(Rec));
    m->f90 = func_00102D00(n * 16);
    m->f8C = n;
    for (i = 0; i < m->f8C; i++) {
        func_00223B50(&m->f88[i]);
    }
}

//@ func_00223C20 0x223c20
static void func_00223C20(Mgr *m) {
    func_00102E90(m->f88);
    func_00102E90(m->f90);
    m->f88 = 0;
    m->f8C = 0;
}

//@ func_00223C60 0x223c60
static u64 **func_00223C60(u64 h) {
    int i;
    for (i = 0; i < 9; i++) {
        D_00597BC0[i] = func_00105C70(h, 0);
    }
    return D_00597BC0;
}

//@ func_00223CD0 0x223cd0
static void func_00223CD0(u64 **t, int k) {
    int i;
    for (i = 0; i < 9; i++) {
        if (k == 9) {
            func_00105DD0(t[i]);
        } else {
            func_00105D10(t[i], k);
        }
    }
}

//@ func_00223D50 0x223d50
static void **func_00223D50(void) {
    int i;
    for (i = 0; i < 5; i++) {
        D_00597BF0[i] = func_00105730();
    }
    for (i = 0; i < 4; i++) {
        D_00597BF0[i + 5] = func_00105F20();
    }
    return D_00597BF0;
}

//@ func_00223DE0 0x223de0
static void func_00223DE0(void **t, int k) {
    int i;
    for (i = 0; i < 5; i++) {
        if (k == 9) {
            func_00105890(t[i]);
        } else {
            func_001057D0(t[i], k);
        }
    }
    for (i = 0; i < 4; i++) {
        if (k == 9) {
            func_00106080(t[i + 5]);
        } else {
            func_00105FC0(t[i + 5], k);
        }
    }
}

/* x clamped to lo..hi: max.s and min.s in one asm statement (noreorder, as vu0.h's blocks) */
static inline f32 fclamp_ee(f32 x, f32 lo, f32 hi) {
    f32 r;
    __asm__ __volatile__(VU0_NR
        "max.s %0, %1, %2\n"
        "min.s %0, %0, %3\n"
        VU0_RE : "=f"(r) : "f"(x), "f"(lo), "f"(hi));
    return r;
}

/* sets a record's screen rectangle - the scaled texture size, the position (relative, centred or
   as given) clamped to +-1200, the four rotated corners - and its alpha */
//@ func_00223EB0 0x223eb0
static void func_00223EB0(Im *m, Rec *r) {
    TexInfo *t = func_001072C0(r->fB8);
    f32 sx = (0.0f > r->f20) ? 0.0f : r->f20;
    f32 w = (int)t->w * sx;
    f32 sy = (0.0f > r->f30) ? 0.0f : r->f30;
    f32 h = (int)t->h * sy;
    f32 x;
    f32 y;
    f32 cx;
    f32 cy;
    w = (2000.0f > w) ? w : 2000.0f;
    h = (2000.0f > h) ? h : 2000.0f;
    x = 0.0f + r->f00 - 0.5f * (w - (int)t->w);
    y = 0.0f + r->f04 - 0.5f * (h - (int)t->h);
    if (r->fA0 & 0x100) {
        Rec *o = func_00223AB0(m, r->fB0);
        if (o) {
            x += o->f00;
            y += o->f04;
        }
    }
    if (r->fA0 & 8) {
        x = 0.5f * (512.0f - w);
    }
    if (r->fA0 & 0x10) {
        y = 0.5f * (384.0f - h);
    }
    x = fclamp_ee(x, -1200.0f, 1200.0f);
    y = fclamp_ee(y, -1200.0f, 1200.0f);
    r->f70 = x;
    r->f74 = y;
    cx = 0.0f + x + 0.5f * w;
    cy = 0.0f + y + 0.5f * h;
    func_002236C0(&r->f70, &r->f74, cx, cy, r->f50);
    w = x + w - 1.0f;
    r->f78 = w;
    r->f7C = y;
    func_002236C0(&r->f78, &r->f7C, cx, cy, r->f50);
    h = y + h - 1.0f;
    r->f80 = x;
    r->f84 = h;
    func_002236C0(&r->f80, &r->f84, cx, cy, r->f50);
    r->f88 = w;
    r->f8C = h;
    func_002236C0(&r->f88, &r->f8C, cx, cy, r->f50);
    r->fB4 = (int)(128.0f * r->f40);
    if (r->fA0 & 4) {
        r->fB4 = (int)(128.0f * r->f40 * m->f2C);
    }
    r->fB4 = (r->fB4 < 0) ? 0 : r->fB4;
    r->fB4 = (r->fB4 > 0x80) ? 0x80 : r->fB4;
}

/* GS ST word from two floats' bits (stack locals read back with lwu) */
#define GS_ST(s, t) ((u64)*(u32 *)&(s) | ((u64)*(u32 *)&(t) << 32))

/* draw a record as one textured quad: rectangle (func_00223EB0), XYZ / ST / RGBAQ words */
//@ func_002241A0 0x2241a0
static void func_002241A0(Im *m, Rec *r, u64 *p) {
    f32 s;
    f32 t;
    QVec v;
    ImIVec iv;
    func_00223EB0(m, r);
    p[6] = im_xyzp(&v, &iv, &r->f70, &r->f74, &r->fA4);
    p[9] = im_xyzp(&v, &iv, &r->f78, &r->f7C, &r->fA4);
    p[12] = im_xyzp(&v, &iv, &r->f80, &r->f84, &r->fA4);
    p[15] = im_xyzp(&v, &iv, &r->f88, &r->f8C, &r->fA4);
    s = r->f90;
    t = r->f94;
    p[5] = GS_ST(s, t);
    s = r->f98;
    t = r->f94;
    p[8] = GS_ST(s, t);
    s = r->f90;
    t = r->f9C;
    p[11] = GS_ST(s, t);
    s = r->f98;
    t = r->f9C;
    p[14] = GS_ST(s, t);
    p[4] = SCE_GS_SET_RGBAQ(r->fBC, r->fC0, r->fC4, r->fB4, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(r->fBC, r->fC0, r->fC4, r->fB4, 0x3F800000);
    p[10] = SCE_GS_SET_RGBAQ(r->fBC, r->fC0, r->fC4, r->fB4, 0x3F800000);
    p[13] = SCE_GS_SET_RGBAQ(r->fBC, r->fC0, r->fC4, r->fB4, 0x3F800000);
}

/* alpha (0..128) of point (x, y) in rectangle b[0..3] with fade widths b[6] left, b[4]
   top, b[7] right, b[5] bottom; 0 outside */
//@ func_002246A0 0x2246a0
static f32 func_002246A0(f32 *b, f32 x, f32 y) {
    f32 a = 128.0f;
    f32 t;
    f32 e0;
    f32 e1;
    if (x <= b[0] || y <= b[1] || b[2] <= x || b[3] <= y) {
        return 0.0f;
    }
    e0 = b[0] + b[6];
    e1 = b[1] + b[4];
    if (x < e0) {
        t = 128.0f * (x - b[0]) / b[6];
        a = (a > t) ? t : a;
    }
    if (y < e1) {
        t = 128.0f * (y - b[1]) / b[4];
        a = (a > t) ? t : a;
    }
    e0 = b[2] - b[7];
    e1 = b[3] - b[5];
    if (e0 < x) {
        t = 128.0f + -128.0f * (x - e0) / b[7];
        a = (a > t) ? t : a;
    }
    if (e1 < y) {
        t = 128.0f + -128.0f * (y - e1) / b[5];
        a = (a > t) ? t : a;
    }
    return a;
}

/* clip [x0, x1] x [y0, y1] to rectangle b and split it at the fade edges: xs[0..3] /
   ys[0..3] = clipped start, the next two edges inside (or a repeat), clipped end */
//@ func_00224840 0x224840
static void func_00224840(f32 *b, f32 *xs, f32 *ys, f32 x0, f32 y0, f32 x1, f32 y1) {
    int i;
    f32 *px;
    f32 *py;
    f32 cx;
    f32 cy;
    xs[0] = (x0 > b[0]) ? x0 : b[0];
    ys[0] = (y0 > b[1]) ? y0 : b[1];
    xs[3] = (x1 > b[2]) ? b[2] : x1;
    ys[3] = (y1 > b[3]) ? b[3] : y1;
    for (i = 1; i < 3; i++) {
        px = &xs[i] - 1;    /* not &xs[i - 1]: derived from the store pointer */
        py = &ys[i] - 1;
        cx = b[0];
        cy = b[1];
        if (px && *px < cx && cx < x1) {
            xs[i] = cx;
            px = 0;
        }
        if (py && *py < cy && cy < y1) {
            ys[i] = cy;
            py = 0;
        }
        cx = b[0] + b[6];
        cy = b[1] + b[4];
        if (px && *px < cx && cx < x1) {
            xs[i] = cx;
            px = 0;
        }
        if (py && *py < cy && cy < y1) {
            ys[i] = cy;
            py = 0;
        }
        cx = b[2] - b[7];
        cy = b[3] - b[5];
        if (px && *px < cx && cx < x1) {
            xs[i] = cx;
            px = 0;
        }
        if (py && *py < cy && cy < y1) {
            ys[i] = cy;
            py = 0;
        }
        cx = b[2];
        cy = b[3];
        if (px && *px < cx && cx < x1) {
            xs[i] = cx;
            px = 0;
        }
        if (py && *py < cy && cy < y1) {
            ys[i] = cy;
            py = 0;
        }
        if (px) {
            xs[i] = *px;
        }
        if (py) {
            ys[i] = *py;
        }
    }
}

int func_0011BAB0(int x);   /* abs */

/* the game's MIN (a > b ? b : a): one assignment, result preset to b (c.le.s a,b; bc1t) */
#define SL_MIN(a, b) ((a) > (b) ? (b) : (a))

/* GS UV word of texel (s, t): vftoi4 (12.4 fixed point) of (s, t, 0, 0), u | v << 16 */
static inline u64 im_uv(QVec *v, ImIVec *iv, f32 s, f32 t) {
    v->x = s;
    v->y = t;
    v->z = 0.0f;
    v->w = 0.0f;
    vu0FTOI4Vector(iv, v);
    return SCE_GS_SET_UV(iv->x, iv->y);
}

/* draw mode 0x800 / 0x1000 / 0x4000 (fade rectangle b): the record's textured rectangle cut
   at b's fade edges (func_00224840) into a 3 x 3 grid of quads t[j + 3i], per-vertex alpha
   f40 * func_002246A0, texel coordinates 1 + (x - x0) / scale (clamped to the texture size);
   each quad is split along the diagonal with the smaller alpha difference (two vertex orders,
   the second one through func_00223760). The four du / dv / ua / va statements had to be in
   this order (23 other orders: 95-97 %). */
//@ func_00224AC0 0x224ac0
static void func_00224AC0(Im *m, Rec *r, u64 **t, f32 *b) {
    f32 xs[4];
    f32 ys[4];
    int al[4];
    QVec v;
    ImIVec iv;
    TexInfo *tex;
    int i;
    u64 *p;
    int j;
    f32 ua;
    f32 va;
    f32 ub;
    f32 vb;
    f32 du;
    f32 dv;
    func_00223EB0(m, r);
    func_00224840(b, xs, ys, r->f70, r->f74, r->f88, r->f8C);
    tex = func_001072C0(r->fB8);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            p = t[j + i * 3];
            al[0] = (int)(r->f40 * func_002246A0(b, xs[i], ys[j]));
            al[1] = (int)(r->f40 * func_002246A0(b, xs[i + 1], ys[j]));
            al[2] = (int)(r->f40 * func_002246A0(b, xs[i], ys[j + 1]));
            al[3] = (int)(r->f40 * func_002246A0(b, xs[i + 1], ys[j + 1]));
            du = (xs[i + 1] - xs[i]) / r->f20;
            dv = (ys[j + 1] - ys[j]) / r->f30;
            ua = 1.0f + (xs[i] - r->f70) / r->f20;
            va = 1.0f + (ys[j] - r->f74) / r->f30;
            ub = SL_MIN((f32)(tex->w - 1), ua + du);
            vb = SL_MIN((f32)(tex->h - 1), va + dv);
            if (func_0011BAB0(al[1] - al[2]) < func_0011BAB0(al[0] - al[3])) {
                p[6] = im_xyzp(&v, &iv, &xs[i + 1], &ys[j], &r->fA4);
                p[9] = im_xyzp(&v, &iv, &xs[i + 1], &ys[j + 1], &r->fA4);
                p[12] = im_xyzp(&v, &iv, &xs[i], &ys[j], &r->fA4);
                p[15] = im_xyzp(&v, &iv, &xs[i], &ys[j + 1], &r->fA4);
                p[4] = SCE_GS_SET_RGBAQ(r->fBC, r->fC0, r->fC4, al[1], 0x3F800000);
                p[7] = SCE_GS_SET_RGBAQ(r->fBC, r->fC0, r->fC4, al[3], 0x3F800000);
                p[10] = SCE_GS_SET_RGBAQ(r->fBC, r->fC0, r->fC4, al[0], 0x3F800000);
                p[13] = SCE_GS_SET_RGBAQ(r->fBC, r->fC0, r->fC4, al[2], 0x3F800000);
                p[5] = im_uv(&v, &iv, ub, va);
                p[8] = im_uv(&v, &iv, ub, vb);
                p[11] = im_uv(&v, &iv, ua, va);
                p[14] = im_uv(&v, &iv, ua, vb);
            } else {
                func_00223760(p, r->fA4, xs[i], ys[j], xs[i + 1], ys[j + 1]);
                p[4] = SCE_GS_SET_RGBAQ(r->fBC, r->fC0, r->fC4, al[0], 0x3F800000);
                p[7] = SCE_GS_SET_RGBAQ(r->fBC, r->fC0, r->fC4, al[1], 0x3F800000);
                p[10] = SCE_GS_SET_RGBAQ(r->fBC, r->fC0, r->fC4, al[2], 0x3F800000);
                p[13] = SCE_GS_SET_RGBAQ(r->fBC, r->fC0, r->fC4, al[3], 0x3F800000);
                p[5] = im_uv(&v, &iv, ua, va);
                p[8] = im_uv(&v, &iv, ub, va);
                p[11] = im_uv(&v, &iv, ua, vb);
                p[14] = im_uv(&v, &iv, ub, vb);
            }
        }
    }
}

//@ func_00225480 0x225480
static void func_00225480(void *a, f32 *out, Rec *r) {
    func_00223EB0(a, r);
    out[0] = r->f70 + 1.0f;
    out[1] = r->f74 + 1.0f;
    out[2] = r->f88 - 1.0f;
    out[3] = r->f8C - 1.0f;
}

/* a fan of 5 triangles: centre (cx, cy) with colour (r, g, b, 128 * alpha), rim point
   (x, y) rotated 5 times by a / 5 about the centre, rim alpha 0 (GS words p[3..16]) */
//@ func_002254F0 0x2254f0
static void func_002254F0(u64 *p, int z, int r, int g, int b, f32 cx, f32 cy, f32 x, f32 y, f32 a, f32 alpha) {
    f32 px;
    f32 py;
    ImIVec iv;
    QVec v;
    p[4] = im_xyz(&v, &iv, cx, cy, z);
    px = x;
    py = y;
    p[6] = im_xyz(&v, &iv, x, y, z);
    func_002236C0(&px, &py, cx, cy, a / 5.0f);
    p[8] = im_xyz2(&v, &iv, &px, &py, z);
    func_002236C0(&px, &py, cx, cy, a / 5.0f);
    p[10] = im_xyz2(&v, &iv, &px, &py, z);
    func_002236C0(&px, &py, cx, cy, a / 5.0f);
    p[12] = im_xyz2(&v, &iv, &px, &py, z);
    func_002236C0(&px, &py, cx, cy, a / 5.0f);
    p[14] = im_xyz2(&v, &iv, &px, &py, z);
    func_002236C0(&px, &py, cx, cy, a / 5.0f);
    p[16] = im_xyz2(&v, &iv, &px, &py, z);
    p[3] = SCE_GS_SET_RGBAQ(r, g, b, (f32)(int)(128.0f * alpha), 0x3F800000);    /* (u64)float: __fixunssfdi = func_00124A58 */
    p[5] = SCE_GS_SET_RGBAQ(r, g, b, 0, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(r, g, b, 0, 0x3F800000);
    p[9] = SCE_GS_SET_RGBAQ(r, g, b, 0, 0x3F800000);
    p[11] = SCE_GS_SET_RGBAQ(r, g, b, 0, 0x3F800000);
    p[13] = SCE_GS_SET_RGBAQ(r, g, b, 0, 0x3F800000);
    p[15] = SCE_GS_SET_RGBAQ(r, g, b, 0, 0x3F800000);
}

/* draw mode 0x2000: the record's rectangle with fade width w on all sides as a 3 x 3 grid
   (func_00224840 edges): quarter-circle fans (func_002254F0, t[5..8]) in the corners,
   quads (t[0..4]) with per-vertex alpha f40 * func_002246A0 elsewhere */
//@ func_00225BF0 0x225bf0
static void func_00225BF0(Im *m, Rec *r, void **t, f32 w) {
    f32 b[8];
    f32 xs[4];
    f32 ys[4];
    ImIVec iv;
    QVec v;
    int al[4];
    int i;
    int j;
    int k;
    int n = 0;
    int q = 0;
    u64 *p;
    func_00223EB0(m, r);
    b[0] = r->f70;
    b[1] = r->f74;
    b[2] = r->f88;
    b[3] = r->f8C;
    b[4] = w;
    b[5] = w;
    b[6] = w;
    b[7] = w;
    func_00224840(b, xs, ys, b[0], b[1], b[2], b[3]);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            k = j + i * 3;
            if (k == 0) {
                p = t[5 + n++];
                func_002254F0(p, r->fA4, r->fBC, r->fC0, r->fC4, xs[i + 1], ys[j + 1], xs[i + 1], ys[j], 1.5707964f, r->f40);
            } else if (k == 2) {
                p = t[5 + n++];
                func_002254F0(p, r->fA4, r->fBC, r->fC0, r->fC4, xs[i + 1], ys[j], xs[i], ys[j], 1.5707964f, r->f40);
            } else if (k == 6) {
                p = t[5 + n++];
                func_002254F0(p, r->fA4, r->fBC, r->fC0, r->fC4, xs[i], ys[j + 1], xs[i + 1], ys[j + 1], 1.5707964f, r->f40);
            } else if (k == 8) {
                p = t[5 + n++];
                func_002254F0(p, r->fA4, r->fBC, r->fC0, r->fC4, xs[i], ys[j], xs[i], ys[j + 1], 1.5707964f, r->f40);
            } else {
                al[0] = (int)(r->f40 * func_002246A0(b, xs[i], ys[j]));
                al[1] = (int)(r->f40 * func_002246A0(b, xs[i + 1], ys[j]));
                al[2] = (int)(r->f40 * func_002246A0(b, xs[i], ys[j + 1]));
                al[3] = (int)(r->f40 * func_002246A0(b, xs[i + 1], ys[j + 1]));
                p = t[q++];
                p[4] = im_xyzp(&v, &iv, &xs[i], &ys[j], &r->fA4);
                p[6] = im_xyzp(&v, &iv, &xs[i + 1], &ys[j], &r->fA4);
                p[8] = im_xyzp(&v, &iv, &xs[i], &ys[j + 1], &r->fA4);
                p[10] = im_xyzp(&v, &iv, &xs[i + 1], &ys[j + 1], &r->fA4);
                p[3] = SCE_GS_SET_RGBAQ(r->fBC, r->fC0, r->fC4, al[0], 0x3F800000);
                p[5] = SCE_GS_SET_RGBAQ(r->fBC, r->fC0, r->fC4, al[1], 0x3F800000);
                p[7] = SCE_GS_SET_RGBAQ(r->fBC, r->fC0, r->fC4, al[2], 0x3F800000);
                p[9] = SCE_GS_SET_RGBAQ(r->fBC, r->fC0, r->fC4, al[3], 0x3F800000);
            }
        }
    }
}

//@ func_002263B0 0x2263b0
static void func_002263B0(int k) {
    u64 *p = func_00105270();
    p[2] = (u64)0x80 << 32 | 0x44;
    p[3] = 0x43;
    p[4] = 0x5000D;
    p[5] = 0x48;
    p[6] = 0;
    p[7] = 9;
    p[8] = (u64)0x80 << 32 | 0x8001;
    p[9] = 0x3B;
    if (k == 9) {
        PKTDMA(0x30000005, (u32)p);
        PKT32(0x13000000);
        PKT32(0x51000005);
    } else {
        func_001053D0(p, k);
    }
}

/* Record timeline (all f32): f60 start (compared with the manager time m->f20), fA8 local
   time, phase 1 ("in") until f64, phase 3 ("out") from f68 for f6C; fA0 & 0x80 = started.
   The predicates are inlines returning && / || expressions: MWCC materialises each
   (li 1; bc1t; li 0 / sltu; xori), which is the shape of 0x226850-0x2277A0. */
static inline int rec_wait(Im *m, Rec *r) {
    if (r->fA0 & 0x80) {
        return 0;
    }
    return m->f20 < r->f60;
}

static inline int rec_ended(Im *m, Rec *r) {
    if (rec_wait(m, r)) {
        return 0;
    }
    return r->f68 + r->f6C <= r->fA8;
}

static inline int rec_in(Im *m, Rec *r) {
    return r->fA8 < r->f64 && !rec_wait(m, r);
}

static inline int rec_out(Im *m, Rec *r) {
    return r->f68 <= r->fA8 && !rec_ended(m, r) && !rec_wait(m, r);
}

static inline int rec_mid(Im *m, Rec *r) {
    return !(rec_in(m, r) || rec_out(m, r) || rec_wait(m, r) || rec_ended(m, r));
}

/* draw one record: texture upload, then one of the five draw modes (fA0 bits) */
//@ func_00226480 0x226480
static void func_00226480(Im *m, Rec *r) {
    u64 h = func_00104F90(r->fB8, 0x1D00, 0x3FFC, 1);
    if (r->fA0 & 0x800) {
        u64 **t = func_00223C60(h);
        func_00224AC0(m, r, t, m->fA4);
        func_00223CD0(t, 1);
        return;
    } else if (r->fA0 & 0x1000) {
        u64 **t = func_00223C60(h);
        func_00224AC0(m, r, t, m->fC4);
        func_00223CD0(t, 1);
    } else if (r->fA0 & 0x2000) {
        void **t = func_00223D50();
        func_00225BF0(m, r, t, m->f34);
        func_00223DE0(t, 1);
    } else if (r->fA0 & 0x4000) {
        u64 **t = func_00223C60(h);
        func_00225480(m, m->fE4, r);
        func_00224AC0(m, r, t, m->fE4);
        func_00223CD0(t, 1);
    } else {
        u64 *p = func_00105C70(h, 1);
        func_002241A0(m, r, p);
        if (r->fA0 & 0x400) {
            u64 *q = func_001051D0();
            q[2] = 0x48;
            q[3] = 0x43;
            func_00105310(q, 1);
            func_00105D10(p, 1);
            func_002263B0(1);
        } else {
            func_00105D10(p, 1);
        }
    }
}

static inline int rec_draw(Im *m, Rec *r) {
    return (r->fA0 & 1) && !rec_ended(m, r) && !rec_wait(m, r) && !(r->fA0 & 0x40);
}

/* draw the visible records sorted by -fA4 */
//@ func_00226660 0x226660
static void func_00226660(Im *m) {
    int i;
    int n = 0;
    for (i = 0; i < m->f8C; i++) {
        Rec *r = &m->f88[i];
        if (r->fB8 && rec_draw(m, r)) {
            ImKey *k = &m->f90[n];
            k->key = -1.0f * r->fA4;
            k->idx = i;
            n++;
        }
    }
    func_00118740(n, m->f90);
    for (i = 0; i < n; i++) {
        func_00226480(m, &m->f88[m->f90[i].idx]);
    }
}

/* the callees of func_002277A0 must be static C defined before it: it keeps a0 / a1 / f12 /
   f4 across their calls */
//@ func_00226850 0x226850
static void func_00226850(Im *m, Rec *r, f32 dt) {
    if (rec_in(m, r)) {
        r->f40 = 0.0f + r->f40 + r->f44 * dt;
    } else if (rec_mid(m, r)) {
        r->f40 = 0.0f + r->f40 + r->f48 * dt;
    } else if (rec_out(m, r)) {
        r->f40 = 0.0f + r->f40 + r->f4C * dt;
    }
    r->f40 = (0.0f > r->f40) ? 0.0f : r->f40;
    r->f40 = (1.0f > r->f40) ? r->f40 : 1.0f;
}

//@ func_00226C10 0x226c10
static void func_00226C10(Im *m, Rec *r, f32 dt) {
    if (rec_in(m, r)) {
        r->f20 = 0.0f + r->f20 + r->f24 * dt;
        r->f30 = 0.0f + r->f30 + r->f34 * dt;
    } else if (rec_mid(m, r)) {
        r->f20 = 0.0f + r->f20 + r->f28 * dt;
        r->f30 = 0.0f + r->f30 + r->f38 * dt;
    } else if (rec_out(m, r)) {
        r->f20 = 0.0f + r->f20 + r->f2C * dt;
        r->f30 = 0.0f + r->f30 + r->f3C * dt;
    }
    r->f20 = (0.0f > r->f20) ? 0.0f : r->f20;
    r->f30 = (0.0f > r->f30) ? 0.0f : r->f30;
}

//@ func_00227010 0x227010
static void func_00227010(Im *m, Rec *r, f32 dt) {
    if (rec_in(m, r)) {
        r->f00 = 0.0f + r->f00 + r->f08 * dt;
        r->f04 = 0.0f + r->f04 + r->f0C * dt;
    } else if (rec_mid(m, r)) {
        r->f00 = 0.0f + r->f00 + r->f10 * dt;
        r->f04 = 0.0f + r->f04 + r->f14 * dt;
    } else if (rec_out(m, r)) {
        r->f00 = 0.0f + r->f00 + r->f18 * dt;
        r->f04 = 0.0f + r->f04 + r->f1C * dt;
    }
}

//@ func_002273C0 0x2273c0
static void func_002273C0(Im *m, Rec *r, f32 dt) {
    if (rec_in(m, r)) {
        r->f50 = 0.0f + r->f50 + r->f54 * dt;
    } else if (rec_mid(m, r)) {
        r->f50 = 0.0f + r->f50 + r->f58 * dt;
    } else if (rec_out(m, r)) {
        r->f50 = 0.0f + r->f50 + r->f5C * dt;
    }
    if (3.14159274f < r->f50) {
        r->f50 -= 6.28318548f;
    } else if (r->f50 < -3.14159274f) {
        r->f50 += 6.28318548f;
    }
}

/* advance a record by dt, splitting the step at the next phase boundary */
//@ func_002277A0 0x2277a0
static void func_002277A0(Im *m, Rec *r, f32 dt) {
    f32 t;
    if (rec_in(m, r)) {
        t = r->f64 - r->fA8;
        t = (dt > t) ? t : dt;
    } else if (rec_mid(m, r)) {
        t = r->f68 - r->fA8;
        t = (dt > t) ? t : dt;
    } else if (rec_out(m, r)) {
        t = r->f68 + r->f6C - r->fA8;
        t = (dt > t) ? t : dt;
    } else {
        t = dt;
    }
    func_00226850(m, r, t);
    func_00226C10(m, r, t);
    func_00227010(m, r, t);
    func_002273C0(m, r, t);
    if (!rec_wait(m, r)) {
        r->fA8 += t;
        t = dt - t;
        func_00226850(m, r, t);
        func_00226C10(m, r, t);
        func_00227010(m, r, t);
        func_002273C0(m, r, t);
        r->fA8 += t;
    }
}

static inline int near1(f32 t) {
    return !(0.0001f <= fabs_bits(t - 1.0f));
}

//@ func_00227BD0 0x227bd0
static void func_00227BD0(Im *m, f32 dt) {
    int i;
    Rec *r;
    f32 t;
    for (i = 0; i < m->f8C; i++) {
        r = &m->f88[i];
        if (r->fA0 & 1) {
            if (r->fA0 & 2) {
                t = (f32)((int)(0.0001f + r->fA8) + 1) - r->fA8;
                if (!near1(t)) {
                    func_002277A0(m, r, t);
                }
            } else {
                func_002277A0(m, r, dt);
            }
        }
    }
}

/* record 1000 drives m->f30 (+3 per time unit in its "out" phase, max 0x7F); when it has
   ended, m->f30 = 0 and flag 1 */
//@ func_00227CC0 0x227cc0
static void func_00227CC0(Im *m, f32 dt) {
    Rec *r = func_00223AB0(m, 1000);
    if (rec_out(m, r)) {
        m->f30 += (int)(3.0f * dt);
        m->f30 = (m->f30 < 0x7F) ? m->f30 : 0x7F;
    }
    if (!(m->f00 & 1) && (r->fA0 & 1) && rec_ended(m, r)) {
        m->f30 = 0;
        m->f00 |= 1;
    }
}

/* start a record when its time comes, free it when it has ended (unless fA0 & 0x20); with
   fA0 & 0x200 it holds its "out" phase until record fB0 is in its own */
//@ func_00227E80 0x227e80
static void func_00227E80(Mgr *m, Rec *r) {
    if (!(r->fA0 & 0x80) && !rec_wait(m, r)) {
        r->fA0 |= 0x80;
        r->fA8 = 0.0f;
    }
    if (rec_ended(m, r) && !(r->fA0 & 0x20)) {
        func_00223B50(r);
    }
    if (r->fA0 & 0x200) {
        Rec *o = func_00223AB0(m, r->fB0);
        if (o && rec_out(m, o) && !rec_out(m, r)) {
            r->f68 = r->fA8;
        }
    }
}

//@ func_00228140 0x228140
static void func_00228140(Mgr *m) {
    int i;
    for (i = 0; i < m->f8C; i++) {
        func_00227E80(m, &m->f88[i]);
    }
}

//@ func_002281B0 0x2281b0
static void func_002281B0(Rec *r, void *src) {
    func_00118E30(r, src, 0x70);
    r->f4C = (r->f4C - r->f48) / r->f6C;
    r->f48 = (r->f48 - r->f44) / (r->f68 - r->f64);
    r->f44 = (r->f44 - r->f40) / r->f64;
    r->f50 = 3.14159274f * r->f50 / 180.0f;
    r->f54 = 3.14159274f * r->f54 / 180.0f;
    r->f58 = 3.14159274f * r->f58 / 180.0f;
    r->f5C = 3.14159274f * r->f5C / 180.0f;
    r->fBC = 0x80;
    r->fC0 = 0x80;
    r->fC4 = 0x80;
    r->fA8 = 0.0f;
}

//@ func_00228290 0x228290
static void func_00228290(Im *o) {
    int k = (u32)(func_00102090() * 4) % 314;
    f32 a = 0.01f * k;
    o->f2C = 0.5f + 0.5f * vu0Micro00(a);
}

/* full-screen sprite (4 vertices x 0x7000..0x9000, y +-0xE00 / SPR 0x154 around 0x8000)
   at depth 0xFFFE - z with colour (r, g, b, a) */
//@ func_00228310 0x228310
static void func_00228310(int z, u32 r, u32 g, u32 b, u32 a, int k) {
    u64 *p = func_00105730();
    u64 c = SCE_GS_SET_RGBAQ(r, g, b, a, 0x3F800000);
    p[3] = c;
    p[5] = c;
    p[7] = c;
    p[9] = c;
    p[4] = SCE_GS_SET_XYZ(0x7000, -0xE00 / SPR(int, 0x154) + 0x8000, 0xFFFE - z);
    p[6] = SCE_GS_SET_XYZ(0x9000, -0xE00 / SPR(int, 0x154) + 0x8000, 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(0x7000, 0xE00 / SPR(int, 0x154) + 0x8000, 0xFFFE - z);
    p[10] = SCE_GS_SET_XYZ(0x9000, 0xE00 / SPR(int, 0x154) + 0x8000, 0xFFFE - z);
    if (k == 9) {
        PKTDMA(0x30000006, (u32)p);
        PKT32(0x13000000);
        PKT32(0x51000006);
    } else {
        func_001057D0(p, k);
    }
}

//@ func_00228530 0x228530
static void func_00228530(int a, int k) {
    u64 *p = func_00105270();
    p[2] = (u64)0x80 << 32 | 0x49;
    p[3] = 0x43;
    p[4] = 0x43001;
    p[5] = 0x48;
    p[6] = 0;
    p[7] = 9;
    p[8] = (u64)0x80 << 32 | 0x8001;
    p[9] = 0x3B;
    if (k == 9) {
        PKTDMA(0x30000005, (u32)p);
        PKT32(0x13000000);
        PKT32(0x51000005);
    } else {
        func_001053D0(p, k);
    }
    func_00228310(0, 0, 0, 0, a, k);
}

//@ func_00228630 0x228630
static void func_00228630(int a, int k) {
    u64 *p = func_00105270();
    p[2] = (u64)0x80 << 32 | 0x42;
    p[3] = 0x43;
    p[4] = 0x43001;
    p[5] = 0x48;
    p[6] = 0;
    p[7] = 9;
    p[8] = (u64)0x80 << 32 | 0x8001;
    p[9] = 0x3B;
    if (k == 9) {
        PKTDMA(0x30000005, (u32)p);
        PKT32(0x13000000);
        PKT32(0x51000005);
    } else {
        func_001053D0(p, k);
    }
    func_00228310(0, a, a, a, 0x80, k);
}

/* records 1000 / 1001 (Im.f94 / f9C sprites), then one record (id 1002 + i) per unlocked
   picture i of 24 (game-state bit k(i)); script entry 0x6C for the current one
   (D_004E2DC4[0]), 0x68 for the others; at most 15 kept (random others freed) */
//@ func_00228730 0x228730
static void func_00228730(Im *m) {
    int ids[24];
    int i;
    int k;
    int n;
    int *p;
    Rec *r = func_00223B00(m);
    r->fAC = 1000;
    r->fA0 |= 1;
    r->fA0 |= 0x20;
    r->f60 = 99999.0f;
    r->fB8 = 0;
    r = func_00223B00(m);
    r->fAC = 1001;
    r->fA0 |= 1;
    r->fA0 |= 0x20;
    r->f60 = 99999.0f;
    r->fB8 = 0;
    m->f84 = 0.0f;
    for (i = 0; i < 24; i++) {
        ids[i] = i;
        k = 0;
        switch (i) {
        case 0: k = 0; break;
        case 1: k = 1; break;
        case 2: k = 2; break;
        case 3: k = 3; break;
        case 4: k = 4; break;
        case 5: k = 5; break;
        case 6: k = 7; break;
        case 7: k = 8; break;
        case 8: k = 9; break;
        case 9: k = 10; break;
        case 10: k = 11; break;
        case 11: k = 13; break;
        case 12: k = 14; break;
        case 13: k = 15; break;
        case 14: k = 16; break;
        case 15: k = 17; break;
        case 16: k = 18; break;
        case 17: k = 19; break;
        case 18: k = 20; break;
        case 19: k = 21; break;
        case 20: k = 22; break;
        case 21: k = 23; break;
        case 22: k = 24; break;
        case 23: k = 25; break;
        }
        if (D_004DEAB0.flags[k >> 3] & (u8)(1 << (k % 8))) {
            r = func_00223B00(m);
            if (i == D_004E2DC4[0]) {
                func_002281B0(r, (u8 *)m->f80 + m->f80[0x6C / 4]);
            } else {
                func_002281B0(r, (u8 *)m->f80 + m->f80[0x68 / 4]);
            }
            r->fAC = i + 1002;
            r->fA4 = 5;
            r->fA0 |= 1;
            func_00223540(r, (u8 *)m->f80 + m->f80[(u32)i + 2]);    /* (u32): no i * 4 induction variable */
            m->f84 += 1.0f;
        }
    }
    n = (int)m->f84 - 15;
    if (n > 0) {
        func_002234B0(ids, 24);
        for (i = 0, p = ids; i < 24; i++, p++) {
            r = func_00223AB0(m, *p + 1002);
            if (r && *p != D_004E2DC4[0]) {
                func_00223B50(r);
                n--;
            }
            if (n <= 0) {
                break;
            }
        }
        m->f84 = 15.0f;
    }
}

/* full-screen animated texture (Im.f94 / f9C, a random frame) as a sprite scaled by the
   record's f20 / f30 (512 x 448 at 1.0, max 0xFA0), placed at (f00, f04), alpha 128 * f40 */
//@ func_00228A50 0x228a50
static void func_00228A50(ImAnim *a, Rec *r) {
    ImAnimHdr *h = a->f08;
    u64 *p;
    f32 sx;
    f32 sy;
    int w;
    int ht;
    int x;
    int y;
    int al;
    func_00143F80((T143Anim *)a, ((u32)func_00102090() >> 1) % h->f0C);
    p = func_00105980(func_00107080(a->f10, 0, 0, 0, h->f08, h->f0A), 0);
    sx = (0.0f > r->f20) ? 0.0f : r->f20;
    w = (int)(512.0f * sx);
    sy = (0.0f > r->f30) ? 0.0f : r->f30;
    ht = (int)(448.0f * sy);
    w = (w < 0xFA0) ? w : 0xFA0;
    ht = (ht < 0xFA0) ? ht : 0xFA0;
    x = (int)r->f00 - ((w - 0x200) >> 1);
    y = (int)r->f04 - ((ht - 0x1C0) >> 1);
    al = (int)(128.0f * r->f40);
    p[6] = SCE_GS_SET_XYZ((x << 4) + 0x7000, ((y << 4) - 0xE00) / SPR(int, 0x154) + 0x8000, 0xFFF6);
    p[8] = SCE_GS_SET_XYZ(((w + x) << 4) + 0x7000, (((ht + y) << 4) - 0xE00) / SPR(int, 0x154) + 0x8000, 0xFFF6);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, al, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(((h->f08 - 1) << 4) | 8, ((h->f0A - 1) << 4) | 8);
    PKTDMA(0x30000005, (u32)p);
    PKT32(0x13000000);
    PKT32(0x51000005);
}

/* with Im.f00 & 0x10: draw records 1000 (Im.f94) and 1001 (Im.f9C) and the fades */
//@ func_00228D40 0x228d40
static void func_00228D40(Scr *s) {
    Rec *a = func_00223AB0(s, 1000);
    Rec *b = func_00223AB0(s, 1001);
    if (s->f00 & 0x10) {
        if (rec_draw(s, a)) {
            func_002263B0(9);
            func_00228A50(s->f94, a);
            func_00228530(s->f30, 9);
            func_00228630(s->f30, 9);
        }
        if (rec_draw(s, b)) {
            func_002263B0(9);
            func_00228A50(s->f9C, b);
            if (!rec_out(s, a)) {
                func_00228530(s->f30, 9);
                func_00228630(s->f30, 9);
            }
        }
    }
}

//@ func_00229070 0x229070
void func_00229070(Im *m) {
    int i;
    func_00118BC0(m, sizeof(Im));
    func_00223B90(m, 0x40);
    for (i = 0; i < 16; i++) {
        m->f3C[i] = 0x5AA;
    }
    m->f80 = func_001026A0(1, 0x944, 0, 1, 0, 0, "im_manager.c", 0x529);
    func_00228730(m);
    m->f34 = 16.0f;
}

//@ func_00229120 0x229120
void func_00229120(Mgr *m) {
    m->f94 = func_00102D80(0x40, 0x24);
    m->f98 = func_001026A0(1, 0x942, 0, 0, 0, 0, "im_manager.c", 0x531);
    m->f9C = func_00102D80(0x40, 0x24);
    m->fA0 = func_001026A0(1, 0x943, 0, 0, 0, 0, "im_manager.c", 0x534);
}

//@ func_002291C0 0x2291c0
void func_002291C0(Mgr *m) {
    if (m->f00 & 0x10) {
        func_00144020(m->f94);
        func_00144020(m->f9C);
        m->f00 &= ~0x10;
    }
    func_00102E90(m->f98);
    func_00102E90(m->f94);
    func_00102E90(m->fA0);
    func_00102E90(m->f9C);
}

//@ func_00229230 0x229230
void func_00229230(Mgr *m) {
    func_00223C20(m);
    func_00102E90(m->f80);
}


/* per-frame update: records, then the script; m stays in a0 across the static
   func_00227BD0 (no reload before func_00227CC0) */
//@ func_00229260 0x229260
void func_00229260(Im *m, f32 dt) {
    func_00227BD0(m, dt);
    func_00227CC0(m, dt);
    if (func_00102930(0) && !D_0039C678 && !func_00244110()) {
        func_00244210(m->f7C);
    }
    m->f20 += dt;
    m->f28 += dt;
}

//@ func_002292F0 0x2292f0
void func_002292F0(Mgr *m) {
    if (!(m->f00 & 0x10) && func_00102930(0)) {
        func_00144060(m->f94, m->f98, 0x1D00);
        func_00144060(m->f9C, m->fA0, 0x1D00);
        m->f00 |= 0x10;
    }
    func_00228290(m);
    func_00228140(m);
}

//@ func_00229370 0x229370
void func_00229370(Scr *s) {
    func_00228D40(s);
    func_00226660(s);
}

/* new record: id, two script offsets (func_00223540 data, func_002281B0 data), u16 */
//@ func_002293A0 0x2293a0
void func_002293A0(Scr *s) {
    u16 w;
    int off;
    int id;
    Rec *r;
    u8 *a;
    u8 *b;
    r = func_00223B00(s);
    if (r) {
        func_00223B50(r);
        scr_arg(s, &id);
        scr_arg(s, &off);
        a = s->f04 + off + 4;
        scr_arg(s, &off);
        b = s->f04 + off + 4;
        scr_arg(s, &w);
        func_002281B0(r, b);
        func_00223540(r, a);
        r->fAC = id;
        r->fA4 = w;
        r->fA0 |= 1;
    }
}

//@ func_00229510 0x229510
void func_00229510(Scr *s) {
    u16 bit;
    int id;
    Rec *r;
    scr_arg(s, &id);
    scr_arg(s, &bit);
    r = func_00223AB0(s, id);
    if (r) {
        r->fA0 |= 1 << bit;
    }
}

//@ func_002295C0 0x2295c0
void func_002295C0(Scr *s) {
    u16 bit;
    int id;
    Rec *r;
    scr_arg(s, &id);
    scr_arg(s, &bit);
    r = func_00223AB0(s, id);
    if (r) {
        if (bit == 0) {
            r->fA0 = 0;
            r->fA0 |= 1;
        } else {
            r->fA0 &= ~(1 << bit);
        }
    }
}

//@ func_00229690 0x229690
void func_00229690(Scr *s) {
    f32 x;
    f32 y;
    int id;
    Rec *r;
    scr_arg(s, &id);
    scr_arg(s, &x);
    scr_arg(s, &y);
    r = func_00223AB0(s, id);
    if (r) {
        f32 b = y;      /* the copies give the original's load order (y first) */
        f32 a = x;
        r->f00 = a;
        r->f04 = b;
    }
}

//@ func_00229770 0x229770
void func_00229770(Im *s) {
    u16 v;
    scr_arg(s, &v);
    if (s->f00 & 4) {
        if (s->f7C == v) {
            s->f7C = s->f3C[s->f38++];
            if (!func_00244260(v)) {
                s->f7C = 0x5AA;
            }
        }
    } else {
        s->f3C[s->f38++] = v;
    }
}

//@ func_00229830 0x229830
void func_00229830(Scr *s) {
    int i;
    for (i = 0; i < s->f08[6]; i++) {
        int id;
        Rec *r;
        scr_arg(s, &id);
        r = func_00223AB0(s, id);
        if (r) {
            func_00223B50(r);
        }
    }
}

/* (id, script offset, u16) triples: func_00229E60 for each */
//@ func_002298E0 0x2298e0
void func_002298E0(Scr *s) {
    int i;
    for (i = 0; i < s->f08[6] / 3; i++) {
        u16 w;
        int id;
        int off;
        Rec *r;
        scr_arg(s, &id);
        scr_arg(s, &off);
        scr_arg(s, &w);
        r = func_00223AB0(s, id);
        if (r) {
            func_002281B0(r, s->f04 + off + 4);
            r->fA4 = w;
        }
    }
}

//@ func_00229A40 0x229a40
void func_00229A40(Scr *s) {
    if (s->f0C) {
        s->f04 = s->f0C;
        s->f08 = s->f10;
        s->f20 = s->f24;
        s->f24 = 0.0f;
        s->f0C = 0;
        s->f10 = 0;
    }
}

//@ func_00229A80 0x229a80
void func_00229A80(Scr *s) {
    u8 *a = s->f18++;
    u8 *b = s->f1C++;
    s->f14 = func_001DE8F0(&s->f30, s->f14, *a, *b);
}

/* new record (no null check): id, fB0 value, two script offsets (func_002281B0 data,
   func_00223540 data), u16; flags 1 | 0x100 */
//@ func_00229AD0 0x229ad0
void func_00229AD0(Scr *s) {
    u16 w;
    int off;
    int id;
    int v;
    Rec *r;
    u8 *a;
    u8 *b;
    scr_arg(s, &id);
    scr_arg(s, &v);
    r = func_00223B00(s);
    func_00223B50(r);
    scr_arg(s, &off);
    a = s->f04 + off + 4;
    scr_arg(s, &off);
    b = s->f04 + off + 4;
    scr_arg(s, &w);
    func_002281B0(r, a);
    func_00223540(r, b);
    r->fAC = id;
    r->fA4 = w;
    r->fA0 |= 1;
    r->fB0 = v;
    r->fA0 |= 0x100;
}

//@ func_00229C80 0x229c80
void func_00229C80(Scr *s) {
    int id;
    int v;
    Rec *r;
    scr_arg(s, &id);
    scr_arg(s, &v);
    r = func_00223AB0(s, id);
    if (r) {
        r->fB0 = v;
        r->fA0 |= 0x200;
    }
}

/* create records from a table at script offset off: word 0 = count, then offsets of the
   entries; ids base, base + 1, ... */
//@ func_00229D30 0x229d30
void func_00229D30(Scr *s) {
    int off;
    int base;
    u32 *p;
    u32 i;
    Rec *r;
    scr_arg(s, &off);
    scr_arg(s, &base);
    p = (u32 *)(s->f04 + off + 4);
    for (i = 0; i < p[0]; i++) {
        r = func_00223B00(s);
        if (!r) {
            return;
        }
        func_00223540(r, (u8 *)p + p[i + 1]);
        r->f60 = 99999.0f;
        r->fAC = base + i;
        r->fA4 = 3;
        r->fA0 |= 1;
    }
}

//@ func_00229E60 0x229e60
void func_00229E60(Scr *s) {
    u16 w;
    int id;
    int off;
    Rec *r;
    scr_arg(s, &id);
    r = func_00223AB0(s, id);
    if (r) {
        scr_arg(s, &off);
        func_002281B0(r, s->f04 + off + 4);
        scr_arg(s, &w);
        r->fA4 = w;
    }
}

//@ func_00229F50 0x229f50
void func_00229F50(Scr *s) {
    int i;
    for (i = 0; i < s->f08[6]; i++) {
        int id;
        Rec *r;
        scr_arg(s, &id);
        r = func_00223AB0(s, id);
        if (r) {
            r->f60 = 0.0f;
        }
    }
}

//@ func_00229FF0 0x229ff0
void func_00229FF0(Scr *s) {
    int i;
    for (i = 0; i < s->f08[6]; i++) {
        int id;
        Rec *r;
        scr_arg(s, &id);
        r = func_00223AB0(s, id);
        if (r) {
            r->fA8 = r->f68;
        }
    }
}

//@ func_0022A090 0x22a090
void func_0022A090(Scr *s) {
    int off;
    u8 *a = s->f18++;
    u8 *b = s->f1C++;
    s->f14 = func_001DE8F0(&off, s->f14, *a, *b);
    s->f0C = s->f04;
    s->f10 = s->f08;
    func_0022A980(s, s->f04 + off + 4);
    s->f24 = s->f20;
    s->f20 = 0.0f;
    s->f00 |= 2;
}

//@ func_0022A120 0x22a120
void func_0022A120(Scr *s) {
    f32 n;
    int i;
    f32 step;
    f32 x;
    scr_arg(s, &n);
    step = n / (s->f84 - 1.0f);
    x = 0.0f;
    for (i = 0; i < 24; i++) {
        Rec *r = func_00223AB0(s, i + 1002);
        if (r) {
            if (i == D_004E2DC4[0]) {
                r->f00 = 512.0f + n;
            } else {
                r->f00 = 0.0f + 512.0f + step * x;
                x += 1.0f;
            }
            r->f60 = 0.0f;
        }
    }
}

//@ func_0022A210 0x22a210
void func_0022A210(Scr *s) {
    f32 v;
    int id;
    Rec *r;
    scr_arg(s, &id);
    scr_arg(s, &v);
    r = func_00223AB0(s, id);
    if (r) {
        r->f40 = v;
    }
}

//@ func_0022A2B0 0x22a2b0
void func_0022A2B0(Scr *s) {
    s->f00 |= 8;
}

//@ func_0022A2C0 0x22a2c0
void func_0022A2C0(Scr *s) {
    s->f0C = s->f04;
    s->f10 = s->f08;
    func_0022A980(s, (u8 *)s->f80 + s->f80[1]);
    s->f24 = s->f20;
    s->f20 = 0.0f;
    s->f00 |= 2;
}

//@ func_0022A320 0x22a320
void func_0022A320(Scr *s) {
    u8 *a = s->f18++;
    u8 *b = s->f1C++;
    s->f14 = func_001DE8F0(&s->f20, s->f14, *a, *b);
}

//@ func_0022A370 0x22a370
void func_0022A370(Scr *s) {
    u16 v;
    u8 *a = s->f18++;
    u8 *b = s->f1C++;
    s->f14 = func_001DE8F0(&v, s->f14, *a, *b);
    func_0017C170(D_0039C0F0[v]);
}

//@ func_0022A3E0 0x22a3e0
void func_0022A3E0(Scr *s) {
    u8 *a = s->f18++;
    u8 *b = s->f1C++;
    s->f14 = func_001DE8F0(&s->f34, s->f14, *a, *b);
}

//@ func_0022A430 0x22a430
void func_0022A430(Scr *s) {
    int id;
    Rec *r;
    scr_arg(s, &id);
    r = func_00223AB0(s, id);
    if (r) {
        scr_arg(s, &r->fBC);
        scr_arg(s, &r->fC0);
        scr_arg(s, &r->fC4);
    }
}

/* set draw rectangle k (0..2): x, y, w, h (stored as x1 = x + w, y1 = y + h), 4 fades */
//@ func_0022A530 0x22a530
void func_0022A530(Scr *s) {
    u16 k;
    f32 *b;
    scr_arg(s, &k);
    if (k == 0) {
        b = s->fA4;
    } else if (k == 1) {
        b = s->fC4;
    } else {
        b = s->fE4;
    }
    scr_arg(s, &b[0]);
    scr_arg(s, &b[1]);
    scr_arg(s, &b[2]);
    scr_arg(s, &b[3]);
    b[2] += b[0];
    b[3] += b[1];
    scr_arg(s, &b[4]);
    scr_arg(s, &b[5]);
    scr_arg(s, &b[6]);
    scr_arg(s, &b[7]);
}

//@ func_0022A760 0x22a760
void func_0022A760(Scr *s) {
    u16 v;
    u8 *a = s->f18++;
    u8 *b = s->f1C++;
    s->f14 = func_001DE8F0(&v, s->f14, *a, *b);
    func_00244890(D_0039C0F8[v], 0, 0x2CDC, 0x2CDC, 0x1000);
}

//@ func_0022A7E0 0x22a7e0
void func_0022A7E0(Scr *s) {
    int op = s->f08[5];
    if (op < 27 && D_00369F60[op]) {
        D_00369F60[op](s);
    }
}

//@ func_0022A830 0x22a830
static void func_0022A830(Scr *s) {
    int op = s->f08[4];
    if (op < 1 && D_0039C100[op]) {
        D_0039C100[op](s);
    }
}

/* a command with both opcodes 0 waits (until f20 reaches the time of func_001DE990);
   the opcode is passed separately (gives the original's a0 = command, a1 = opcode) */
static inline int scr_wait(int op, u8 *c) {
    int r = op == 0;
    if (r) {
        r = c[5] == 0;
    }
    return r;
}

/* make p the current command (func_0022A980 without the script start) */
static inline void scr_go(Scr *s, u8 *p) {
    u8 *q;
    s->f08 = p;
    q = p + p[6];
    s->f14 = p + q[7] + 7;
    s->f18 = s->f08 + 7;
    s->f1C = s->f08 + s->f08[6] + 8;
}

//@ func_0022A880 0x22a880
void func_0022A880(Scr *s) {
    while (s->f08[4] != 0xFF) {
        if (scr_wait(s->f08[4], s->f08)) {
            if (s->f20 < func_001DE990(s->f08)) {
                return;
            }
        }
        func_0022A830(s);
        if (s->f00 & 2) {
            s->f00 &= ~2;
        } else {
            scr_go(s, s->f04 + *(u32 *)s->f08);
        }
    }
}

//@ func_0022A980 0x22a980
void func_0022A980(Scr *s, u8 *p) {
    u8 *q;
    s->f04 = p;
    s->f08 = p;
    q = p + p[6];
    s->f14 = p + q[7] + 7;
    s->f18 = s->f08 + 7;
    s->f1C = s->f08 + s->f08[6] + 8;
}

//@ func_0022A9D0 0x22a9d0
void func_0022A9D0(Scr *s) {
    while (s->f08[4] != 0xFF) {
        int op;
        if (scr_wait(s->f08[4], s->f08)) {
            s->f20 = func_001DE990(s->f08);
        }
        op = s->f08[5];
        if (op == 5 || op == 20 || op == 16 || op == 11) {
            func_0022A830(s);
        }
        scr_go(s, s->f04 + *(u32 *)s->f08);
    }
    s->f00 |= 4;
    s->f20 = 0.0f;
}

//@ func_0022AAF0 0x22aaf0
void func_0022AAF0(void) {
    int i;
    for (i = 0; i < 2; i++) {
        func_00244840(D_0039C0F8[i], 0);
    }
}
