/* ModelSugo6.c -- 0x2E6190-0x2E9440 (57 functions, 0x32B0 bytes): the board-game
   (sugoroku) mode's model objects. Written from scratch in staging/ModelSugo6.c (batches 41
   and 43, harness only) and promoted into the build in batch 46. Notes:
   docs/notes/batch41.md, batch43.md, batch46.md; func_002E9140 matched by the select study
   (docs/notes/select_study.md), applied in batch 55.

   func_002E7080 matched in batch 77 from batch 76's fix; func_002E64B0 (batch 102's fix),
   func_002E6690 and func_002E67E0 matched in batch 103 (a chain of same-unit static callees:
   each caller keeps a value in a register across its call). func_002E6990 (the
   last asm function, VU0 inline asm) matched in batch 257: all 57 are C. Parked: none.

   Data the C emits (.rodata, units.csv range 0x38F080-0x38F0C0): jtbl 0x38F080 (0x30,
   func_002E76F0) and "ModelSugo6.c" 0x38F0B0 (0xD, func_002E8A90). Data of this unit used
   through externs:
     .rodata 0x38EFF0 u8[21][2]   D_0038EFF0, per model type: (model file index, texture
                                  index) (func_002E8B20, func_002E9140)
     .rodata 0x38C9F0             D_0038C9F0, another unit's square tables (func_002E72F0)
     .rodata 0x38F020 f32[8][3]   D_0038F020, board positions {x, z, facing} (func_002E8570 only)
     .data   0x36D730..0x36D7B0   light tables for func_00149960 / func_0014FF00
     .data   0x36D7C0 u8[][4][4]  D_0036D7C0 (func_002E6F10)
     .data   0x36D7F8 SgXZ[7]     D_0036D7F8, x/z pairs (func_002E7080)
     .bss    0x5C5C30 SgBlk       D_005C5C30 (0x1F0): object pointer tables, model table,
                                  texture state (splat labels D_005C5C38 / C48 / D88 / DB8 /
                                  DBC / DC0 / E14 / E18 / E1C are its members)
     .bss    0x5C127A..0x5C127F   D_005C127A / 7E / 7F bytes (turn order, turn, board size)
     .bss    0x5BE140             D_005BE140, the board-game state block (asm units) */

#include "common.h"
#include "linkdata.h"
#include "macros.h"
#include "tu_00104290.h"  /* the packet functions (batch 257) */
#include "model.h"
#include "types.h"
#include "vu0.h"
#include "effect.h"        /* func_001CE720 */
#include "ModelManager.h"  /* func_001C4970 */
#include "MotionManager.h" /* func_0017AD60 */
#include "SceneTitle.h"    /* func_002A8900, func_002A8980, func_002A8A20 */
#include "sugoroku.h"      /* SgPl / SgGame, D_005BE140 */
#include "ModelSugo6.h"    /* this unit's functions other units call (batch 67; func_002E9140 was a forward declaration here) */

/* object with one model instance, 0x1E0 bytes (func_002E6370) */
typedef struct {
    ModelInst m;    /* 0x000 */
    QVec f170;      /* 0x170 (0,0,0,1) */
    QVec f180;      /* 0x180 */
    QVec f190;      /* 0x190 */
    QVec f1A0;      /* 0x1A0 */
    QVec pos;       /* 0x1B0 (0,0,0,1) effect position (func_002E7280) */
    QVec f1C0;      /* 0x1C0 x / z from D_0036D7F8 */
    int f1D0;       /* 0x1D0 */
    int f1D4;       /* 0x1D4 nonzero = drawn */
    u8 pad1D8[8];
} SgObjA;

/* object with two model instances, 0x300 bytes (func_002E7580) */
typedef struct {
    ModelInst m[2]; /* 0x000, 0x170 */
    QVec pos;       /* 0x2E0 (0,0,0,1) */
    QVec f2F0;      /* 0x2F0 */
} SgObjC;

/* object set up by the next unit (func_002EC250), 0x2A0 bytes (func_002E7BC0) */
typedef struct {
    u8 pad00[0x50];
    QVec f50;          /* 0x050 copied from f280 (func_002E7ED0) */
    QVec f60;          /* 0x060 copied from pos */
    u8 pad70[0x10];
    ModelInst2 *f80;   /* 0x080 passed to func_00149960 */
    u8 pad84[0x1EC];
    QVec pos;          /* 0x270 (0,0,0,1) */
    QVec f280;         /* 0x280 (0,pi,0,0) */
    int f290;          /* 0x290 */
    int f294;          /* 0x294 */
    u8 pad298[8];
} SgObjB;

/* object with one model instance and a position, 0x190 bytes (func_002E8050) */
typedef struct {
    ModelInst m;    /* 0x000 */
    QVec pos;       /* 0x170 (0,0,0,1) */
    QVec f180;      /* 0x180 */
} SgObjD;

/* object with four model instances (D_005C5DB8), 0x5E0 bytes (func_002E8420) */
typedef struct {
    ModelInst m[4]; /* 0x000 */
    QVec f5C0;      /* 0x5C0 (0,0,0,1) */
    int f5D0[4];    /* 0x5D0 8 = not drawn (func_002E86D0) */
} SgObjE;

/* texture file: 0x08 entry size, 0x10 entries of 8 bytes */
typedef struct {
    int f0;
    int f4;
} SgTexEnt;
typedef struct {
    int f0;
    int f4;
    int f8;           /* 0x08 */
    int fC;
} SgTex;

/* .bss 0x5C5C30, 0x1F0 bytes */
typedef struct {
    SgObjA *a[2];          /* 0x000 */
    SgObjB *b[4];          /* 0x008 D_005C5C38 */
    SgObjC *c[0x50];       /* 0x018 D_005C5C48 */
    SgObjD *d[4][3];       /* 0x158 D_005C5D88 */
    SgObjE *e;             /* 0x188 D_005C5DB8 */
    SgObjD *f;             /* 0x18C D_005C5DBC (0x190 bytes, func_002E87D0) */
    Model *mdl[21];        /* 0x190 D_005C5DC0 */
    SgTex *tex;            /* 0x1E4 D_005C5E14 */
    int texk;              /* 0x1E8 D_005C5E18 */
    u8 texc;               /* 0x1EC D_005C5E1C */
    u8 pad1ED[3];
} SgBlk;

