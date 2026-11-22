/* im_manager.c -- 0x223470-0x22AB40 (81 functions, 0x76D0 bytes), staging copy (batches
   11, 12, 14: 71 of 81 match; not done: 0x223760, 0x223EB0, 0x2241A0, 0x224AC0, 0x2254F0,
   0x225BF0, 0x227E80, 0x228730, 0x228A50, 0x228D40).
   Harness only: tools/dk.sh python3 tools/mwcc_try.py staging/im_manager.c --data
   The unit is still an asm unit in the build; functions here are in address order, the
   ones not done yet are simply absent. A manager of 0xC8-byte records (Rec, table at
   Mgr.f88, count Mgr.f8C) driven by small byte-code scripts (Scr: f08 = current command,
   f18/f1C = argument byte streams, command tables D_00369F60 / D_0039C100).
   See docs/notes/batch11.md, batch12.md, batch14.md. */

#include "common.h"
#include "types.h"
#include "linkdata.h"
#include "tu_0017BFE0.h"
#include "SeManager.h"
#include "vu0.h"
#include "macros.h"

#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)

/* 0xC8-byte record of the manager */
typedef struct {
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
    u8 pad78[0x88 - 0x78];
    f32 f88;            /* 0x88 x1 */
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
    u8 padB4[0xB8 - 0xB4];
    u8 *fB8;            /* 0xB8 texture (func_00223540) */
    int fBC;            /* 0xBC 0x80 */
    int fC0;            /* 0xC0 0x80 */
    int fC4;            /* 0xC4 0x80 */
} Rec; /* 0xC8 */

/* draw-order key (Im.f90, sorted by func_00118740) */
typedef struct {
    f32 key;            /* 0x00 -fA4 (draw priority) */
    int idx;            /* 0x04 record index */
    int pad[2];
} ImKey; /* 0x10 */

/* the manager object: a byte-code script state (0x00-0x34) and a record table (0x88) */
typedef struct {
    u32 f00;            /* 0x00 flags (2, 8, 0x10) */
    u8 *f04;            /* 0x04 script start */
    u8 *f08;            /* 0x08 current command: [4] / [5] opcodes, [6] length */
    u8 *f0C;            /* 0x0C saved f04 */
    u8 *f10;            /* 0x10 saved f08 */
    u8 *f14;            /* 0x14 value stream */
    u8 *f18;            /* 0x18 argument stream a */
    u8 *f1C;            /* 0x1C argument stream b */
    f32 f20;            /* 0x20 */
    f32 f24;            /* 0x24 saved f20 */
    f32 f28;            /* 0x28 */
    f32 f2C;            /* 0x2C 0.5 + 0.5 sin (func_00228290) */
    int f30;            /* 0x30 */
    f32 f34;            /* 0x34 (16.0) */
    int f38;            /* 0x38 number of queued sound ids */
    int f3C[16];        /* 0x3C queued sound ids (0x5AA = none) */
    int f7C;            /* 0x7C current sound id */
    u32 *f80;           /* 0x80 script file: word 1 = offset of the first script */
    f32 f84;            /* 0x84 */
    Rec *f88;           /* 0x88 record table */
    int f8C;            /* 0x8C number of records */
    ImKey *f90;         /* 0x90 draw-order keys, one per record */
    void *f94;          /* 0x94 */
    void *f98;          /* 0x98 */
    void *f9C;          /* 0x9C */
    void *fA0;          /* 0xA0 */
    f32 fA4[8];         /* 0xA4 rectangle + fades (func_002246A0 layout), mode 0x800 */
    f32 fC4[8];         /* 0xC4 mode 0x1000 */
    f32 fE4[8];         /* 0xE4 mode 0x4000 (func_00225480 fills 0..3) */
} Im; /* 0x104 */
typedef Im Mgr;
typedef Im Scr;


extern void (*D_00369F60[])(Scr *s);    /* .data, 27 command handlers (opcode [5]) */
extern void (*D_0039C100[1])(Scr *s);   /* .sdata, handler for opcode [4] == 0 */
extern int D_0039C0F8[2];               /* .sdata, two sound ids */
extern u8 D_0039C0F0[8];                /* .sdata */
extern u64 *D_00597BC0[];             /* .bss, 9 handles */
extern void *D_00597BF0[];            /* .bss, 5 + 4 handles */

extern int func_00102090(void);
u8 *func_001DE8F0(void *dst, u8 *p, int a, int b);
void func_00228D40(Scr *s);
void func_00226660(Scr *s);
void func_00223EB0(void *a, Rec *r);
void func_00227E80(Mgr *m, Rec *r);
void func_00144020(void *p);

