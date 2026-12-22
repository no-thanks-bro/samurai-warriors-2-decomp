/* Bullet.c (0x1B2E80-0x1B5390): the bullet / effect objects - the 0xC0 records of
   MotionManager.h's pool D_004BD2F0 (MotionManager.h's Eff) started from their 0x48-byte
   parameter records (LINKDATA file 0x152 at D_0039C4F0 + 0x10, loaded by func_001B4E90).

   The head 0x1B2E80-0x1B4A30 was the file-map row tu_001B2E80, written as a staging file in
   batch 282 and joined here in batch 281 (calls go both ways, one object type, one record type,
   no data of its own: docs/notes/batch282.md, "Unit boundary: tu_001B2E80").
   func_001B2E80 a random direction in the XZ plane, func_001B2F90 the nearest character in
   front of a direction, func_001B3410 starts an effect object from its record, func_001B3320
   the same against a character's height, func_001B3A30 releases its sound / effect handles,
   func_001B3A90 the per-frame step, func_001B4A30 the release. */

#include "common.h"
#include "linkdata.h"
#include "types.h"          /* QVec, Chara, D_00484350, D_00377170 */
#include "ModelManager.h"   /* D_00515060 */
#include "model.h"          /* ModelInst, Model, func_00150070 */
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
    u8 pad18[2];
    u8 f1A;             /* 0x1A sound id (0, 0xFF = none) */
    u8 pad1B[0xB];
    u16 f26;            /* 0x26 model index + 1 (0, 0xFFFF = none) */
    u8 pad28[8];
    int f30;            /* 0x30 flags: 1 ground height, 0x8000 / 0x10000 aim, 0x8000000 */
    u8 pad34;
    u8 f35;             /* 0x35 */
    u16 f36;            /* 0x36 -> f78 */
    u8 f38;             /* 0x38 -> f80 */
    u8 f39;             /* 0x39 -> f74 speed */
    u8 f3A;             /* 0x3A */
    u8 f3B;             /* 0x3B added to f80 per frame */
    u8 f3C;             /* 0x3C -> f7C */
    s8 f3D;             /* 0x3D turn of f20, degrees per frame */
    u8 f3E;             /* 0x3E added to f7C per step */
    u8 f3F;             /* 0x3F drift speed along f50 */
    u8 f40;             /* 0x40 nonzero: random turn (func_001B2E80) */
    s8 f41;             /* 0x41 yaw, degrees */
    s8 f42;             /* 0x42 pitch, degrees */
    u8 f43;             /* 0x43 the record it goes on with (flag 0x400) */
    u8 pad44;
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
    u32 fA8;            /* 0xA8 steps done */
    f32 fAC;            /* 0xAC fall speed (flag 4) */
    u64 fB0;            /* 0xB0 */
    void *fB8;          /* 0xB8 */
} Bullet;

/* ---- other units ---- */

extern u8 D_0036C630[];     /* .data in ItemModel.c's row: the alternate id of an effect */
ModelInst *func_001C5B70(void);          /* ModelManager.c (global, not in ModelManager.h) */
void func_00257A50(int k, void **a, void **b, void **c, BulletVec *p, BulletVec *d, Chara *o);
                                         /* tu_00257480 (asm) */
void func_00258570(void *a, void *b, void *c);  /* tu_00257480.c (HxFx *, HxFx *, HxSlot *) */

void func_001FAEB0(void *a, void *b);    /* StgTexture.c (BulletHit *, unused) */

/* func_001FAEB0's hit record (types.h's SecHit is 0x30, the callbacks keep a normal behind it:
   tu_00332E20.c's T33Hit) */
typedef struct {
    void *f00;          /* 0x00 from */
    void *f04;          /* 0x04 to */
    Chara *f08;         /* 0x08 */
    f32 f0C;            /* 0x0C */
    f32 f10;            /* 0x10 */
    f32 f14;            /* 0x14 */
    union { int w; u8 b; } f18; /* 0x18 */
    u8 pad1C[4];
    BulletVec f20;      /* 0x20 hit point */
    BulletVec f30;      /* 0x30 hit normal */
} BulletHit;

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