typedef struct {
    f32 x;
    f32 z;
} SgXZ;

/* SgPl / SgGame, D_005BE140 / SG_GAME: include/sugoroku.h */
/* (the byte at 0x2F0A + 6 * i = owner of board square i, read by func_002E9140) */

extern SgBlk D_005C5C30;
extern u8 D_0038EFF0[][2];
extern u8 D_005C127F[];          /* .bss byte (lui-addressed), 1 = 0x50 objects in c[], else 0x39 */
extern f32 D_0036D730[3][4];     /* .data light tables passed to func_00149960 */
extern f32 D_0036D760[3][4];
extern f32 D_0036D790[4];
static int func_002E6190(QVec *pos);
void func_002EC250(SgObjB *p);
void func_002EC2D0(SgObjB *p, int a, int b, int c);
extern f32 D_0036D7A0[4];        /* .data, third argument of func_0014FF00 */
extern f32 D_0036D7B0[4];
void func_002E72F0(int i, int *t0, int *t1);
void func_002E8170(int a, int b);
static void func_002E8570(void);
static void func_002E88B0(void);
void func_002E6990(int i);
extern u8 D_005C127A[];          /* .bss u8[4]: player order (?) */
extern u8 D_005C127E[];          /* .bss byte: current turn index into D_005C127A (?) */
static void func_002E9060(void);
void func_002E9350(void);
#define PKT_SP SPR(u32 *, 0x158)       /* scratchpad GS packet pointer (as Bullet.c) */
#define PKT32(v) (*PKT_SP++ = (v))
static void func_002E7D30(SgObjB *p, f32 t);
static void func_002E9080(int k, u8 c);
void func_002EC550(SgObjB *p);
void func_002EC600(SgObjB *p);
void func_002EC9A0(SgObjB *p);

/* abs.s with a matching constraint: `mov.s f0, f12; abs.s f0, f0` while x stays live, in place
   (`abs.s f12, f12`) once it is dead (0x2E64B0, 0x2E6540) */
