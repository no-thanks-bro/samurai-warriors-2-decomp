/* StgTexture.c -- 0x1FACE0-0x1FEBA0 (51 functions, 0x3EC0 bytes).
   Batch 6 decomp, written in the real build; functions tagged "//@ name 0xADDR" for
   tools/mwcc_try.py. Status: 51/51 MATCH with the harness defaults (batch 313). VU0 functions use
   include/vu0.h (batch 10: 0x1FACE0, 0x1FAEF0, 0x1FD330, 0x1FD490 matched; 0x1FE330 matched
   in batch 139 with an optimizer pragma;
   batch 217: the other ten matched, 0x1FB080, 0x1FB290, 0x1FB4C0, 0x1FB880, 0x1FBB50,
   0x1FBE10, 0x1FC170, 0x1FCFA0, 0x1FE170, 0x1FE660 - the "class D" note of batch 10 was
   wrong: two vu0.h blocks back to back; docs/notes/batch217.md); func_001FDAA0 matched in batch 103, func_001FCB90 in batch 313.
   Stage textures: the stage's TIM2 set (LINKDATA BNS 0x58D + stage info f2) is uploaded
   to GS memory and TEX0/TEX1 values kept per texture at SPR 0x760; plus the per-stage
   object table (0x70-byte objects, SPR 0x1D0) and its node lists / bit array.

   Data of this unit:
     .rodata 0x37BAF8 "StgTexture.c" (0xD)         emitted by func_001FC840
             0x37BB08 float[2] {-1, 1}            asm func_001FCFA0, via INCLUDE_RODATA
             0x37BB10 jump table (10 entries)      emitted by func_001FDD60
     .bss    0x5830F0 void * file, 0x5830F4 / 0x5830F8 / 0x5830FC int GS addresses
             (cleared together as 16 bytes) -- extern
     .sbss   0x39C5F0 u8 * bit array, 2 bits per object -- extern
   Scratchpad (0x70000000 + ofs, SPR() below): 0x158 packet pointer, 0x1D0 Obj70 array,
   0x1D4 / 0x1D8 / 0x1DC buffers (0x1DC = Row25 table of node lists), 0x1E0 0x50 bytes,
   0x760 TexRegs array / 0x764 count / 0x768, 0x888 mode, 0x88C index, 0xB50 table. */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "SecretsScene.h"
#include "ObjAction.h"
#include "Stage.h"
#include "Field.h"
#include "StgTexture.h"
#include "vu0.h"
#include "tu_00196E60.h"   /* the object slots and counters (batch 131) */
#include "tu_0024EDC0.h"   /* func_00250BF0, func_00250970 (batch 147) */
#include "tu_00204B00.h"   /* the stage object draws func_00205000 .. func_00207EB0 (batch 167) */
#include "tu_002081B0.h"   /* func_00208260, func_002082E0 / 8310 / 8340, func_00208390 (batch 181) */
#include "tu_002105B0.h"   /* func_00210650 / 0670 / 0690 (batch 247) */

/* a word of the scratchpad work area (0x70000000 + ofs) */
#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
#define SPR_ADDR(ofs) ((void *)(0x70000000 + (ofs)))

/* DMA packet write pointer at SPR 0x158: the original's packet macros [I: forms that match
   func_001FC430 - the 32-bit stores force a reload of the pointer, the 64-bit ones do not] */
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)
#define PKT64(a, b) do { u64 *_q = SPR(u64 *, 0x158); _q[0] = (a); _q[1] = (b); SPR(u64 *, 0x158) = _q + 2; } while (0)
/* ---- VU0 functions (batch 10, include/vu0.h) ---- */
typedef struct { f32 m[4][4]; } __attribute__((aligned(16))) StMat;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) StVec;
/* abs.s through asm, as fminf_ee; volatile: a plain asm is scheduled after the next constant */
static inline f32 fabsf_ee(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}


/* Obj70 (0x70-byte object, array at SPR 0x1D0): include/types.h */

/* 100-byte row of 25 ints, array at SPR 0x1DC */
typedef struct {
    int v[25];
} Row25;

/* list node walked by func_001FCB00: ObjNode, include/types.h */

/* offset table at the start of a loaded file: count, then offsets from the table start */
typedef struct {
    int count;
    int ofs[1];
} OfsTbl;

/* one texture entry of the stage texture file: type 2 has a second image */
typedef struct {
    int type;
    int ofs[2];         /* from the start of this entry */
} TexEnt;

/* 16 bytes per stage texture at SPR 0x760: two GS register values (d[0] from
   func_00107830, d[1] 0x60 or the second image's setting) */
typedef struct {
    u64 d[2];
} TexRegs;

/* TIM2 picture header (file + 0x10) */
typedef struct {
    u8 pad0[4];
    int f4;             /* 0x04 */
    u8 pad8[0x13 - 8];
    u8 f13;             /* 0x13 */
} Tim2Pic;

/* table at SPR 0xB50 */
typedef struct {
    u8 pad[2];
    u8 e[1];            /* 0x2 */
} TblB50;

extern void *D_005830F0[];
extern int D_005830F4[];
extern int D_005830F8[];
extern int D_005830FC[];
extern u8 *D_0039C5F0;

static void func_001FACE0(SecHit *o, void *b, int c);   /* b unused */
static int func_001FBB50(void *a, void *b, int c, float f);
static void func_001FD330(Obj70 *o);
static void func_001FBE10(void *a, void *b);
void *func_001FDAA0();   /* (Obj70 *o), K&R definition: see func_001FDC90 */
static void func_001FD8E0(Obj70 *o, void *sel);
static int func_001FD490(Obj70 *o, u16 *e, void *k, int f);
static u8 func_001FD5F0(Obj70 *o, u16 *e);
int func_001071B0(void *tim2);                                  /* "TIM2" header check */
/* func_00107790: types.h (batch 46) */
/* func_00107830: types.h (batch 46) */
static void func_001FC530(u64 *dst, u8 *tim2, u32 second);
static void func_001FC6A0(void *buf, int n);
void func_001FC720(OfsTbl *t);
static int func_001FCAA0(int a, int b);
static void func_001FCAD0(int a, int b, int c);
/* direction tables D_003772E0 / D_00377300: include/Field.h */

extern void func_002166E0(SecHit *, int);
//@ func_001FACE0 0x1FACE0
static void func_001FACE0(SecHit *o, void *b, int c) {
    o->f18.w = 0;
    o->f14 = 1.0f;
    vu0SubVector((void *)0x700006E0, o->f4, o->f0);
    SPR(f32, 0x700) = vu0Distance((void *)0x700006E0, (void *)0x700000C0);
    vu0Normalize((void *)0x700006F0, (void *)0x700006E0);
    if (!(0.1f <= vu0DistanceXZ((void *)0x700006E0, (void *)0x700000C0))) {
        o->f18.w = 0x8000;
    } else {
        SPR(u8, 0x708) = c ? 2 : 0;
        SPR(u8, 0x709) = func_00342130(o);
        if (SPR(u8, 0x709)) {
            func_00341980(o, 2);
            if (!c || !(D_004E2F70[0] & 8)) {
                func_002166E0(o, 0);
            }
        }
    }
}

