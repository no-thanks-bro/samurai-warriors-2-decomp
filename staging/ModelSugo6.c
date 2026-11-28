/* ModelSugo6.c -- 0x2E6190-0x2E9440 (57 functions, 0x32B0 bytes).
   Staging copy (harness only, not in the build; batches 41 and 43): the board-game
   (sugoroku) mode's model objects. Functions in address order; a function still in asm is a
   placeholder comment. Status and notes: docs/notes/batch41.md, docs/notes/batch43.md.

   Status: 47 of 57 functions MATCH (harness, --data clean). Parked in #if 0 blocks at their
   place: func_002E64B0, func_002E7080 (batch 41), func_002E9140 (batch 43). func_002E6690 is
   blocked by func_002E64B0. Still asm: 0x2E67E0, 6990, 72F0, 7D30, 88B0, 8B20.

   Data the C emits (.rodata): jtbl 0x38F080 (0x30, func_002E76F0) and "ModelSugo6.c"
   0x38F0B0 (0xD, func_002E8A90). Data of this unit used through externs:
     .rodata 0x38EFF0 u8[21][2]   D_0038EFF0, per model type: (?, texture index); also read
                                  by the asm func_002E8B20 and the parked func_002E9140
     .rodata 0x38F020 f32[8][3]   D_0038F020, board positions {x, z, facing} (func_002E8570 only)
     .data   0x36D730..0x36D7B0   light tables for func_00149960 / func_0014FF00
     .data   0x36D7C0 u8[][4][4]  D_0036D7C0 (func_002E6F10)
     .data   0x36D7F8 SgXZ[7]     D_0036D7F8, x/z pairs (func_002E7080, parked)
     .bss    0x5C5C30 SgBlk       D_005C5C30 (0x1F0): object pointer tables, model table,
                                  texture state (splat labels D_005C5C38 / C48 / D88 / DB8 /
                                  DBC / DC0 / E14 / E18 / E1C are its members)
     .bss    0x5C127A..0x5C127F   D_005C127A / 7E / 7F bytes (turn order, turn, board size)
     .bss    0x5BE140             D_005BE140, the board-game state block (asm units) */

#include "common.h"
#include "linkdata.h"
#include "macros.h"
#include "model.h"
#include "types.h"
#include "vu0.h"

/* u8 views of ModelInst bytes 0x166 / 0x167 (model.h has s8 f166 and a pad at 0x167;
   this unit reads both with lbu): for promotion as u8 fields */
#define MI_B166(p) (((u8 *)(p))[0x166])
#define MI_B167(p) (((u8 *)(p))[0x167])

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

/* .bss 0x5BE140: the board-game state block (asm units); per-player records of 0x30
   bytes at 0x2E50 (only the bytes read here) */
typedef struct {
    u8 pad00[0xD];
    u8 fD;          /* 0x2E5D + 0x30 * j */
    u8 pad0E[0x14];
    u8 f22;         /* 0x2E72 + 0x30 * j: object index */
    u8 f23;         /* 0x2E73 + 0x30 * j: piece colour (func_002E9140) */
    struct {
        u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } f24;          /* 0x2E74 + 0x30 * j: b4..b6 = row 0..2 hidden (func_002E8280) */
    u8 pad25[0xB];
} SgPl;
typedef struct {
    u8 pad[0x2E50];
    SgPl pl[4];     /* 0x2E50 */
} SgGame;
extern u8 D_005BE140[];
#define SG_GAME ((SgGame *)D_005BE140)
/* (the byte at 0x2F0A + 6 * i = owner of board square i, read by the parked func_002E9140) */