static inline f32 fabsf_m(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %0" : "=f"(r) : "0"(x));
    return r;
}
/* abs.s into another register, `abs.s f2, f0` (StgTexture's fabsf_ee) */
static inline f32 fabsf_ee(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

#define SPR_MAT ((void *)0x70000000) /* scratchpad matrix */
#define SPR_C0 ((void *)0x700000C0)  /* scratchpad vector */

extern u8 D_0036D7C0[][4][4]; /* .data, indexed by three quarter-turn numbers */

/* view-space clip test against w (func_002E6190) */
static inline int sg_clip_out(QVec *v) {
    if (!(v->x <= v->w) || v->x < -v->w) {
        return 1;
    }
    if (!(v->y <= v->w) || v->y < -v->w) {
        return 1;
    }
    if (!(v->z <= v->w) || v->z < -v->w) {
        return 1;
    }
    return 0;
}

//@ func_002E6190 0x2E6190
static int func_002E6190(QVec *pos) {
    QVec v;
    vu0CopyVector(&v, pos);
    vu0ApplyMatrix(&v, (u8 *)D_0039C4C0 + 0xC0, &v);
    if (sg_clip_out(&v)) {
        return 0;
    }
    vu0CopyVector(&v, pos);
    vu0ApplyMatrix(&v, (u8 *)D_0039C4C0 + 0x100, &v);
    vu0ScaleVector(&v, &v, 1.0f / v.w);
    if (356.0f < fabsf_ee(v.x - 2048.0f)) {
        return 0;
    }
    return !(212.0f < fabsf_ee(v.y - 2048.0f));
}

//@ func_002E6330 0x2E6330
static void func_002E6330(QVec *pos, int id) {
    SPR(int, 0xD60) = 0;
    func_001CE720(id, pos, 0, 0);
}

//@ func_002E6370 0x2E6370
static void func_002E6370(int i, int type) {
    SgObjA *p;
    D_005C5C30.a[i] = func_00102D80(0x10, 0x1E0);
    p = D_005C5C30.a[i];
    func_0014FC20(&p->m);
    func_0014FC80(&p->m, (int)D_005C5C30.mdl[type]);
    p->m.f167 = type;
    p->m.f166 = 0;
    p->f170.x = 0.0f;
    p->f170.y = 0.0f;
    p->f170.z = 0.0f;
    p->f170.w = 1.0f;
    p->f180.x = 0.0f;
    p->f180.y = 0.0f;
    p->f180.z = 0.0f;
    p->f180.w = 0.0f;
    p->pos.x = 0.0f;
    p->pos.y = 0.0f;
    p->pos.z = 0.0f;
    p->pos.w = 1.0f;
    p->f190.x = 0.0f;
    p->f190.y = 0.0f;
    p->f190.z = 0.0f;
    p->f190.w = 0.0f;
    p->f1C0.x = 0.0f;
    p->f1C0.y = 0.0f;
    p->f1C0.z = 0.0f;
    p->f1C0.w = 0.0f;
    p->f1A0.x = 0.0f;
    p->f1A0.y = 0.0f;
    p->f1A0.z = 0.0f;
    p->f1A0.w = 0.0f;
    p->f1D0 = 0;
    p->f1D4 = 0;
}

//@ func_002E6460 0x2E6460
static void func_002E6460(int i) {
    SgObjA *p = D_005C5C30.a[i];
    func_0014FD20(&p->m);
    func_00102E90(p);
    D_005C5C30.a[i] = 0;
}

/* func_002E64B0: static - only func_002E6690 / func_002E6990 call it, and 0x2E6690 keeps f3
   across the call (batch 102 fix: the last compare returned as a value). */
//@ func_002E64B0 0x2E64B0
static int func_002E64B0(f32 a) {
    f32 t;
    if (!(0.0017453294f <= fabsf_m(a))) {
        return 1;
    }
    t = fabsf_m(a);
    if (!(0.0017453294f <= fabsf_m(1.5707964f - t))) {
        return 1;
    }
    t = fabsf_m(a);
    return 0.0017453294f > 3.1415927f - t;
}

/* static: only func_002E67E0 calls it. Parameter order (f32 *p, f32 a) - both orders
   compile to the same code here, the caller needs the pointer first (batch 103). */
//@ func_002E6540 0x2E6540
static int func_002E6540(f32 *p, f32 a) {
    f32 d = 0.7853982f - fabsf_m(a);
    if (!(0.2617994f <= fabsf_ee(d))) {
        *p *= -1.2f + 0.2f * fabsf_ee(d) / 0.2617994f;
        if (!(0.0017453294f <= fabsf_ee(*p))) {
            *p = 0.08726647f;
        }
        return 1;
    }
    d = 2.3561945f - fabsf_m(a);
    if (!(0.2617994f <= fabsf_ee(d))) {
        *p *= -1.2f + 0.2f * fabsf_ee(d) / 0.2617994f;
        if (!(0.0017453294f <= fabsf_ee(*p))) {
            *p = 0.08726647f;
        }
        return 1;
    }
    return 0;
}

/* func_002E6690: static (only func_002E67E0 calls it); it keeps f3 (the argument) live
   across `jal func_002E64B0`, which needs that callee as a static C function above it
   (batch 103: matched at the first run once 0x2E64B0 was static; one if / else-if chain
   with a result variable, the early-return form adds a branch per arm). */
//@ func_002E6690 0x2E6690
static f32 func_002E6690(f32 a) {
    f32 r;
    if (func_002E64B0(a)) {
        r = 0.0f;
    } else if (!(0.7853982f <= fabsf_ee(a))) {
        r = 0.1f * -a;
    } else if (!(2.3561945f <= fabsf_ee(a))) {
        if (0.0f < a) {
            r = 0.1f * (1.5707964f - a);
        } else {
            r = 0.1f * (-1.5707964f - a);
        }
    } else if (0.0f < a) {
        r = 0.1f * (3.1415927f - a);
    } else {
        r = 0.1f * (-3.1415927f - a);
    }
    return r;
}
/* func_002E67E0: keeps its argument in a1 across the calls of func_002E6540 and
   func_002E6690, so both are static C above it; static, its only caller is func_002E6990.
   Its last miss (the first lwc1 read p through a0, the original through the a1 copy) was
   func_002E6540's parameter order: `(f32 *p, f32 a)` - the pointer argument is evaluated
   first, so a0 is overwritten before the float load (batch 103). */
//@ func_002E67E0 0x2E67E0
static void func_002E67E0(SgObjA *p) {
    if (!func_002E6540(&p->f190.x, p->f1C0.x)) {
        p->f190.x = func_002E6690(p->f1C0.x);
    }
    p->f190.x = wrap_h(p->f190.x);
    if (!func_002E6540(&p->f190.y, p->f1C0.y)) {
        p->f190.y = func_002E6690(p->f1C0.y);
    }
    p->f190.y = wrap_h(p->f190.y);
    if (!func_002E6540(&p->f190.z, p->f1C0.z)) {
        p->f190.z = func_002E6690(p->f1C0.z);
    }
    p->f190.z = wrap_h(p->f190.z);
}
/* one physics step of object a[i] (caller func_002E8D30): saves the position in f1A0, moves it by
   the velocity f180, turns the angles f1C0 by f190 (wrap_h), rebuilds the matrix from them
   (vu0Micro50 times a unit matrix, Sony's vu0MulMatrix loop - the asm's "handwritten" addi
   lines); while f1D0 is set, a bounce off the floor (-50, with damping and func_002E67E0) and
   off the walls (+-300 / -600), friction 0.98 and gravity +5, and f1D0 cleared once the
   angles are square (func_002E64B0) and it moved less than 0.01. Batch 257: MATCH at the
   first run - `m` declared before `d` (d at sp+0x10), the compares as `!(c <= v)` / `c < v`.
   Global: static changes func_002E8D30's code (94.8%). */
//@ func_002E6990 0x2e6990
void func_002E6990(int i) {
    SgObjA *p = D_005C5C30.a[i];
    QVec m[4];
    QVec d;
    vu0CopyVector(&p->f1A0, &p->pos);
    vu0AddVector(&p->pos, &p->pos, &p->f180);
    p->f1C0.x = wrap_h(p->f1C0.x + p->f190.x);
    p->f1C0.y = wrap_h(p->f1C0.y + p->f190.y);
    p->f1C0.z = wrap_h(p->f1C0.z + p->f190.z);
    p->f1C0.w = 0.0f;
    vu0UnitMatrix(m);
    vu0Micro50(p->m.m120, &p->f1C0, &p->pos);
    vu0MulMatrix(p->m.m120, p->m.m120, m);
    if (p->f1D0 == 0) {
            p->f180.x = 0.0f;
            p->f180.y = 0.0f;
            p->f180.z = 0.0f;
            p->f180.w = 0.0f;
            p->f190.x = 0.0f;
            p->f190.y = 0.0f;
            p->f190.z = 0.0f;
            p->f190.w = 0.0f;
            return;
        }
        vu0SubVector(&d, &p->pos, &p->f170);
        if (-50.0f <= d.y) {
            vu0ScaleVector(&p->f180, &p->f180, 0.9f);
            p->f180.y *= -0.9f;
            p->pos.y = -50.0f + p->f170.y;
            func_002E67E0(p);
        } else if (!(-600.0f <= d.y)) {
            p->f180.y *= -1.0f;
            p->pos.y = -600.0f + p->f170.y;
        }
        if (!(-300.0f <= d.x)) {
            p->f180.x *= -1.0f;
            p->pos.x = -300.0f + p->f170.x;
        } else if (300.0f < d.x) {
            p->f180.x *= -1.0f;
            p->pos.x = 300.0f + p->f170.x;
        }
        if (!(-300.0f <= d.z)) {
            p->f180.z *= -1.0f;
            p->pos.z = -300.0f + p->f170.z;
        } else if (300.0f < d.z) {
            p->f180.z *= -1.0f;
            p->pos.z = 300.0f + p->f170.z;
        }
        vu0ScaleVector(&p->f180, &p->f180, 0.98f);
        p->f180.y += 5.0f;
        if (func_002E64B0(p->f1C0.x) && func_002E64B0(p->f1C0.y) && func_002E64B0(p->f1C0.z)) {
            if (!(0.0001f <= vu0Distance2(&p->f1A0, &p->pos))) {
                p->f1D0 = 0;
            }
        }
}

//@ func_002E6EA0 0x2E6EA0
static void func_002E6EA0(int i) {
    SgObjA *p = D_005C5C30.a[i];
    if (p->f1D4) {
        func_002E9080(D_0038EFF0[p->m.f167][1], p->m.f166);
        func_0014FD40(&p->m);
    }
}

/* angle -> nearest quarter turn 0..3 (func_002E6F10) */
static inline int sg_quad(f32 a) {
    return ((int)((3.1415927f + a) / 0.7853982f) + 1) / 2 % 4;
}

//@ func_002E6F10 0x2E6F10
int func_002E6F10(int i) {
    SgObjA *p = D_005C5C30.a[i];
    if (p->f1D4) {
        return D_0036D7C0[sg_quad(p->f1C0.x)][sg_quad(p->f1C0.y)][sg_quad(p->f1C0.z)];
    }
    return 0;
}

/* x / z of table entry k into the object's f1C0. x is read through a volatile pointer (the
   original loads it first; batch 76 scheduling rule, guide section 6); the table is sized
   (an incomplete array lets the first store move above the z load) */
extern SgXZ D_0036D7F8[7];
//@ func_002E7080 0x2E7080
void func_002E7080(int i, int k) {
    SgObjA *p = D_005C5C30.a[i];
    f32 x = *(volatile f32 *)&D_0036D7F8[k].x;
    f32 z = D_0036D7F8[k].z;
    p->f1C0.x = x;
    p->f1C0.y = 0.0f;
    p->f1C0.z = z;
    p->f1C0.w = 0.0f;
}

//@ func_002E70D0 0x2E70D0
static void func_002E70D0(void) {
    QVec d;
    QVec m;
    f32 r;
    SgObjA *a = D_005C5C30.a[0];
    SgObjA *b = D_005C5C30.a[1];
    vu0SubVector(&d, &a->pos, &b->pos);
    if (22500.0f < vu0Distance2(&d, SPR_C0)) {
        return;
    }
    vu0AddVector(&m, &a->f180, &b->f180);
    vu0ScaleVector(&m, &m, 0.5f);
    vu0Normalize(&d, &d);
    r = vu0Distance(&m, SPR_C0);
    vu0ScaleVector(&d, &d, r);
    vu0AddVector(&a->f180, &m, &d);
    vu0ScaleVector(&d, &d, -1.0f);
    vu0AddVector(&b->f180, &m, &d);
}

//@ func_002E7280 0x2E7280
void func_002E7280(int i, int id, QVec *ofs) {
    QVec v;
    SgObjA *p = D_005C5C30.a[i];
    if (ofs == NULL) {
        vu0CopyVector(&v, &p->pos);
    } else {
        vu0AddVector(&v, &p->pos, ofs);
    }
    func_002E6330(&v, id);
}

/* D_0038C9F0 (square tables): types.h (batch 77) */
//@ func_002E72F0 0x2E72F0
#pragma push
#pragma opt_rebuildconditionals off
void func_002E72F0(int i, int *t0, int *t1) {
    int a;
    int b;
    int k;
    int found = 0;
    int f = D_005C127F[0];
    u8 c;
    u32 v;
    u8 *r;
    u8 *e;
    for (k = 0; k < 4; k++) {
        if (i == (f == 1 ? (int)D_0038C9F0[SG_GAME->pl[k].fD * 3 + 0x77E]
                         : (int)D_0038C9F0[SG_GAME->pl[k].fD * 3 + 0x77F])) {
            if (SG_GAME->pl[k].f14 == 1) {
                b = 10;
            } else {
                b = 9;
            }
            a = 4;
            found = 1;
            break;
        }
    }
    if (!found) {
        r = D_005BE140 + i * 6;
        v = *(s16 *)(r + 0x2F08);
        if (v < 200) {
            c = 15;
        } else if (v < 300) {
            c = 16;
        } else if (v < 400) {
            c = 17;
        } else {
            c = 18;
        }
        if (f == 1) {
            e = D_0038C9F0 + i * 14;
        } else {
            e = D_0038C9F0 + i * 14 + 0x460;
        }
        switch (e[6]) {
        case 0:
            break;
        case 1:
            a = 5;
            if (r[0x2F0A] < 4) {
                if (v < 400) {
                    b = 11;
                } else if (v < 800) {
                    b = 12;
                } else if (v < 1200) {
                    b = 13;
                } else {
                    b = 14;
                }
            } else {
                b = c;
            }
            break;
        case 2:
            a = 8;
            if (r[0x2F0A] < 4) {
                if (v < 400) {
                    b = 11;
                } else if (v < 800) {
                    b = 12;
                } else if (v < 1200) {
                    b = 13;
                } else {
                    b = 14;
                }
            } else {
                b = c;
            }
            break;
        case 3:
            a = 6;
            b = 19;
            break;
        case 4:
            a = 7;
            b = 20;
            break;
        }
    }
    if (t0) {
        *t0 = a;
    }
    if (t1) {
        *t1 = b;
    }
}
#pragma pop

//@ func_002E7580 0x2E7580
static void func_002E7580(int i, int t0, int t1, int c) {
    SgObjC *p;
    D_005C5C30.c[i] = func_00102D80(0x10, 0x300);
    p = D_005C5C30.c[i];
    func_0014FC20(&p->m[0]);
    func_0014FC80(&p->m[0], (int)D_005C5C30.mdl[t0]);
    p->m[0].f167 = t0;
    p->m[0].f166 = c;
    func_0014FC20(&p->m[1]);
    func_0014FC80(&p->m[1], (int)D_005C5C30.mdl[t1]);
    p->m[1].f167 = t1;
    if (t1 == 9 || t1 == 10) {
        p->m[1].f166 = c % 4;
    } else {
        p->m[1].f166 = 0;
    }
    p->pos.x = 0.0f;
    p->pos.y = 0.0f;
    p->pos.z = 0.0f;
    p->pos.w = 1.0f;
    p->f2F0.x = 0.0f;
    p->f2F0.y = 0.0f;
    p->f2F0.z = 0.0f;
    p->f2F0.w = 0.0f;
}

//@ func_002E7690 0x2E7690
static void func_002E7690(int i) {
    SgObjC *p = D_005C5C30.c[i];
    func_0014FD20(&p->m[1]);
    func_0014FD20(&p->m[0]);
    func_00102E90(p);
    D_005C5C30.c[i] = 0;
}

//@ func_002E76F0 0x2E76F0
void func_002E76F0(int i) {
    QVec m[4];
    QVec v;
    SgObjC *p = D_005C5C30.c[i];
    vu0Micro50(m, &p->f2F0, &p->pos);
    vu0MulMatrix(p->m[0].m120, SPR_MAT, m);
    vu0CopyVector(&v, &p->pos);
    switch (p->m[1].f167) {
    case 9:
    case 10:
        v.z += 55.0f;
        break;
    case 11:
        v.z += 85.0f;
        break;
    case 12:
    case 13:
    case 14:
        v.z += 75.0f;
        break;
    case 15:
    case 16:
    case 17:
    case 18:
        v.z += 85.0f;
        break;
    case 19:
        v.z += 70.0f;
        break;
    case 20:
        v.z += 60.0f;
        break;
    }
    vu0Micro50(m, &p->f2F0, &v);
    vu0MulMatrix(p->m[1].m120, SPR_MAT, m);
}

//@ func_002E78E0 0x2E78E0
#pragma push
#pragma opt_rebuildconditionals off
static void func_002E78E0(void) {
    int i;
    SgObjC *p;
    for (i = 0; (D_005C127F[0] == 1 ? 0x50 : 0x39) > i; i++) {
        p = D_005C5C30.c[i];
        if (func_002E6190(&p->pos)) {
            func_002E9080(D_0038EFF0[p->m[0].f167][1], p->m[0].f166);
            func_0014FD40(&p->m[0]);
        }
    }
}
#pragma pop

//@ func_002E79A0 0x2E79A0
#pragma push
#pragma opt_rebuildconditionals off
static void func_002E79A0(void) {
    int i;
    SgObjC *p;
    for (i = 0; (D_005C127F[0] == 1 ? 0x50 : 0x39) > i; i++) {
        p = D_005C5C30.c[i];
        if (func_002E6190(&p->pos)) {
            func_002E9080(D_0038EFF0[p->m[1].f167][1], p->m[1].f166);
            func_0014FD40(&p->m[1]);
        }
    }
}
#pragma pop

//@ func_002E7A60 0x2E7A60
void func_002E7A60(int i, int t0, int t1) {
    SgObjC *p = D_005C5C30.c[i];
    func_00150070(&p->m[0], D_005C5C30.mdl[t0]);
    p->m[0].f167 = t0;
    func_00150070(&p->m[1], D_005C5C30.mdl[t1]);
    p->m[1].f167 = t1;
}

//@ func_002E7AF0 0x2E7AF0
void func_002E7AF0(int i, int c) {
    SgObjC *p = D_005C5C30.c[i];
    p->m[0].f166 = c;
    if (p->m[1].f167 == 9 || p->m[1].f167 == 10) {
        p->m[1].f166 = c % 4;
    } else {
        p->m[1].f166 = 0;
    }
}

//@ func_002E7B50 0x2E7B50
void func_002E7B50(int i, int id, QVec *ofs) {
    QVec v;
    SgObjC *p = D_005C5C30.c[i];
    if (ofs == NULL) {
        vu0CopyVector(&v, &p->pos);
    } else {
        vu0AddVector(&v, &p->pos, ofs);
    }
    func_002E6330(&v, id);
}

//@ func_002E7BC0 0x2E7BC0
static void func_002E7BC0(int i) {
    SgObjB *p;
    int j;
    D_005C5C30.b[i] = func_00102D80(0x10, 0x2A0);
    p = D_005C5C30.b[i];
    p->pos.x = 0.0f;
    p->pos.y = 0.0f;
    p->pos.z = 0.0f;
    p->pos.w = 1.0f;
    p->f280.x = 0.0f;
    p->f280.y = 3.1415927f;
    p->f280.z = 0.0f;
    p->f280.w = 0.0f;
    p->f290 = 0;
    func_002EC250(p);
    if (i < 4) {
        for (j = 0; j < 4; j++) {
            if (i == SG_GAME->pl[j].f22) {
                break;
            }
        }
        D_005C5C30.b[i]->f294 = SG_GAME->pl[j].fD;
        func_002EC2D0(p, p->f294, p->f294, p->f294 * 4);
    }
    func_00149960(p->f80, D_0036D730, D_0036D760, D_0036D790);
}

//@ func_002E7CE0 0x2E7CE0
static void func_002E7CE0(int i) {
    SgObjB *p = D_005C5C30.b[i];
    func_002EC550(p);
    func_00102E90(p);
    D_005C5C30.b[i] = 0;
}

/* the next unit's (tu_002EC250, asm) motion channels of an SgObjB: func_002ECA60 / ECAB0 /
   ECB00 return the k-th 0x20-byte record of a table found through p->f78; its f0 points to a
   header whose f8 is the frame count; ECAA0 / ECAF0 / ECB40 read the frame (0x88 ...),
   ECB50 / ECBC0 / ECBD0 set record + frame, ECB60 / ECB90 = channel active */
typedef struct {
    u8 pad0[8];
    u32 f8;         /* 0x08 frame count */
} SgMotHdr;
typedef struct {
    SgMotHdr *f0;
    u8 pad4[0x1C];
} SgMot;
SgMot *func_002ECA60(SgObjB *p, int k);
f32 func_002ECAA0(SgObjB *p);
void func_002ECB50(SgObjB *p, SgMot *m, f32 t);
int func_002ECB60(SgObjB *p);
SgMot *func_002ECAB0(SgObjB *p, int k);
f32 func_002ECAF0(SgObjB *p);
void func_002ECBC0(SgObjB *p, SgMot *m, f32 t);
int func_002ECB90(SgObjB *p);
SgMot *func_002ECB00(SgObjB *p, int k);
f32 func_002ECB40(SgObjB *p);
void func_002ECBD0(SgObjB *p, SgMot *m, f32 t);

//@ func_002E7D30 0x2E7D30
static void func_002E7D30(SgObjB *p, f32 t) {
    SgMot *m;
    f32 r;
    m = func_002ECA60(p, 0);
    r = func_002ECAA0(p);
    r += t;
    if ((f32)(m->f0->f8 - 1) < r) {
        r = 0.0f;
    }
    func_002ECB50(p, m, r);
    if (func_002ECB60(p)) {
        m = func_002ECAB0(p, 0);
        r = func_002ECAF0(p);
        r += t;
        if ((f32)(m->f0->f8 - 1) < r) {
            r = 0.0f;
        }
        func_002ECBC0(p, m, r);
    }
    if (func_002ECB90(p)) {
        m = func_002ECB00(p, 0);
        r = func_002ECB40(p);
        r += t;
        if ((f32)(m->f0->f8 - 1) < r) {
            r = 0.0f;
        }
        func_002ECBD0(p, m, r);
    }
}

//@ func_002E7ED0 0x2E7ED0
static void func_002E7ED0(int i, f32 t) {
    SgObjB *p = D_005C5C30.b[i];
    func_002E7D30(p, t); /* t (f12) passed through untouched */
    vu0CopyVector(&p->f60, &p->pos);
    vu0CopyVector(&p->f50, &p->f280);
}

//@ func_002E7F30 0x2E7F30
static void func_002E7F30(int i) {
    func_002EC600(D_005C5C30.b[i]);
}

//@ func_002E7F60 0x2E7F60
static void func_002E7F60(int i) {
    SgObjB *p = D_005C5C30.b[i];
    if (p->f290) {
        func_002EC9A0(p);
    }
}

//@ func_002E7FA0 0x2E7FA0
static void func_002E7FA0(int i, int id, QVec *ofs) {
    QVec v;
    SgObjB *p = D_005C5C30.b[i];
    if (ofs == NULL) {
        vu0CopyVector(&v, &p->pos);
    } else {
        vu0AddVector(&v, &p->pos, ofs);
    }
    func_002E6330(&v, id);
}

//@ func_002E8010 0x2E8010
void func_002E8010(int j, int id, QVec *ofs) {
    func_002E7FA0(SG_GAME->pl[j].f22, id, ofs);
}

//@ func_002E8050 0x2E8050
static void func_002E8050(int a, int b, int type, int c) {
    SgObjD *p;
    D_005C5C30.d[a][b] = func_00102D80(0x10, 0x190);
    p = D_005C5C30.d[a][b];
    func_0014FC20(&p->m);
    func_0014FC80(&p->m, (int)D_005C5C30.mdl[type]);
    p->m.f167 = type;
    p->m.f166 = c;
    p->pos.x = 0.0f;
    p->pos.y = 0.0f;
    p->pos.z = 0.0f;
    p->pos.w = 1.0f;
    p->f180.x = 0.0f;
    p->f180.y = 0.0f;
    p->f180.z = 0.0f;
    p->f180.w = 0.0f;
}

//@ func_002E8110 0x2E8110
static void func_002E8110(int a, int b) {
    SgObjD *p = D_005C5C30.d[a][b];
    func_0014FD20(&p->m);
    func_00102E90(p);
    D_005C5C30.d[a][b] = 0;
}

//@ func_002E8170 0x2E8170
void func_002E8170(int a, int b) {
    QVec m[4];
    QVec v;
    SgObjD *p = D_005C5C30.d[a][b];
    vu0CopyVector(&v, &p->pos);
    v.x += 90.0f;
    v.z -= 90.0f;
    vu0Micro50(m, &p->f180, &v);
    if (a != D_005C127A[D_005C127E[0]]) {
        m[0].x = m[1].y = m[2].z = 0.8f;
    }
    vu0MulMatrix(p->m.m120, SPR_MAT, m);
}
//@ func_002E8280 0x2E8280
static void func_002E8280(void) {
    int j, b, f;
    SgObjD *p;
    for (b = 0; b < 3; b++) {
        for (j = 0; j < 4; j++) {
            if (b == 0) {
                f = SG_GAME->pl[j].f24.b4 != 0;
            } else if (b == 1) {
                f = SG_GAME->pl[j].f24.b5 != 0;
            } else {
                f = SG_GAME->pl[j].f24.b6 != 0;
            }
            if (!f) {
                p = D_005C5C30.d[j][b];
                if (func_002E6190(&p->pos)) {
                    func_002E9080(D_0038EFF0[p->m.f167][1], p->m.f166);
                    func_0014FD40(&p->m);
                }
            }
        }
    }
}

//@ func_002E83A0 0x2E83A0
void func_002E83A0(int a, int b, int id, QVec *ofs) {
    QVec v;
    SgObjD *p = D_005C5C30.d[a][b];
    if (ofs == NULL) {
        vu0CopyVector(&v, &p->pos);
    } else {
        vu0AddVector(&v, &p->pos, ofs);
    }
    func_002E6330(&v, id);
}

//@ func_002E8420 0x2E8420
static void func_002E8420(int type, int c) {
    SgObjE *e;
    int j;
    D_005C5C30.e = func_00102D80(0x10, 0x5E0);
    e = D_005C5C30.e;
    for (j = 0; j < 4; j++) {
        func_0014FC20(&e->m[j]);
        func_0014FC80(&e->m[j], (int)D_005C5C30.mdl[type]);
        e->m[j].f167 = type;
        e->m[j].f166 = c;
        e->f5D0[j] = 8;
    }
    e->f5C0.x = 0.0f;
    e->f5C0.y = 0.0f;
    e->f5C0.z = 0.0f;
    e->f5C0.w = 1.0f;
}

//@ func_002E8500 0x2E8500
static void func_002E8500(void) {
    int j;
    SgObjE *e = D_005C5C30.e;
    for (j = 0; j < 4; j++) {
        func_0014FD20(&e->m[j]);
    }
    func_00102E90(e);
    D_005C5C30.e = 0;
}

/* .rodata 0x38F020, 8 board positions {x, z, facing}; only func_002E8570 reads it */
extern f32 D_0038F020[8][3];

//@ func_002E8570 0x2E8570
static void func_002E8570(void) {
    QVec m[4];
    QVec r;
    QVec v;
    SgObjE *e = D_005C5C30.e;
    int j, k;
    for (j = 0; j < 4; j++) {
        k = e->f5D0[j];
        if (k < 8) {
            v.x = D_0038F020[k][0];
            v.y = 0.0f;
            v.z = D_0038F020[k][1];
            v.w = 1.0f;
            r.x = 0.0f;
            r.y = D_0038F020[k][2];
            r.z = 0.0f;
            r.w = 0.0f;
            vu0AddVector(&v, &v, &e->f5C0);
            vu0Micro50(m, &r, &v);
            vu0MulMatrix(e->m[j].m120, SPR_MAT, m);
        }
    }
}
//@ func_002E86D0 0x2E86D0
static void func_002E86D0(void) {
    int j;
    SgObjE *e = D_005C5C30.e;
    for (j = 0; j < 4; j++) {
        func_002E9080(D_0038EFF0[e->m[j].f167][1], e->m[j].f166);
        if (D_005C5C30.e->f5D0[j] < 8) {
            func_0014FD40(&e->m[j]);
        }
    }
}

//@ func_002E8770 0x2E8770
void func_002E8770(void) {
    D_005C5C30.e->f5D0[0] = 8;
    D_005C5C30.e->f5D0[1] = 8;
    D_005C5C30.e->f5D0[2] = 8;
    D_005C5C30.e->f5D0[3] = 8;
}

//@ func_002E87B0 0x2E87B0
void func_002E87B0(int c) {
    SgObjE *e = D_005C5C30.e;
    e->m[0].f166 = c;
    e->m[1].f166 = c;
    e->m[2].f166 = c;
    e->m[3].f166 = c;
}

//@ func_002E87D0 0x2E87D0
static void func_002E87D0(int type, int c) {
    SgObjD *p;
    D_005C5C30.f = func_00102D80(0x10, 0x190);
    p = D_005C5C30.f;
    func_0014FC20(&p->m);
    func_0014FC80(&p->m, (int)D_005C5C30.mdl[type]);
    p->m.f167 = type;
    p->m.f166 = c;
    p->pos.x = 0.0f;
    p->pos.y = 0.0f;
    p->pos.z = 0.0f;
    p->pos.w = 1.0f;
    p->f180.x = 0.0f;
    p->f180.y = 0.0f;
    p->f180.z = 0.0f;
    p->f180.w = 0.0f;
}

//@ func_002E8870 0x2E8870
static void func_002E8870(void) {
    SgObjD *p = D_005C5C30.f;
    func_0014FD20(&p->m);
    func_00102E90(p);
    D_005C5C30.f = 0;
}

//@ func_002E88B0 0x2E88B0
static void func_002E88B0(void) {
    QVec m[4];
    QVec v;
    SgObjD *p = D_005C5C30.f;
    f32 t = (f32)((u32)func_00102090() % 90) / 90.0f;
    vu0CopyVector(&v, &p->pos);
    v.y -= 5.0f;
    vu0Micro50(m, &p->f180, &v);
    m[2].z = m[0].x = 0.6f - 0.1f * vu0Micro00(6.2831855f * t - 3.1415927f);
    m[1].y = 1.0f;
    vu0MulMatrix(p->m.m120, SPR_MAT, m);
}

//@ func_002E8A30 0x2E8A30
static void func_002E8A30(void) {
    SgObjD *p = D_005C5C30.f;
    func_002E9080(D_0038EFF0[p->m.f167][1], p->m.f166);
    func_0014FD40(&p->m);
}

//@ func_002E8A80 0x2E8A80
void func_002E8A80(int c) {
    D_005C5C30.f->m.f166 = c;
}

//@ func_002E8A90 0x2E8A90
void func_002E8A90(void) {
    int j;
    D_005C5C30.tex = func_001026A0(1, 0xD9, 0, 0, 0, 0, "ModelSugo6.c", 0x46D);
    for (j = 0; j < 4; j++) {
        func_002A8900(SG_GAME->pl[j].fD);
        func_002A8980(SG_GAME->pl[j].fD, 1);
        func_002A8A20(SG_GAME->pl[j].fD * 4);
    }
}
//@ func_002E8B20 0x2E8B20
void func_002E8B20(void) {
    SgBlk *const b = &D_005C5C30;
    SgTex *t;
    SgTexEnt *e;
    int i;
    int vram;
    int next;
    u64 h;
    vu0Normalize(D_0036D730, D_0036D730);
    b->texk = 0x27;
    b->texc = 0xFF;
    func_00102930(1);
    t = b->tex;
    e = (SgTexEnt *)(t + 1);
    vram = 0x1820;
    for (i = 0; i < 21; i++) {
        func_00107790((u8 *)t + t->f8 * e[D_0038EFF0[i][1]].f0, vram, 0x4000, &next, 0);
        h = func_00107830((u8 *)t + t->f8 * e[D_0038EFF0[i][1]].f0, vram, 0x3FFC);
        vram = next;
        b->mdl[i] = func_00102D80(0x10, 0x30);
        func_00148500(b->mdl[i]);
        func_001486C0((u8 *)t + t->f8 * e[D_0038EFF0[i][0]].f0, b->mdl[i], h);
    }
    func_002E9140(0);
}
//@ func_002E8CA0 0x2E8CA0
void func_002E8CA0(void) {
    SgBlk *const b = &D_005C5C30;
    int i;
    func_00102960();
    func_00102930(1);
    func_002E9350();
    for (i = 0; i < 21; i++) {
        func_00148780(b->mdl[i]);
        func_00102E90(b->mdl[i]);
        b->mdl[i] = 0;
    }
    func_00102E90(b->tex);
    b->tex = 0;
    func_001C4970();
    func_0017AD60();
}
//@ func_002E8D30 0x2E8D30
#pragma push
#pragma opt_rebuildconditionals off
void func_002E8D30(f32 t) {
    int i, j;
    for (i = 0; (D_005C127F[0] == 1 ? 0x50 : 0x39) > i; i++) {
        func_002E76F0(i);
    }
    for (i = 0; i < 4; i++) {
        func_002E7ED0(i, t);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            func_002E8170(i, j);
        }
    }
    func_002E8570();
    func_002E88B0();
    for (i = 0; i < 2; i++) {
        func_002E6990(i);
    }
    if (D_005C5C30.a[0]->f1D4 && D_005C5C30.a[1]->f1D4) {
        func_002E70D0();
    }
}
#pragma pop