//@ func_001FAEB0 0x1faeb0
void func_001FAEB0(void *a, void *b) {
    func_001FACE0(a, b, 1);
}

//@ func_001FAED0 0x1faed0
void func_001FAED0(void *a, int c) {
    func_001FACE0(a, NULL, c);
}

/* same hit test as SecretsScene func_001FAA80 (SecHit: include/types.h) */
//@ func_001FAEF0 0x1FAEF0
int func_001FAEF0(SecHit *o, int a) {
    o->f18.w = 0;
    o->f14 = 1.0f;
    vu0SubVector((void *)0x700006E0, o->f4, o->f0);
    vu0Normalize((void *)0x700006F0, (void *)0x700006E0);
    SPR(f32, 0x700) = vu0Distance((void *)0x700006E0, (void *)0x700000C0);
    SPR(u8, 0x708) = 0;
    SPR(int, 0x70C) = a;
    if (!(0.1f <= vu0DistanceXZ((void *)0x700006E0, (void *)0x700000C0))) {
        SPR(u8, 0x708) |= 1;
    }
    SPR(u8, 0x709) = func_00342130(o);
    if (SPR(u8, 0x709)) {
        func_002166E0(o, 3);
    }
    return SPR(int, 0x738) & 0x200;
}

/* box d (min @0, max @0x10) grown to take in point p */
static inline void st_BoxAddPoint(void *d, void *p)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf4, 0x0(%0)\n"
        "lqc2 $vf5, 0x10(%0)\n"
        "lqc2 $vf6, 0x0(%1)\n"
        "vmini.xyzw $vf7, $vf4, $vf6\n"
        "vmax.xyzw $vf8, $vf5, $vf6\n"
        "sqc2 $vf7, 0x0(%0)\n"
        "sqc2 $vf8, 0x10(%0)\n"
        VU0_RE : : "r"(d), "r"(p) : "memory");
}

/* an object's quad: two edges' end points */
typedef struct {
    u8 pad00[0x20];
    StVec a[2];         /* 0x20 */
    StVec b[2];         /* 0x40 */
} StQuad;
#define ST_HIT ((SecHit *)0x70000720)

//@ func_001FB080 0x1fb080
int func_001FB080(StQuad *o, Chara *c, int a) {
    StVec b[2];
    int i;
    ST_HIT->f8 = c;
    ST_HIT->fC = 0.0f;
    ST_HIT->f10 = 0.0f;
    ST_HIT->f18.w = 0;
    ST_HIT->f14 = 1.0f;
    vu0MinMaxVector(b, &o->b[0], &o->b[1]);
    st_BoxAddPoint(b, &o->a[0]);
    st_BoxAddPoint(b, &o->a[1]);
    ST_HIT->f0 = &b[0];
    ST_HIT->f4 = &b[1];
    SPR(u8, 0x708) = 0;
    SPR(u8, 0x709) = func_00342130(ST_HIT);
    SPR(int, 0x70C) = a;
    if (SPR(u8, 0x709)) {
        for (i = 0; i <= 3; i++) {
            ST_HIT->f0 = &o->b[i >> 1];
            ST_HIT->f4 = &o->a[i & 1];
            vu0SubVector((void *)0x700006E0, ST_HIT->f4, ST_HIT->f0);
            SPR(f32, 0x700) = vu0Distance((void *)0x700006E0, (void *)0x700000C0);
            if (0.1f <= SPR(f32, 0x700)) {
                vu0Normalize((void *)0x700006F0, (void *)0x700006E0);
                func_002166E0(ST_HIT, 3);
                if (SPR(int, 0x738) & 0x200) {
                    break;
                }
            }
        }
    }
    return SPR(int, 0x738) & 0x200;
}

int func_00190890(u8 *c, int k);                            /* tu_00190780.c */
//@ func_001FB290 0x1fb290
int func_001FB290(StVec *p, f32 r) {
    u8 c[2];
    f32 xz[2];
    StVec b[2];
    
    xz[0] = p->x;
    xz[1] = p->z;
    c[0] = (int)xz[0] / 5000;
    c[1] = (int)xz[1] / 5000;
    if (!func_00190890(c, 2)) {
        c[0]++;
        if (!func_00190890(c, 2)) {
            c[0]--;
            c[1]++;
            if (!func_00190890(c, 2)) {
                c[0]--;
                c[1]--;
                if (!func_00190890(c, 2)) {
                    c[0]++;
                    c[1]--;
                    if (!func_00190890(c, 2)) {
                        return 0;
                    }
                }
            }
        }
    }
    b[0].x = 5000.0f * (int)c[0];
    b[0].z = 5000.0f * (int)c[1];
    b[1].x = 5000.0f + b[0].x;
    b[1].z = 5000.0f + b[0].z;
    vu0GrowBoxXZ(b, b, r);
    return b[1].x > p->x && b[1].z > p->z && p->x > b[0].x && p->z > b[0].z;
}

/* the ray record (SecHit plus the hit point and normal; tu_00161xxx T161Ray), also at SPR 0x720 */
typedef struct {
    void *f0;           /* 0x00 from */
    void *f4;           /* 0x04 to */
    Chara *f8;          /* 0x08 */
    f32 fC;             /* 0x0C */
    f32 f10;            /* 0x10 */
    f32 f14;            /* 0x14 */
    union { int w; u8 b; } f18; /* 0x18 flags */
    f32 f1C;            /* 0x1C */
    StVec f20;          /* 0x20 hit point */
    StVec f30;          /* 0x30 hit normal */
} StRay;
#define ST_RAY ((StRay *)0x70000720)

