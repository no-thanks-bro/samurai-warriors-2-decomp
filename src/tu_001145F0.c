/* tu_001145F0: written from scratch as a staging file (batch 274). The file map's row
   tu_001145F0 (0x1145F0-0x114ED0, 7 functions), between the Sony sound library sd_call_00111E38
   and tu_00114ED0_gs_cdvd. Boundary: docs/notes/batch274.md, "Unit boundary: tu_001145F0".

   A small 3D sound library (tu_002E9440.c is its only user): a listener (camera matrix,
   position, direction, up, velocity, speed of sound), sound objects (position, velocity,
   distances, roll-off, volume, the left / right gains and the Doppler factor it computes)
   and voices (the SPU volumes and pitch made from an object). Its VU0 code is Sony's libvu0
   text with Sony's own registers (vf4..vf9), written as local inlines below (include/vu0.h
   has only vu0ApplyMatrixSony of them).

   Data of this unit:
     .data 0x35DE40-0x35DE70  D_0035DE40, the pitch table 2^(2^i / 4096), i = 0..11 - kept as an
                              extern (the file map's .data row tu_00114ED0_gs_cdvd 0x35D6FC-
                              0x35E050 is too wide: notes) */

#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S114Vec;

/* the listener (tu_002E9440.c's Se3Lis) */
typedef struct {
    S114Vec m[4];           /* 0x00 the camera matrix (world -> listener) */
    S114Vec pos;            /* 0x40 */
    S114Vec dir;            /* 0x50 */
    S114Vec up;             /* 0x60 */
    S114Vec vel;            /* 0x70 */
    f32 f80;                /* 0x80 */
    f32 f84;                /* 0x84 the roll-off scale */
    f32 f88;                /* 0x88 the Doppler scale */
    f32 f8C;                /* 0x8C the speed of sound (340) */
} S114Lis;

/* a sound object (tu_002E9440.c's Se3Obj) */
typedef struct {
    S114Vec pos;            /* 0x00 */
    S114Vec vel;            /* 0x10 */
    f32 f20;                /* 0x20 the distance of full volume */
    f32 f24;                /* 0x24 the distance where the roll-off stops */
    f32 f28;                /* 0x28 the roll-off factor */
    f32 f2C;                /* 0x2C the Doppler factor */
    f32 f30;                /* 0x30 volume */
    f32 f34;                /* 0x34 out: left gain */
    f32 f38;                /* 0x38 out: right gain */
    f32 f3C;                /* 0x3C out: pitch factor (Doppler) */
    f32 f40;                /* 0x40 the distance below which the sound is not panned */
    f32 f44;                /* 0x44 the distance of silence (0 = none) */
} S114Obj;

/* a voice (tu_002E9440.c's Se3Voice) */
typedef struct {
    f32 f00;                /* 0x00 volume */
    f32 f04;                /* 0x04 pan -1..1 */
    f32 f08;                /* 0x08 pitch in octaves */
    int f0C;                /* 0x0C out: left volume */
    int f10;                /* 0x10 out: right volume */
    int f14;                /* 0x14 out: pitch */
    f32 f18;                /* 0x18 left gain of the pan */
    f32 f1C;                /* 0x1C right gain of the pan */
    int f20;                /* 0x20 pitch of f08 */
    int f24;                /* 0x24 pan changed */
    int f28;                /* 0x28 pitch changed */
} S114Voice;

/* .data */
extern f32 D_0035DE40[12];

/* sqrt.s as an asm (never removed: func_00114840 computes one root it does not use) */
static inline f32 s114Sqrt(f32 x)
{
    f32 r;

    __asm__ __volatile__("sqrt.s %0, %1\n" : "=f"(r) : "f"(x));
    return r;
}

/* Sony's libvu0 text (sceVu0*), Sony's registers */
static inline void s114UnitMatrix(void *m)
{
    __asm__ __volatile__(
        "vsub.xyzw $vf4, $vf0, $vf0\n"
        "vadd.w $vf4, $vf4, $vf0\n"
        "vmr32.xyzw $vf5, $vf4\n"
        "vmr32.xyzw $vf6, $vf5\n"
        "vmr32.xyzw $vf7, $vf6\n"
        "sqc2 $vf4, 0x30(%0)\n"
        "sqc2 $vf5, 0x20(%0)\n"
        "sqc2 $vf6, 0x10(%0)\n"
        "sqc2 $vf7, 0x0(%0)\n"
        : : "r"(m) : "memory");
}

