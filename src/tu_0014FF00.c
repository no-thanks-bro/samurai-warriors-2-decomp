/* tu_0014FF00: written from scratch as a staging file (batch 256). The file map's row
   tu_0014FF00 (0x14FF00-0x151020, 17 functions), between src/tu_00147B30.c (the model
   module) and src/tu_00151020.c (the character action code). Boundary: docs/notes/batch256.md,
   "Unit boundary: tu_0014FF00".

   Two halves:
   - 0x14FF00-0x150660, the tail of the model module: VIF / GIF packets written at the
     scratchpad packet pointer (SPR 0x158) - the light matrices (func_0014FF00, the same
     libvu0 builders as tu_00147B30's func_00149960), the ambient colour (func_00150010),
     the camera block (func_00150080: the shared .data DMA chain D_00362D80, the depth
     scale D_0047C0D0, the camera vector and matrix), the VU1 microprogram uploads
     (func_001501D0 / func_00150280 / func_00150330: DMA ref tags over the vu_microcode_2
     block), the GS test / alpha / z-buffer A+D packets (func_001504B0 / func_00150590),
     and the model instance's model pointer (func_00150070).
   - 0x150660-0x151020, character (Chara, types.h) helpers: the stick direction relative to
     the facing as four flag bits of f13C (func_00150660 / func_00150980: eight 44-degree
     sectors), the flag masks (func_00150CC0 / func_00150CE0), the motion animations of
     the two 0x70 slots at Chara + 0x290 / + 0x300 (func_00150D00), and the clear of the
     movement block (func_00150DE0 releases its effects first, func_00150EF0 does not;
     func_00150F80 also clears the lock-on and the grab links).

   Data used:
     .data 0x362D80-0x362DC0 (the file map's tu_0014FF00 .data row): D_00362D80, the four
           qwords func_00150080 sends by a DMA ref tag - extern (only that function)
     .bss  0x47C0D0-0x47C0E0 (the file map's tu_0014FF00 .bss row): D_0047C0D0, a QVec whose
           w func_00150080 sets before sending it (a function-local static in the original) - extern const (only that function)
     .vudata 0x370100-0x374210 (vu_microcode_2): the labels D_00370F00 .. D_00374210 that
           bound the three microprograms - extern
     .bss D_004C45F8 / D_004C4608 (MotionManager.c's D_004C45D0 records, 0xD0 each:
           members s20.f8 / s30.f8), D_004BD2F0 (MotionManager.h's effect pool) - extern */

#include "common.h"
#include "types.h"          /* Chara, Mov, Act, QVec, func_00118950 (fill) */
#include "macros.h"         /* SPR */
#include "vu0.h"
#include "model.h"          /* ModelInst, Model, func_00150070, func_0014FF00 */
#include "MotionManager.h"  /* Eff, D_004BD2F0 */
#include "tu_00100DE0.h"    /* func_00100FB0 (z buffer base) */
#include "tu_001D5740.h"    /* func_001D59D0 */

/* ---- types ---- */

typedef struct { QVec r[4]; } T14FMat;

/* the per-player camera (types.h's Rec240, 0x240) as far as this unit reads it */
typedef struct {
    u8 pad000[0x80];
    T14FMat m80;            /* 0x080 */
    T14FMat mC0;            /* 0x0C0 */
    T14FMat m100;           /* 0x100 */
    u8 pad140[0x80];
    QVec v1C0;              /* 0x1C0 */
    u8 pad1D0[0x40];
    f32 f210;               /* 0x210 depth scale */
    u8 pad214[0x2C];
} T14FCam;

/* an animation entry (0x20) of MotionManager.c's tables */
typedef struct { u8 pad[0x20]; } T14FAnm;

/* the record of D_004C45D0[] (MotionManager.c's MmRec, 0xD0) seen from its member f8 */
typedef struct {
    T14FAnm *f0;            /* 0x00 the animation table */
    u8 pad04[0xCC];
} T14FSet;