extern SgBlk D_005C5C30;
extern u8 D_0038EFF0[][2];
extern u8 D_005C127F[];          /* .bss byte (lui-addressed), 1 = 0x50 objects in c[], else 0x39 */
extern f32 D_0036D730[3][4];     /* .data light tables passed to func_00149960 */
extern f32 D_0036D760[3][4];
extern f32 D_0036D790[4];
void func_00149960(ModelInst2 *, const float (*)[4], const float (*)[4], const float *);
int func_002E6190(QVec *pos);
void func_002EC250(SgObjB *p);
void func_002EC2D0(SgObjB *p, int a, int b, int c);
extern QVec D_00484300;          /* .bss GS colour (also Bullet.c) */
extern f32 D_0036D7A0[4];        /* .data, third argument of func_0014FF00 */
extern f32 D_0036D7B0[4];
void func_00105490(u64 *p);
void func_0014FF00(const float (*)[4], const float (*)[4], const float *);
void func_00107790(void *tim2, int vram, int cbp, int *pvram, int *pcbp); /* (StgTexture.c) */
void func_002E72F0(int i, int *t0, int *t1);
void func_002E8170(int a, int b);
void func_002E8570(void);
void func_002E88B0(void);
void func_002E6990(int i);
extern u8 D_005C127A[];          /* .bss u8[4]: player order (?) */
extern u8 D_005C127E[];          /* .bss byte: current turn index into D_005C127A (?) */
void func_002A8900(int a);       /* (sc_ctrl.c) */
void func_002A8980(int a, int b);
void func_002A8A20(int a);
void func_00148780(Model *m);    /* (ModelManager.c) */
void func_001C4970(void);        /* (ModelManager.h) */
void func_0017AD60(void);        /* (MotionManager.c) */
void func_002E9060(void);
void func_002E9350(void);
#define PKT_SP SPR(u32 *, 0x158)       /* scratchpad GS packet pointer (as Bullet.c) */
#define PKT32(v) (*PKT_SP++ = (v))
int func_001CE720(int p, QVec *pos, QVec *dir, int x); /* effect.c */
void func_00104DB0(void *p, int c, int n);
void func_0014FD40(ModelInst *inst);
void func_002E7D30(SgObjB *p, f32 t);
void func_002E9080(int k, u8 c);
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