//@ func_002E8E70 0x2E8E70
void func_002E8E70(void) {
    int i;
    for (i = 0; i < 4; i++) {
        func_002E7F30(i);
    }
}

//@ func_002E8EB0 0x2E8EB0
void func_002E8EB0(void) {
    u64 *pk;
    u32 *q;
    int i;
    pk = func_001051D0();
    pk[2] = 0;
    pk[3] = 0x3D;
    func_00105490(pk);
    q = PKT_SP;
    *q++ = 0x10000001;
    *q++ = 0;
    PKT_SP = q;
    PKT32(0);
    PKT32(0x6C010001);
    D_00484300.w = 255.0f;
    vu0FTOI4Vector(PKT_SP, &D_00484300);
    PKT_SP += 4;
    func_0014FF00(D_0036D730, D_0036D760, D_0036D7A0);
    func_002E9060();
    func_002E78E0();
    func_002E8A30();
    func_002E79A0();
    func_002E8280();
    func_002E9060();
    for (i = 0; i < 4; i++) {
        func_002E7F60(i);
    }
    func_002E9060();
    func_0014FF00(D_0036D730, D_0036D760, D_0036D7A0);
    pk = func_00106170();
    func_00106210(pk, 0);
    func_001062E0(pk);
    func_002E86D0();
    func_0014FF00(D_0036D730, D_0036D760, D_0036D7B0);
    for (i = 0; i < 2; i++) {
        func_002E6EA0(i);
    }
    func_002E9060();
}

