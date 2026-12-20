/* tu_001B2E80: written from scratch as a staging file (batch 282). The file-map row
   tu_001B2E80 (0x1B2E80-0x1B4A30) between src/cmnparts.c and src/Bullet.c: the start of an
   effect / bullet object (the 0xC0 records of MotionManager.h's pool D_004BD2F0, Bullet.c's
   Bullet) from its parameter record. Calls go both ways with src/Bullet.c (func_001B3A90 calls
   func_001B4A30 / 0x1B4B40 / 0x1B4B70, Bullet.c's func_001B4A30 calls func_001B3A30) and the
   row has no data of its own: it is the head of Bullet.c (docs/notes/batch282.md, "Unit
   boundary: tu_001B2E80"). The types below are Bullet.c's with the fields this row adds.

   func_001B2E80 a random direction in the XZ plane, func_001B2F90 the nearest character in
   front of a direction, func_001B3410 starts an effect object from its record, func_001B3320
   the same against a character's height, func_001B3A30 releases its sound / effect handles,
   func_001B3A90 the per-frame step (a giant, still asm). */

#include "common.h"
#include "types.h"          /* QVec, Chara, D_00484350, D_00377170 */
#include "model.h"          /* ModelInst, Model, func_00150070 */
#include "ModelManager.h"   /* D_00515060 */
#include "SecretsScene.h"   /* func_001FA700 */
#include "tu_002DBD20.h"    /* func_002DBE10 */
#include "macros.h"         /* SPR */
#include "vu0.h"

/* ---- types (src/Bullet.c's, with this row's fields) ---- */

typedef QVec BulletVec;   /* types.h */
typedef ModelInst BulletInst;

/* the parameter record of a bullet / effect (0x48 bytes: tu_00332E20.c's D_0039C4F0 + 0x10
   records; Bullet.c tests f30's bit 25) */
typedef struct {
    u8 pad00[0x17];
    u8 f17;             /* 0x17 0xFF = none, else -> Bullet.f84 */
    u8 pad18[0xE];
    u16 f26;            /* 0x26 model index + 1 (0, 0xFFFF = none) */
    u8 pad28[8];
    int f30;            /* 0x30 flags: 1 ground height, 0x8000 / 0x10000 aim, 0x8000000 */
    u8 pad34;
    u8 f35;             /* 0x35 */
    u16 f36;            /* 0x36 -> f78 */
    u8 f38;             /* 0x38 -> f80 */
    u8 f39;             /* 0x39 -> f74 speed */
    u8 f3A;             /* 0x3A */
    u8 pad3B;
    u8 f3C;             /* 0x3C -> f7C */
    u8 pad3D[3];
    u8 f40;             /* 0x40 nonzero: random turn (func_001B2E80) */
    s8 f41;             /* 0x41 yaw, degrees */
    s8 f42;             /* 0x42 pitch, degrees */
    u8 pad43[2];
    u8 f45;             /* 0x45 sound / effect id, 0xFF = none */
    u8 pad46[2];
} BulletOwner;

/* Bullet object (0xC0, MotionManager.h's Eff) [V offsets]. */
typedef struct {
    BulletVec f00;      /* 0x00 start position */
    BulletVec f10;      /* 0x10 direction */
    BulletVec f20;      /* 0x20 */
    BulletVec f30;      /* 0x30 position (passed as a vector) */
    BulletVec f40;      /* 0x40 */
    BulletVec f50;      /* 0x50 */
    BulletVec f60;      /* 0x60 */
    BulletOwner *f70;   /* 0x70 */
    f32 f74;            /* 0x74 */
    f32 f78;            /* 0x78 */
    f32 f7C;            /* 0x7C */
    f32 f80;            /* 0x80 */
    f32 f84;            /* 0x84 */
    Chara *f88;         /* 0x88: the owner character (released with func_0016B1C0) */
    s8 b0 : 1;          /* 0x8C bit 0 */
    s8 b1 : 1;          /* 0x8C bit 1 */
    s8 b2 : 1;          /* 0x8C bit 2 */
    s8 b3 : 1;          /* 0x8C bit 3 */
    int f90;            /* 0x90 */
    s16 pad94;
    s16 f96;            /* 0x96 */
    void *f98;          /* 0x98 */
    void *f9C;          /* 0x9C */
    BulletInst *fA0;    /* 0xA0 */
    Chara *fA4;         /* 0xA4 the aimed-at character */
    int fA8;            /* 0xA8 */
    int fAC;            /* 0xAC */
    u64 fB0;            /* 0xB0 */
    void *fB8;          /* 0xB8 */
} Bullet;

