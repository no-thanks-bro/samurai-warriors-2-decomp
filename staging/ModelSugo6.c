/* ModelSugo6.c -- 0x2E6190-0x2E9440 (57 functions, 0x32B0 bytes).
   Batch 41 staging copy (harness only, not in the build): the board-game (sugoroku) mode's
   model objects. Functions in address order; a function still in asm is a placeholder
   comment. Status and notes: docs/notes/batch41.md.

   Status: 28 of the 30 attempted functions MATCH (harness, --data clean: the C emits no
   data); func_002E64B0 and func_002E7080 parked in #if 0 blocks at their place.

   Data of this unit used here (all extern, nothing emitted by the C):
     .rodata 0x38EFF0 u8[21][2]   D_0038EFF0, per model type: (?, texture index)
     .data   0x36D7F8 SgXZ[7]     D_0036D7F8, x/z pairs (func_002E7080, parked)
     .bss    0x5C5C30 SgBlk       D_005C5C30 (0x1F0): object pointer tables, model table,
                                  texture state (splat labels D_005C5C38 / C48 / D88 / DB8 /
                                  DBC / DC0 / E14 / E18 / E1C are its members)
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

/* object with four model instances (D_005C5DB8) */
typedef struct {
    ModelInst m[4]; /* 0x000 */
    u8 pad5C0[0x10];
    int f5D0[4];    /* 0x5D0 */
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
    ModelInst *f;          /* 0x18C D_005C5DBC */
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
    u8 pad23[0xD];
} SgPl;
typedef struct {
    u8 pad[0x2E50];
    SgPl pl[4];     /* 0x2E50 */
} SgGame;
extern u8 D_005BE140[];
#define SG_GAME ((SgGame *)D_005BE140)

extern SgBlk D_005C5C30;
extern u8 D_0038EFF0[][2];
int func_001CE720(int p, QVec *pos, QVec *dir, int x); /* effect.c */
void func_00104DB0(void *p, int c, int n);
void func_0014FD40(ModelInst *inst);
void func_002E7D30(SgObjB *p);
void func_002E9080(int k, u8 c);
void func_002EC550(SgObjB *p);
void func_002EC600(SgObjB *p);
void func_002EC9A0(SgObjB *p);

/* func_002E6190: asm */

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
static inline f32 fabsf_m(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %0" : "=f"(r) : "0"(x));
    return r;
}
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

/* func_002E6540: asm */
/* func_002E6690: asm */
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

/* func_002E6F10: asm */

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

/* func_002E70D0: asm */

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

/* func_002E76F0: asm */
/* func_002E78E0: asm */
/* func_002E79A0: asm */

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

/* func_002E7BC0: asm */

//@ func_002E7CE0 0x2E7CE0
void func_002E7CE0(int i) {
    SgObjB *p = D_005C5C30.b[i];
    func_002EC550(p);
    func_00102E90(p);
    D_005C5C30.b[i] = 0;
}

/* func_002E7D30: asm */

//@ func_002E7ED0 0x2E7ED0
void func_002E7ED0(int i) {
    SgObjB *p = D_005C5C30.b[i];
    func_002E7D30(p);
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

/* func_002E8170: asm */
/* func_002E8280: asm */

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

/* func_002E8420: asm */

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

/* func_002E8570: asm */
/* func_002E86D0: asm */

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

/* func_002E87D0: asm */

//@ func_002E8870 0x2E8870
void func_002E8870(void) {
    ModelInst *p = D_005C5C30.f;
    func_0014FD20(p);
    func_00102E90(p);
    D_005C5C30.f = 0;
}

/* func_002E88B0: asm */

//@ func_002E8A30 0x2E8A30
void func_002E8A30(void) {
    ModelInst *p = D_005C5C30.f;
    func_002E9080(D_0038EFF0[MI_B167(p)][1], MI_B166(p));
    func_0014FD40(p);
}

//@ func_002E8A80 0x2E8A80
void func_002E8A80(int c) {
    MI_B166(D_005C5C30.f) = c;
}

/* func_002E8A90: asm */
/* func_002E8B20: asm */
/* func_002E8CA0: asm */
/* func_002E8D30: asm */

//@ func_002E8E70 0x2E8E70
void func_002E8E70(void) {
    int i;
    for (i = 0; i < 4; i++) {
        func_002E7F30(i);
    }
}

/* func_002E8EB0: asm */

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

/* func_002E9140: asm */
/* func_002E9350: asm */