//@ func_001FB4C0 0x1fb4c0
void func_001FB4C0(StRay *o) {
    StVec p;
    StVec q;
    int n;
    int i;
    f32 hit;
    vu0SubVector((void *)0x700006E0, o->f4, o->f0);
    SPR(f32, 0x700) = vu0Distance((void *)0x700006E0, (void *)0x700000C0);
    vu0Normalize((void *)0x700006F0, (void *)0x700006E0);
    SPR(u8, 0x708) = 0;
    o->f18.w = 0;
    o->f14 = 1.0f;
    if (!(0.1f <= SPR(f32, 0x700))) {
        SPR(u8, 0x709) = func_00342130((SecHit *)o);
        if (SPR(u8, 0x709)) {
            func_002166E0((SecHit *)o, 6);
        }
        if (!o->f18.b) {
            o->f18.w |= 0x8000;
        }
    } else {
        vu0CopyVector(&q, o->f0);
        ST_RAY->f0 = &p;
        ST_RAY->f4 = &q;
        hit = 0.0f;
        ST_RAY->f8 = o->f8;
        ST_RAY->fC = o->fC;
        ST_RAY->f10 = o->f10;
        n = (int)(0.0008f * SPR(f32, 0x700)) + 1;
        for (i = 0; i < n; i++) {
            vu0CopyVector(&p, &q);
            {
                void *a4 = o->f4;
                void *a0 = o->f0;
                vu0InterVector(&q, a4, a0, (f32)(i + 1) / (f32)n);
            }
            ST_RAY->f18.w = 0;
            ST_RAY->f14 = 1.0f;
            {
                void *d = (void *)0x700006E0;
                void *t4 = ST_RAY->f4;
                void *t0 = ST_RAY->f0;
                vu0SubVector(d, t4, t0);
            }
            SPR(f32, 0x700) = vu0Distance((void *)0x700006E0, (void *)0x700000C0);
            vu0Normalize((void *)0x700006F0, (void *)0x700006E0);
            SPR(u8, 0x709) = func_00342130((SecHit *)ST_RAY);
            if (SPR(u8, 0x709)) {
                func_00341980((SecHit *)ST_RAY, 1);
                func_002166E0((SecHit *)ST_RAY, 6);
                if (ST_RAY->f18.w & 0x100) {
                    hit = ST_RAY->f1C;
                    ST_RAY->f18.w = 0;
                    ST_RAY->f14 = 1.0f;
                }
                func_002166E0((SecHit *)ST_RAY, 1);
                if (ST_RAY->f18.b) {
                    break;
                }
            }
        }
        o->f18.w = ST_RAY->f18.w;
        o->f14 = ST_RAY->f14;
        vu0CopyVector(&o->f20, &ST_RAY->f20);
        vu0CopyVector(&o->f30, &ST_RAY->f30);
        if (hit != 0.0f) {
            o->f18.w |= 0x100;
            o->f1C = hit;
        }
    }
}

//@ func_001FB880 0x1fb880
int func_001FB880(void *a, void *b) {
    StVec p;
    StVec q;
    int n;
    int i;
    SPR(f32, 0x700) = vu0Distance(a, b);
    if (!(0.1f <= SPR(f32, 0x700))) {
        return 1;
    }
    vu0CopyVector(&q, a);
    ST_HIT->f0 = &p;
    ST_HIT->f4 = &q;
    ST_HIT->f8 = NULL;
    ST_HIT->fC = 45.0f;
    ST_HIT->f10 = 0.0f;
    SPR(u8, 0x708) = 0;
    n = (int)(0.0008f * SPR(f32, 0x700)) + 1;
    for (i = 0; i < n; i++) {
        vu0CopyVector(&p, &q);
        vu0InterVector(&q, b, a, (f32)(i + 1) / (f32)n);
        ST_HIT->f18.w = 0;
        ST_HIT->f14 = 1.0f;
        {
            void *d = (void *)0x700006E0;
            void *t4 = ST_HIT->f4;
            void *t0 = ST_HIT->f0;
            vu0SubVector(d, t4, t0);
        }
        SPR(f32, 0x700) = vu0Distance((void *)0x700006E0, (void *)0x700000C0);
        vu0Normalize((void *)0x700006F0, (void *)0x700006E0);
        SPR(u8, 0x709) = func_00342130(ST_HIT);
        if (SPR(u8, 0x709)) {
            p.y += -50.0f;
            q.y += -50.0f;
            func_00341980(ST_HIT, 0);
            func_002166E0(ST_HIT, 5);
            if (ST_HIT->f18.b) {
                break;
            }
            q.y -= -50.0f;
        }
    }
    return i == n;
}

//@ func_001FBB50 0x1fbb50
static int func_001FBB50(void *a, void *b, int c, float f) {
    StVec p;
    StVec q;
    int n;
    int i;
    SPR(f32, 0x700) = vu0Distance(a, b);
    if (!(0.1f <= SPR(f32, 0x700))) {
        return 1;
    }
    vu0CopyVector(&q, a);
    ST_HIT->f0 = &p;
    ST_HIT->f4 = &q;
    ST_HIT->f8 = NULL;
    ST_HIT->fC = f;
    ST_HIT->f10 = 0.0f;
    SPR(u8, 0x708) = 0;
    n = (int)(0.00099999993f * SPR(f32, 0x700)) + 1;
    for (i = 0; i < n; i++) {
        vu0CopyVector(&p, &q);
        vu0InterVector(&q, b, a, (f32)(i + 1) / (f32)n);
        ST_HIT->f18.w = 0;
        ST_HIT->f14 = 1.0f;
        {
            void *d = (void *)0x700006E0;
            void *t4 = ST_HIT->f4;
            void *t0 = ST_HIT->f0;
            vu0SubVector(d, t4, t0);
        }
        SPR(f32, 0x700) = vu0Distance((void *)0x700006E0, (void *)0x700000C0);
        vu0Normalize((void *)0x700006F0, (void *)0x700006E0);
        SPR(u8, 0x709) = func_00342130(ST_HIT);
        if (SPR(u8, 0x709)) {
            func_00341980(ST_HIT, c);
            func_002166E0(ST_HIT, 4);
            if (c == 3) {
                func_00341980(ST_HIT, 0);
            }
            if (ST_HIT->f18.b) {
                break;
            }
        }
    }
    return i == n;
}

//@ func_001FBE10 0x1fbe10
static void func_001FBE10(void *a, void *b) {
    StVec p;
    StVec q;
    int n;
    int i;
    vu0SubVector((void *)0x700006E0, b, a);
    SPR(f32, 0x700) = vu0Distance((void *)0x700006E0, (void *)0x700000C0);
    vu0Normalize((void *)0x700006F0, (void *)0x700006E0);
    SPR(u8, 0x708) = 0;
    vu0CopyVector(&q, a);
    ST_HIT->f0 = &p;
    ST_HIT->f4 = &q;
    ST_HIT->f8 = NULL;
    ST_HIT->fC = 40.0f;
    ST_HIT->f10 = 40.0f;
    n = (int)(0.0008f * SPR(f32, 0x700)) + 1;
    for (i = 0; i < n; i++) {
        vu0CopyVector(&p, &q);
        vu0InterVector(&q, b, a, (f32)(i + 1) / (f32)n);
        ST_HIT->f18.w = 0;
        ST_HIT->f14 = 1.0f;
        {
            void *d = (void *)0x700006E0;
            void *t4 = ST_HIT->f4;
            void *t0 = ST_HIT->f0;
            vu0SubVector(d, t4, t0);
        }
        SPR(f32, 0x700) = vu0Distance((void *)0x700006E0, (void *)0x700000C0);
        SPR(u8, 0x709) = func_00342130(ST_HIT);
        if (SPR(u8, 0x709)) {
            func_002166E0(ST_HIT, 2);
        }
    }
}