/* static (batch 290): only this file calls it (func_001B3410, func_001B3A90);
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

/* static (batch 281, tools/static_scan.py): only func_001B3410 calls it */
//@ func_001B2F90 0x1b2f90
static Chara *func_001B2F90(BulletVec *dir, BulletVec *pos, Chara *self, f32 best, f32 range) {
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
    e->fAC = 0.0f;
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

extern void func_0016B1C0(void *, Bullet *);
void func_001B4A30(Bullet *p);
void func_001B4B40(Bullet *p);
void func_001B4B70(Bullet *p, BulletOwner *q);

/* the sideways drift f60 along f50 at f3F a frame; past the radius f40 (and moving outwards)
   a new random direction towards the other side */
#define BLT_DRIFT(e, r, dt) \
    if ((r)->f40 > 0) { \
        BulletVec q; \
        f32 w = (f32)(int)(r)->f40 * (f32)(int)(r)->f40; \
        vu0ScaleVector(&q, &(e)->f50, (f32)(int)(r)->f3F * (dt)); \
        vu0AddVector(&(e)->f60, &(e)->f60, &q); \
        if (vu0InnerProduct(&(e)->f60, &(e)->f50) > 0.0f && \
            vu0Distance2XZ(&(e)->f60, (void *)0x700000C0) > w) { \
            func_001B2E80(&(e)->f50, -1.5707964f, 1.5707964f, \
                          BLT_WRAP(3.1415927f + vu0Micro30((e)->f50.x, (e)->f50.z))); \
        } \
    }

/* parameter record k of the file at D_0039C4F0 */
static inline BulletOwner *blt_rec(int k) {
    BulletOwner *t = (BulletOwner *)((u8 *)D_0039C4F0 + 0x10);
    return &t[k];
}

/* the per-frame step: grows and moves the object, homes in on fA4, tests the way from f40 to
   f30 against the walls and the ground, feeds the effect's direction, counts f84 down and then
   goes on with the record f43 or releases the object */
//@ func_001B3A90 0x1b3a90
void func_001B3A90(Bullet *e, f32 dt) {
    BulletVec v;
    BulletVec s;
    BulletVec m[4];
    BulletOwner *r;
    f32 w;
    if (!e->b0) {
        return;
    }
    r = e->f70;
    if (e->f88 != NULL) {
        dt *= e->f88->m.f6C;
    } else {
        dt *= D_0039BF7C;
    }
    if (e->fA8 != 0) {
        vu0CopyVector(&e->f40, &e->f30);
    }
    if (!e->b2) {
        e->f78 += (int)r->f3A * dt;
        e->f80 += (int)r->f3B * dt;
        e->f7C += (int)r->f3E;
        switch (r->f35) {       /* 0 flies on its own, 1 stays with its owner */
        case 0:
            vu0ScaleVector(&s, &e->f10, e->f74 * dt);
            vu0AddVector(&e->f00, &e->f00, &s);
            vu0Micro70(m, (void *)0x70000000, 3.1415927f * r->f3D / 180.0f);
            vu0ApplyMatrix(&e->f20, m, &e->f20);
            vu0ScaleVector(&v, &e->f20, e->f7C);
            BLT_DRIFT(e, r, dt);
            vu0AddVector(&e->f30, &v, &e->f00);
            vu0AddVector(&e->f30, &e->f30, &e->f60);
            break;
        case 1:
            vu0CopyVector(&e->f00, &e->f88->f90);
            vu0CopyVector(&e->f10, &e->f88->f70);
            w = r->f3D * dt;
            vu0Micro70(m, (void *)0x70000000, 3.1415927f * w / 180.0f);
            vu0ApplyMatrix(&e->f20, m, &e->f20);
            vu0ScaleVector(&v, &e->f20, e->f7C);
            BLT_DRIFT(e, r, dt);
            vu0AddVector(&e->f30, &v, &e->f00);
            vu0AddVector(&e->f30, &e->f30, &e->f60);
            break;
        }
    }
    if (r->f30 & 4) {
        e->fAC += dt;
        e->f00.y += e->fAC;
    }
    if (r->f30 & 0x10000) {     /* turns towards fA4 */
        if (e->fA4 != NULL) {
            if (!e->fA4->f11C || !e->fA4->b198_1) {
                e->fA4 = NULL;
            } else if (5.0f < (f32)e->fA8) {
                BulletVec d;
                f32 t;
                f32 u;
                vu0SubVector(&d, &e->fA4->f90, &e->f30);
                d.y = 0.0f;
                vu0Normalize(&d, &d);
                t = ((f32)e->fA8 - 5.0f) / 60.0f;
                u = 1.0f - (1.0f > t ? t : 1.0f);
                if (!(0.0f <= vu0InnerProduct(&d, &e->f10)) || (e->fA4->m.f30->f18 & 0x800)) {
                    e->fA4 = NULL;
                    vu0ScaleVector(&e->f50, &e->f50, 0.25f * u);
                } else {
                    vu0ScaleVector(&e->f50, &d, 0.25f * u);
                }
            }
        }
        vu0AddVector(&e->f10, &e->f50, &e->f10);
        vu0Normalize(&e->f10, &e->f10);
    }
    if (!(r->f30 & 0x20000000)) {
        BulletVec p;
        int k = (r->f30 & 0x4000000) ? 0 : 1;
        if (r->f30 & 0x80000) {
            if (0.0001f < vu0Distance2(&e->f40, &e->f30)) {
                BulletHit h;
                h.f00 = &e->f40;
                h.f04 = &e->f30;
                h.f08 = NULL;
                h.f0C = e->f78;
                h.f10 = e->f80;
                func_001FAEB0(&h, (void *)k);
                if (h.f18.w & 0x8000) {
                    vu0CopyVector(&e->f30, &e->f40);
                } else if (h.f18.w & 0xFF) {    /* bounces off the wall */
                    BulletVec m2[4];
                    f32 a;
                    f32 b;
                    vu0UnitMatrix(m2);
                    a = vu0Micro30(e->f10.x, e->f10.z);
                    a += 3.1415927f;
                    if (a > 3.1415927f) {
                        a -= 6.2831855f;
                    }
                    b = a - vu0Micro30(h.f30.x, h.f30.z);
                    if (b > 3.1415927f) {
                        b -= 6.2831855f;
                    } else if (b < -3.1415927f) {
                        b += 6.2831855f;
                    }
                    b *= -2.0f;
                    e->f10.x *= -0.6f;
                    e->f10.z *= -0.6f;
                    vu0Micro70(m2, m2, b);
                    vu0ApplyMatrix(&e->f10, m2, &e->f10);
                }
            }
        } else {
            if (0.0001f < vu0Distance2XZ(&e->f40, &e->f30)) {
                BulletHit h;
                BulletVec a;
                BulletVec b;
                vu0CopyVector(&a, &e->f40);
                vu0CopyVector(&b, &e->f30);
                h.f00 = &a;
                h.f04 = &b;
                h.f08 = NULL;
                h.f0C = e->f78;
                h.f10 = 2.0f * e->f80;
                func_001FAEB0(&h, (void *)k);
                if (h.f18.b) {
                    if (r->f30 & 0x100) {
                        vu0CopyVector(&e->f30, &e->f40);
                    } else {
                        vu0CopyVector(&e->f30, &h.f20);
                        e->f84 = 0.0f;
                    }
                }
            }
        }
        vu0CopyVector(&p, &e->f30);
        p.y = e->f40.y;
        if (r->f30 & 1) {
            e->f30.y = func_001FA700(&p);
        } else if (r->f30 & 0x80000) {
            f32 y = func_001FA700(&p);
            if (y < e->f30.y) {
                e->f00.y = e->f30.y = y - dt;
                e->fAC = 0.0f;
                vu0ScaleVector(&e->f10, &e->f10, 0.6f);
            }
        } else {
            f32 y = func_001FA700(&p);
            if (y < e->f30.y) {
                e->f30.y = y;
                e->f84 = 0.0f;
            }
        }
    }
    if (e->f70->f45 == 0x75) {
        if (e->fB8 != NULL) {
            BulletVec *d = ((BulletVec **)e->fB8)[1];
            vu0SubVector(d, &e->f30, &e->f40);
            vu0Normalize(d, d);
        } else if (e->f98 != NULL) {
            BulletVec *d = *(BulletVec **)((u8 *)e->f98 + 0xF8);
            vu0SubVector(d, &e->f30, &e->f40);
            vu0Normalize(d, d);
        }
    }
    if (!e->b1) {
        e->f84 -= dt;
        if (e->f84 <= 0.0f) {
            e->f84 = 0.0f;
            if (r->f30 & 0x400) {
                Chara *o = e->f88;
                u16 g = e->f96;
                BulletOwner *n = blt_rec(r->f43);
                func_001B3A30(e);
                func_001B4B40(e);
                func_001B3410(e, n, &e->f30, &e->f20, o);
                func_001B4B70(e, n);
                e->f96 = g;
            } else {
                func_001B4A30(e);
            }
        }
    }
    e->fA8++;
}

//@ func_001B4A30 0x1b4a30
void func_001B4A30(Bullet *p) {
    if (p->f88 != NULL) {
        func_0016B1C0(p->f88, p);
    }
    if (p->f70 != NULL && (p->f70->f30 & 0x2000000)) {
        func_00255E90(5, &p->f30);
    }
    func_001B4B40(p);
    func_001B3A30(p);
    p->f70 = NULL;
    p->f88 = NULL;
    p->b0 = 0;
    p->b1 = 0;
    p->b2 = 0;
    p->b3 = 0;
    p->f90 = 0;
    p->fA4 = 0;
    p->f96 = 3;
    p->fB0 = 0;
    p->fAC = 0.0f;
    p->fA0 = NULL;
    p->f98 = 0;
    p->f9C = 0;
    p->fB8 = 0;
}

//@ func_001B4B40 0x1b4b40
void func_001B4B40(Bullet *p) {
    if (p->fA0 != NULL) {
        p->fA0->used = 0;
        p->fA0 = NULL;
    }
}

/* Plays the sound of the record q, if it has one, at the position of the object p */
//@ func_001B4B70 0x1b4b70
void func_001B4B70(Bullet *p, BulletOwner *q) {
    int id;
    if (q != NULL && q->f1A != 0 && q->f1A != 0xFF) {
        func_0015E9D0(&id, q->f1A);
        func_002EACD0(id, 0, &p->f30);
    }
}

/* hit segment: four corner vectors at 0x20..0x50 */
typedef struct {
    u8 pad00[0x20];
    BulletVec f20;
    BulletVec f30;
    BulletVec f40;
    BulletVec f50;
} Seg;
typedef struct { u8 pad[0x50]; Seg *f50; } Hit;
typedef struct { BulletVec a, b, c, d, e; } Five;
extern int func_0016C7B0(Five *, BulletVec *, int, f32, f32);
//@ func_001B4BD0 0x1b4bd0
void func_001B4BD0(Bullet *p, Hit *h, BulletVec *out, int arg3) {
    BulletVec pos;
    Five s;
    BulletVec m1;
    BulletVec m2;
    Seg *g = h->f50;
    vu0CopyVector(&s.a, &g->f40);
    vu0CopyVector(&s.e, &g->f40);
    vu0CopyVector(&s.b, &g->f50);
    vu0CopyVector(&s.c, &g->f30);
    vu0CopyVector(&s.d, &g->f20);
    vu0CopyVector(&pos, &p->f30);
    pos.y += 2.0f * p->f80;
    if (func_0016C7B0(&s, &pos, arg3, 2.0f * (2.0f * p->f80), 2.0f * p->f78)) {
        vu0SubVector(&m1, &g->f20, &g->f30);
        vu0ScaleVector(&m1, &m1, 0.5f);
        vu0AddVector(&m1, &m1, &g->f30);
        vu0SubVector(&m2, &g->f40, &g->f50);
        vu0ScaleVector(&m2, &m2, 0.5f);
        vu0AddVector(&m2, &m2, &g->f50);
        vu0SubVector(out, &m1, &m2);
        vu0Normalize(out, out);
    }
}

#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
/* func_0014FD40: model.h, D_00484300: types.h (batch 46) */
//@ func_001B4D70 0x1b4d70
void func_001B4D70(Bullet *p, f32 a) {
    BulletVec t;
    if (p->fA0 != NULL) {
        f32 w;
        u32 *q;
        vu0ApplyMatrix(&t, D_0039C4C0, (u8 *)p->fA0 + 0x150);
        w = func_001C5C10(t.z, a);
        q = PKT_SP;
        *q++ = 0x10000001;
        *q++ = 0;
        PKT_SP = q;
        PKT32(0);
        PKT32(0x6C010001);
        D_00484300.w = w;
        vu0FTOI4Vector(PKT_SP, &D_00484300);
        PKT_SP += 4;
        vu0Micro50((u8 *)p->fA0 + 0x120, (void *)0x700000C0, &p->f30);
        func_0014FD40(p->fA0);
    }
}

/* ---- 0x1b4e90: string literal (__FILE__ of Bullet.c) owned by this function:
   the unit's rodata range in config/units.csv makes the C object provide it */
//@ func_001B4E90 0x1b4e90
void func_001B4E90(void) {
    D_0039C4F0 = func_001026A0(1, 0x152, 0, 1, 0, 0, "Bullet.c", 0x2DF);
}

//@ func_001B4ED0 0x1b4ed0
void func_001B4ED0(void) {
    func_00102E90(D_0039C4F0);
    D_0039C4F0 = NULL;
}

/* Interpolator (0x14 bytes) [V offsets]: moves cur[] towards tgt[] and f10 towards f11
 * over f12 frames; f13 counts frames. -1 in cur/tgt[2..3] means "unused". */
typedef struct {
    s16 cur[4];     /* 0x00 */
    s16 tgt[4];     /* 0x08 */
    u8 f10;         /* 0x10 */
    u8 f11;         /* 0x11 */
    u8 len;         /* 0x12 */
    u8 time;        /* 0x13 */
} BulletLerp;

#define LERP_K 0.8f

//@ func_001B4EF0 0x1b4ef0
int func_001B4EF0(BulletLerp *l, s16 *out, u8 *outb, int linear, f32 scale) {
    f32 t;
    f32 k;

    l->time++;
    if (l->time >= l->len) {
        if (out != NULL) {
            out[0] = l->tgt[0];
            out[1] = l->tgt[1];
            out[2] = l->tgt[2];
            out[3] = l->tgt[3];
        }
        l->cur[0] = l->tgt[0];
        l->cur[1] = l->tgt[1];
        l->cur[2] = l->tgt[2];
        l->cur[3] = l->tgt[3];
        l->f10 = l->f11;
        l->time = 0;
        l->len = 0;
        if (outb != NULL) {
            *outb = l->f11;
        }
        return 1;
    }
    if (linear) {
        /* a ternary, not if/else: if/else gets 2 padding nops after div.s */
        t = (l->len == 0) ? 0.0f : (f32)l->time / (f32)l->len;
    } else if (l->len == 0) {
        t = 0.0f;
    } else {
        k = 0.3f * l->len;
        if (l->time < (u8)k) {
            t = (LERP_K * l->time) / k;
        } else {
            t = LERP_K + ((1.0f - LERP_K) * (l->time - k)) / (l->len - k);
        }
    }
    if (out != NULL) {
        out[0] = l->cur[0] + scale * (t * (l->tgt[0] - l->cur[0]));
        out[1] = l->cur[1] + scale * (t * (l->tgt[1] - l->cur[1]));
        if (l->cur[2] != -1 && l->tgt[2] != -1) {
            out[2] = l->cur[2] + scale * (t * (l->tgt[2] - l->cur[2]));
        } else {
            out[2] = -1;
        }
        if (l->cur[3] != -1 && l->tgt[3] != -1) {
            out[3] = l->cur[3] + scale * (t * (l->tgt[3] - l->cur[3]));
        } else {
            out[3] = -1;
        }
    }
    if (outb != NULL) {
        *outb = l->f10 + t * (l->f11 - l->f10);
    }
    return 0;
}