u64 *func_00105C70(u64 h, int a);     /* SceneLoading.c: GS packet for a texture handle */
void func_0022A980(Scr *s, u8 *p);
void func_00105DD0(u64 *h);
void func_00105D10(u64 *h, int k);
void *func_00105730(void);
void *func_00105F20(void);
void func_00144060(void *a, void *b, int n);
void func_00228140(Mgr *m);
f32 func_001DE990(void);
void func_00228310(int z, u32 r, u32 g, u32 b, u32 a, int k);
void func_002281B0(Rec *r, void *src);
void func_00105890(void *h);
void func_001057D0(void *h, int k);
void func_00106080(void *h);
void func_00105FC0(void *h, int k);
u64 *func_00105270(void);
void func_001053D0(u64 *p, int k);
void func_00228730(Im *m);
int func_00244260(int id);             /* SeManager.c (asm) */
void func_00223B90(Mgr *m, int n);
void func_00223540(Rec *r, u8 *src);
u64 func_00104F90(void *tim, int vram, int cbp, int a);     /* SceneLoading.c */
u64 *func_001051D0(void);                                   /* SceneLoading.c */
void func_00105310(u64 *p, int a);                          /* SceneLoading.c */
void func_00224AC0(Im *m, Rec *r, u64 **t, f32 *b);
void func_00225BF0(Im *m, Rec *r, void **t, f32 x);
void func_002241A0(Im *m, Rec *r, u64 *h);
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
void func_002234B0(int *a, int n) {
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
void func_00223540(Rec *r, u8 *src) {
    TexInfo *t = func_001072C0(src);
    r->fB8 = src;
    r->f90 = 1.0f / (u32)t->w;
    r->f94 = 1.0f / (u32)t->h;
    r->f98 = (f32)(t->w - 1) / func_00223470(t->w);
    r->f9C = (f32)(t->h - 1) / func_00223470(t->h);
}

//@ func_002236C0 0x2236c0
void func_002236C0(f32 *x, f32 *y, f32 cx, f32 cy, f32 a) {
    f32 dx = *x - cx;
    f32 dy = *y - cy;
    *x = dx * vu0Micro10(a) + dy * vu0Micro00(a);
    *y = dy * vu0Micro10(a) - dx * vu0Micro00(a);
    *x += cx;
    *y += cy;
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
Rec *func_00223B00(Mgr *m) {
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
void func_00223B50(Rec *r) {
    func_00118BC0(r, sizeof(Rec));
    r->f60 = -1.0f;
    r->fAC = -1;
    r->fB0 = -1;
}

//@ func_00223B90 0x223b90
void func_00223B90(Mgr *m, int n) {
    int i;
    m->f88 = func_00102D00(n * sizeof(Rec));
    m->f90 = func_00102D00(n * 16);
    m->f8C = n;
    for (i = 0; i < m->f8C; i++) {
        func_00223B50(&m->f88[i]);
    }
}

//@ func_00223C20 0x223c20
void func_00223C20(Mgr *m) {
    func_00102E90(m->f88);
    func_00102E90(m->f90);
    m->f88 = 0;
    m->f8C = 0;
}

//@ func_00223C60 0x223c60
u64 **func_00223C60(u64 h) {
    int i;
    for (i = 0; i < 9; i++) {
        D_00597BC0[i] = func_00105C70(h, 0);
    }
    return D_00597BC0;
}

//@ func_00223CD0 0x223cd0
void func_00223CD0(u64 **t, int k) {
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
void **func_00223D50(void) {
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
void func_00223DE0(void **t, int k) {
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

/* alpha (0..128) of point (x, y) in rectangle b[0..3] with fade widths b[6] left, b[4]
   top, b[7] right, b[5] bottom; 0 outside */
//@ func_002246A0 0x2246a0
f32 func_002246A0(f32 *b, f32 x, f32 y) {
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
void func_00224840(f32 *b, f32 *xs, f32 *ys, f32 x0, f32 y0, f32 x1, f32 y1) {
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

//@ func_00225480 0x225480
void func_00225480(void *a, f32 *out, Rec *r) {
    func_00223EB0(a, r);
    out[0] = r->f70 + 1.0f;
    out[1] = r->f74 + 1.0f;
    out[2] = r->f88 - 1.0f;
    out[3] = r->f8C - 1.0f;
}

//@ func_002263B0 0x2263b0
void func_002263B0(int k) {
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
void func_00226480(Im *m, Rec *r) {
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
void func_00226660(Im *m) {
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

/* |x| by clearing the sign bit in $t2 (fixed $t1 / $t2: an asm helper; the same five
   instructions appear in 4 other functions, e.g. DistantView 0x23B120) */
static inline f32 fabs_bits(f32 x) {
    f32 r;
    __asm__ __volatile__(".set noreorder
"
        "mfc1 $t2, %1
"
        "lui $t1, 0x7FFF
"
        "ori $t1, $t1, 0xFFFF
"
        "and $t2, $t2, $t1
"
        "mtc1 $t2, %0
"
        ".set reorder
" : "=f"(r) : "f"(x) : "t1", "t2");
    return r;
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
void func_00227CC0(Im *m, f32 dt) {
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

//@ func_00228140 0x228140
void func_00228140(Mgr *m) {
    int i;
    for (i = 0; i < m->f8C; i++) {
        func_00227E80(m, &m->f88[i]);
    }
}

//@ func_002281B0 0x2281b0
void func_002281B0(Rec *r, void *src) {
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
void func_00228290(Im *o) {
    int k = (u32)(func_00102090() * 4) % 314;
    f32 a = 0.01f * k;
    o->f2C = 0.5f + 0.5f * vu0Micro00(a);
}

/* full-screen sprite (4 vertices x 0x7000..0x9000, y +-0xE00 / SPR 0x154 around 0x8000)
   at depth 0xFFFE - z with colour (r, g, b, a) */
//@ func_00228310 0x228310
void func_00228310(int z, u32 r, u32 g, u32 b, u32 a, int k) {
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
void func_00228530(int a, int k) {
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
void func_00228630(int a, int k) {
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

int func_00244110(void);                /* SeManager.c */
extern int D_0039C678;                  /* SeManager.c */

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
void func_0022A830(Scr *s) {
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
            if (s->f20 < func_001DE990()) {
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
            s->f20 = func_001DE990();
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