//@ func_001FC070 0x1fc070
static void func_001FC070(int a) {
    Chara *c;
    if (!(D_004E2F70[0] & 0x100000) && a != 4) {
        c = func_001FA680();
        if (c) {
            func_001FBE10(&c->f90, (u8 *)D_0039C4C0 + 0x1C0);
            c = &D_00484350[0];
        } else if (a == 3) {
            c = &D_00484350[1];
        } else {
            c = &D_00484350[0];
        }
        func_001FBE10(&c->f90, (u8 *)D_0039C4C0 + 0x1C0);
    }
}

//@ func_001FC110 0x1fc110
void func_001FC110(void *a, void *b) {
    func_001FBB50(a, b, 0, 45.0f);
}

//@ func_001FC140 0x1fc140
void func_001FC140(void *a, void *b) {
    func_001FBB50(a, b, 3, 145.0f);
}

//@ func_001FC170 0x1fc170
int func_001FC170(void *a, void *b) {
    StVec p;
    StVec q;
    int n;
    int i;
    SPR(f32, 0x700) = vu0Distance(a, b);
    if (!(0.1f <= SPR(f32, 0x700))) {
        return 1;
    }
    vu0CopyVector(&q, a);
    ST_HIT->f0 = &p;
    ST_HIT->f4 = &q;
    ST_HIT->f8 = NULL;
    ST_HIT->fC = 10.0f;
    ST_HIT->f10 = 0.0f;
    SPR(u8, 0x708) = 0;
    n = (int)(0.0008f * SPR(f32, 0x700)) + 1;
    for (i = 0; i < n; i++) {
        vu0CopyVector(&p, &q);
        vu0InterVector(&q, b, a, (f32)(i + 1) / (f32)n);
        ST_HIT->f18.w = 0;
        ST_HIT->f14 = 1.0f;
        {
            void *d = (void *)0x700006E0;
            void *t4 = ST_HIT->f4;
            void *t0 = ST_HIT->f0;
            vu0SubVector(d, t4, t0);
        }
        SPR(f32, 0x700) = vu0Distance((void *)0x700006E0, (void *)0x700000C0);
        vu0Normalize((void *)0x700006F0, (void *)0x700006E0);
        SPR(u8, 0x709) = func_00342130(ST_HIT);
        if (SPR(u8, 0x709)) {
            func_00341980(ST_HIT, 2);
            func_002166E0(ST_HIT, 0);
            if (ST_HIT->f18.b) {
                break;
            }
        }
    }
    return i == n;
}

//@ func_001FC400 0x1fc400
int func_001FC400(int i) {
    TblB50 *t = SPR(TblB50 *, 0xB50);
    int k;
    if (i == 0) {
        return 15;
    }
    k = i - 1; /* a separate index keeps "addiu -1; addu; lbu 2" (t->e[i - 1] folds to +1) */
    return t->e[k];
}

//@ func_001FC430 0x1fc430
void func_001FC430(u64 *tex) {
    PKTDMA(0x10000003, 0);                  /* DMA cnt, 3 qwords */
    PKT32(0x11000000);                      /* VIF FLUSH */
    PKT32(0x50000003);                      /* VIF DIRECT 3 */
    PKT64(0x1000000000008002, 0xE);         /* GIFtag NLOOP 2, EOP, A+D */
    PKT64(tex[1], 0x14);                    /* TEX1_1 */
    PKT64(tex[0], 6);                       /* TEX0_1 */
}

//@ func_001FC4D0 0x1fc4d0
void func_001FC4D0(void) {
    if (SPR(void *, 0x760)) {
        func_00102E90(SPR(void *, 0x760));
        SPR(void *, 0x760) = NULL;
    }
    if (D_005830F0[0]) {
        func_00102E90(D_005830F0[0]);
        D_005830F0[0] = NULL;
    }
}

//@ func_001FC530 0x1fc530
static void func_001FC530(u64 *dst, u8 *tim2, u32 second) {
    Tim2Pic *pic = (Tim2Pic *)(tim2 + 0x10);
    int vram;
    int cbp;
    int dummy;
    if (!func_001071B0(tim2)) {
        return;
    }
    vram = D_005830F4[0];
    if (pic->f4) {
        if (pic->f13 == 5) {
            cbp = D_005830FC[0];
            func_00107790(tim2, vram, cbp, D_005830F4, D_005830FC);
        } else {
            cbp = D_005830F8[0];
            func_00107790(tim2, vram, cbp, D_005830F4, D_005830F8);
            if (!(D_005830F8[0] & 3)) {
                D_005830F8[0] -= 8;
            }
        }
    } else {
        cbp = D_005830F8[0];
        func_00107790(tim2, vram, cbp, D_005830F4, &dummy);
    }
    if (second) {
        dst[1] = ((u64)second << 2) | 0x1E8B00080360;
    } else {
        dst[0] = func_00107830(tim2, vram, cbp);
        dst[1] = 0x60;
    }
}

//@ func_001FC6A0 0x1fc6a0
static void func_001FC6A0(void *buf, int n) {
    D_005830F4[0] = 0x1920;
    D_005830FC[0] = 0x3DD0;
    D_005830F8[0] = 0x3ECC;
    SPR(int, 0x768) = 0;
    if (n) {
        D_005830F0[0] = buf;
        SPR(int, 0x764) = n;
        SPR(void *, 0x760) = func_00102D00(n * 16);
    }
    func_00118BC0(SPR(void *, 0x760), SPR(int, 0x764) * 16);
}

//@ func_001FC720 0x1fc720
void func_001FC720(OfsTbl *tbl) {
    OfsTbl *t;
    u64 *dst;
    u32 i;
    TexEnt *e;
    if (tbl) {
        t = tbl;
    } else {
        u8 *h;
        func_001FC6A0(NULL, 0);
        h = D_005830F0[0];
        if (D_004E2DC8[0] == 4) {
            t = (OfsTbl *)(((OfsTbl *)h)->ofs[1] + (u32)h);
        } else {
            t = (OfsTbl *)(((OfsTbl *)h)->ofs[0] + (u32)h);
        }
    }
    /* indexed, not pointer IVs: MWCC makes the i*16 and t+4i IVs itself (statement
       order decides their registers) */
    for (i = 0; i < SPR(u32, 0x764); i++) {
        dst = SPR(TexRegs *, 0x760)[i].d;
        e = (TexEnt *)(t->ofs[i] + (u32)t);
        func_001FC530(dst, (u8 *)(e->ofs[0] + (u32)e), 0);
        if (e->type == 2) {
            func_001FC530(dst, (u8 *)(e->ofs[1] + (u32)e), 1);
        }
    }
}

/* stg_cur(): include/types.h */

