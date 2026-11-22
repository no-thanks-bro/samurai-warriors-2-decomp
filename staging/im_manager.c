/* im_manager.c -- 0x223470-0x22AB40 (81 functions, 0x76D0 bytes), staging copy (batch 11).
   Harness only: tools/dk.sh python3 tools/mwcc_try.py staging/im_manager.c --data
   The unit is still an asm unit in the build; functions here are in address order, the
   ones not done yet are simply absent. A manager of 0xC8-byte records (Rec, table at
   Mgr.f88, count Mgr.f8C) driven by small byte-code scripts (Scr: f08 = current command,
   f18/f1C = argument byte streams, command tables D_00369F60 / D_0039C100).
   See docs/notes/batch11.md. */

#include "common.h"
#include "types.h"
#include "linkdata.h"
#include "tu_0017BFE0.h"
#include "SeManager.h"
#include "vu0.h"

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
    u8 pad90[0xA0 - 0x90];
    u32 fA0;            /* 0xA0 flags, bit 0 = used, bit 1 */
    int fA4;            /* 0xA4 */
    f32 fA8;            /* 0xA8 */
    int fAC;            /* 0xAC id (-1 = none) */
    int fB0;            /* 0xB0 (-1) */
    u8 padB4[0xBC - 0xB4];
    int fBC;            /* 0xBC 0x80 */
    int fC0;            /* 0xC0 0x80 */
    int fC4;            /* 0xC4 0x80 */
} Rec; /* 0xC8 */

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
    void *f90;          /* 0x90 buffer */
    void *f94;          /* 0x94 */
    void *f98;          /* 0x98 */
    void *f9C;          /* 0x9C */
    void *fA0;          /* 0xA0 */
    u8 padA4[0x104 - 0xA4];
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
void func_00228310(int a, int b, int c, int d, int e, int k);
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

/* read one argument of the current command into dst (streams f18 / f1C, values f14) */
static inline void scr_arg(Scr *s, void *dst) {
    u8 *a = s->f18++;
    u8 *b = s->f1C++;
    s->f14 = func_001DE8F0(dst, s->f14, *a, *b);
}

//@ func_00223470 0x223470
u32 func_00223470(u16 n) {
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

void func_00227CC0(Im *m, f32 dt);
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