/* an animation slot of a character (0x70; Chara + 0x290 / + 0x300) */
typedef struct {
    u8 pad00[0x4C];
    s8 b4C_0 : 1;           /* 0x4C */
    s8 b4C_1 : 1;
    s8 b4C_2 : 1;           /* follows the action's animation */
    u8 pad4D[0x13];
    T14FAnm *f60;           /* 0x60 */
    int f64;                /* 0x64 frame */
    u8 pad68[8];
} T14FSlot;

/* the motion set (Chara.f110; tu_00151020.c's MotSet) */
typedef struct {
    u8 pad00[8];
    Act *f08;               /* 0x08 the action table (its first entry: the idle action) */
    u8 pad0C[0x10];
    u8 f1C;                 /* 0x1C character id */
} T14FMot;

/* the current action record (types.h's Act) with the two animation ids */
typedef struct {
    u8 pad00[8];
    u16 f08;                /* 0x08 slot 0x300 animation, 0xFFFF = none */
    u16 f0A;                /* 0x0A slot 0x290 animation, 0xFFFF = none */
} T14FAct;

/* the movement block (types.h's Mov) with the members its clear sets */
typedef struct {
    u8 pad00[0x30];
    Act *f30;               /* 0x30 current action */
    u8 pad34[0x20];
    f32 f54;                /* 0x54 */
    u8 pad58[0x20];
    s16 f78;                /* 0x78 effect id, -1 = none */
    u8 pad7A[6];
    s16 f80[6];             /* 0x80 effect ids, -1 = free */
    u8 pad8C[8];
    u8 f94;                 /* 0x94 */
    u8 f95;                 /* 0x95 */
    u8 pad96[2];
    u16 f98;                /* 0x98 */
    u8 pad9A[0x16];
} T14FMov;

#define T14F_PKT SPR(u32 *, 0x158)
#define T14F_PKT32(v) (*T14F_PKT++ = (v))
#define T14F_PKTDMA(w0, w1) do { u32 *_p = T14F_PKT; _p[0] = (w0); _p[1] = (w1); T14F_PKT = _p + 2; } while (0)
/* DMA ref tag over a VU1 microprogram from s to e (qword count rounded up) */
#define T14F_REF(s, e) ((((u32)((e) - (s)) + 15) >> 4) | 0x30000000)
#define T14F_SLOT(c, ofs) ((T14FSlot *)((u8 *)(c) + (ofs)))
#define T14F_MOV(c) ((T14FMov *)&(c)->m)
#define T14F_MOT(c) ((T14FMot *)(c)->f110)

/* ---- data (extern) ---- */

extern u8 D_00362D80[];     /* .data: DMA chain of 4 qwords */
extern const QVec D_0047C0D0;     /* .bss */
extern u8 D_00370F00[];     /* .vudata microprogram bounds */
extern u8 D_00371F58[];
extern u8 D_00372000[];
extern u8 D_003730E8[];
extern u8 D_00373100[];
extern u8 D_00374210[];
extern T14FSet D_004C45F8[];    /* MotionManager.c D_004C45D0[].s20.f8 */
extern T14FSet D_004C4608[];    /* MotionManager.c D_004C45D0[].s30.f8 */

/* ---- functions ---- */

void func_001434E8(void *d, const void *s, const void *a, const void *b);                 /* libvu0 (gcc) */
void func_001435A8(void *d, const void *s, const void *a, const void *b, const void *c);  /* libvu0 (gcc) */
void func_001B4A30(Eff *p);
int func_0016AF20(Chara *o);
Chara *func_0016B030(Chara *o);

/* the other global functions: include/model.h (batch 251) */
void func_00150080(T14FCam *cam);
void func_00150330(T14FCam *cam);