//@ func_001FC840 0x1fc840
void func_001FC840(void) {
    int idx;
    int k;
    Info64 *r; /* through a record pointer: k*5 reuses k's register, table load into v0 */
    int old;
    OfsTbl *t;
    func_00118BC0(SPR_ADDR(0x760), 0x10);
    func_00118BC0(D_005830F0, 0x10);
    if (D_004E2DC0[0] == 2) {
        idx = D_004E2DDC[0] - 5;
    } else {
        k = stg_cur();
        if (D_004E2DC0[0] == 2) {
            k = 0x54;
        } else if (D_004E2DC0[0] == 3) {
            k = 0x55;
        }
        r = &D_004C7844[0][k];
        idx = r->f2;
    }
    if (D_004E2DC0[0] != 3) {
        old = func_00102FD0(0);
        t = func_001026A0(1, idx + 0x58D, NULL, 1, 0, 0, "StgTexture.c", 0x108);
        func_00102FD0(old);
        func_001FC6A0(NULL, t->count);
        func_001FC720(t);
        old = func_00102FD0(0);
        func_00102E90(t);
        func_00102FD0(old);
    } else {
        /* mode 3: the file stays loaded (func_001FC6A0 keeps it in D_005830F0) */
        t = func_001026A0(1, idx + 0x58D, NULL, 1, 0, 0, "StgTexture.c", 0x118);
        func_001FC6A0(t, ((OfsTbl *)(t->ofs[0] + (u32)t))->count);
    }
}

//@ func_001FC9F0 0x1fc9f0
void func_001FC9F0(u32 a, u32 b) {
    u32 n = (a << 1) + b; /* a * 2 + b swaps the addu operands */
    D_0039C5F0[n >> 3] |= (u8)(1 << (n & 7));
}

//@ func_001FCA30 0x1fca30
int func_001FCA30(u32 a, u32 b) {
    u32 n = (a << 1) + b;
    u8 *p = D_0039C5F0 + (n >> 3);
    return *p & (u8)(1 << (n & 7));
}

//@ func_001FCA60 0x1fca60
void func_001FCA60(void) {
    /* clear the bit array: 2 bits per entry, in 16-byte units (one expression: split into
       statements, MWCC folds ">> 4 << 4" into "& -16") */
    func_00118920(D_0039C5F0, (((func_00196F70() * 2 + 7) >> 3) + 15) >> 4 << 4 >> 4);
}

//@ func_001FCAA0 0x1fcaa0
static int func_001FCAA0(int a, int b) {
    return SPR(Row25 *, 0x1DC)[b].v[a];
}

//@ func_001FCAD0 0x1fcad0
static void func_001FCAD0(int a, int b, int c) {
    SPR(Row25 *, 0x1DC)[b].v[a] = c;
}

//@ func_001FCB00 0x1fcb00
int func_001FCB00(ObjNode *list) {
    ObjNode *n = list; /* the copy gives "beqz a0; daddu s0,a0" (testing the parameter) */
    while (n) {
        Obj70 *o = &SPR(Obj70 *, 0x1D0)[n->id];
        int r = func_002081B0(o->f54, 7);
        if (r && r - 1 == 0x17) {
            return o->f5A;
        }
        n = n->next;
    }
    return 0xFF;
}

/* starts the drawing of one stage view: the per-view set-up calls, four of them told whether the
   view's value D_0039C648 is still under 1.0 (never in modes 2 and 3) */
//@ func_001FCB90 0x1fcb90
void func_001FCB90(void) {
    int mode = SPR(int, 0x888);
    int f = 0;
    int a = !((0xC >> mode) & 1);
    if (a) {
        int k = SPR(volatile int, 0x88C);
        int b;
        b = D_0039C648[k] >= 1.0f;
        b = !b;
        if (b) {
            f = 1;
        }
    }
    func_001FC070(mode);
    func_00118920(SPR_ADDR(0x1E0), 0x50);
    SPR(int, 0x768) = 0;
    func_00206AA0(1, f);
    func_002066F0(f);
    func_002075F0(f);
    func_002068C0();
    func_00207EB0(f);
    func_00197400();
    if (!((0xD >> mode) & 1)) {
        func_00250BF0();
    }
    func_00206C70();
}

//@ func_001FCC90 0x1fcc90
void func_001FCC90(void) {
    SPR(int, 0x768) = 0;
    func_00206AA0(0, 0);
    func_002066F0(1);
    func_002069F0();
    if ((0xD >> SPR(int, 0x888)) & 1) {
        func_00250BF0();
    }
    func_00205000();
    func_00206C70();
}

//@ func_001FCD00 0x1fcd00
int func_001FCD00(void) {
    u32 n = func_00196F70();
    Obj70 *o = SPR(Obj70 *, 0x1D0);
    u32 i;
    for (i = 0; i < n; i++, o++) {
        if (o->f68 >= 0xC && o->f6B == 0x8F) {
            if (!func_001972D0(o)) {
                return 0;
            }
            o->f69 &= 0xF8;
            o->f6B = 0x90;
            return 1;
        }
    }
    return 0;
}

//@ func_001FCDA0 0x1fcda0
int func_001FCDA0(Chara *c) {
    u32 n = func_00196F70();
    Obj70 *o = SPR(Obj70 *, 0x1D0);
    u32 i;
    for (i = 0; i < n; i++, o++) {
        if (o->f68 >= 0xC && o->f6B == 0x8F) {
            if (!func_001972D0(o)) {
                return 0;
            }
            o->f69 &= 0xF8;
            o->f6B = c->f14E;
            return 1;
        }
    }
    return 0;
}

//@ func_001FCE50 0x1fce50
int func_001FCE50(void) {
    u32 n = func_00196F70();
    Obj70 *o = SPR(Obj70 *, 0x1D0);
    u32 i;
    for (i = 0; i < n; i++, o++) {
        if (o->f68 >= 0xC && o->f6B != 0x8F) {
            func_00197320(o);
            o->f69 |= 7;
            o->f6B = 0x8F;
            return 1;
        }
    }
    return 0;
}

//@ func_001FCEE0 0x1fcee0
int func_001FCEE0(Chara *c) {
    u32 n = func_00196F70();
    Obj70 *o = SPR(Obj70 *, 0x1D0);
    u32 i;
    for (i = 0; i < n; i++, o++) {
        if (o->f68 >= 0xC && o->f6B != 0x8F) {
            if (c && c->f11C) {
                func_00250970(o, &c->f90, c, 5);
            }
            func_00197320(o);
            o->f69 |= 7;
            o->f6B = 0x8F;
            return 1;
        }
    }
    return 0;
}

/* .rodata 0x37BB08 float[2] {-1, 1} of the asm func_001FCFA0 (splat keeps it in its own file) */
INCLUDE_RODATA("asm/nonmatchings/StgTexture", D_0037BB08);
extern const u8 D_0037BB08[];  /* float[2] {-1, 1}; mwccgap makes it const unsigned char[8] (guide: INCLUDE_RODATA for a table the C reads) */