/* ModelInst 0x120: its 4x4 matrix (written by func_002E76F0) -- for promotion as a field */
#define MI_M120(p) ((void *)((u8 *)(p) + 0x120))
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
int func_002E6190(QVec *pos) {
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
void func_002E6330(QVec *pos, int id) {
    SPR(int, 0xD60) = 0;
    func_001CE720(id, pos, 0, 0);
}

//@ func_002E6370 0x2E6370
void func_002E6370(int i, int type) {
    SgObjA *p;
    D_005C5C30.a[i] = func_00102D80(0x10, 0x1E0);
    p = D_005C5C30.a[i];
    func_0014FC20(&p->m);
    func_0014FC80(&p->m, (int)D_005C5C30.mdl[type]);
    MI_B167(&p->m) = type;
    MI_B166(&p->m) = 0;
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
void func_002E6460(int i) {
    SgObjA *p = D_005C5C30.a[i];
    func_0014FD20(&p->m);
    func_00102E90(p);
    D_005C5C30.a[i] = 0;
}

/* func_002E64B0: asm -- PARKED 94.4% (2 bad, 6 runs): constant-temp colouring. The original
   builds pi with `lui v0; ori v1, v0` (the `li v0, 1` of r is scheduled between them, then
   moved into the bc1f delay slot); every form tried keeps r = 1 live across the lui
   (`lui v1; ori v1, v1`). The abs.s helper with the matching constraint ("0") gives the
   original's `mov.s f0, f12; abs.s f0, f0` copies and the in-place `abs.s f12, f12`. */
#if 0
/* (uses fabsf_m, defined at the top) */
static inline int lt_eps(f32 x) {
    int r = 1;
    if (0.0017453294f <= x) {
        r = 0;
    }
    return r;
}
int func_002E64B0(f32 a) {
    f32 t;
    if (!(0.0017453294f <= fabsf_m(a))) {
        return 1;
    }
    t = fabsf_m(a);
    if (!(0.0017453294f <= fabsf_m(1.5707964f - t))) {
        return 1;
    }
    t = fabsf_m(a);
    return lt_eps(3.1415927f - t);
}
#endif

//@ func_002E6540 0x2E6540
int func_002E6540(f32 a, f32 *p) {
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

/* func_002E6690: asm -- BLOCKED by func_002E64B0 (parked): it keeps f3 (the argument)
   live across `jal func_002E64B0`, so 0x2E64B0 must be a static C function first. */
/* func_002E67E0: asm */
/* func_002E6990: asm */

//@ func_002E6EA0 0x2E6EA0
void func_002E6EA0(int i) {
    SgObjA *p = D_005C5C30.a[i];
    if (p->f1D4) {
        func_002E9080(D_0038EFF0[MI_B167(&p->m)][1], MI_B166(&p->m));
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

/* func_002E7080: asm -- PARKED 89.5% (3 bad, 7 runs): FPU colouring / load order of the
   two table floats. The original loads x first into f1 and z into f0, then stores x, 0, z, 0.
   With the incomplete array the store of x is scheduled above the load of z (x in f0); with
   the sized array both loads come first but z is loaded first (into f1); reversed store
   order (w, z, y, x) gives the original registers. Best form below (sized array). */
#if 0
extern SgXZ D_0036D7F8[7];
void func_002E7080(int i, int k) {
    SgObjA *p = D_005C5C30.a[i];
    f32 x = D_0036D7F8[k].x;
    f32 z = D_0036D7F8[k].z;
    p->f1C0.x = x;
    p->f1C0.z = z;
    p->f1C0.y = 0.0f;
    p->f1C0.w = 0.0f;
}
#endif

//@ func_002E70D0 0x2E70D0
void func_002E70D0(void) {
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

/* func_002E72F0: asm */

//@ func_002E7580 0x2E7580
void func_002E7580(int i, int t0, int t1, int c) {
    SgObjC *p;
    D_005C5C30.c[i] = func_00102D80(0x10, 0x300);
    p = D_005C5C30.c[i];
    func_0014FC20(&p->m[0]);
    func_0014FC80(&p->m[0], (int)D_005C5C30.mdl[t0]);
    MI_B167(&p->m[0]) = t0;
    MI_B166(&p->m[0]) = c;
    func_0014FC20(&p->m[1]);
    func_0014FC80(&p->m[1], (int)D_005C5C30.mdl[t1]);
    MI_B167(&p->m[1]) = t1;
    if (t1 == 9 || t1 == 10) {
        MI_B166(&p->m[1]) = c % 4;
    } else {
        MI_B166(&p->m[1]) = 0;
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
void func_002E7690(int i) {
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
    vu0MulMatrix(MI_M120(&p->m[0]), SPR_MAT, m);
    vu0CopyVector(&v, &p->pos);
    switch (MI_B167(&p->m[1])) {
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
    vu0MulMatrix(MI_M120(&p->m[1]), SPR_MAT, m);
}

//@ func_002E78E0 0x2E78E0
#pragma push
#pragma opt_rebuildconditionals off
void func_002E78E0(void) {
    int i;
    SgObjC *p;
    for (i = 0; (D_005C127F[0] == 1 ? 0x50 : 0x39) > i; i++) {
        p = D_005C5C30.c[i];
        if (func_002E6190(&p->pos)) {
            func_002E9080(D_0038EFF0[MI_B167(&p->m[0])][1], MI_B166(&p->m[0]));
            func_0014FD40(&p->m[0]);
        }
    }
}
#pragma pop

//@ func_002E79A0 0x2E79A0
#pragma push
#pragma opt_rebuildconditionals off
void func_002E79A0(void) {
    int i;
    SgObjC *p;
    for (i = 0; (D_005C127F[0] == 1 ? 0x50 : 0x39) > i; i++) {
        p = D_005C5C30.c[i];
        if (func_002E6190(&p->pos)) {
            func_002E9080(D_0038EFF0[MI_B167(&p->m[1])][1], MI_B166(&p->m[1]));
            func_0014FD40(&p->m[1]);
        }
    }
}
#pragma pop

//@ func_002E7A60 0x2E7A60
void func_002E7A60(int i, int t0, int t1) {
    SgObjC *p = D_005C5C30.c[i];
    func_00150070(&p->m[0], D_005C5C30.mdl[t0]);
    MI_B167(&p->m[0]) = t0;
    func_00150070(&p->m[1], D_005C5C30.mdl[t1]);
    MI_B167(&p->m[1]) = t1;
}

//@ func_002E7AF0 0x2E7AF0
void func_002E7AF0(int i, int c) {
    SgObjC *p = D_005C5C30.c[i];
    MI_B166(&p->m[0]) = c;
    if (MI_B167(&p->m[1]) == 9 || MI_B167(&p->m[1]) == 10) {
        MI_B166(&p->m[1]) = c % 4;
    } else {
        MI_B166(&p->m[1]) = 0;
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
void func_002E7BC0(int i) {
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
void func_002E7CE0(int i) {
    SgObjB *p = D_005C5C30.b[i];
    func_002EC550(p);
    func_00102E90(p);
    D_005C5C30.b[i] = 0;
}

/* func_002E7D30: asm */

//@ func_002E7ED0 0x2E7ED0
void func_002E7ED0(int i, f32 t) {
    SgObjB *p = D_005C5C30.b[i];
    func_002E7D30(p, t); /* t (f12) passed through untouched */
    vu0CopyVector(&p->f60, &p->pos);
    vu0CopyVector(&p->f50, &p->f280);
}

//@ func_002E7F30 0x2E7F30
void func_002E7F30(int i) {
    func_002EC600(D_005C5C30.b[i]);
}

//@ func_002E7F60 0x2E7F60
void func_002E7F60(int i) {
    SgObjB *p = D_005C5C30.b[i];
    if (p->f290) {
        func_002EC9A0(p);
    }
}

//@ func_002E7FA0 0x2E7FA0
void func_002E7FA0(int i, int id, QVec *ofs) {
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
void func_002E8050(int a, int b, int type, int c) {
    SgObjD *p;
    D_005C5C30.d[a][b] = func_00102D80(0x10, 0x190);
    p = D_005C5C30.d[a][b];
    func_0014FC20(&p->m);
    func_0014FC80(&p->m, (int)D_005C5C30.mdl[type]);
    MI_B167(&p->m) = type;
    MI_B166(&p->m) = c;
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
void func_002E8110(int a, int b) {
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
    vu0MulMatrix(MI_M120(&p->m), SPR_MAT, m);
}
//@ func_002E8280 0x2E8280
void func_002E8280(void) {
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
                    func_002E9080(D_0038EFF0[MI_B167(&p->m)][1], MI_B166(&p->m));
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
void func_002E8420(int type, int c) {
    SgObjE *e;
    int j;
    D_005C5C30.e = func_00102D80(0x10, 0x5E0);
    e = D_005C5C30.e;
    for (j = 0; j < 4; j++) {
        func_0014FC20(&e->m[j]);
        func_0014FC80(&e->m[j], (int)D_005C5C30.mdl[type]);
        MI_B167(&e->m[j]) = type;
        MI_B166(&e->m[j]) = c;
        e->f5D0[j] = 8;
    }
    e->f5C0.x = 0.0f;
    e->f5C0.y = 0.0f;
    e->f5C0.z = 0.0f;
    e->f5C0.w = 1.0f;
}

//@ func_002E8500 0x2E8500
void func_002E8500(void) {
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
void func_002E8570(void) {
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
            vu0MulMatrix(MI_M120(&e->m[j]), SPR_MAT, m);
        }
    }
}
//@ func_002E86D0 0x2E86D0
void func_002E86D0(void) {
    int j;
    SgObjE *e = D_005C5C30.e;
    for (j = 0; j < 4; j++) {
        func_002E9080(D_0038EFF0[MI_B167(&e->m[j])][1], MI_B166(&e->m[j]));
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
    MI_B166(&e->m[0]) = c;
    MI_B166(&e->m[1]) = c;
    MI_B166(&e->m[2]) = c;
    MI_B166(&e->m[3]) = c;
}

//@ func_002E87D0 0x2E87D0
void func_002E87D0(int type, int c) {
    SgObjD *p;
    D_005C5C30.f = func_00102D80(0x10, 0x190);
    p = D_005C5C30.f;
    func_0014FC20(&p->m);
    func_0014FC80(&p->m, (int)D_005C5C30.mdl[type]);
    MI_B167(&p->m) = type;
    MI_B166(&p->m) = c;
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
void func_002E8870(void) {
    SgObjD *p = D_005C5C30.f;
    func_0014FD20(&p->m);
    func_00102E90(p);
    D_005C5C30.f = 0;
}

/* func_002E88B0: asm */

//@ func_002E8A30 0x2E8A30
void func_002E8A30(void) {
    SgObjD *p = D_005C5C30.f;
    func_002E9080(D_0038EFF0[MI_B167(&p->m)][1], MI_B166(&p->m));
    func_0014FD40(&p->m);
}

//@ func_002E8A80 0x2E8A80
void func_002E8A80(int c) {
    MI_B166(&D_005C5C30.f->m) = c;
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
/* func_002E8B20: asm */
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
void func_002E9060(void) {
    D_005C5C30.texk = 0x27;
    D_005C5C30.texc = 0xFF;
}

//@ func_002E9080 0x2E9080
void func_002E9080(int k, u8 c) {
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

/* func_002E9140: asm -- PARKED 96.2% (5 bad; batch 43, 7 compare runs + 1 compile error):
   pragma conflict. The square-count ternary `D_005C127F == 1 ? 0x50 : 0x39` comes out with
   the original's padding nops (`b; li 0x50; nop` / `li 0x39; nop`) only under
   `opt_rebuildconditionals off` (as in 0x2E78E0 / 79A0 / 8D30 / 9350), but under that
   pragma the player-colour select (`bnez; nop; b; li a3, 4` / `lbu a3`) also gets a nop
   after each arm, which the original does not have. The pragma state at the END of a function applies to all of it (tried
   in-body on/off pairs). Best form below (no pragma; only the two count nops missing).
   Also learnt: the u8-index form of the record reads (not SG_GAME->pl[k]) keeps MWCC from
   sharing one &D_005BE140 register between the square loop's IV and the colour lookup;
   `k >= 4 ? 4 : ..` (the 4 arm first) gives `slti v0; bnez` to the load arm.
   Data: the byte at 0x2F0A + 6 * i of D_005BE140 = owner of square i (0..3, 4+ = none);
   0x2E73 + 0x30 * k = SgPl.f23, colour of player k's pieces. */
#if 0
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
    for (i = 0; (D_005C127F[0] != 1 ? 0x39 : 0x50) > i; i++) {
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
#endif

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