/* ---- other units ---- */

extern u8 D_0036C630[];     /* .data in ItemModel.c's row: the alternate id of an effect */
ModelInst *func_001C5B70(void);          /* ModelManager.c (global, not in ModelManager.h) */
void func_00257A50(int k, void **a, void **b, void **c, BulletVec *p, BulletVec *d, Chara *o);
                                         /* tu_00257480 (asm) */
void func_00258570(void *a, void *b, void *c);  /* tu_00257480.c (HxFx *, HxFx *, HxSlot *) */

/* ---- this file ---- */

void func_001B3410(Bullet *e, BulletOwner *a, BulletVec *b, BulletVec *c, Chara *o);

/* the LCG on the scratchpad word 0x7000015C */
static inline u32 blt_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* the angle wrap to -pi..pi as an expression: an argument that is a call is computed again in
   each arm (tu_00332E20.c's T33_WRAP) */
#define BLT_WRAP(a) ((3.1415927f < (a)) ? (a) - 6.2831855f : ((-3.1415927f >= (a)) ? 6.2831855f + (a) : (a)))

/* model slot i is set up (as ModelManager.c's mdl_ready, static there): the u32 index keeps
   MWCC from sharing the scaling with the caller's &D_00515060[s]; `? 1 : 0` with an int
   result is the original's "beqz; b; li 1 / daddu 0" (`!= 0` gives sltu) */
static inline int blt_mdl_ready(u32 i) {
    return D_00515060[i].f8 ? 1 : 0;
}

static inline f32 blt_abs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* a random float lo..hi: the roll before the scale (the 0xFFFF divisor is built before
   65535.0f), the scale in a local (madd.s s, k - not k, s) */
static inline f32 blt_rnd(f32 lo, f32 hi) {
    u32 k = blt_rand() % 0xFFFF;
    f32 s = (hi - lo) / 65535.0f;
    return lo + s * (f32)k;
}

/* static (batch 290): only this file calls it (func_001B3410, the asm func_001B3A90);
   static, MWCC keeps v0 out of the constants of func_001B3410's call to it - with a
   global func_001B2E80 the caller's -pi / pi take v1 / v0, the original a0 / v1. */
//@ func_001B2E80 0x1b2e80
static void func_001B2E80(BulletVec *v, f32 lo, f32 hi, f32 a) {
    a = a + blt_rnd(lo, hi);
    a = wrap_h(a);      /* wrap_h(a + ...) substitutes the sum into each arm */
    vu0Micro20(a, &v->x, &v->z);
    v->y = 0.0f;
    v->w = 0.0f;
}

//@ func_001B2F90 0x1b2f90
Chara *func_001B2F90(BulletVec *dir, BulletVec *pos, Chara *self, f32 best, f32 range) {
    BulletVec n;
    BulletVec d;
    f32 a0;
    f32 a;
    Chara *c;
    Chara *r = NULL;
    int i;
    u8 k;
    if (self == NULL) {
        return NULL;
    }
    vu0Normalize(&n, dir);
    a0 = BLT_WRAP(vu0Micro30(n.x, n.z));
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        if (c->b198_1 && c->f11C && c != self && (k = self->f154, c->f154 != k)) {
            vu0SubVector(&d, &c->f90, pos);
            if (range < vu0Distance(&d, (void *)0x700000C0)) {
                vu0Normalize(&d, &d);
                a = BLT_WRAP(vu0Micro30(d.x, d.z)) - a0;
                if (a > 3.1415927f) {
                    a -= 6.2831855f;
                } else if (a < -3.1415927f) {
                    a += 6.2831855f;
                }
                a = blt_abs(a);
                if (best > a) {
                    best = a;
                    r = c;
                }
            }
        }
    }
    return r;
}

//@ func_001B3320 0x1b3320
void func_001B3320(Bullet *e, BulletOwner *a, BulletVec *b, BulletVec *c, Chara *o) {
    BulletVec t;
    f32 h;
    f32 g;
    f32 d;
    
    func_001B3410(e, a, b, c, o);
    if (o != NULL) {
        g = o->f114->f80.z;
        h = e->f78 + (int)a->f3A;
        vu0CopyVector(&e->f40, &o->f90);
        if (a != NULL && a->f35 != 1) {
            d = h - g;
            if (d > 0.0f) {
                d += g;
                vu0ScaleVector(&t, &o->f70, -1.0f * d);
                vu0AddVector(&e->f40, &e->f40, &t);
            }
        }
    }
}