typedef struct { StVec a, b; } StBox;
extern void func_00196DB0(StBox *d, Obj70 *o, void *s);
//@ func_001FCFA0 0x1fcfa0
void func_001FCFA0(Obj70 *o, int a) {
    StMat m;
    StMat r;
    int id = o->f54;
    Rec2081F0 *rec = func_002081F0(id);
    StBox *b = (StBox *)(SPR(u8 *, 0x1D4) + o->f56 * 0x20);
    u32 bits = o->f5C;
    StVec *v;
    u16 *e;
    u32 i;
    if (a) {
        o->f65 |= 0x10;
    } else if (func_002081B0(id, 2) == 2) {
        o->f65 |= 0x10;
    } else {
        o->f65 &= ~0x10;
    }
    for (e = rec->e, i = 0; i < 2; i++, e = func_002082B0(e)) {
        if (!(bits & (1 << i))) {
            continue;
        }
        v = func_00210650(*e);
        if (a) {
            func_00208390(&m, e);
            vu0Micro70(&r, (void *)0x70000000, 1.5707964f * ((const f32 *)D_0037BB08)[i]);
            vu0MulMatrix(&m, &m, &r);
            m.m[3][2] -= v[1].z - v[0].z;
            vu0CopyVector(&b->a, &v[0]);
            vu0CopyVector(&b->b, &v[1]);
            b->b.x -= 25.0f;
            b->a.x += 25.0f;
            vu0ApplyMatrix(&b->a, &m, &b->a);
            vu0ApplyMatrix(&b->b, &m, &b->b);
            func_00196DB0(b, o, b);
        } else {
            func_00208390(&m, e);
            vu0ApplyMatrix(&b->a, &m, &v[0]);
            vu0ApplyMatrix(&b->b, &m, &v[1]);
            func_00196DB0(b, o, b);
        }
        b++;
    }
}

//@ func_001FD2A0 0x1fd2a0
void func_001FD2A0(void) {
    u32 n = func_00196F70();
    Obj70 *o = SPR(Obj70 *, 0x1D0);
    u32 i;
    for (i = 0; i < n; i++, o++) {
        int r = func_002081B0(o->f54, 10);
        if (r && !func_002BB320(r)) {
            func_001FCFA0(o, o->f69 & 8);
        }
    }
}

//@ func_001FD330 0x1FD330
static void func_001FD330(Obj70 *o) {
    StMat m;
    f32 a = o->f50;
    if (!(0.05235988f <= fabsf_ee(a))) {
        o->f50 = 0.0f;
        o->f5B = 0;
    } else if (!(0.05235988f <= fabsf_ee(a - 1.5707964f))) {
        o->f50 = 1.5707964f;
        o->f5B = 3;
    } else if (!(0.05235988f <= fabsf_ee(1.5707964f + a))) {
        o->f50 = -1.5707964f;
        o->f5B = 1;
    } else if (!(0.05235988f <= fabsf_ee(a - 3.1415927f)) || !(0.05235988f <= fabsf_ee(3.1415927f + a))) {
        o->f50 = 3.1415927f;
        o->f5B = 2;
    }
    if (o->f5B != 4) {
        vu0Micro70(&m, (void *)0x70000000, o->f50);
        vu0TransMatrix(o, &m, (u8 *)o + 0x30);
    }
}

//@ func_001FD490 0x1FD490
static int func_001FD490(Obj70 *o, u16 *e, void *k, int f) {
    StMat m;
    StBox *b;
    int i;
    if (func_00197060()) {
        return func_00197010();
    }
    i = func_00197000();
    b = &SPR(StBox *, 0x1D4)[i];
    if (o->f56 == 0xFFFF) {
        o->f56 = i;
    }
    if (e) {
        func_00208390(&m, e);
        vu0ApplyMatrix(&b->a, &m, k);
        vu0ApplyMatrix(&b->b, &m, (StVec *)k + 1);
        func_00196DB0(b, o, b);
    } else {
        func_00196DB0(b, o, k);
    }
    if (f) {
        vu0GrowBoxXZ(b, b, 3.0f);
    }
    return func_00197010();
}

//@ func_001FD5F0 0x1fd5f0
static u8 func_001FD5F0(Obj70 *o, u16 *x) {
    int id = o->f54;
    u8 a = func_002082E0(x, func_002081B0(id, 1));
    u8 b = func_00208310(x, func_002081B0(id, 0));
    u8 c = func_00208340(x, func_002081B0(id, 2));
    u8 d = func_002081B0(id, 5);
    u8 e = func_002081B0(id, 4);
    u8 r = 0;
    int g = func_002081B0(id, 10);
    int t;
    if (e == 2) {
        return 0;
    }
    if (a != 0) { /* "!= 0" re-masks the u8 (andi), a bare "if (a)" does not */
        r |= 1;
    }
    if (a == 2) {
        r |= 2;
    }
    if (g) {
        t = func_002BB320(g);
        if (t == 0) {
            r |= 0x12;
        } else if (t == 1) {
            r |= 2;
        }
    }
    if (b == 2) {
        r |= 4;
    }
    if (c == 1) {
        r |= 8;
    }
    if (c == 2) {
        r |= 0x10;
    }
    if (d != 0) {
        r |= 0x20;
    }
    if (o->f58 != 0xFFFF) {
        r |= 0x80;
    }
    return r;
}

//@ func_001FD7C0 0x1fd7c0
static u8 func_001FD7C0(Obj70 *o, u16 *x) {
    int id = o->f54;
    u8 a = func_002082E0(x, func_002081B0(id, 1));
    u8 b = func_00208310(x, func_002081B0(id, 0));
    u8 c = func_00208340(x, func_002081B0(id, 2));
    u8 d = func_002081B0(id, 6);
    u8 e = func_002081B0(id, 4);
    u8 r = 0; /* after the last call: lands in the delay slot of the "e == 2" test */
    if (e == 2) {
        return r;
    }
    if (b == 1) {
        if (a != 2) {
            r |= 1;
        }
        if (c == 1) {
            r |= 0x40;
        }
    }
    if (d != 15) {
        r |= 2;
    }
    return r;
}