static inline void s114OuterProduct(void *d, void *a, void *b)
{
    __asm__ __volatile__(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "vopmula.xyz $ACC, $vf4, $vf5\n"
        "vopmsub.xyz $vf6, $vf5, $vf4\n"
        "vsub.w $vf6, $vf6, $vf6\n"
        "sqc2 $vf6, 0x0(%0)\n"
        : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void s114Normalize(void *d, void *a)
{
    __asm__ __volatile__(
        "lqc2 $vf4, 0x0(%1)\n"
        "vmul.xyz $vf5, $vf4, $vf4\n"
        "vaddy.x $vf5, $vf5, $vf5y\n"
        "vaddz.x $vf5, $vf5, $vf5z\n"
        "vsqrt $Q, $vf5x\n"
        "vwaitq\n"
        "vaddq.x $vf5, $vf0, $Q\n"
        "vnop\n"
        "vnop\n"
        "vdiv $Q, $vf0w, $vf5x\n"
        "vsub.xyzw $vf6, $vf0, $vf0\n"
        "vwaitq\n"
        "vmulq.xyz $vf6, $vf4, $Q\n"
        "sqc2 $vf6, 0x0(%0)\n"
        : : "r"(d), "r"(a) : "memory");
}

static inline void s114TransMatrix(void *d, void *m, void *v)
{
    __asm__ __volatile__(
        "lqc2 $vf4, 0x0(%2)\n"
        "lqc2 $vf5, 0x30(%1)\n"
        "lq $7, 0x0(%1)\n"
        "lq $8, 0x10(%1)\n"
        "lq $9, 0x20(%1)\n"
        "vadd.xyz $vf5, $vf5, $vf4\n"
        "sq $7, 0x0(%0)\n"
        "sq $8, 0x10(%0)\n"
        "sq $9, 0x20(%0)\n"
        "sqc2 $vf5, 0x30(%0)\n"
        : : "r"(d), "r"(m), "r"(v) : "memory", "$7", "$8", "$9");
}

static inline void s114InversMatrix(void *d, void *m)
{
    __asm__ __volatile__(
        "lq $8, 0x0(%1)\n"
        "lq $9, 0x10(%1)\n"
        "lq $10, 0x20(%1)\n"
        "lqc2 $vf4, 0x30(%1)\n"
        "vmove.xyzw $vf5, $vf4\n"
        "vsub.xyz $vf4, $vf4, $vf4\n"
        "vmove.xyzw $vf9, $vf4\n"
        "qmfc2.ni $11, $vf4\n"
        "pextlw $12, $9, $8\n"
        "pextuw $13, $9, $8\n"
        "pextlw $14, $11, $10\n"
        "pextuw $15, $11, $10\n"
        "pcpyld $8, $14, $12\n"
        "pcpyud $9, $12, $14\n"
        "pcpyld $10, $15, $13\n"
        "qmtc2.ni $8, $vf6\n"
        "qmtc2.ni $9, $vf7\n"
        "qmtc2.ni $10, $vf8\n"
        "vmulax.xyz $ACC, $vf6, $vf5x\n"
        "vmadday.xyz $ACC, $vf7, $vf5y\n"
        "vmaddz.xyz $vf4, $vf8, $vf5z\n"
        "vsub.xyz $vf4, $vf9, $vf4\n"
        "sq $8, 0x0(%0)\n"
        "sq $9, 0x10(%0)\n"
        "sq $10, 0x20(%0)\n"
        "sqc2 $vf4, 0x30(%0)\n"
        : : "r"(d), "r"(m) : "memory", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15");
}

static inline void s114ApplyMatrix(void *d, void *m, void *v)
{
    __asm__ __volatile__(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "lqc2 $vf6, 0x20(%1)\n"
        "lqc2 $vf7, 0x30(%1)\n"
        "lqc2 $vf8, 0x0(%2)\n"
        "vmulax.xyzw $ACC, $vf4, $vf8x\n"
        "vmadday.xyzw $ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw $ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
        "sqc2 $vf9, 0x0(%0)\n"
        : : "r"(d), "r"(m), "r"(v) : "memory");
}

static inline void s114SubVector(void *d, void *a, void *b)
{
    __asm__ __volatile__(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "vsub.xyzw $vf6, $vf4, $vf5\n"
        "sqc2 $vf6, 0x0(%0)\n"
        : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline f32 s114InnerProduct(void *a, void *b)
{
    f32 r;

    __asm__ __volatile__(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "vmul.xyz $vf5, $vf4, $vf5\n"
        "vaddy.x $vf5, $vf5, $vf5y\n"
        "vaddz.x $vf5, $vf5, $vf5z\n"
        "qmfc2.ni $2, $vf5\n"
        "mtc1 $2, %0\n"
        : "=f"(r) : "r"(a), "r"(b) : "memory", "$2");
    return r;
}

//@ func_001145F0 0x1145F0
void func_001145F0(S114Lis *l)
{
    l->pos.x = 0.0f;
    l->pos.y = 0.0f;
    l->pos.z = 0.0f;
    l->pos.w = 1.0f;
    l->dir.x = 0.0f;
    l->dir.y = 0.0f;
    l->dir.z = 1.0f;
    l->dir.w = 0.0f;
    l->up.x = 0.0f;
    l->up.y = -1.0f;
    l->up.z = 0.0f;
    l->up.w = 0.0f;
    l->vel.x = 0.0f;
    l->vel.y = 0.0f;
    l->vel.z = 0.0f;
    l->vel.w = 0.0f;
    l->f80 = 1.0f;
    l->f84 = 1.0f;
    l->f88 = 1.0f;
    l->f8C = 340.0f;
}

//@ func_00114650 0x114650
void func_00114650(S114Lis *l)
{
    S114Vec m0[4];
    S114Vec xd;

    s114UnitMatrix(m0);
    s114OuterProduct(&xd, &l->up, &l->dir);
    s114Normalize(&m0[0], &xd);
    s114Normalize(&m0[2], &l->dir);
    s114OuterProduct(&m0[1], &m0[2], &m0[0]);
    s114TransMatrix(m0, m0, &l->pos);
    s114InversMatrix(l->m, m0);
}

//@ func_001147C0 0x1147C0
void func_001147C0(S114Obj *o)
{
    o->pos.x = 0.0f;
    o->pos.y = 0.0f;
    o->pos.z = 0.0f;
    o->pos.w = 1.0f;
    o->vel.x = 0.0f;
    o->vel.y = 0.0f;
    o->vel.z = 0.0f;
    o->vel.w = 0.0f;
    o->f20 = 1.0f;
    o->f24 = 1e9f;
    o->f28 = 1.0f;
    o->f2C = 1.0f;
    o->f30 = 1.0f;
    o->f40 = 0.0f;
    o->f44 = 0.0f;
    o->f38 = 0.70710677f;
    o->f34 = 0.70710677f;
    o->f3C = 1.0f;
}

//@ func_00114820 0x114820
void func_00114820(S114Obj *o, f32 a, f32 b, f32 c, f32 d)
{
    o->f20 = a;
    o->f24 = b;
    o->f40 = c;
    o->f44 = d;
}

/* computes a sound object's left / right gains (pan and distance roll-off) and its Doppler pitch
   factor for a listener */
//@ func_00114840 0x114840
void func_00114840(S114Obj *o, S114Lis *l)
{
    S114Vec t;
    f32 x;
    f32 z;
    f32 h;
    f32 lv;
    f32 rv;
    f32 d;
    f32 n;
    f32 g;
    f32 r;
    f32 q;
    f32 gv;
    f32 d0;

    s114ApplyMatrix(&t, l, o);
    d0 = s114Sqrt(s114InnerProduct(&t, &t));    /* never used */
    s114ApplyMatrix(&t, l, o);
    z = t.z;
    x = t.x;
    q = x * x + z * z;
    h = s114Sqrt(q);
    if (h == 0.0f) {
        lv = rv = 0.70710677f;
    } else if (o->f40 == 0.0f) {
        x = x / h / 2.0f;
        lv = s114Sqrt(0.5f + x);
        rv = s114Sqrt(0.5f - x);
        if (z < 0.0f) {
            lv = -lv;
        }
    } else if (s114Sqrt(s114InnerProduct(&t, &t)) < o->f40) {
        lv = rv = 0.70710677f;
    } else {
        x = x / h / 2.0f;
        lv = s114Sqrt(0.5f + x);
        rv = s114Sqrt(0.5f - x);
        if (z < 0.0f) {
            lv = -lv;
        }
    }

    d = s114Sqrt(s114InnerProduct(&t, &t));
    r = o->f28 * l->f84;
    g = 0.0f;
    if (r <= 0.0f || d < (n = o->f20)) {
        g = 1.0f;
    } else if (o->f44 == 0.0f) {
        if (d > o->f24) {
            d = o->f24;
        }
        g = n / (n + r * (d - n));
    } else if (d >= o->f44) {
        g = 0.0f;
    } else if (d > o->f24 && d < o->f44) {
        g = n / (n + r * (o->f24 - n)) * (o->f44 - d) / (o->f44 - o->f24);
    } else {
        g = n / (n + r * (d - n));
    }
    gv = o->f30 * g;
    o->f34 = lv * gv;
    o->f38 = rv * gv;

    s114SubVector(&t, o, &l->pos);
    s114Normalize(&t, &t);
    d = l->f8C + o->f2C * (l->f88 * s114InnerProduct(&t, &o->vel));
    if (d > 0.0f) {
        d = (l->f8C + o->f2C * (l->f88 * s114InnerProduct(&t, &l->vel))) / d;
    }
    if (d <= 0.0f) {
        o->f3C = 0.0f;
    } else {
        if (d == 0.0f) {
            d = 1.0f;
        }
        o->f3C = d;
    }
}

//@ func_00114C40 0x114C40
void func_00114C40(S114Voice *v)
{
    v->f00 = 0.0f;
    v->f04 = 0.0f;
    v->f08 = 0.0f;
    v->f10 = 0;
    v->f0C = 0;
    v->f14 = 0x1000;
    v->f1C = 0.70710677f;
    v->f18 = 0.70710677f;
    v->f20 = 0x1000;
    v->f24 = 0;
    v->f28 = 0;
}

//@ func_00114C80 0x114c80
void func_00114C80(S114Voice *v, S114Obj *o)
{
    int k;
    int p;
    u32 b;
    int i;
    f32 f;
    f32 lg;
    f32 rg;
    f32 q;

    if (v->f28) {
        k = (int)(v->f08 * 4096.0f);
        if (k == 0) {
            p = 0x1000;
        } else if (k >= 0x1000) {
            p = 0x2000;
        } else if (k <= -0x1000) {
            p = 0x800;
        } else {
            b = (k < 0) ? -k : k;
            f = 1.0f;
            for (i = 0; i < 12u; i++) {
                if (b & 1) {
                    f *= D_0035DE40[i];
                }
                b >>= 1;
            }
            if (k > 0) {
                q = f * 4096.0f;
            } else {
                q = 4096.0f / f;
            }
            p = (int)q;
        }
        v->f20 = p;
        v->f28 = 0;
    }
    p = v->f20;
    if (o != NULL) {
        if (o->f3C == 0.0f) {
            lg = rg = 0.0f;
        } else {
            lg = o->f34;
            rg = o->f38;
            p = (int)((f32)p * o->f3C);
            if (p < 0x800) {
                p = 0x800;
            } else if (p > 0x2000) {
                p = 0x2000;
            }
        }
        v->f0C = (int)(16383.0f * lg * v->f00);
        v->f10 = (int)(16383.0f * rg * v->f00);
        v->f14 = p;
    } else {
        if (v->f24) {
            f = v->f04 / 2.0f;
            v->f18 = s114Sqrt(0.5f - f);
            v->f1C = s114Sqrt(0.5f + f);
            v->f24 = 0;
        }
        lg = v->f18;
        rg = v->f1C;
        v->f0C = (int)(16383.0f * lg * v->f00);
        v->f10 = (int)(16383.0f * rg * v->f00);
        v->f14 = p;
    }
}
