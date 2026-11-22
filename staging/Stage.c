/* Stage.c -- 0x191570-0x1961E0 (72 functions, 0x4C70 bytes), staging copy (batch 11).
   Harness only: tools/dk.sh python3 tools/mwcc_try.py staging/Stage.c --data
   The unit is still an asm unit in the build; functions here are in address order, the
   ones not done yet are simply absent. Stage / field grid code: the scratchpad holds the
   stage work area (SPR 0x7E0..0x8A0, 0xB54..0xBA0); see docs/notes/batch11.md. */

#include "common.h"
#include "types.h"
#include "linkdata.h"
#include "vu0.h"
#include "macros.h"

#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { f32 m[4][4]; } __attribute__((aligned(16))) Mat;

static inline f32 fabsf_ee(f32 x) {
    f32 r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* vertex/cell of the stage grid (SPR 0x7F0 array, (w+1) x (h+1), w/h = SPR 0x840/0x841) */
typedef struct {
    void *f00;          /* 0x00 */
    s16 f04;            /* 0x04 height */
    u8 f06;             /* 0x06 low 7 bits */
    u8 pad07[4];
    u8 f0B;             /* 0x0B flags */
    u8 f0C;             /* 0x0C low 7 bits */
    u8 b0D_0 : 2;       /* 0x0D */
    u8 b0D_2 : 3;       /* 0x0D bits 2-4 */
    u8 b0D_5 : 3;
    u8 b0E_0 : 3;       /* 0x0E bits 0-2 */
    u8 b0E_3 : 2;
    u8 b0E_5 : 1;       /* 0x0E bit 5 */
    u8 b0E_6 : 1;       /* 0x0E bit 6 */
    u8 b0E_7 : 1;
    u8 pad0F[4];
    u8 f13;             /* 0x13 flags */
} Cell; /* 0x14 */

/* block record (SPR 0x7F4 + 4*i arrays of 50 x 50) */
typedef struct {
    void *f00;          /* 0x00 */
    u8 pad04[2];
    u8 f06;             /* 0x06 low 7 bits */
    u8 b07_0 : 2;       /* 0x07 bits 0-1: used (bit 0: ...) */
    u8 b07_2 : 3;       /* 0x07 bits 2-4 */
    u8 b07_5 : 3;
    u8 pad08[3];
    u8 f0B;             /* 0x0B flags */
} Blk; /* 0x0C */

/* current camera (D_0039C4C0, types.h void *) */
typedef struct {
    u8 pad000[0x100];
    Mat m100;           /* 0x100 view matrix */
    u8 pad140[0x80];
    Vec v1C0;           /* 0x1C0 position (y = 0x1C4) */
    u8 pad1D0[0x10];
    Vec v1E0;           /* 0x1E0 */
    u8 pad1F0[8];
    f32 f1F8;           /* 0x1F8 */
    f32 f1FC;
    f32 f200;           /* 0x200 */
} Cam;

/* stage words in the game state (D_004E2DDC = D_004DEAB0 + 0x432C) */
typedef struct {
    u8 pad[0x432C];
    int ddc[5];         /* 0x432C */
} Gs432C;

typedef struct { u8 data[0x1E90]; } Rec1E90;
extern Rec1E90 D_004CAE20[2][5];
extern u32 *D_0039C4EC;
extern int D_0039C4A8;
extern int D_004E2F7C[];
extern f32 D_0039BF7C;

/* defined further down in this file */
Blk *func_00194830(int i, int x, int z);
Cell *func_00194800(int x, int z);
int func_00194690(int x, int z);
void *func_00194940(int x, int z);
int func_00193770(void);

void func_00191550(int x);
void func_00197690(void);
int func_003525B0(int);
void func_00197790(int);
void func_0024F1C0(void);
void func_001FCA60(void);
void func_00197620(void);
void func_00205930(void);
void func_00197980(void);
void func_001FC4D0(void);
void func_00209DE0(void);
void func_00209910(int);
void func_00209000(void);
void func_0020A010(void);
void func_00209B20(void);
void func_002096E0(void);
void *func_002210F0(int a, int i);
f32 func_00208D40(int mode, u8 *a);
void func_00193370(int mode, u8 *a);
void func_00197210(int mode, f32 f);
void func_00195D40(int mode, u8 *a);
void func_00197070(int k);
void func_001FC720(void *t);
void func_00353CC0(void);
void func_00196A90(void);
void func_00194330(void);
void func_002BB8B0(int *p);
void func_00209C60(void);
void func_0020A0A0(void);
void func_00196250(void *p);
void func_00196450(void);
void func_001979D0(int a);
void func_00196EE0(void);
void func_002BB4A0(void);
void func_00194DE0(void);
int func_002090C0(int k, int r);
int func_002093D0(int k, int r);
int func_001948E0(void);
void func_001FC840(void);
int func_00196AA0(void *p);
void func_00196C20(u32 a, u32 b, u32 c);
void func_00197A10(int a);
void func_00193E10(void);
void func_00194080(int n);
void func_00196140(void);
void func_001961D0(void);
void func_00193D20(void);
void func_001941E0(void);
void func_00193CF0(void);
u8 func_00191880(int k, int m, u8 *pt);
u8 func_00191B40(int k, int m, u8 *pt);
u8 func_001920F0(int k, int m, u8 *pt);
u8 func_001927F0(int k, int m, u8 *pt);
u8 func_00192CE0(int k, int m, u8 *pt);
void func_002BA650(void);
void func_00250690(void);

/* PARKED func_00191570 (0x191570, 0x50): 70.6% (7 bad, orig 17 comp 17), best form below.
   Residual: the return value's constant 0x70000B90 - the original materialises it with
   "lui at / ori at / addu v0,a0,at" scheduled early (not CSE'd with the stores' lui 0x7000);
   ours re-uses the lui of the last store (lui v0 / ori v0,v1,0xB90) after it. Tried 20 forms
   (C4 struct, u8[4] rows, SPR struct, pointer local, int/u32 index, int return). Batch 12:
   int parameters (the caller 0x195D40 passes unmasked ints; same 70.6%), 11 more return /
   index forms (pointer + int folds the constant into the stores: 29%). Leaf - the
   static-callee / pass-through checks do not apply. */
#if 0
u8 *func_00191570(int i, int a, int b, int c, int d) {
    ((u8 *)0x70000B90)[i * 4] = a;
    ((u8 *)0x70000B91)[i * 4] = b;
    ((u8 *)0x70000B92)[i * 4] = c;
    ((u8 *)0x70000B93)[i * 4] = d;
    return (u8 *)(i * 4 + 0x70000B90);
}
#endif

//@ func_001915C0 0x1915c0
Rec1E90 *func_001915C0(int i) {
    return &D_004CAE20[SPR(int, 0x88C)][i];
}

//@ func_001915F0 0x1915f0
int func_001915F0(u8 *bits, int x, int z) {
    int n = x + z * 250;
    u8 *p = bits + (n >> 3);
    return !(*p & (u8)(1 << (n & 7)));
}

//@ func_00191640 0x191640
static int func_00191640(u8 *r, u8 *p) {
    int res = 0;
    int b = 0;
    int a = 0;
    if (p[0] < r[2] && r[3] > p[1]) {
        a = 1;
    }
    if (a && p[0] >= r[0]) {
        b = 1;
    }
    if (b && p[1] >= r[1]) {
        res = 1;
    }
    return res;
}

//@ func_001916C0 0x1916c0
static void func_001916C0(u8 *bits, u8 *r) {
    int x, z;
    for (z = r[1]; z < r[3]; z++) {
        for (x = r[0]; x < r[2]; x++) {
            int n = x + z * 250;
            u8 *p = bits + (n >> 3);
            *p |= (u8)(1 << (n & 7));
        }
    }
}

//@ func_00191760 0x191760
static void func_00191760(u8 *bits, u8 *r) {
    int x, z;
    for (z = r[1]; z < r[3]; z++) {
        for (x = r[0]; x < r[2]; x++) {
            int n = x + z * 250;
            u8 *p = bits + (n >> 3);
            *p &= (u8)~(1 << (n & 7));
        }
    }
}

//@ func_00191800 0x191800
static int func_00191800(u8 *bits, u8 *r1, u8 *r2, u8 *pt) {
    if (func_00191640(r1, pt)) {
        func_001916C0(bits, r2);
        return 1;
    }
    if (func_00191640(r2, pt)) {
        func_001916C0(bits, r1);
        return 1;
    }
    return 0;
}

static inline void rect4(u8 *p, int x0, int z0, int x1, int z1) {
    p[0] = x0;
    p[1] = z0;
    p[2] = x1;
    p[3] = z1;
}

/* region rectangles {x0, z0, x1, z1} (stage 1); 5 bytes each so they come out 8 apart */
//@ func_00191880 0x191880
u8 func_00191880(int k, int m, u8 *pt) {
    static const u8 D_003775E8[5] = { 0x50, 0x78, 0x55, 0x82 };
    static const u8 D_003775F0[5] = { 0x5F, 0x78, 0x64, 0x82 };
    static const u8 D_003775F8[5] = { 0x50, 0x78, 0x64, 0x7B };
    u8 r = 0;
    u8 a[4];
    u8 b[4];
    Rec1E90 *t;
    Rec1E90 *t0;
    if (m <= 0) {
        r |= 0x40;
        rect4(a, 0x4B, 0x6E, 0x6E, 0x8C);
        rect4(b, 0x50, 0x5B, 0x6E, 0x6E);
        if (!func_00191640(a, pt) && !func_00191640(b, pt)) {
            r |= 0x80;
        } else {
            rect4(a, 0x6E, 0x6E, 0x78, 0x78);
            if (func_00191640(a, pt)) {
                r |= 0x80;
            }
        }
        t0 = D_004CAE20[k];
        rect4(a, 0x41, 0x64, 0x5A, 0x81);
        rect4(b, 0x5A, 0x6E, 0x73, 0x81);
        func_00191800(t0->data, a, b, pt);
        rect4(a, 0x46, 0x5A, 0x50, 0x6E);
        rect4(b, 0x50, 0x5A, 0x5A, 0x6E);
        func_00191800(t0->data, a, b, pt);
        t = t0 + 1;
        if (func_00191640((u8 *)D_003775E8, pt)) {
            r |= 2;
            func_00191760(t->data, (u8 *)D_003775E8);
            func_00191760(t->data, (u8 *)D_003775F8);
        } else if (func_00191640((u8 *)D_003775F0, pt)) {
            r |= 2;
            func_00191760(t->data, (u8 *)D_003775F0);
            func_00191760(t->data, (u8 *)D_003775F8);
        }
    } else {
        t = D_004CAE20[k];
        if (func_00191640((u8 *)D_003775F8, pt)) {
            r |= 1;
            func_00191760(t->data, (u8 *)D_003775E8);
            func_00191760(t->data, (u8 *)D_003775F0);
        } else if (func_00191640((u8 *)D_003775E8, pt)) {
            r |= 1;
            func_00191760(t->data, (u8 *)D_003775E8);
        } else if (func_00191640((u8 *)D_003775F0, pt)) {
            r |= 1;
            func_00191760(t->data, (u8 *)D_003775F0);
        }
    }
    return r;
}

/* region rectangles (stage 2) */
//@ func_00191B40 0x191b40
u8 func_00191B40(int k, int m, u8 *pt) {
    static const u8 D_00377600[5] = { 0x46, 0x46, 0x50, 0x5A };
    static const u8 D_00377608[5] = { 0x3C, 0x46, 0x50, 0x5A };
    static const u8 D_00377610[5] = { 0x3C, 0x32, 0x50, 0x3C };
    static const u8 D_00377618[5] = { 0x3C, 0x46, 0x46, 0x4C };
    static const u8 D_00377620[5] = { 0x3C, 0x46, 0x50, 0x50 };
    static const u8 D_00377628[5] = { 0x3C, 0x32, 0x45, 0x37 };
    static const u8 D_00377630[5] = { 0x3C, 0x32, 0x50, 0x3C };
    static const u8 D_00377638[5] = { 0x3C, 0x50, 0x46, 0x5A };
    static const u8 D_00377640[5] = { 0x3C, 0x46, 0x50, 0x5A };
    static const u8 D_00377648[5] = { 0x46, 0x3C, 0x50, 0x46 };
    static const u8 D_00377650[5] = { 0x46, 0x32, 0x50, 0x50 };
    static const u8 D_00377658[5] = { 0x32, 0x3C, 0x64, 0x46 };
    u8 r = 0;
    u8 a[4];
    u8 b[4];
    Rec1E90 *t;
    Rec1E90 *t0;
    if (m <= 0) {
        if (m == -1) {
            r |= 0xC0;
        } else {
            r |= 0x40;
            if (func_00191640((u8 *)D_00377600, pt)) {
                r |= 0x80;
            } else if (func_00191640((u8 *)D_00377610, pt)) {
                if (!func_00191640((u8 *)D_00377628, pt)) {
                    r |= 0x80;
                }
            } else if (func_00191640((u8 *)D_00377658, pt)) {
                r |= 0x80;
            }
        }
        t0 = D_004CAE20[k];
        func_00191800(t0->data, (u8 *)D_00377608, (u8 *)D_00377610, pt);
        rect4(a, 0x3C, 0x5A, 0x50, 0x73);
        func_00191800(t0->data, (u8 *)D_00377608, a, pt);
        rect4(a, 0x3C, 0x3C, 0x50, 0x46);
        func_00191800(t0->data, (u8 *)D_00377608, a, pt);
        rect4(a, 0x50, 0x2D, 0x69, 0x73);
        func_00191800(t0->data, (u8 *)D_00377608, a, pt);
        rect4(a, 0x23, 0x19, 0x3C, 0x3C);
        func_00191800(t0->data, (u8 *)D_00377610, a, pt);
        rect4(a, 0x3C, 0x19, 0x50, 0x31);
        func_00191800(t0->data, (u8 *)D_00377610, a, pt);
        rect4(a, 0x46, 0x3C, 0x5A, 0x46);
        if (func_00191640((u8 *)D_00377628, pt)) {
            func_001916C0(t0->data, a);
        }
        rect4(b, 0x3D, 0x37, 0x42, 0x3C);
        t = t0 + 1;
        if (func_00191640((u8 *)D_00377618, pt)) {
            r |= 2;
            func_00191760(t->data, (u8 *)D_00377618);
            func_00191760(t->data, (u8 *)D_00377620);
        } else if (func_00191640((u8 *)D_00377628, pt)) {
            r |= 2;
            func_00191760(t->data, (u8 *)D_00377628);
            func_00191760(t->data, (u8 *)D_00377630);
        } else if (func_00191640((u8 *)D_00377658, pt) || func_00191640(b, pt)) {
            r |= 2;
            func_00191760(t->data, (u8 *)D_00377648);
            rect4(a, 0x4A, 0x3B, 0x4B, 0x3C);
            func_00191760(t->data, a);
            rect4(a, 0x4D, 0x46, 0x59, 0x47);
            func_00191760(t->data, a);
        } else {
            rect4(b, 0x1E, 0x32, 0x3C, 0x50);
            rect4(a, 0x50, 0x28, 0x78, 0x5A);
            if (func_00191640(b, pt)) {
                r |= 2;
                func_00191760(t->data, (u8 *)D_00377648);
            } else if (func_00191640(a, pt)) {
                r |= 2;
                func_00191760(t->data, (u8 *)D_00377648);
            }
        }
    } else if (m == 1) {
        t = D_004CAE20[k];
        if (func_00191640((u8 *)D_00377650, pt)) {
            r |= 0x41;
            func_00191760(t->data, (u8 *)D_00377658);
            rect4(a, 0x32, 0x32, 0x3C, 0x50);
            func_00191760(t->data, a);
            rect4(a, 0x50, 0x28, 0x64, 0x5A);
            func_00191760(t->data, a);
        }
        if (func_00191640((u8 *)D_00377620, pt)) {
            r |= 1;
            func_00191760(t->data, (u8 *)D_00377618);
        } else if (func_00191640((u8 *)D_00377630, pt)) {
            r |= 1;
            func_00191760(t->data, (u8 *)D_00377628);
        }
        if (func_00191640((u8 *)D_00377638, pt)) {
            r |= 4;
            func_00191760(t[2].data, (u8 *)D_00377640);
        }
    } else {
        t = D_004CAE20[k] + 1;
        if (func_00191640((u8 *)D_00377640, pt)) {
            r |= 2;
            func_00191760(t->data, (u8 *)D_00377638);
        }
    }
    return r;
}

/* region rectangles (stage 3) */
//@ func_001920F0 0x1920f0
u8 func_001920F0(int k, int m, u8 *pt) {
    static const u8 D_00377660[5] = { 0x51, 0x5B, 0x59, 0x63 };
    static const u8 D_00377668[5] = { 0x51, 0x65, 0x59, 0x6D };
    static const u8 D_00377670[5] = { 0x5B, 0x5B, 0x63, 0x63 };
    static const u8 D_00377678[5] = { 0x59, 0x64, 0x64, 0x6E };
    static const u8 D_00377680[5] = { 0x50, 0x5A, 0x5A, 0x5F };
    static const u8 D_00377688[5] = { 0x58, 0x5A, 0x5E, 0x65 };
    static const u8 D_00377690[5] = { 0x54, 0x64, 0x59, 0x6E };
    static const u8 D_00377698[5] = { 0x59, 0x64, 0x5E, 0x6E };
    static const u8 D_003776A0[5] = { 0x50, 0x5A, 0x54, 0x65 };
    static const u8 D_003776A8[5] = { 0x54, 0x61, 0x64, 0x65 };
    static const u8 D_003776B0[5] = { 0x50, 0x64, 0x59, 0x68 };
    static const u8 D_003776B8[5] = { 0x59, 0x6A, 0x64, 0x6E };
    static const u8 D_003776C0[5] = { 0x59, 0x65, 0x64, 0x6E };
    static const u8 D_003776C8[5] = { 0x50, 0x65, 0x59, 0x6E };
    static const u8 D_003776D0[5] = { 0x50, 0x6E, 0x5A, 0x78 };
    static const u8 D_003776D8[5] = { 0x50, 0x5A, 0x64, 0x64 };
    static const u8 D_003776E0[5] = { 0x50, 0x64, 0x64, 0x65 };
    static const u8 D_003776E8[5] = { 0x58, 0x5A, 0x64, 0x5F };
    static const u8 D_003776F0[5] = { 0x5A, 0x64, 0x64, 0x69 };
    u8 r = 0;
    u8 a[4];
    Rec1E90 *t;
    Rec1E90 *t0;
    if (m <= 0) {
        r |= 0xC0;
        t0 = D_004CAE20[k];
        rect4(a, 0x50, 0x41, 0x73, 0x5A);
        func_00191800(t0->data, (u8 *)D_00377660, a, pt);
        rect4(a, 0x5A, 0x5B, 0x73, 0x7D);
        func_00191800(t0->data, (u8 *)D_00377660, a, pt);
        rect4(a, 0x46, 0x6E, 0x5A, 0x7D);
        func_00191800(t0->data, (u8 *)D_00377660, a, pt);
        rect4(a, 0x37, 0x6E, 0x73, 0x87);
        func_00191800(t0->data, (u8 *)D_00377668, a, pt);
        rect4(a, 0x50, 0x4B, 0x5A, 0x5A);
        func_00191800(t0->data, (u8 *)D_00377668, a, pt);
        rect4(a, 0x5A, 0x4B, 0x73, 0x87);
        func_00191800(t0->data, (u8 *)D_00377668, a, pt);
        rect4(a, 0x64, 0x5A, 0x7D, 0x7D);
        func_00191800(t0->data, (u8 *)D_00377670, a, pt);
        rect4(a, 0x41, 0x5B, 0x59, 0x7D);
        func_00191800(t0->data, (u8 *)D_00377670, a, pt);
        rect4(a, 0x41, 0x4B, 0x59, 0x87);
        func_00191800(t0->data, (u8 *)D_00377678, a, pt);
        t = t0 + 1;
        if (func_00191640((u8 *)D_00377680, pt)) {
            r |= 2;
            func_00191760(t->data, (u8 *)D_003776D8);
            func_00191760(t->data, (u8 *)D_003776E0);
            rect4(a, 0x53, 0x5B, 0x5A, 0x5D);
            if (func_00191640(a, pt)) {
                r &= 0x7F;
            }
        } else if (func_00191640((u8 *)D_00377688, pt)) {
            r |= 2;
            func_00191760(t->data, (u8 *)D_003776D8);
            func_00191760(t->data, (u8 *)D_003776E0);
        } else if (func_00191640((u8 *)D_00377690, pt)) {
            r |= 2;
            func_00191760(t->data, (u8 *)D_003776C8);
            func_00191760(t->data, (u8 *)D_003776E0);
            rect4(a, 0x56, 0x67, 0x5A, 0x6D);
            if (func_00191640(a, pt)) {
                r &= 0x7F;
            }
        } else if (func_00191640((u8 *)D_00377698, pt)) {
            r |= 2;
            func_00191760(t->data, (u8 *)D_003776C0);
            rect4(a, 0x58, 0x67, 0x5C, 0x6D);
            if (func_00191640(a, pt)) {
                r &= 0x7F;
            }
        }
    } else if (m == 1) {
        t0 = D_004CAE20[k];
        t = t0 + 1;
        func_00191800(t->data, (u8 *)D_003776D8, (u8 *)D_003776C0, pt);
        func_00191800(t->data, (u8 *)D_003776D8, (u8 *)D_003776C8, pt);
        func_00191800(t->data, (u8 *)D_003776D8, (u8 *)D_003776D0, pt);
        func_00191800(t->data, (u8 *)D_003776C0, (u8 *)D_003776C8, pt);
        func_00191800(t->data, (u8 *)D_003776C0, (u8 *)D_003776D0, pt);
        if (func_00191640((u8 *)D_003776D8, pt)) {
            rect4(a, 0x50, 0x65, 0x64, 0x66);
            func_00191760(t->data, a);
        }
        if (func_00191640((u8 *)D_003776A0, pt) || func_00191640((u8 *)D_00377680, pt)) {
            r |= 1;
            func_00191760(t0->data, (u8 *)D_00377680);
        } else if (func_00191640((u8 *)D_003776B8, pt) || func_00191640((u8 *)D_00377698, pt)) {
            r |= 1;
            func_00191760(t0->data, (u8 *)D_00377698);
        }
        if (func_00191640((u8 *)D_003776A8, pt) || func_00191640((u8 *)D_00377688, pt)) {
            r |= 1;
            func_00191760(t0->data, (u8 *)D_00377688);
        }
        if (func_00191640((u8 *)D_003776B0, pt) || func_00191640((u8 *)D_00377690, pt)) {
            r |= 1;
            func_00191760(t0->data, (u8 *)D_00377690);
        }
        t = t0 + 2;
        if (func_00191640((u8 *)D_003776E8, pt)) {
            r |= 4;
            rect4(a, 0x51, 0x5A, 0x62, 0x64);
            func_00191760(t->data, a);
            rect4(a, 0x51, 0x64, 0x59, 0x6B);
            func_00191760(t->data, a);
        } else if (func_00191640((u8 *)D_003776F0, pt)) {
            r |= 4;
            rect4(a, 0x53, 0x64, 0x63, 0x6B);
            func_00191760(t->data, a);
        }
    } else {
        t = D_004CAE20[k] + 1;
        r |= 2;
        func_00191760(t->data, (u8 *)D_003776E8);
        func_00191760(t->data, (u8 *)D_003776F0);
    }
    return r;
}

/* region rectangles (stage 4) */
//@ func_001927F0 0x1927f0
u8 func_001927F0(int k, int m, u8 *pt) {
    static const u8 D_003776F8[5] = { 0x8D, 0x47, 0x9F, 0x59 };
    static const u8 D_00377700[5] = { 0x93, 0x50, 0xA0, 0x5A };
    static const u8 D_00377708[5] = { 0x8D, 0x54, 0x96, 0x59 };
    static const u8 D_00377710[5] = { 0x8D, 0x4B, 0x91, 0x59 };
    static const u8 D_00377718[5] = { 0x95, 0x47, 0x99, 0x51 };
    static const u8 D_00377720[5] = { 0x95, 0x48, 0xA0, 0x51 };
    static const u8 D_00377728[5] = { 0x8D, 0x48, 0x94, 0x50 };
    static const u8 D_00377730[5] = { 0x97, 0x46, 0x9F, 0x50 };
    static const u8 D_00377738[5] = { 0x8D, 0x52, 0x96, 0x59 };
    static const u8 D_00377740[5] = { 0x97, 0x51, 0x9F, 0x59 };
    static const u8 D_00377748[5] = { 0x9F, 0x28, 0xBE, 0x6E };
    static const u8 D_00377750[5] = { 0x78, 0x28, 0xA0, 0x48 };
    u8 r = 0;
    u8 a[4];
    Rec1E90 *t;
    Rec1E90 *t0;
    if (m <= 0) {
        r |= 0x40;
        if (m == -1) {
            r |= 0x80;
        } else if (!func_00191640((u8 *)D_00377708, pt)) {
            r |= 0x80;
        }
        t0 = D_004CAE20[k];
        if (func_00191640((u8 *)D_003776F8, pt)) {
            rect4(a, 0xA1, 0x3B, 0xAA, 0x5A);
            func_001916C0(t0->data, a);
            rect4(a, 0x8C, 0x3B, 0x96, 0x47);
            func_001916C0(t0->data, a);
            rect4(a, 0x8C, 0x2F, 0xAA, 0x3B);
            func_001916C0(t0->data, a);
        }
        func_00191800(t0->data, (u8 *)D_00377728, (u8 *)D_00377730, pt);
        func_00191800(t0->data, (u8 *)D_00377728, (u8 *)D_00377740, pt);
        func_00191800(t0->data, (u8 *)D_00377738, (u8 *)D_00377730, pt);
        rect4(a, 0x8C, 0x59, 0xAC, 0x66);
        func_00191800(t0->data, (u8 *)D_00377728, a, pt);
        rect4(a, 0x80, 0x5A, 0x96, 0x66);
        func_00191800(t0->data, (u8 *)D_00377730, a, pt);
        rect4(a, 0x80, 0x30, 0x8C, 0x5B);
        func_00191800(t0->data, (u8 *)D_00377730, a, pt);
        rect4(a, 0x76, 0x5A, 0x96, 0x70);
        func_00191800(t0->data, (u8 *)D_00377738, a, pt);
        rect4(a, 0x76, 0x3A, 0x8C, 0x5A);
        func_00191800(t0->data, (u8 *)D_00377738, a, pt);
        func_00191800(t0->data, (u8 *)D_00377740, a, pt);
        if (func_00191640((u8 *)D_00377738, pt) || func_00191640((u8 *)D_00377728, pt)) {
            rect4(a, 0x97, 0x4D, 0x98, 0x4E);
            func_00191760(t0->data, a);
        }
        t = t0 + 1;
        if (func_00191640((u8 *)D_00377708, pt)) {
            r |= 2;
            func_00191760(t->data, (u8 *)D_00377708);
            func_00191760(t->data, (u8 *)D_00377710);
        } else if (func_00191640((u8 *)D_00377700, pt)) {
            r |= 2;
            func_00191760(t->data, (u8 *)D_00377708);
        }
    } else if (m == 1) {
        t = D_004CAE20[k];
        if (func_00191640((u8 *)D_00377708, pt)) {
            r |= 1;
            func_00191760(t->data, (u8 *)D_00377708);
            func_00191760(t->data, (u8 *)D_00377700);
        } else if (func_00191640((u8 *)D_00377710, pt)) {
            r |= 1;
            func_00191760(t->data, (u8 *)D_00377708);
        }
        rect4(a, 0x96, 0x47, 0xA0, 0x4A);
        if (func_00191640((u8 *)D_00377718, pt) || func_00191640(a, pt)) {
            r |= 4;
            func_00191760(t[2].data, (u8 *)D_00377720);
        }
    } else {
        t0 = D_004CAE20[k];
        func_00191760(t0->data, (u8 *)D_00377748);
        func_00191760(t0->data, (u8 *)D_00377750);
        t = t0 + 1;
        r |= 3;
        func_00191760(t->data, (u8 *)D_00377718);
        if (!func_00191640((u8 *)D_00377718, pt)) {
            rect4(a, 0x95, 0x47, 0x99, 0x48);
            func_001916C0(t->data, a);
        }
    }
    return r;
}

/* region rectangles (stage 5) */
//@ func_00192CE0 0x192ce0
u8 func_00192CE0(int k, int m, u8 *pt) {
    static const u8 D_00377758[5] = { 0x29, 0x3D, 0x3B, 0x4F };
    static const u8 D_00377760[5] = { 0x29, 0x3E, 0x30, 0x46 };
    static const u8 D_00377768[5] = { 0x33, 0x3C, 0x3B, 0x46 };
    static const u8 D_00377770[5] = { 0x29, 0x48, 0x32, 0x4F };
    static const u8 D_00377778[5] = { 0x33, 0x47, 0x3B, 0x4F };
    static const u8 D_00377780[5] = { 0x3E, 0x47, 0x45, 0x4F };
    static const u8 D_00377788[5] = { 0x2F, 0x46, 0x3C, 0x50 };
    static const u8 D_00377790[5] = { 0x29, 0x4A, 0x32, 0x4F };
    static const u8 D_00377798[5] = { 0x29, 0x41, 0x2D, 0x4F };
    static const u8 D_003777A0[5] = { 0x31, 0x3D, 0x35, 0x47 };
    static const u8 D_003777A8[5] = { 0x31, 0x3E, 0x3C, 0x47 };
    static const u8 D_003777B0[5] = { 0x3B, 0x1E, 0x5A, 0x64 };
    static const u8 D_003777B8[5] = { 0x14, 0x1E, 0x3C, 0x3E };
    u8 r = 0;
    u8 a[4];
    u8 b[4];
    Rec1E90 *t;
    Rec1E90 *t0;
    if (m <= 0) {
        r |= 0xC0;
        t0 = D_004CAE20[k];
        rect4(b, 0x28, 0x25, 0x3C, 0x31);
        func_00191800(t0->data, (u8 *)D_00377758, b, pt);
        rect4(a, 0x46, 0x40, 0x4F, 0x4B);
        rect4(b, 0x30, 0x42, 0x3B, 0x57);
        func_00191800(t0->data, a, b, pt);
        rect4(a, 0x46, 0x4B, 0x4F, 0x56);
        rect4(b, 0x30, 0x35, 0x3B, 0x50);
        func_00191800(t0->data, a, b, pt);
        func_00191800(t0->data, (u8 *)D_00377760, (u8 *)D_00377768, pt);
        func_00191800(t0->data, (u8 *)D_00377760, (u8 *)D_00377778, pt);
        func_00191800(t0->data, (u8 *)D_00377770, (u8 *)D_00377768, pt);
        rect4(b, 0x28, 0x4F, 0x46, 0x5C);
        func_00191800(t0->data, (u8 *)D_00377760, b, pt);
        rect4(b, 0x1C, 0x50, 0x32, 0x5C);
        func_00191800(t0->data, (u8 *)D_00377768, b, pt);
        rect4(b, 0x1C, 0x26, 0x28, 0x51);
        func_00191800(t0->data, (u8 *)D_00377768, b, pt);
        rect4(b, 0x12, 0x50, 0x32, 0x66);
        func_00191800(t0->data, (u8 *)D_00377770, b, pt);
        rect4(b, 0x12, 0x30, 0x28, 0x50);
        func_00191800(t0->data, (u8 *)D_00377770, b, pt);
        func_00191800(t0->data, (u8 *)D_00377778, b, pt);
        if (func_00191640((u8 *)D_00377770, pt) || func_00191640((u8 *)D_00377760, pt)) {
            rect4(b, 0x33, 0x43, 0x34, 0x44);
            func_00191760(t0->data, b);
        }
        func_001916C0(t0->data, (u8 *)D_00377780);
        rect4(a, 0x28, 0x46, 0x50, 0x50);
        if (func_00191640(a, pt)) {
            rect4(b, 0x3E, 0x47, 0x50, 0x4F);
            func_00191760(t0->data, b);
        }
        t = t0 + 1;
        if (func_00191640((u8 *)D_00377790, pt)) {
            r |= 2;
            func_00191760(t->data, (u8 *)D_00377790);
            func_00191760(t->data, (u8 *)D_00377798);
        } else if (func_00191640((u8 *)D_00377788, pt)) {
            r |= 2;
            func_00191760(t->data, (u8 *)D_00377790);
        }
    } else if (m == 1) {
        t = D_004CAE20[k];
        if (func_00191640((u8 *)D_00377790, pt)) {
            r |= 1;
            func_00191760(t->data, (u8 *)D_00377790);
            func_00191760(t->data, (u8 *)D_00377788);
        } else if (func_00191640((u8 *)D_00377798, pt)) {
            r |= 1;
            func_00191760(t->data, (u8 *)D_00377790);
        }
        rect4(b, 0x32, 0x3D, 0x3C, 0x40);
        if (func_00191640((u8 *)D_003777A0, pt) || func_00191640(b, pt)) {
            r |= 4;
            func_00191760(t[2].data, (u8 *)D_003777A8);
        }
    } else {
        t0 = D_004CAE20[k];
        func_00191760(t0->data, (u8 *)D_003777B0);
        func_00191760(t0->data, (u8 *)D_003777B8);
        t = t0 + 1;
        r |= 3;
        func_00191760(t->data, (u8 *)D_003777A0);
        if (!func_00191640((u8 *)D_003777A0, pt)) {
            rect4(b, 0x31, 0x3D, 0x35, 0x3E);
            func_001916C0(t->data, b);
        }
    }
    return r;
}

#pragma push
#pragma opt_rebuildconditionals off
/* stage word of D_004E2DDC (same shape as stg_cur() of include/types.h) */
static inline int stg_ddc(void) {
    if (D_004E2DC0[0] != 2) {
        return D_004E2DDC[0];
    }
    return D_004E2DDC[D_004E2FA8[0] % 5];
}

/* the arguments are passed through unchanged (a0-a2 stay live: the original's a3 for the
   D_004E2FA8 load) */
//@ func_00193260 0x193260
u8 func_00193260(int k, int m, u8 *pt) {
    u8 r = 0;
    int t = stg_ddc();
    if (t == 1) {
        r |= func_00191880(k, m, pt);
    } else if (t == 2) {
        r |= func_00191B40(k, m, pt);
    } else if (t == 3) {
        r |= func_001920F0(k, m, pt);
    } else if (t == 5) {
        r |= func_001927F0(k, m, pt);
    } else if (t == 6) {
        r |= func_00192CE0(k, m, pt);
    }
    return r;
}

extern f32 D_0039C648[2];

/* the compare is materialised (li 1; bc1f; li 0) through this inline + "== 0" / "!= 0";
   a plain "!ge1(x)" folds the negation and branches directly */
static inline int ge1(f32 x) {
    return x >= 1.0f;
}

/* the explicit "return;" ending the first two arms keeps the last sb out of the b's delay
   slot (sb; b exit; ld ra / nop), as in the original */
//@ func_00193370 0x193370
void func_00193370(int mode, u8 *a) {
    Vec *v = (Vec *)(a + 0x1C0);
    int k = (0x18 >> mode) & 1;
    int n;
    int i;
    u8 pt[2];
    if (D_004E2DC0[0] == 2) {
        ((u8 *)0x70000B98)[k] = 1;
        if (ge1(D_0039C648[k]) == 0) {
            ((u8 *)0x70000B98)[k] |= 0x80;
        }
        return;
    } else if (!func_00193770()) {
        ((u8 *)0x70000B98)[k] = 0x41;
        if (ge1(D_0039C648[k]) == 0) {
            ((u8 *)0x70000B98)[k] |= 0x80;
        }
        return;
    } else {
        pt[0] = 0.00199999986f * v->x;
        pt[1] = 0.00199999986f * v->z;
        n = func_001938B0(v);
        if (n == -1) {
            func_00118920(D_004CAE20[k], 0x1E9);
            for (i = 1; i < 5; i++) {
                func_00118950(&D_004CAE20[k][i], 0x1E90, 0xFF);
            }
            ((u8 *)0x70000B98)[k] = 1;
            ((u8 *)0x70000B98)[k] |= func_00193260(k, -1, pt);
        } else {
            for (i = 0; i < 5; i++) {
                if (n == i) {
                    func_00118920(&D_004CAE20[k][i], 0x1E9);
                } else {
                    func_00118950(&D_004CAE20[k][i], 0x1E90, 0xFF);
                }
            }
            ((u8 *)0x70000B98)[k] = 1 << n;
            ((u8 *)0x70000B98)[k] |= func_00193260(k, n, pt);
        }
        if (ge1(D_0039C648[k]) != 0) {
            ((u8 *)0x70000B98)[k] &= 0x7F;
        }
    }
}

//@ func_001936F0 0x1936f0
int func_001936F0(int mode, u8 *p) {
    int k = (0x18 >> mode) & 1;
    if (!func_00191640((u8 *)0x70000B90 + k * 4, p + 0x1E)) {
        return 0;
    }
    return func_001915F0((u8 *)&D_004CAE20[k][p[0x1C]], p[0x1E], p[0x1F]) != 0;
}
#pragma pop

//@ func_00193770 0x193770
int func_00193770(void) {
    return SPR(int, 0x87C);
}

//@ func_00193780 0x193780
f32 func_00193780(int i) {
    return ((f32 *)0x70000B7C)[i];
}

/* the float compare is materialised (li 1/li 0, xori) through the inline; the early
   "return i" (not break) gives the original's "bnez inc; nop; b exit" */
static inline int ge_f(f32 t, f32 x) {
    return !(t < x);
}

//@ func_001937A0 0x1937a0
int func_001937A0(f32 x) {
    int i;
    for (i = 0; i < SPR(int, 0x87C); i++) {
        if (!ge_f(((f32 *)0x70000B7C)[i + 1] + 50.0f, x)) {
            return i;
        }
    }
    return i;
}

//@ func_00193810 0x193810
int func_00193810(Vec *v) {
    int x = (int)(0.00199999986f * v->x);   /* 0x3B03126E, one ulp below 0.002f */
    int z = (int)(0.00199999986f * v->z);
    int n = func_001937A0(v->y);
    int i;
    for (i = n; i > 0; i--) {
        if (func_00194830(i, x, z) != 0) {
            return i;
        }
    }
    return 0;
}

//@ func_001938B0 0x1938b0
int func_001938B0(Vec *v) {
    int x = (int)(0.00199999986f * v->x);
    int z = (int)(0.00199999986f * v->z);
    int n = func_001937A0(v->y);
    int i;
    Blk *b;
    for (i = n; i > 0; i--) {
        b = func_00194830(i, x, z);
        if (b && (b->b07_0 & 1)) {
            return i;
        }
    }
    b = func_00194830(1, x, z);
    if (b && b->b07_0) {
        return 0;
    }
    return -1;
}

//@ func_00193990 0x193990
static void func_00193990(int k, u8 *a) {
    vu0CopyMatrix((Mat *)0x70000890 + k, a + 0x40);
    ((Mat *)0x70000890)[k].m[2][2] = 1.02020204f;
    ((Mat *)0x70000890)[k].m[3][2] = -6060.60596f;
    vu0MulMatrix((Mat *)0x70000910 + k, (Mat *)0x70000890 + k, a);
    vu0MulMatrix((Mat *)0x70000990 + k, a + 0x80, (Mat *)0x70000910 + k);
}

/* opt_propagation off keeps the original's unfolded loop guard (slti at, s0(=0), 10) */
#pragma push
#pragma opt_propagation off
//@ func_00193AB0 0x193ab0
void func_00193AB0(int a) {
    int i;
    for (i = 0; i < 10; i++) {
        vu0CopyVector((u8 *)0x70000A10 + a * 160 + i * 16, func_002210F0(0, i));
    }
}
#pragma pop

//@ func_00193B30 0x193b30
void func_00193B30(int mode, u8 *a) {
    int k = (0x18 >> mode) & 1;
    f32 f = func_00208D40(mode, a);
    func_00193990(k, a);
    func_00193370(mode, a);
    func_00197210(mode, f);
    func_00195D40(mode, a);
    func_00193AB0(k);
    func_00197070(k);
}

//@ func_00193BC0 0x193bc0
void func_00193BC0(void) {
    func_0024F1C0();
    func_001FCA60();
    func_00197620();
    func_00205930();
}

//@ func_00193C00 0x193c00
void func_00193C00(f32 t) {
    if (0.0001f <= t) {
        if (!(D_004E2F70[0] & 0x100000)) {
            if (D_0039C4A8) {
                t = t / (0.25f * D_0039BF7C);
            } else {
                t = t / D_0039BF7C;
            }
        }
        SPR(f32, 0x874) = 60.0f * t;
        SPR(f32, 0x878) = 1.0f / SPR(f32, 0x874);
        SPR(f32, 0x870) += SPR(f32, 0x878);
        func_002BA650();
        func_00250690();
    }
}

//@ func_00193CD0 0x193cd0
void func_00193CD0(void) {
    func_00197690();
}

//@ func_00193CF0 0x193cf0
void func_00193CF0(void) {
    func_00197790(func_003525B0(5));
}

//@ func_00193D20 0x193d20
void func_00193D20(void) {
    if (D_004E2DC0[0] == 2) {
        u32 i;
        for (i = 0; i < 5; i++) {
            if (((void **)0x70000B68)[i]) {
                func_00102E90(((void **)0x70000B68)[i]);
                ((void **)0x70000B68)[i] = 0;
            }
        }
        for (i = 1; i < 5; i++) {
            if (((void **)0x70000B54)[i]) {
                func_00102E90(((void **)0x70000B54)[i]);
                ((void **)0x70000B54)[i] = 0;
            }
        }
    }
    if (SPR(void *, 0x884)) {
        func_00102E90(SPR(void *, 0x884));
        SPR(void *, 0x884) = 0;
    }
    if (SPR(void *, 0x880)) {
        func_00102E90(SPR(void *, 0x880));
        SPR(void *, 0x880) = 0;
    }
}

/* "(u32)(w - 5) + 0x43F": the cast keeps the original's separate addiu -5 / addiu 0x43F
   (plain "w - 5 + 0x43F", an inline or a local are folded to + 0x43A) */
//@ func_00193E10 0x193e10
void func_00193E10(void) {
    if (D_004E2DC0[0] == 2) {
        SPR(void *, 0x880) = func_001026A0(1, (u32)(D_004E2DDC[0] - 5) + 0x43F, 0, 1, 0, 0, "Stage.c", 0x454);
        SPR(void *, 0x884) = func_001026A0(1, 0x546, 0, 1, 0, 0, "Stage.c", 0x455);
    } else {
        int k = stg_cur();
        int idx;
        Info64 *r;
        if (D_004E2DC0[0] == 2) {
            k = 0x54;
        } else if (D_004E2DC0[0] == 3) {
            k = 0x55;
        }
        r = &D_004C7844[0][k];
        idx = r->f2;
        SPR(void *, 0x880) = func_001026A0(1, idx + 0x43F, 0, 1, 0, 0, "Stage.c", 0x459);
        SPR(void *, 0x884) = func_001026A0(1, idx + 0x4E6, 0, 1, 0, 0, "Stage.c", 0x45A);
    }
    if (D_004E2DC0[0] == 2) {
        u32 i;
        SPR(void *, 0xB54) = SPR(void *, 0x880);
        for (i = 1; i < 5; i++) {
            ((void **)0x70000B54)[i] = func_001026A0(1, (u32)(((Gs432C *)&D_004DEAB0)->ddc[i] - 5) + 0x43F, 0, 1, 0, 0, "Stage.c", 0x46A);
        }
        for (i = 0; i < 5; i++) {
            ((void **)0x70000B68)[i] = func_001026A0(1, (u32)(((Gs432C *)&D_004DEAB0)->ddc[i] - 5) + 0x4E6, 0, 1, 0, 0, "Stage.c", 0x473);
        }
    }
}

//@ func_00194080 0x194080
void func_00194080(int n) {
    int i;
    SPR(int, 0x87C) = n;
    if (D_004E2DC0[0] == 2) {
        SPR(int, 0x87C) = 0;
    }
    if (func_00193770() || D_004E2DC0[0] == 2) {
        /* unrolled by the compiler: the i = 0 copy keeps "+ 0.0f" (mtc1 zero; add.s) */
        for (i = 0; i < 5; i++) {
            ((f32 *)0x70000B7C)[i] = (int)SPR(u16 *, 0xB50)[0];
            ((f32 *)0x70000B7C)[i] += i * 1000.0f;
            ((f32 *)0x70000B7C)[i] *= -1.0f;
        }
    }
    func_00196450();
}

/* PARKED func_001941E0 (0x1941E0, 0x110): 91.0% (7 bad, orig 67 comp 67).
   Residual: temporaries only - the original sets the constant 2 (v1) and loads D_0039C4EC
   into a0 before the base; ours loads D_0039C4EC into v1 and the 2 into v0. Batch 12: the
   mode local "int m = D_004E2DC0[0];" declared first fixed the a1/a2 (base / mode) swap
   (88.1% -> 91.0%). Static-callee / pass-through checks do not apply (void(void), only an
   extern callee). Tried: declaration orders, embedded "(m = ...) == 2", statement orders of
   m / base, record pointer vs indexed f2 (79% -> 88% in batch 11), struct base. */
#if 0
void func_001941E0(void) {
    int m = D_004E2DC0[0];
    u8 *base = (u8 *)D_0039C4EC[1] + 4;
    u8 *p;
    int k;
    Info64 *r;
    if (m == 2) {
        p = base + 0x1B0;
    } else {
        k = stg_cur();
        if (m == 2) {
            k = 0x54;
        } else if (m == 3) {
            k = 0x55;
        }
        r = &D_004C7844[0][k];
        p = base + r->f2 * 16;
    }
    func_00118BC0((void *)0x70000870, 0x330);
    func_00118BC0(D_004CAE20, 0x131A0);
    SPR(u8 *, 0xB50) = p;
    SPR(f32, 0x874) = 60.0f;
    SPR(f32, 0x878) = 1.0f / 60.0f;
}
#endif

//@ func_001942F0 0x1942f0
void func_001942F0(void) {
    func_00197980();
    func_00196140();
    func_001961D0();
    func_001FC4D0();
    func_00193D20();
}

//@ func_00194330 0x194330
void func_00194330(void) {
    func_00196250((void *)0x70000B54);
    func_00196450();
    func_001979D0(((int *)0x70000B68)[D_004E2FA8[0] % 5]);
    func_00196EE0();
    func_002BB4A0();
}

//@ func_001943A0 0x1943a0
void func_001943A0(void) {
    int m = D_004E2DC0[0];
    if (m == 2 && D_004E2FA8[0] % 5) {
        func_00194330();
    } else if (m == 3) {
        func_001FC720(0);
        func_00353CC0();
    }
    func_00196A90();
}

/* LINKDATA-style block: word 0 = count, words 1.. = offsets made absolute */
static inline void reloc(u32 *h) {
    u32 i;
    for (i = 0; i < h[0]; i++) {
        h[i + 1] += (u32)h;
    }
}

/* PARKED func_00194420 (0x194420, 0x160): 92.0% (8 bad, orig 88 comp 88).
   Residual: pure register colouring in the mode-2 loop - the outer counter k is a0 and the
   inner walking pointer a2 in the original, swapped here (a2 / a0). Fixed on the way: the
   four header words read into locals declared d, a, b, c and loaded in that order (s3..s0),
   the table pointer t declared before k. Tried 9 reloc-inline / loop / declaration forms.
   Batch 12 static-callee check: all five same-file callees (0x1941E0 as C, 0x193E10,
   0x194080, 0x194330, 0x193CF0 - each called only from Stage.c) made static: no change
   (the other functions still match with them static). 6 more loop forms: no change. */
#if 0
void func_00194420(void) {
    u32 **t;
    int k;
    u32 *h;
    u32 d, a, b, c;
    func_001941E0();
    func_00193E10();
    h = SPR(u32 *, 0x880);
    reloc(h);
    d = h[1];
    a = h[2];
    b = h[3];
    c = h[4];
    func_001FC840();
    func_00194080(func_00196AA0((void *)d));
    func_00196C20(a, b, c);
    func_00197A10(SPR(int, 0x884));
    if (D_004E2DC0[0] == 2) {
        t = (u32 **)0x70000B58;
        for (k = 1; k < 5; k++, t++) {
            reloc(*t);
        }
        func_00194330();
    } else {
        func_00196EE0();
        if (D_004E2F7C[0] == 1) {
            func_00193CF0();
        }
        func_002BB4A0();
    }
}
#endif

//@ func_00194580 0x194580
void func_00194580(void) {
    if (D_0039C4EC) {
        func_00102E90(D_0039C4EC);
        D_0039C4EC = 0;
    }
}

//@ func_001945B0 0x1945b0
void func_001945B0(void) {
    u32 i;
    D_0039C4EC = func_001026A0(1, 0x27, 0, 1, 0, 0, "Stage.c", 0x532);
    for (i = 0; i < D_0039C4EC[0]; i++) {
        D_0039C4EC[i + 1] += (u32)D_0039C4EC;
    }
    func_002BB8B0((int *)D_0039C4EC[2]);
}

//@ func_00194640 0x194640
int func_00194640(void) {
    return SPR(int, 0x814);
}

//@ func_00194650 0x194650
u8 *func_00194650(void) {
    return SPR(u8 *, 0x818);
}

//@ func_00194660 0x194660
int func_00194660(void) {
    return SPR(int, 0x81C);
}

//@ func_00194670 0x194670
u8 *func_00194670(void) {
    return func_00194650() + 0x50;
}

//@ func_00194690 0x194690
int func_00194690(int x, int z) {
    return x >= 0 && z >= 0 && x < SPR(u8, 0x840) && z < SPR(u8, 0x841);
}

//@ func_001946E0 0x1946e0
void func_001946E0(u8 *out, int x, int z) {
    x = MAX(x, 0);
    z = MAX(z, 0);
    out[0] = MIN(SPR(u8, 0x840) - 1, x);
    out[1] = MIN(SPR(u8, 0x841) - 1, z);
}

/* taken from staging/vu0/Stage__func_00194760.c (VU0 study) */
//@ func_00194760 0x194760
void func_00194760(Vec *v) {
    vu0ClampVector(v, v, (Vec *)0x70000830, 0.0001f);
}

//@ func_001947A0 0x1947a0
void func_001947A0(Cell **out, int x, int z) {
    out[0] = &SPR(Cell *, 0x7F0)[x + (SPR(u8, 0x840) + 1) * z];
    out[1] = out[0] + 1;
    out[2] = out[1] + SPR(u8, 0x840);
    out[3] = out[2] + 1;
}

//@ func_00194800 0x194800
Cell *func_00194800(int x, int z) {
    return &SPR(Cell *, 0x7F0)[x + (SPR(u8, 0x840) + 1) * z];
}

/* the inline's own return gives the original's "bnez exit; nop; b exit; li v0,0" */
#pragma push
#pragma opt_rebuildconditionals off
static inline Blk *blk_used(Blk *b) {
    if (!b->b07_0) {
        return 0;
    }
    return b;
}

//@ func_00194830 0x194830
Blk *func_00194830(int i, int x, int z) {
    u8 *o = (u8 *)0x70000842 + i * 2;
    int dx = x - o[0];
    int dz = z - o[1];
    if (dx < 0 || dz < 0 || dx >= 50 || dz >= 50) {
        return 0;
    }
    return blk_used(&((Blk **)0x700007F4)[i][dx + dz * 50]);
}
#pragma pop

//@ func_001948E0 0x1948e0
int func_001948E0(void) {
    return ((int (*)[2])0x700007E0)[SPR(int, 0x88C)][SPR(int, 0x150)];
}

//@ func_00194910 0x194910
int func_00194910(void) {
    return SPR(int, 0x808);
}

//@ func_00194920 0x194920
int func_00194920(void) {
    return SPR(int, 0x80C);
}

//@ func_00194930 0x194930
int func_00194930(void) {
    return SPR(int, 0x810);
}

//@ func_00194940 0x194940
void *func_00194940(int x, int z) {
    return func_00194800(x, z)->f00;
}

#pragma push
#pragma opt_rebuildconditionals off
//@ func_00194960 0x194960
void *func_00194960(int i, int x, int z) {
    Blk *b = func_00194830(i, x, z);
    if (!b) {
        return 0;
    }
    return b->f00;
}
#pragma pop

#pragma push
#pragma opt_rebuildconditionals off
//@ func_00194990 0x194990
ObjNode *func_00194990(int i, int x, int z) {
    ObjNode *r;
    if ((func_00193770() && i) || D_004E2DC0[0] == 2) {
        Blk *b = func_00194830(i, x, z);
        if (!b) {
            return 0;
        }
        return b->f00;
    }
    if (func_00194690(x, z)) {
        r = func_00194940(x, z);
    } else {
        r = 0;
    }
    return r;
}
#pragma pop

#pragma push
#pragma opt_rebuildconditionals off
//@ func_00194A50 0x194a50
void *func_00194A50(Vec *v, int m) {
    int x = (int)(0.00199999986f * v->x);
    int z = (int)(0.00199999986f * v->z);
    Blk *b;
    Cell *c;
    void *r;
    if (!func_00194690(x, z)) {
        return 0;
    }
    if (func_00193770()) {
        int i = func_001938B0(v);
        if (i > 0) {
            b = func_00194830(i, x, z);
            if (!b) {
                return 0;
            }
            if (b->f0B & (u8)m) {
                r = b->f00;
            } else {
                r = 0;
            }
            return r;
        }
    } else if (D_004E2DC0[0] == 2) {
        b = func_00194830(D_004E2FA8[0] % 5, x, z);
        if (!b) {
            return 0;
        }
        if (b->f0B & (u8)m) {
            r = b->f00;
        } else {
            r = 0;
        }
        return r;
    }
    c = func_00194800(x, z);
    if (!(c->f13 & (u8)m)) {
        return 0;
    }
    return c->f00;
}
#pragma pop

//@ func_00194BE0 0x194be0
int func_00194BE0(int x, int z, void *p, u8 fl, int set) {
    Cell *c = func_00194800(x, z);
    c->f13 |= fl;
    if (set) {
        c->b0E_6 = 1;
    }
    if (p) {
        c->f00 = p;
    }
    return c->f0C & 0x7F;
}

//@ func_00194C60 0x194c60
int func_00194C60(int i, int x, int z, void *p, u8 fl) {
    Blk *b = func_00194830(i, x, z);
    if (!b) {
        return 9;
    }
    b->f0B |= fl;
    if (p) {
        b->f00 = p;
    }
    return b->f06 & 0x7F;
}

#pragma push
#pragma opt_rebuildconditionals off
//@ func_00194CC0 0x194cc0
int func_00194CC0(int i, int x, int z) {
    if ((func_00193770() && i) || D_004E2DC0[0] == 2) {
        Blk *b = func_00194830(i, x, z);
        if (!b) {
            return 0;
        }
        return b->b07_2;
    }
    return func_00194800(x, z)->b0D_2;
}
#pragma pop

//@ func_00194D70 0x194d70
int func_00194D70(int x, int z) {
    Cell *c = func_00194800(x, z);
    if (c->b0E_5) {
        return c->b0E_0;
    }
    return 8;
}

//@ func_00194DB0 0x194db0
int func_00194DB0(int x, int z) {
    return func_00194800(x, z)->f0C & 0x7F;
}

//@ func_00194DE0 0x194de0
void func_00194DE0(void) {
    int r = func_001948E0();
    Cam *cam = D_0039C4C0;
    int i;
    PKTDMA(0x10000000, 0);
    PKT32(0x11000000);
    PKT32(0);
    if (D_004E2DC0[0] == 2) {
        func_002090C0(0, r);
        return;
    }
    for (i = SPR(int, 0x84C); i > 0; i--) {
        if ((u8)(1 << i) & ((u8 *)0x70000B98)[SPR(int, 0x88C)]) {
            if (func_00193780(i) >= cam->v1C0.y - 0.0001f) {
                r = func_002090C0(i, r);
            }
        }
    }
    if (((u8 *)0x70000B98)[SPR(int, 0x88C)] & 1) {
        for (i = 0; i < 3; i++) {
            r = func_002093D0(i, r);
        }
    }
    func_00193770();
}

/* PARKED func_00194F50 (0x194F50, 0x1E0): 87.3% (15 bad, orig 118 comp 118).
   NOT under #if 0 and without its //@ tag on purpose: func_001954B0 matches only when
   func_00194F50 is a static function defined before it (MWCC then knows the callee's
   register use and allocates 0x1954B0's temporaries from v1 up, as the original).
   Residual: pure register colouring - x0 (orig t2) and oz (orig t0) swapped. Batch 12
   solved the constant order (lui 0.002 / lbu r[0] / lui 0.5) by reading ox = r[0] AFTER
   x0's conversion. Solved earlier: the clamps are MAX(x, lo) / MIN(hi - 2, x) ternaries; the
   two andi 0xFF on ox/oz come from passing them to a u8 parameter of an inline (markA);
   oz = r[1] read after the first clamp. Static-callee / pass-through checks do not apply
   (leaf, parameters used in place). Tried 48+24 declaration orders, embedded assignments
   (ox = r[0] / oz = r[1] inside MAX), no-local forms, clamp order. */
static inline void markA(u32 *bits, int x0, int z0, int x1, int z1, u8 ox, u8 oz) {
    x0 -= ox;
    x1 -= ox;
    z0 -= oz;
    z1 -= oz;
    bits[z0] |= 3 << x0;
    bits[z0 + 1] |= 3 << x0;
    bits[z1] |= 3 << x0;
    bits[z1 + 1] |= 3 << x0;
    bits[z0] |= 3 << x1;
    bits[z0 + 1] |= 3 << x1;
    bits[z1] |= 3 << x1;
    bits[z1 + 1] |= 3 << x1;
}

static void func_00194F50(Cam *c, u8 *r, u32 *bits) {
    int x0, z0, oz, ox;
    int x1, z1;
    x0 = (int)(0.00199999986f * c->v1C0.x - 0.5f);
    ox = r[0];
    z0 = (int)(0.00199999986f * c->v1C0.z - 0.5f);
    x0 = MAX(x0, ox);
    oz = r[1];
    z0 = MAX(z0, oz);
    x0 = MIN(r[2] - 2, x0);
    z0 = MIN(r[3] - 2, z0);
    x1 = x0 + (int)(2.9f * c->v1E0.x);
    z1 = z0 + (int)(2.9f * c->v1E0.z);
    x1 = MAX(x1, ox);
    z1 = MAX(z1, oz);
    x1 = MIN(r[2] - 2, x1);
    z1 = MIN(r[3] - 2, z1);
    markA(bits, x0, z0, x1, z1, ox, oz);
}

static inline void mark2(u32 *bits, int x, int z) {
    bits[z] |= 3 << x;
    bits[z + 1] |= 3 << x;
}

/* the embedded "(z = r[1])" puts the 500.0f constant before the r[] loads (lui a2 early,
   as the original); "z = r[1]; p.z = 500.0f * z;" loads it late into a1 */
//@ func_00195130 0x195130
void func_00195130(Cam *c, u8 *r, u32 *bits, f32 ymax) {
    Vec q;
    Vec p;
    f32 lim;
    int x;
    Cell *cp;
    int z;
    f32 d;
    lim = 0.5f * c->f1F8;
    p.z = 500.0f * (z = r[1]);
    p.w = 1.0f;
    for (; z < r[3] - 1; z++) {
        cp = func_00194800(r[0] + 1, z + 1);
        x = r[0];
        p.x = 500.0f * x;
        p.z += 500.0f;
        for (; x < r[2] - 1; x++, cp++) {
            p.x += 500.0f;
            d = vu0Distance2XZ(&p, &c->v1C0);
            if (!(25000000.0f <= d)) {
                p.y = cp->f04;
                vu0ApplyMatrix(&q, &c->m100, &p);
                if (fabsf_ee(c->f200 - q.x / q.w) < lim) {
                    mark2(bits, x - r[0], z - r[1]);
                } else {
                    p.y -= 2000.0f;
                    vu0ApplyMatrix(&q, &c->m100, &p);
                    if (fabsf_ee(c->f200 - q.x / q.w) < lim) {
                        mark2(bits, x - r[0], z - r[1]);
                    }
                }
            } else if (!(ymax <= d)) {
                p.y = cp->f04;
                vu0ApplyMatrix(&q, &c->m100, &p);
                if (fabsf_ee(c->f200 - q.x / q.w) < lim) {
                    mark2(bits, x - r[0], z - r[1]);
                }
            }
        }
    }
    func_00194F50(c, r, bits);
}

//@ func_001954B0 0x1954b0
void func_001954B0(Cam *c, u8 *r, u32 *bits, f32 y, f32 ymax) {
    Vec q;
    Vec p;
    f32 lim;
    int x, z;
    f32 d;
    lim = 0.5f * c->f1F8;
    z = r[1];
    p.z = 500.0f * z;
    p.w = 1.0f;
    for (; z < r[3] - 1; z++) {
        x = r[0];
        p.x = 500.0f * x;
        p.z += 500.0f;
        for (; x < r[2] - 1; x++) {
            p.x += 500.0f;
            d = vu0Distance2XZ(&p, &c->v1C0);
            if (!(25000000.0f <= d)) {
                p.y = y + 1000.0f;
                vu0ApplyMatrix(&q, &c->m100, &p);
                if (fabsf_ee(c->f200 - q.x / q.w) < lim) {
                    mark2(bits, x - r[0], z - r[1]);
                } else {
                    p.y = y - 2000.0f;
                    vu0ApplyMatrix(&q, &c->m100, &p);
                    if (fabsf_ee(c->f200 - q.x / q.w) < lim) {
                        mark2(bits, x - r[0], z - r[1]);
                    }
                }
            } else if (!(ymax <= d)) {
                p.y = y + 1000.0f;
                vu0ApplyMatrix(&q, &c->m100, &p);
                if (fabsf_ee(c->f200 - q.x / q.w) < lim) {
                    mark2(bits, x - r[0], z - r[1]);
                }
            }
        }
    }
    func_00194F50(c, r, bits);
}

/* PARKED func_001957B0 (0x1957B0, 0x310): 87.3% (28 bad, orig 195 comp 197).
   Residual: FPU register colouring of the long-lived floats (original d = f25, lim = f26,
   ymax = f27, y = f28; ours lim = f25, ymax = f26, y = f27, d = f28 - d is coloured last)
   and the evaluation order of the last compare (original: abs first, then d / ymax; two
   extra nops in ours). Batch 12: "ymax *= 1.1025f" in place (the original multiplies f27 in
   place, no new local) and the embedded "p.z = 500.0f * (z = r[1])" (86.2% -> 87.3%).
   Static-callee check does not apply (func_00194800 is also called from tu_00341D40);
   declaration order of cp / lim / x,z / d has no effect (48 orders), nor the flipped
   compare. Control flow, VU0 blocks and the cell pointer cp (++ per x, only set on the
   y == 0 path) are right. 1.1025f is 0x3F8D1EB7 (1.10249984f). */
#if 0
void func_001957B0(Cam *c, u8 *r, u32 *bits, f32 y, f32 ymax) {
    Vec q;
    Vec p;
    Cell *cp;
    f32 lim;
    int x, z;
    f32 d;
    lim = 0.5f * c->f1F8;
    ymax *= 1.10249984f;
    p.z = 500.0f * (z = r[1]);
    p.w = 1.0f;
    for (; z < r[3] - 1; z++) {
        x = r[0];
        p.x = 500.0f * x;
        p.z += 500.0f;
        for (; x < r[2] - 1; x++, cp++) {
            p.x += 500.0f;
            d = vu0Distance2XZ(&p, &c->v1C0);
            if (!(4000000.0f <= d)) {
                mark2(bits, x - r[0], z - r[1]);
            } else if (!(ymax <= d)) {
                if (y != 0.0f) {
                    p.y = y + 1000.0f;
                } else {
                    cp = func_00194800(x + 1, z + 1);
                    p.y = cp->f04;
                }
                vu0ApplyMatrix(&q, &c->m100, &p);
                if (fabsf_ee(c->f200 - q.x / q.w) < lim * (2.0f - d / ymax)) {
                    mark2(bits, x - r[0], z - r[1]);
                }
            }
        }
    }
}
#endif

//@ func_00195AC0 0x195ac0
void func_00195AC0(Cam *c, u32 *bits) {
    Vec q;
    Vec p;
    int wx, wz, z0, x0, x1, z1, x, z;
    f32 lim;
    lim = 0.5f * c->f1F8;
    x0 = (int)(0.5f + (2.5f * (c->v1E0.x - 1.0f) + 0.0001999999804f * c->v1C0.x)); /* 0x3951B716 */
    z0 = (int)(0.5f + (2.5f * (c->v1E0.z - 1.0f) + 0.0001999999804f * c->v1C0.z));
    wx = (SPR(u8, 0x840) + 9) / 10;
    wz = (SPR(u8, 0x841) + 9) / 10;
    x1 = MIN(x0 + 5, wx);
    z1 = MIN(z0 + 5, wz);
    if (x0 < 0) {
        x0 = 0;
    }
    if (z0 < 0) {
        z0 = 0;
    }
    p.y = 0.0f;
    p.z = 5000.0f * z0;
    p.w = 1.0f;
    for (z = z0; z < z1 - 1; z++) {
        p.x = 5000.0f * x0;
        p.z += 5000.0f;
        for (x = x0; x < x1 - 1; x++) {
            f32 d;
            p.x += 5000.0f;
            vu0ApplyMatrix(&q, &c->m100, &p);
            if (fabsf_ee(c->f200 - q.x / q.w) < lim) {
                d = vu0Distance2XZ(&p, &c->v1C0);
                if (!(4.0e8f <= d)) {
                    bits[z] |= 3 << x;
                    bits[z + 1] |= 3 << x;
                }
            }
        }
    }
}

u8 *func_00191570(int i, int x0, int z0, int x1, int z1);
void func_001957B0(Cam *c, u8 *r, u32 *bits, f32 y, f32 ymax);

//@ func_00195D40 0x195d40
void func_00195D40(int mode, u8 *a) {
    Vec v;
    Cam *c = (Cam *)a;
    int k = (0x18 >> mode) & 1;
    int n;
    f32 ymax;
    f32 y;
    f32 h;
    int i;
    int x0, z0, x1, z1;
    u8 *r;
    u32 *bits;
    if ((0xC >> mode) & 1) {
        n = 0xF;
    } else {
        n = 0x16;
    }
    ymax = func_00208D40(mode, (u8 *)c);   /* through c: a1 is re-copied from s2 */
    y = 0.0f;
    if (func_00193770()) {
        i = func_001938B0(&c->v1C0);
        if (i >= 0) {
            y = func_00193780(i);
        }
    } else if (D_004E2DC0[0] == 2) {
        y = func_00193780(0);
    }
    v.x = c->v1E0.x;
    v.y = 0.0f;
    v.z = c->v1E0.z;
    v.w = 0.0f;
    vu0Normalize(&v, &v);
    h = 0.5f * (n - 1);
    x0 = 0.0f + h * (c->v1E0.x - 1.0f) + 0.00199999986f * c->v1C0.x;
    z0 = 0.0f + h * (c->v1E0.z - 1.0f) + 0.00199999986f * c->v1C0.z;
    x1 = MIN(x0 + n, SPR(u8, 0x840));
    z1 = MIN(z0 + n, SPR(u8, 0x841));
    if (x0 < 0) {
        x0 = 0;
    }
    if (z0 < 0) {
        z0 = 0;
    }
    if (x1 < 0) {
        x1 = 0;
    }
    if (z1 < 0) {
        z1 = 0;
    }
    r = func_00191570(k, x0, z0, x1, z1);
    bits = (u32 *)((u8 *)0x70000BA0 + k * 0x60);
    ymax *= ymax;
    func_00118920(bits, 6);
    if (mode == 1) {
        func_001957B0(c, r, bits, y, ymax);
    } else if (y != 0.0f) {
        func_001954B0(c, r, bits, y, ymax);
    } else {
        func_00195130(c, r, bits, ymax);
    }
    bits = (u32 *)((u8 *)0x70000C80 + k * 0x70);
    func_00118920(bits, 7);
    func_00195AC0(c, bits);
}

//@ func_00196040 0x196040
void func_00196040(void) {
    func_00191550(5);
    func_00209DE0();
    func_00209910(1);
    func_00209000();
    func_0020A010();
}

//@ func_00196080 0x196080
void func_00196080(void) {
    if (((u8 *)0x70000B98)[SPR(int, 0x88C)] & 0x80) {
        int m = SPR(int, 0x888);
        if (!((0xC >> m) & 1) && m != 4) {
            func_00209C60();
            func_00209910(0);
            func_00209000();
            func_0020A0A0();
        }
    }
}

//@ func_00196100 0x196100
void func_00196100(void) {
    SPR(int, 0x768) = 0;
    func_00209B20();
    func_002096E0();
    func_00194DE0();
    func_0020A010();
}

//@ func_00196140 0x196140
void func_00196140(void) {
    int i;
    for (i = 0; i < 2; i++) {
        if (((void *(*)[2])0x700007E0)[i][0]) {
            func_00102E90(((void *(*)[2])0x700007E0)[i][0]);
            ((void *(*)[2])0x700007E0)[i][0] = 0;
        }
        if (((void *(*)[2])0x700007E0)[i][1]) {
            func_00102E90(((void *(*)[2])0x700007E0)[i][1]);
            ((void *(*)[2])0x700007E0)[i][1] = 0;
        }
    }
}

//@ func_001961D0 0x1961d0
void func_001961D0(void) {
}