//@ func_001FD8E0 0x1fd8e0
static void func_001FD8E0(Obj70 *o, void *sel) {
    int id = o->f54;
    Rec2081F0 *s = func_002081F0(id);
    int r = func_002081B0(id, 10); /* int: stays in a0 for func_002BB320(r) */
    u8 f;
    if (o->f5C == 0) {
        if ((u8)func_002081B0(id, 2) == 4) {
            func_001FD490(o, NULL, (u8 *)s + 0x10, 0);
            o->f66 = 1;
            o->f65 |= 0x10;
        }
        return;
    }
    if (o->f5B == 4 || !sel) {
        o->f66 = 5;
        return;
    }
    if (r && (u32)func_002BB320(r) < 2) {
        o->f66 = 5;
        return;
    }
    if (o->f65) {
        f = o->f65;
        if (f & 2) {
            o->f66 = 2;
        } else if (f & 4) {
            if (f & 1) {
                o->f66 = 3;
            } else {
                o->f66 = 4;
            }
        } else if (f & 1) {
            if (o->f64 & 1) {
                o->f66 = 2;
            } else {
                o->f66 = 1;
            }
        } else {
            if (o->f64 & 1) {
                o->f66 = 0;
            } else {
                o->f66 = 1;
            }
        }
    }
    if (o->f64) {
        o->f64 |= 4;
    }
}

/* func_001FDAA0 (Obj70 *o), K&R definition (func_001FDC90 calls it without an argument).
   The stack slot of the spilled return value (0xD0, the bottom of its 16-byte area; a plain
   `ret = p` / `ret = NULL` gave a 4-byte home at 0xDC): a block-local r takes p or NULL on the
   two arms and is copied into ret after them - a value merging two named variables gets a
   16-byte allocator slot at +0 (batch 98's lead, matched in batch 103). */
//@ func_001FDAA0 0x1FDAA0
void *func_001FDAA0(o)
    Obj70 *o;
{
    Rec2081F0 *s = func_002081F0(o->f54);
    u16 *p = s->e;
    int sel = 0xFFFF;
    void *ret = NULL;
    u32 i;
    u32 n;
    u8 a;
    u8 b;
    u8 *k;
    u8 *q;
    u32 j;
    for (i = 0; i < s->f4; i++, p = func_002082B0(p)) {
        n = func_00210670(*p);
        a = func_001FD7C0(o, p);
        b = func_001FD5F0(o, p);
        if (n) {
            o->f65 |= b;
            o->f64 |= a;
            if (a != 0 || (b & ~0x80)) {
                k = func_00210650(*p);
                q = func_00210690(*p);
                for (j = 0; j < n; j++, k += 0x20) {
                    void *r;
                    o->f5C |= 1 << i;
                    if (q[j] == 4 && sel == 0xFFFF) {
                        sel = func_001FD490(o, p, k, a || (b & 4));
                        r = p;
                    } else {
                        func_001FD490(o, p, k, a || (b & 4));
                        r = NULL;
                    }
                    ret = r;
                }
            }
        }
    }
    return ret;
}

//@ func_001FDC90 0x1fdc90
static int func_001FDC90(Obj70 *o) {
    if (func_00208260(o->f54)) {
        u8 r = func_002081B0(o->f54, 10);
        if (r == 0x1C) {
            o->f68 = 0xE;
        } else if (r == 0x23) {
            o->f68 = 0xC;
        } else if (r == 0x40) {
            o->f68 = 0xD;
        } else {
            o->f68 = 0xF;
        }
        o->f69 |= 7;
        return 0;
    }
    func_001FD330(o);
    /* the original calls func_001FDAA0(o) without setting a0: its static callee
       func_001FD330 (still asm here) left a0 = o. func_001FDAA0 has no prototype (K&R
       definition) so the call without the argument compiles. */
    func_001FD8E0(o, func_001FDAA0());
    return 1;
}

//@ func_001FDD60 0x1fdd60
static void func_001FDD60(Obj70 *o, int flag, int x, int y, u8 dir) {
    u8 r = func_002081B0(o->f54, 3);
    u8 d;
    if (r == 0xFF) {
        /* the empty cases make it a 10-entry jump table (jtbl_0037BB10) */
        switch (dir) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 8:
            break;
        case 5:
            dir = 1;
            break;
        case 6:
            dir = 2;
            break;
        case 7:
            dir = 3;
            break;
        case 9:
            dir = 0;
            break;
        }
    }
    o->f61 = dir;
    if (D_004E2DC0[0] != 2 && !flag) {
        d = func_00194D70(x, y);
        if (d != 8) {
            x += D_003772E0[d];
            y += D_00377300[d];
            if (func_00194690(x, y)) {
                o->f62 = d;
                o->f63 = func_00194DB0(x, y);
            }
        }
    }
}

//@ func_001FDEB0 0x1fdeb0
static u8 func_001FDEB0(Obj70 *o, int a, int b, int c, int d) {
    ObjNode *e;
    ObjNode *p;
    u8 f = o->f64; /* declared last: s0 */
    if (func_00197060()) {
        func_00196FB0();
        return 0;
    }
    e = (ObjNode *)(SPR(u8 *, 0x1D8) + func_00196FA0() * 8);
    p = func_00194990(a, b, c);
    if (o->f65) {
        f |= 0x80;
    }
    e->id = func_00196F70();
    if (!p) {
        if (a || D_004E2DC0[0] == 2) {
            f = func_00194C60(a, b, c, e, f);
        } else {
            f = func_00194BE0(b, c, e, f, d);
        }
    } else {
        while (p->next) {
            p = p->next;
        }
        p->next = e;
        if (a || D_004E2DC0[0] == 2) {
            f = func_00194C60(a, b, c, NULL, f);
        } else {
            f = func_00194BE0(b, c, NULL, f, d);
        }
    }
    func_00196FB0();
    return f;
}

//@ func_001FE070 0x1fe070
static void func_001FE070(Obj70 *o, int a, int b) {
    ObjNode *e;
    ObjNode *p;
    if ((u8)func_002081B0(o->f54, 3) >= 10) {
        if (func_00197060()) {
            func_00196FB0();
            return;
        }
        e = (ObjNode *)(SPR(u8 *, 0x1D8) + func_00196FA0() * 8);
        p = (ObjNode *)func_001FCAA0(a, b);
        e->id = func_00196F70();
        if (!p) {
            func_001FCAD0(a, b, (int)e);
        } else {
            while (p->next) {
                p = p->next;
            }
            p->next = e;
        }
        func_00196FB0();
    }
}

int func_002F4F20(int k, QVec *pos, QVec *dir, f32 y);  /* tu_002F3C20.h */
//@ func_001FE170 0x1fe170
static int func_001FE170(Obj70 *o) {
    int k;
    StMat m;
    Rec2081F0 *r = func_002081F0(o->f54);
    int key = func_002081B0(o->f54, 7);
    u16 *e = r->e;
    QVec *v;
    
    u32 i;
    if (r->f2 == 0) {
        return 0;
    }
    if (key == 0) {
        return 0;
    }
    k = key - 1;
    if (func_00197060()) {
        return k == 0x17;
    }
    for (i = 0; i < r->f4; i++, e = func_002082B0(e));
    v = (QVec *)e;
    for (i = 0; i < r->f2; i++) {
        vu0TransMatrix(&m, (void *)0x70000000, v++);
        vu0MulMatrix(&m, o, &m);
        if (i == 0) {
            o->f5A = func_002F4F20(k, (QVec *)m.m[3], v++, o->f50);
        } else {
            func_002F4F20(k, (QVec *)m.m[3], v++, o->f50);
        }
    }
    return k == 0x17;
}