//@ func_002E9060 0x2E9060
static void func_002E9060(void) {
    D_005C5C30.texk = 0x27;
    D_005C5C30.texc = 0xFF;
}

//@ func_002E9080 0x2E9080
static void func_002E9080(int k, u8 c) {
    SgBlk *const b = &D_005C5C30; /* declared first; the first reads stay folded %lo loads */
    SgTex *t = D_005C5C30.tex;
    SgTexEnt *e = (SgTexEnt *)(t + 1); /* entry table right after the 0x10-byte header */
    if (D_005C5C30.texk != k) {
        func_00104DB0((u8 *)t + t->f8 * e[k].f0, c, 0x3FFC);
    } else if (b->texc != c) {
        func_00104DB0((u8 *)t + t->f8 * e[k].f0, c, 0x3FFC);
    }
    b->texk = k;
    b->texc = c;
}

/* the board's square count (D_005C127F == 1: the small board, 0x50 squares). The enum-typed
   target keeps the select below as branches with 8-aligned labels (`b J; li 0x50; nop; L:
   li 0x39; nop; J:`) where an int is rebuilt into a conditional expression (select study,
   docs/notes/select_study.md; batch 55) */
typedef enum { SG_SQ_LARGE = 0x39, SG_SQ_SMALL = 0x50 } SgSqCount;
static inline int sg_sq_count(void) {
    SgSqCount n;
    if (D_005C127F[0] == 1) {
        n = SG_SQ_SMALL;
    } else {
        n = SG_SQ_LARGE;
    }
    return n;
}
//@ func_002E9140 0x2E9140
void func_002E9140(int load) {
    SgBlk *const b = &D_005C5C30;
    int t0;
    int t1;
    int next;
    int vram;
    int i, j;
    int k, c;
    if (load) {
        SgTex *t = b->tex;
        SgTexEnt *e = (SgTexEnt *)(t + 1);
        vram = 0x1820;
        for (i = 0; i < 21; i++) {
            func_00107790((u8 *)t + t->f8 * e[D_0038EFF0[i][1]].f0, vram, 0x4000, &next, 0);
            vram = next;
        }
    }
    b->texk = 0x27;
    b->texc = 0xFF;
    for (i = 0; i < 4; i++) {
        func_002E7BC0(i);
    }
    for (i = 0; i < 2; i++) {
        func_002E6370(i, 1);
    }
    for (i = 0; sg_sq_count() > i; i++) {
        func_002E72F0(i, &t0, &t1);
        k = D_005BE140[0x2F0A + i * 6];
        if (k >= 4) c = 4; else c = D_005BE140[0x2E73 + k * 0x30];
        func_002E7580(i, t0, t1, c);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (i >= 4) c = 4; else c = D_005BE140[0x2E73 + i * 0x30];
            func_002E8050(i, j, 3, c);
        }
    }
    func_002E8420(0, 4);
    func_002E87D0(2, 4);
}

//@ func_002E9350 0x2E9350
#pragma push
#pragma opt_rebuildconditionals off
void func_002E9350(void) {
    int a, b;
    func_002E8870();
    func_002E8500();
    for (a = 0; a < 4; a++) {
        for (b = 0; b < 3; b++) {
            func_002E8110(a, b);
        }
    }
    for (b = 0; (D_005C127F[0] == 1 ? 0x50 : 0x39) > b; b++) {
        func_002E7690(b);
    }
    for (b = 0; b < 2; b++) {
        func_002E6460(b);
    }
    for (b = 0; b < 4; b++) {
        func_002E7CE0(b);
    }
}
#pragma pop