static inline f32 t14f_fabs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* the lights: two 4 x 4 blocks built by the libvu0 functions, sent to VU1 0x0B */
//@ func_0014FF00 0x14ff00
void func_0014FF00(const float (*l0)[4], const float (*l1)[4], const float *l2) {
    T14FMat a;
    T14FMat b;
    func_001434E8(&a, l0[0], l0[1], l0[2]);
    func_001435A8(&b, l1[0], l1[1], l1[2], l2);
    T14F_PKTDMA(0x10000008, 0);
    T14F_PKT32(0);
    T14F_PKT32(0x6C08000B);
    vu0CopyMatrix(T14F_PKT, &a);
    T14F_PKT += 16;
    vu0CopyMatrix(T14F_PKT, &b);
    T14F_PKT += 16;
}

/* the ambient colour, VU1 0x12 */
//@ func_00150010 0x150010
void func_00150010(void *c) {
    T14F_PKTDMA(0x10000001, 0);
    T14F_PKT32(0);
    T14F_PKT32(0x6C010012);
    vu0CopyVector(T14F_PKT, c);
    T14F_PKT += 4;
}

//@ func_00150070 0x150070
void func_00150070(ModelInst *inst, Model *m) {
    inst->f160 = (int)m;
}

/* the camera block: the .data chain, then the depth scale (VU1 0x00), the camera vector and
   matrix (VU1 0x02) */
//@ func_00150080 0x150080
void func_00150080(T14FCam *cam) {
    T14F_PKTDMA(0x30000004, (u32)D_00362D80);
    T14F_PKT32(0x13000000);
    T14F_PKT32(0);
    /* const: the static's store is scheduled free of the packet stores */
    ((QVec *)&D_0047C0D0)->w = 65525.0f * cam->f210;
    T14F_PKTDMA(0x10000001, 0);
    T14F_PKT32(0);
    T14F_PKT32(0x6C010000);
    vu0CopyVector(T14F_PKT, (QVec *)&D_0047C0D0);
    T14F_PKT += 4;
    T14F_PKTDMA(0x10000005, 0);
    T14F_PKT32(0);
    T14F_PKT32(0x6C050002);
    vu0CopyVector(T14F_PKT, &cam->v1C0);
    T14F_PKT += 4;
    vu0CopyMatrix(T14F_PKT, &cam->m100);
    T14F_PKT += 16;
}

/* the VU1 microprogram uploads */
//@ func_001501D0 0x1501d0
void func_001501D0(void) {
    T14F_PKTDMA(T14F_REF(D_00372000, D_003730E8), (u32)D_00372000);
    T14F_PKT32(0x0300023C);
    T14F_PKT32(0x0200008B);
    T14F_PKTDMA(0x10000000, 0);
    T14F_PKT32(0);
    T14F_PKT32(0x1500000C);
}

//@ func_00150280 0x150280
void func_00150280(void) {
    T14F_PKTDMA(T14F_REF(D_00370F00, D_00371F58), (u32)D_00370F00);
    T14F_PKT32(0x0300023C);
    T14F_PKT32(0x0200008B);
    T14F_PKTDMA(0x10000000, 0);
    T14F_PKT32(0);
    T14F_PKT32(0x1500000C);
}

//@ func_00150330 0x150330
void func_00150330(T14FCam *cam) {
    T14F_PKTDMA(0x10000004, 0);
    T14F_PKT32(0);
    T14F_PKT32(0x6C040003);
    vu0CopyMatrix(T14F_PKT, &cam->mC0);
    T14F_PKT += 16;
    T14F_PKTDMA(0x10000004, 0);
    T14F_PKT32(0);
    T14F_PKT32(0x6C040007);
    vu0CopyMatrix(T14F_PKT, &cam->m80);
    T14F_PKT += 16;
    T14F_PKTDMA(T14F_REF(D_00373100, D_00374210), (u32)D_00373100);
    T14F_PKT32(0x0300023C);
    T14F_PKT32(0x0200008B);
    T14F_PKTDMA(0x10000000, 0);
    T14F_PKT32(0);
    T14F_PKT32(0x1500000C);
}