/* min.s through asm (func_001FE330) */
static inline f32 st_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* Matched with an optimizer pragma (batch 138 sweep, applied in batch 139): without it the
   min.s results of the first func_001946E0 call get other FPRs (95.2%). The pragma may stand
   for a source spelling nobody has found. */
#pragma push
#pragma opt_dead_assignments off
//@ func_001FE330 0x1fe330
static void func_001FE330(Obj70 *o, u8 *out, int flag) {
    u8 k0[2];
    u8 k1[2];
    StBox b;
    StVec c;
    int x, z;
    Rec2081F0 *r = func_002081F0(o->f54);
    func_00196DB0(&b, o, (u8 *)r + 0x10);
    vu0InterVector((u8 *)o + 0x40, &b.a, &b.b, 0.5f);
    vu0ScaleVector(&b.a, &b.a, 0.02f / 10.0f);
    vu0ScaleVector(&b.b, &b.b, 0.02f / 10.0f);
    vu0GrowBoxXZ(&b, &b, flag ? 0.5f : -0.0001f);
    vu0InterVector(&c, &b.a, &b.b, 0.5f);
    x = st_min(b.a.x, 249.0001f);
    z = st_min(b.a.z, 249.0001f);
    func_001946E0(k0, x, z);
    func_001946E0(k1, (int)st_min(b.b.x, 249.0001f), (int)st_min(b.b.z, 249.0001f));
    func_001946E0(out, (int)st_min(c.x, 249.0001f), (int)st_min(c.z, 249.0001f));
    o->f6C = k0[0];
    o->f6D = k0[1];
    o->f6E = k1[0];
    o->f6F = k1[1];
}
#pragma pop

//@ func_001FE520 0x1fe520
static void func_001FE520(Obj70 *o) {
    int id = o->f54;
    Rec2081F0 *s = func_002081F0(id);
    int r = func_002081B0(id, 9);
    u16 *p = s->e;
    u32 i;
    u32 j;
    u32 n;
    u8 *q;
    if (D_004E2DC0[0] == 3) {
        return;
    }
    if (D_004E2DC0[0] == 2) {
        for (i = 0; i < s->f4; i++, p = func_002082B0(p)) {
            n = func_00210670(*p);
            q = func_00210690(*p);
            for (j = 0; j < n; j++) {
                if (q[j] <= 3) {
                    func_00197570(o);
                    break;
                }
            }
            if (n > j) { /* "j < n" compares into v1, the original uses at */
                break;
            }
        }
    }
    if (r && r - 1 != 2) {
        func_001975E0(o);
    }
}

u16 func_0024EF60(Obj70 *o);            /* tu_0024EDC0.c */
int func_00196F80(void);                /* tu_00196E60.c */
//@ func_001FE660 0x1fe660
int func_001FE660(int id, QVec *v, f32 f, int k) {
    u8 out[2];
    Obj70 tmp;
    StMat m;
    StVec p;
    Obj70 *o;
    int r1;
    int x;
    int z;
    int r2;
    vu0CopyVector(&p, v);
    if ((u8)k != 0) {
        p.y += func_00193780((u8)k);
    }
    vu0Micro70(&m, (void *)0x70000000, f);
    vu0TransMatrix(&m, &m, &p);
    if (func_00197060()) {
        o = &tmp;
        func_00118BC0(o, 0x70);
    } else {
        o = &SPR(Obj70 *, 0x1D0)[func_00196F70()];
    }
    vu0CopyMatrix(o, &m);
    o->f50 = f;
    o->f54 = id;
    o->f56 = 0xFFFF;
    o->f5A = 0xFF;
    o->f5B = 4;
    o->f60 = k;
    o->f62 = 8;
    o->f6A = 0xFF;
    o->f6B = 0x8F;
    if (func_00197060()) {
        o->f58 = 0xFFFF;
    } else {
        o->f58 = func_0024EF60(o);
    }
    r1 = func_001FDC90(o);
    r2 = func_001FE170(o);
    func_001FE330(o, out, r2);
    if (r1) {
        for (z = o->f6D; z <= o->f6F; z++) {
            for (x = o->f6C; x <= o->f6E; x++) {
                u8 d = func_001FDEB0(o, (u8)k, x, z, r2);
                if (out[0] == x && out[1] == z) {
                    func_001FDD60(o, (u8)k, x, z, d);
                }
            }
        }
        for (z = o->f6D / 10; z <= o->f6F / 10; z++) {
            for (x = o->f6C / 10; x <= o->f6E / 10; x++) {
                func_001FE070(o, x, z);
            }
        }
    }
    if (func_00197060()) {
        return 0;
    }
    func_001FE520(o);
    return func_00196F80();
}

//@ func_001FE9B0 0x1fe9b0
void func_001FE9B0(void) {
    if (D_0039C5F0) {
        func_00102E90(D_0039C5F0);
        D_0039C5F0 = NULL;
    }
    if (SPR(void *, 0x1DC)) {
        func_00102E90(SPR(void *, 0x1DC));
        SPR(void *, 0x1DC) = NULL;
    }
    if (SPR(void *, 0x1D8)) {
        func_00102E90(SPR(void *, 0x1D8));
        SPR(void *, 0x1D8) = NULL;
    }
    if (SPR(void *, 0x1D4)) {
        func_00102E90(SPR(void *, 0x1D4));
        SPR(void *, 0x1D4) = NULL;
    }
    if (SPR(void *, 0x1D0)) {
        func_00102E90(SPR(void *, 0x1D0));
        SPR(void *, 0x1D0) = NULL;
    }
}

//@ func_001FEA60 0x1fea60
void func_001FEA60(u32 n, u32 m, u32 k) {
    u32 bits = (((n * 2 + 7) >> 3) + 15) & ~15;
    if (D_004E2DC0[0] != 2 || D_004E2FA8[0] % 5 == 0) {
        SPR(Obj70 *, 0x1D0) = func_00102D00(n * sizeof(Obj70));
        SPR(void *, 0x1D4) = func_00102D80(16, k * 32);
        SPR(void *, 0x1D8) = func_00102D00(m * 8);
        SPR(void *, 0x1DC) = func_00102D00(0x9C4);
        D_0039C5F0 = func_00102D80(16, bits);
    }
    func_00118BC0(SPR(void *, 0x1D0), n * sizeof(Obj70));
    func_00118BC0(SPR(void *, 0x1D8), m * 8);
    func_00118BC0(SPR(void *, 0x1D4), k * 32);
    func_00118BC0(SPR(void *, 0x1DC), 0x9C4);
    func_00118BC0(D_0039C5F0, bits);
}