//@ func_001B3410 0x1b3410
void func_001B3410(Bullet *e, BulletOwner *a, BulletVec *b, BulletVec *c, Chara *o) {
    BulletVec t1;
    BulletVec t0;
    BulletVec m[4];
    BulletVec ax;
    int k;
    int s;
    if (o != NULL && o->b19C_7 && (o->f15A == 3 || (a->f30 & 0x8000000))) {
        return;
    }
    e->f70 = a;
    e->f74 = (int)a->f39;
    e->f78 = (int)a->f36;
    e->f7C = (int)a->f3C;
    e->f80 = (int)a->f38;
    e->f88 = o;
    if (o != NULL) {
        e->f96 = o->f154;
    } else {
        e->f96 = 3;
    }
    if (a->f17 == 0xFF) {
        e->f84 = 0.0f;
        e->b1 = 1;
    } else {
        e->f84 = (int)a->f17;
        e->b1 = 0;
    }
    vu0CopyVector(&e->f00, b);
    if (o != NULL && (a->f41 != 0 || a->f42 != 0)) {
        vu0OuterProduct(&ax, c, &D_00377170);
        vu0Normalize(&ax, &ax);
        func_002DBE10(m, &ax, 3.1415927f * a->f42 / 180.0f);
        vu0Micro70(m, m, 3.1415927f * a->f41 / 180.0f);
        vu0ApplyMatrix(&e->f10, m, c);
    } else {
        vu0CopyVector(&e->f10, c);
    }
    vu0CopyVector(&e->f20, &e->f10);
    if (a->f40 > 0) {
        func_001B2E80(&e->f50, -3.1415927f, 3.1415927f, 0.0f);
    } else {
        e->f50.x = 0.0f;
        e->f50.y = 0.0f;
        e->f50.z = 0.0f;
        e->f50.w = 0.0f;
    }
    e->f60.x = 0.0f;
    e->f60.y = 0.0f;
    e->f60.z = 0.0f;
    e->f60.w = 0.0f;
    if (a->f30 & 0x8000) {
        e->fA4 = func_001B2F90(&e->f10, b, e->f88, 0.5235988f, 0.0f);
        if (e->fA4 != NULL) {
            vu0SubVector(&e->f10, &e->fA4->f90, &e->f00);
            vu0Normalize(&e->f10, &e->f10);
            vu0CopyVector(&e->f20, &e->f10);
        }
        e->fA4 = NULL;
    } else if (a->f30 & 0x10000) {
        e->fA4 = func_001B2F90(&e->f10, b, e->f88, 0.5235988f, 0.0f);
        vu0Normalize(&e->f10, &e->f10);
    } else {
        e->fA4 = NULL;
    }
    vu0ScaleVector(&t0, &e->f10, e->f74);
    vu0ScaleVector(&t1, &e->f20, e->f7C);
    vu0AddVector(&e->f30, &t1, &e->f00);
    vu0CopyVector(&e->f40, &e->f30);
    e->b0 = 1;
    e->fB0 = 0;
    if (a->f30 & 1) {
        e->f00.y = e->f30.y = func_001FA700(&e->f30);
    }
    k = a->f45;
    if (k != 0xFF) {
        if (e->b3) {
            k = D_0036C630[k];
        }
        func_00257A50(k, &e->f98, &e->f9C, &e->fB8, &e->f30, &e->f10, e->f88);
    }
    s = a->f26;
    if (s != 0xFFFF && s != 0) {
        if (e->f88 != NULL && (e->f88->f158 == 0x58 || e->f88->f158 == 0x59 || e->f88->f158 == 0x5A || e->f88->f158 == 0x5B)) {
            s += e->f88->f158 - 0x58;
        }
        if (blt_mdl_ready(s)) {
            e->fA0 = func_001C5B70();
            if (e->fA0 != NULL) {
                func_00150070(e->fA0, &D_00515060[s]);
                e->fA0->used = 1;
            }
        }
    }
    e->fA8 = 0;
    e->fAC = 0;
}

//@ func_001B3A30 0x1b3a30
void func_001B3A30(Bullet *e) {
    if (e->f70 != NULL && e->f70->f45 != 0xFF) {
        func_00258570(e->f98, e->f9C, e->fB8);
        e->f98 = NULL;
        e->f9C = NULL;
        e->fB8 = NULL;
    }
}

/* func_001B3A90: asm */