/* GS state through PATH2: TEST_1 (alpha test GEQUAL aref, z test GEQUAL), ALPHA_1, ZBUF_1 */
//@ func_001504B0 0x1504b0
void func_001504B0(int aref) {
    u64 *q;
    T14F_PKTDMA(0x10000004, 0);
    T14F_PKT32(0);
    T14F_PKT32(0x50000004);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008003;  /* GIF tag: nloop 3, eop, A+D */
    q[1] = 0xE;
    q[2] = ((u64)(u8)aref << 4) | 0x5000B;
    q[3] = 0x47;                /* TEST_1 */
    q[4] = 0x44;
    q[5] = 0x42;                /* ALPHA_1 */
    q[6] = (u64)func_00100FB0() | 0x3A000000;
    q[7] = 0x4E;                /* ZBUF_1 */
    SPR(u64 *, 0x158) = q + 8;
}

//@ func_00150590 0x150590
void func_00150590(void) {
    u64 *q;
    T14F_PKTDMA(0x10000004, 0);
    T14F_PKT32(0);
    T14F_PKT32(0x50000004);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008003;
    q[1] = 0xE;
    q[2] = 0x5C00D;
    q[3] = 0x47;
    q[4] = 0x44;
    q[5] = 0x42;
    q[6] = (u64)func_00100FB0() | 0x3A000000;
    q[7] = 0x4E;
    SPR(u64 *, 0x158) = q + 8;
}

/* the stick direction d relative to the facing, as the bits 0x04000000 (forward),
   0x08000000 (back), 0x10000000 / 0x20000000 (the two sides); k: the low bits. The second
   zero (z, assigned twice) is not folded by MWCC: the original's extra or (batch 256) */
//@ func_00150660 0x150660
void func_00150660(Chara *c, QVec *d, int k) {
    u32 m = 0;
    f32 dir = c->f50.y;
    u32 z = 0;
    if (!(t14f_fabs(d->x) <= 0.0001f && t14f_fabs(d->z) <= 0.0001f)) {
        f32 a = vu0Micro30(d->x, d->z) - dir;
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        if (-2.7576203f < a && -1.9896754f >= a) {
            m |= 0x08000000;
            m |= 0x10000000;
        } else if (-1.9896754f < a && -1.1519173f > a) {
            m |= 0x10000000;
        } else if (-1.1519173f <= a && -0.38397247f > a) {
            m |= 0x04000000;
            m |= 0x10000000;
        } else if (-0.38397247f <= a && 0.38397247f >= a) {
            m |= 0x04000000;
        } else if (0.38397247f < a && 1.1519173f >= a) {
            m |= 0x04000000;
            m |= 0x20000000;
        } else if (1.1519173f < a && 1.9896754f > a) {
            m |= 0x20000000;
        } else if (1.9896754f <= a && 2.7576203f > a) {
            m |= 0x08000000;
            m |= 0x20000000;
        } else {
            m |= 0x08000000;
        }
    } else {
        z = 0;
    }
    c->f13C = k | (z | m);
    vu0Normalize(&c->f1D0, d);
}

//@ func_00150980 0x150980
void func_00150980(Chara *c, QVec *d) {
    u32 m = 0;
    f32 dir;
    u32 z = 0;
    c->f13C &= 0x03FFFFFF;
    dir = c->f50.y;
    if (!(t14f_fabs(d->x) <= 0.0001f && t14f_fabs(d->z) <= 0.0001f)) {
        f32 a = vu0Micro30(d->x, d->z) - dir;
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        if (-2.7576203f < a && -1.9896754f >= a) {
            m |= 0x08000000;
            m |= 0x10000000;
        } else if (-1.9896754f < a && -1.1519173f > a) {
            m |= 0x10000000;
        } else if (-1.1519173f <= a && -0.38397247f > a) {
            m |= 0x04000000;
            m |= 0x10000000;
        } else if (-0.38397247f <= a && 0.38397247f >= a) {
            m |= 0x04000000;
        } else if (0.38397247f < a && 1.1519173f >= a) {
            m |= 0x04000000;
            m |= 0x20000000;
        } else if (1.1519173f < a && 1.9896754f > a) {
            m |= 0x20000000;
        } else if (1.9896754f <= a && 2.7576203f > a) {
            m |= 0x08000000;
            m |= 0x20000000;
        } else {
            m |= 0x08000000;
        }
    } else {
        z = 0;
    }
    c->f13C |= z | m;
    vu0Normalize(&c->f1D0, d);
}

//@ func_00150CC0 0x150cc0
void func_00150CC0(Chara *c, u32 m) {
    c->f13C &= 0x3FFF8000;
    c->f13C |= m;
}

//@ func_00150CE0 0x150ce0
void func_00150CE0(Chara *c, u32 m) {
    c->f13C &= 0x3C007FFF;
    c->f13C |= m;
}

/* the two animation slots follow the current action's animations */
//@ func_00150D00 0x150d00
void func_00150D00(Chara *c) {
    Mov *m = &c->m;
    u16 id;
    if (c->f155 == 0) {
        id = ((T14FAct *)m->f30)->f0A;
        if (id != 0xFFFF && T14F_SLOT(c, 0x290)->b4C_2) {
            T14FSlot *s = T14F_SLOT(c, 0x290);
            s->f60 = &D_004C4608[T14F_MOT(c)->f1C].f0[id];
            s->f64 = 0;
        }
        id = ((T14FAct *)m->f30)->f08;
        if (id != 0xFFFF && T14F_SLOT(c, 0x300)->b4C_2) {
            T14FSlot *s = T14F_SLOT(c, 0x300);
            s->f60 = &D_004C45F8[T14F_MOT(c)->f1C].f0[id];
            s->f64 = 0;
        }
    }
}

/* clear the movement block (its effects released first) */
//@ func_00150DE0 0x150de0
void func_00150DE0(Chara *o) {
    T14FMot *ms = T14F_MOT(o);
    int i;                      /* declared before m: i gets s3, m s2 */
    T14FMov *m = T14F_MOV(o);
    if (m->f78 != -1) {
        func_001B4A30(&D_004BD2F0[m->f78]);
    }
    for (i = 0; i < 6; i++) {
        if (m->f80[i] != -1) {
            func_001B4A30(&D_004BD2F0[m->f80[i]]);
        }
    }
    func_00118950(m, 0xB0, 0);
    m->f78 = -1;
    m->f80[0] = -1;
    m->f80[1] = -1;
    m->f80[2] = -1;
    m->f80[3] = -1;
    m->f80[4] = -1;
    m->f80[5] = -1;
    m->f94 = 0xFF;
    m->f95 = 0xFF;
    m->f54 = 1.0f;
    m->f98 = 0xFFFF;
    if (ms) {
        m->f30 = ms->f08;
    }
}

/* clear the movement block */
//@ func_00150EF0 0x150ef0
void func_00150EF0(Chara *o) {
    T14FMot *ms = T14F_MOT(o);
    T14FMov *m = T14F_MOV(o);
    func_00118950(m, 0xB0, 0);
    m->f78 = -1;
    m->f80[0] = -1;
    m->f80[1] = -1;
    m->f80[2] = -1;
    m->f80[3] = -1;
    m->f80[4] = -1;
    m->f80[5] = -1;
    m->f94 = 0xFF;
    m->f95 = 0xFF;
    m->f54 = 1.0f;
    m->f98 = 0xFFFF;
    if (ms) {
        m->f30 = ms->f08;
    }
}

/* clear a character's movement block, its lock-on and its grab partners' blocks */
//@ func_00150F80 0x150f80
void func_00150F80(Chara *o) {
    Mov *m = &o->m;
    Chara *t = o->m.f90;
    Chara *p;
    if (t) {
        m->f90 = NULL;
        t->m.f90 = NULL;
    }
    p = m->fA0;
    if (p) {
        func_0016AF20(o);
        func_00150DE0(p);
    }
    if (m->fA8) {
        p = func_0016B030(o);
        func_001D59D0(o, p, 0);
        func_00150DE0(p);
    }
    func_00150DE0(o);
}
