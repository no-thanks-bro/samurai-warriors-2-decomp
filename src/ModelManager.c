/* ModelManager.c -- 0x1C40D0-0x1C5DE0 (37 functions, 0x1D10 bytes).
   Batch 4 decomp, promoted to src/; functions tagged "//@ name 0xADDR" for tools/mwcc_try.py.
   Model manager: per-kind model descriptor tables (.data 0x3636B0, 0x363AB0), loaded model
   resources, GS texture allocation, and fixed pools of model instances in .bss.
   Status: 37/37 MATCH with the harness defaults (also with -DDEFINE_DATA); func_001C4330
   (VU0) with include/vu0.h since batch 10. Model / ModelInst / ModelInst2: include/model.h. Variables stay
   extern; the DEFINE_DATA path is not enabled in the build (rodata range = the literal only).

   Data of this unit:
     .rodata 0x377DF0 float[3][4], 0x377E20 float[3][4], 0x377E50 float[4] (func_001C55F0)
                                                          -- defined under DEFINE_DATA
             0x377E60 "ModelManager.c" (0xF) -- reached through the extern D_00377E60 (no
                      rodata range; it could now come from the C object)
     .data   0x3636B0 MdlDesc[64] (0x400), 0x363AB0 MdlDesc2[206] (0xCE0) -- extern
             (0x363170.. vec4[10] written by func_001C4330 lies before the file_map range)
     .sbss   0x39C4F4 MdlParam *, 0x39C4F8 / 0x39C500 / 0x39C508 u64 texture handles
     .bss    0x4FC500 MdlTex[18], 0x4FC620 VramState, 0x4FC630 MdlSlot[206],
             0x4FD310 ModelInst2[8], 0x4FE410 ModelInst[16], 0x4FFB10 ModelInst2[2],
             0x4FFF50 ModelInst[16], 0x501650 ModelInst2[24], 0x504950 ModelInst[183]
             (+0x80 unreferenced gap), 0x515060 Model[206], 0x517700 ModelInst2[4],
             0x517F80 ModelInst2[45], 0x51DF20 ModelInst2[12], 0x51F8A0 MdlRes[64]
             (ends 0x524CA0 = unit .bss end; 14 objects = file_map's 14 items) */

#include "common.h"
#include "linkdata.h"
#include "macros.h"
#include "model.h"
#include "types.h"
#include "HorseModel.h"
#include "ModelManager.h"
#include "vu0.h"

/* Model (0x30), ModelInst (0x170), ModelInst2 (0x220): include/model.h */

/* .data 0x3636B0: 64 descriptors of 16 bytes */
typedef struct {
    u16 f0;   /* 0x0 */
    u16 f2;   /* 0x2 */
    int f4;   /* 0x4 */
    int f8;   /* 0x8 */
    u16 fC;   /* 0xC */
    u8 fE;    /* 0xE */
    u8 fF;    /* 0xF */
} MdlDesc;

/* .data 0x363AB0: 206 (0xCE) descriptors of 16 bytes */
typedef struct {
    int f0;   /* 0x0 texture file (LINKDATA BNS index), 0xFFFF = none */
    int f4;   /* 0x4 model file (LINKDATA BNS index) */
    int f8;   /* 0x8 */
    u8 fC;    /* 0xC */
    u8 fD;    /* 0xD */
    u16 fE;   /* 0xE */
} MdlDesc2;

/* .bss 0x4FC630: 206 (0xCE) slots of 16 bytes, one per MdlDesc2 */
typedef struct {
    int f0;   /* 0x0 */
    int id;   /* 0x4 0xFFFF = free */
    int f8;   /* 0x8 */
    int fC;   /* 0xC 0xFFFF = none */
} MdlSlot;
#define MDL_NUM_SLOTS 0xCE

/* .bss 0x4FC500: 18 entries of 16 bytes */
typedef struct {
    int id;   /* 0x0 0xFFFF = free */
    int f4;
    u64 f8;   /* 0x8 */
} MdlTex;

extern MdlDesc D_003636B0[];
extern MdlDesc2 D_00363AB0[];
extern MdlTex D_004FC500[18];
/* .bss 0x4FC620 (0x10): GS memory allocator for the model textures */
typedef struct {
    int vram[2];  /* 0x0 texture area use, area 0 at 0x2AA000, area 1 at 0x2C2000 */
    int clut;     /* 0x8 CLUT use, at 0x2CA000, +0x400 per texture */
    s16 fC;       /* 0xC small-texture pairing toggle */
    s16 fE;       /* 0xE textures uploaded */
} VramState;
extern VramState D_004FC620;
extern MdlSlot D_004FC630[MDL_NUM_SLOTS];
extern ModelInst2 D_004FD310[8];
extern ModelInst D_004FE410[16];
extern ModelInst2 D_004FFB10[2];
extern ModelInst D_004FFF50[16];
extern ModelInst2 D_00501650[24];
extern ModelInst D_00504950[183];
extern ModelInst2 D_00517700[4];
extern ModelInst2 D_00517F80[45];
extern ModelInst2 D_0051DF20[12];

extern u64 func_001077D0(void *, int, int, int, int, int, int);
extern void func_001498C0(ModelInst2 *);
extern void func_00148E80(ModelInst2 *, int);
extern void func_00149670(ModelInst2 *, int, int, int);
extern void func_00149780(ModelInst2 *, int, int, int, int, int);
extern void func_00149960(ModelInst2 *, const float (*)[4], const float (*)[4], const float *);

#ifdef DEFINE_DATA /* -DDEFINE_DATA: .rodata tables defined here (checked against the ELF) */
/* 0x377DF0 / 0x377E20 / 0x377E50: default light directions, light colours, ambient
   passed to func_00149960 by func_001C55F0 */
const float D_00377DF0[3][4] = { { 0, 0, 1, 0 }, { 1, 0, 0, 0 }, { 0, 1, 0, 0 } };
const float D_00377E20[3][4] = { { 255, 255, 255, 1 }, { 128, 128, 128, 1 }, { 128, 128, 128, 1 } };
const float D_00377E50[4] = { 64, 64, 64, 1 };
#else
extern const float D_00377DF0[3][4];
extern const float D_00377E20[3][4];
extern const float D_00377E50[4];
#endif

/* .bss 0x51F8A0: 64 loaded resources of 0x150 bytes, one per MdlDesc */
typedef struct {
    int f0;      /* nonzero = set up */
    u8 pad[0x8C];
} MdlObjA0;     /* reset by func_001480D0 (init and release) */
typedef struct {
    int f0;
    u8 pad[0x1C];
} MdlObj20;     /* reset by func_00147B70 */
typedef struct {
    int f0;
    u8 pad[0xC];
} MdlObj10;     /* reset by func_00147F60 */
typedef struct {
    void *buf;        /* 0x00 loaded LINKDATA BNS file */
    int f4;           /* 0x04 nonzero = set up */
    u8 pad08[8];
    MdlObjA0 o10;     /* 0x10 set up by func_001480E0 */
    u64 tex;          /* 0xA0 texture handle for the models (func_001486C0) */
    u8 padA8[8];
    Model m[2];       /* 0xB0, 0xE0 */
    MdlObj20 o110;    /* 0x110 */
    MdlObj10 o130[2]; /* 0x130, 0x140 */
} MdlRes; /* 0x150 */
extern MdlRes D_0051F8A0[64];
extern char D_00377E60[]; /* "ModelManager.c" */
/* per-resource parameters, file loaded into D_0039C4F4 (freed by func_001C48D0) */
typedef struct {
    u8 pad[0x96];
    u8 f96;
    u8 f97;
    u8 pad98[8];
} MdlParam; /* 0xA0 */
extern MdlParam *D_0039C4F4;
extern u64 D_0039C4F8;             /* default texture handle */

/* texture file: GS image header at +0x10 */
typedef struct {
    u8 pad[0x14];
    u16 w;   /* 0x14 */
    u16 h;   /* 0x16 */
} TexHdr;
extern Model D_00515060[MDL_NUM_SLOTS]; /* .bss 0x515060, one Model per MdlDesc2 */
extern float D_0039C0E4;               /* .sbss/.sdata (gp) */
extern float D_0039C0E8;
extern void func_00148780(Model *);
extern void func_00147B70(MdlObj20 *);
extern void func_00147F60(MdlObj10 *);
extern void func_001487F0(Model *, MdlParam *);
extern void func_001487C0(Model *, int, int, int, int, int, int);
extern void func_00147B90(void *, MdlObj20 *);
extern void func_00147F80(void *, MdlObj10 *);

u16 func_001C5CC0(int i);
u16 func_001C5CE0(int i);
int func_001C5D00(int i);
int func_001C5D20(int i);
u8 func_001C5D60(int i);
u8 func_001C5D80(int i);
int func_001C4BA0(int i);
void func_001C4970(void);
int func_001C4FC0(int i);
void func_001C5550(int i);
u16 func_001C5D40(int i);
u16 func_001C5DC0(int i);
MdlDesc2 *func_001C5DA0(int i);
MdlTex *func_001C42A0(int id);
MdlSlot *func_001C41E0(int id);
void func_001C40D0(void);
void func_001C4220(void);

/* "is set up" helpers: the u32 index keeps MWCC from sharing the index scaling with
   the caller's int-indexed &D[i] (the original recomputes it after the calls). */
static inline u8 slot_ready(u32 i) {
    return D_004FC630[i].f8 != 0;
}

static inline u8 mdl_ready(u32 i) {
    return D_00515060[i].f8 != 0;
}

/* same test with an int index: here the original shares the scaling with &D_00515060[i] */
static inline u8 mdl_ready_i(int i) {
    return D_00515060[i].f8 != 0;
}

//@ func_001C40D0 0x1C40D0
void func_001C40D0(void) {
    int i;
    MdlSlot *s;
    for (i = 0, s = D_004FC630; i < MDL_NUM_SLOTS; i++, s++) {
        s->f0 = 0;
        s->f8 = 0;
        s->id = 0xFFFF;
        s->fC = 0xFFFF;
    }
}

//@ func_001C41E0 0x1C41E0
MdlSlot *func_001C41E0(int id) {
    int i;
    MdlSlot *s;
    for (i = 0, s = D_004FC630; i < MDL_NUM_SLOTS; i++, s++) {
        if (s->id == id) {
            return s;
        }
    }
    return NULL;
}

//@ func_001C4220 0x1C4220
void func_001C4220(void) {
    int i;
    MdlTex *t;
    func_00118BC0(&D_004FC620, 0x10);
    for (i = 0, t = D_004FC500; i < 18; i++, t++) {
        t->id = 0xFFFF;
        t->f8 = 0;
    }
}

//@ func_001C42A0 0x1C42A0
MdlTex *func_001C42A0(int id) {
    int i;
    for (i = 0; i < 18; i++) {
        if (id == D_004FC500[i].id) {
            return &D_004FC500[i];
        }
    }
    for (i = 0; i < 18; i++) {
        if (D_004FC500[i].id == 0xFFFF) {
            return &D_004FC500[i];
        }
    }
    return NULL;
}

/* .data 0x363120: direction vectors at +0x50 (0x363170, 10 x 16 bytes) set up by
   func_001C4330 (also read by MotionManager func_00178AA0). &D.v[i] keeps the +0x50 add,
   D.v[i].x folds it into %lo(D_00363170). */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) MdlVec;
typedef struct { u8 pad[0x50]; MdlVec v[10]; } MdlDirTbl;
extern MdlDirTbl D_00363120;
int func_001C4BD0(int i, int alt, int wait);
int func_001C4CF0(int i);
int func_001C50C0(int i, int wait);
int func_001C5200(int i, int fmt, int area);

/* angle wrapped into [-pi, pi]: returns in an inline (if/else or ?: give other branches) */
static inline f32 wrap_pi(f32 a) {
    if (3.1415927f < a) {
        return a - 6.2831855f;
    }
    if (!(-3.1415927f < a)) {
        return 6.2831855f + a;
    }
    return a;
}

/* ModelManager init */
//@ func_001C4330 0x1C4330
void func_001C4330(void) {
    MdlVec m[4];
    int i;
    int n;
    ModelInst2 *p;
    void *buf;
    f32 a;

    func_00102650(1, 0x14E);
    D_0039C4F4 = func_001026A0(1, 0x14E, NULL, 1, 0, 0, D_00377E60, 0xB4);
    D_00363120.v[0].x = 0.0f;
    D_00363120.v[0].y = 0.0f;
    D_00363120.v[0].z = 0.0f;
    D_00363120.v[0].w = 1.0f;
    for (i = 1; i < 10; i++) {
        a = 0.7853982f * i;
        a = wrap_pi(a);
        D_00363120.v[i].x = 0.0f;
        D_00363120.v[i].y = 0.0f;
        D_00363120.v[i].z = 1.5f;
        D_00363120.v[i].w = 1.0f;
        vu0UnitMatrix(m);
        vu0Micro70(m, m, a);
        vu0ApplyMatrix(&D_00363120.v[i], m, &D_00363120.v[i]);
    }
    buf = func_001026A0(1, 0x154, NULL, 1, 0, 0, D_00377E60, 0xC8);
    D_0039C500 = func_001077F0(buf, 0x2920, 0x3CE4);
    D_0039C508 = func_001077F0(buf, 0x2920, 0x3CE0);
    func_00102E90(buf);
    {
        MdlRes *r;
        for (i = 0, r = D_0051F8A0; i < 64; i++, r++) {
            func_001480D0(&r->o10);
            func_00148500(&r->m[0]);
            func_00148500(&r->m[1]);
            func_00147B70(&r->o110);
            func_00147F60(&r->o130[0]);
            func_00147F60(&r->o130[1]);
        }
    }
    for (i = 0; i < 64; i++) {
        if (func_001C5D40(i)) {
            func_001C4BD0(i, 0, 1);
            func_001C4CF0(i);
        }
    }
    n = 0;
    p = D_0051DF20;
    for (i = 0; i < 12; i++, p++) {
        func_00148A70(p);
        p->f202 = n++;
    }
    for (i = 0, p = D_00517F80; i < 45; i++, p++) {
        func_00148A70(p);
        p->f202 = n++;
    }
    for (i = 0, p = D_00517700; i < 4; i++, p++) {
        func_00148A70(p);
        p->f202 = n++;
    }
    for (i = 0, p = D_004FFB10; i < 2; i++, p++) {
        func_00148A70(p);
        p->f202 = n++;
    }
    {
        Model *md;
        for (i = 0, md = D_00515060; i < MDL_NUM_SLOTS; i++, md++) {
            func_00148500(md);
        }
    }
    buf = func_001026A0(1, 0x23A, NULL, 1, 0, 0, D_00377E60, 0x106);
    D_0039C4F8 = func_001077F0(buf, 0x2A20, 0x3ED0);
    func_00102E90(buf);
    func_001C40D0();
    for (i = 0; i < MDL_NUM_SLOTS; i++) {
        if (func_001C5DC0(i)) {
            func_001C50C0(i, 1);
            func_001C5200(i, -1, 0);
        }
    }
    {
        ModelInst *q;
        for (i = 0, q = D_00504950; i < 183; i++, q++) {
            func_0014FC20(q);
            q->f166 = i;
        }
        for (i = 0, p = D_00501650; i < 24; i++, p++) {
            func_00148A70(p);
            p->f202 = i;
        }
        for (i = 0, q = D_004FE410; i < 16; i++, q++) {
            func_0014FC20(q);
            q->f166 = i;
        }
        for (i = 0, p = D_004FD310; i < 8; i++, p++) {
            func_00148A70(p);
            p->f202 = i;
        }
        for (i = 0, q = D_004FFF50; i < 16; i++, q++) {
            func_0014FC20(q);
            q->f166 = i;
        }
    }
    func_001C4220();
    func_001C40D0();
    func_002F3750();
}

//@ func_001C48D0 0x1C48D0
void func_001C48D0(void) {
    int i;
    func_002F38A0();
    func_001C4970();
    for (i = 0; i < 0x40; i++) {
        if (func_001C5D40(i)) {
            func_001C4FC0(i);
        }
    }
    for (i = 0; i < MDL_NUM_SLOTS; i++) {
        if (func_001C5DC0(i)) {
            func_001C5550(i);
        }
    }
    func_00102E90(D_0039C4F4);
    D_0039C4F4 = NULL;
}

//@ func_001C4970 0x1C4970
void func_001C4970(void) {
    int i;
    ModelInst2 *p;
    ModelInst *q;
    for (i = 0; i < 0x40; i++) {
        if (!func_001C5D40(i)) {
            func_001C4FC0(i);
        }
    }
    for (i = 0, p = D_0051DF20; i < 12; i++, p++) {
        if (p->f1F8) {
            func_001498C0(p);
        }
    }
    for (i = 0, p = D_00517F80; i < 45; i++, p++) {
        if (p->f1F8) {
            func_001498C0(p);
        }
    }
    for (i = 0, p = D_00517700; i < 4; i++, p++) {
        if (p->f1F8) {
            func_001498C0(p);
        }
    }
    for (i = 0, p = D_004FFB10; i < 2; i++, p++) {
        if (p->f1F8) {
            func_001498C0(p);
        }
    }
    for (i = 0; i < MDL_NUM_SLOTS; i++) {
        if (!func_001C5DC0(i)) {
            func_001C5550(i);
        }
    }
    for (i = 0, q = D_00504950; i < 183; i++, q++) {
        func_0014FD20(q);
    }
    for (i = 0, p = D_00501650; i < 24; i++, p++) {
        if (p->f1F8) {
            func_001498C0(p);
        }
    }
    for (i = 0, q = D_004FE410; i < 16; i++, q++) {
        func_0014FD20(q);
    }
    for (i = 0, p = D_004FD310; i < 8; i++, p++) {
        if (p->f1F8) {
            func_001498C0(p);
        }
    }
    for (i = 0, q = D_004FFF50; i < 16; i++, q++) {
        func_0014FD20(q);
    }
    func_001C4220();
    func_002F3920();
}

//@ func_001C4BA0 0x1C4BA0
int func_001C4BA0(int i) {
    return func_001C5CC0(i) == 0xFFFF;
}

//@ func_001C4BD0 0x1C4BD0
int func_001C4BD0(int i, int alt, int wait) {
    MdlRes *r = &D_0051F8A0[i];
    if (r->buf != NULL || D_0051F8A0[i].f4 != 0) {
        return 1;
    }
    if (func_001C4BA0(i)) {
        return 1;
    }
    if (alt) {
        r->buf = func_001026A0(1, func_001C5CE0(i), NULL, wait, 0, 0, D_00377E60, 0x1C6);
    } else {
        r->buf = func_001026A0(1, func_001C5CC0(i), NULL, wait, 0, 0, D_00377E60, 0x1CA);
    }
    return 1;
}

//@ func_001C4CF0 0x1C4CF0
int func_001C4CF0(int i) {
    int *o;
    int *h;
    int type;
    MdlParam *e;
    MdlRes *r;
    if (D_0051F8A0[i].f4) {
        return 1;
    }
    if (func_001C4BA0(i)) {
        return 1;
    }
    r = &D_0051F8A0[i];
    h = r->buf;
    type = h[0];
    e = &D_0039C4F4[i];
    func_001480E0((u8 *)h + (h[1] & ~3), &r->o10, func_001C5D00(i), func_001C5D20(i));
    if (i == 0x3C) {
        func_001486C0((u8 *)h + (h[2] & ~3), &r->m[0], D_0039C508);
    } else {
        func_001486C0((u8 *)h + (h[2] & ~3), &r->m[0], r->tex);
    }
    o = &h[3];
    func_001487F0(&r->m[0], e);
    if (type == 6) {
        if (i == 0x3C) {
            func_001486C0((u8 *)h + (*o & ~3), &r->m[1], D_0039C508);
        } else {
            func_001486C0((u8 *)h + (*o & ~3), &r->m[1], r->tex);
        }
        o++;
        func_001487C0(&r->m[1], e->f96, e->f97, 0, 0, 0, 0);
    }
    if (func_001C5D60(i)) {
        func_00147B90((u8 *)h + (*o & ~3), &r->o110);
        o++;
    }
    if (func_001C5D80(i)) {
        func_00147F80((u8 *)h + (o[0] & ~3), &r->o130[0]);
        func_00147F80((u8 *)h + (o[1] & ~3), &r->o130[1]);
    }
    r->f4 = 1;
    return 1;
}

//@ func_001C4F30 0x1C4F30
void func_001C4F30(void) {
    int i;
    MdlRes *p;
    for (i = 0, p = D_0051F8A0; i < 0x40; p++, i++) {
        if (!func_001C5D40(i) && !p->f4 && p->buf) {
            func_00102E90(D_0051F8A0[i].buf);
            D_0051F8A0[i].buf = NULL;
        }
    }
}

//@ func_001C4FC0 0x1C4FC0
int func_001C4FC0(int i) {
    MdlRes *r;
    if (D_0051F8A0[i].f4 == 0) {
        return 1;
    }
    if (func_001C4BA0(i)) {
        return 1;
    }
    r = &D_0051F8A0[i];
    if (r->o10.f0) {
        func_001480D0(&r->o10);
    }
    if (r->m[0].f8) {
        func_00148780(&r->m[0]);
    }
    if (r->m[1].f8) {
        func_00148780(&r->m[1]);
    }
    if (r->o110.f0) {
        func_00147B70(&r->o110);
    }
    if (r->o130[0].f0) {
        func_00147F60(&r->o130[0]);
    }
    if (r->o130[1].f0) {
        func_00147F60(&r->o130[1]);
    }
    func_00102E90(r->buf);
    r->buf = NULL;
    r->f4 = 0;
    return 1;
}

//@ func_001C50C0 0x1C50C0
int func_001C50C0(int i, int wait) {
    MdlDesc2 *d;
    MdlSlot *s;
    if (slot_ready(i) || mdl_ready(i)) {
        return 1;
    }
    d = func_001C5DA0(i);
    s = &D_004FC630[i];
    if (d->f0 != 0xFFFF && func_001C41E0(d->f0) == NULL) {
        func_00102FD0(0);
        s->f0 = (int)func_001026A0(1, d->f0, NULL, wait, 0, 0, D_00377E60, 0x26C);
        s->id = d->f0;
        func_00102FD0(1);
    }
    s->f8 = (int)func_001026A0(1, d->f4, NULL, wait, 0, 0, D_00377E60, 0x274);
    s->fC = d->f4;
    return 1;
}

//@ func_001C5200 0x1C5200
int func_001C5200(int i, int fmt, int area) {
    VramState *const v = &D_004FC620;
    u64 tex = D_0039C4F8;
    MdlSlot *s;
    MdlDesc2 *d;
    if (mdl_ready_i(i)) {
        return 1;
    }
    s = &D_004FC630[i];
    d = func_001C5DA0(i);
    if (d->f0 != 0xFFFF) {
        MdlTex *t = func_001C42A0(d->f0);
        if (t->id != 0xFFFF) {
            tex = t->f8;
        } else {
            TexHdr *hdr;
            int dst;
            int clut;
            int size;
            if (s->f0 == 0) {
                return 1;
            }
            if (area == 0) {
                dst = v->vram[0] + 0x2AA000;
            } else {
                dst = v->vram[1] + 0x2C2000;
            }
            clut = v->clut + 0x2CA000;
            hdr = (TexHdr *)(s->f0 + 0x10);
            if (fmt >= 0 && (u16)fmt != hdr->h) {
                return 1;
            }
            tex = func_001077D0((void *)s->f0, 0, 0, hdr->w, hdr->h, dst / 256, clut / 256);
            if (hdr->h < 0x40) {
                if (v->fC == 1) {
                    size = hdr->w * 96;
                    v->fC = 0;
                } else {
                    size = hdr->w * hdr->h / 2;
                    v->fC++;
                }
            } else {
                size = hdr->w * hdr->h;
            }
            v->vram[area] += size;
            v->clut += 0x400;
            func_00102FD0(0);
            func_00102E90((void *)s->f0);
            s->f0 = 0;
            func_00102FD0(1);
            t->id = d->f0;
            t->f8 = tex;
            v->fE++;
        }
    }
    func_001486C0((void *)s->f8, &D_00515060[i], tex);
    s->f8 = 0;
    func_001487C0(&D_00515060[i], 0, d->fC, 0, 0, 0, 0);
    return 1;
}

//@ func_001C5490 0x1C5490
void func_001C5490(void) {
    D_004FC620.fC = 0;
}

//@ func_001C54A0 0x1C54A0
void func_001C54A0(void) {
    int i;
    MdlSlot *s;
    for (i = 0, s = D_004FC630; i < MDL_NUM_SLOTS; i++, s++) {
        if (!func_001C5DC0(i)) {
            if (s->f0) {
                func_00102FD0(0);
                func_00102E90((void *)s->f0);
                func_00102FD0(1);
                s->f0 = 0;
                s->id = 0xFFFF;
            }
            if (s->f8) {
                func_00102E90((void *)s->f8);
                s->f8 = 0;
                s->fC = 0xFFFF;
            }
        }
    }
    func_001C40D0();
}


//@ func_001C5550 0x1C5550
void func_001C5550(int i) {
    if (mdl_ready(i)) {
        int id = func_001C5DA0(i)->f0;
        if (id != 0xFFFF) {
            MdlTex *t = func_001C42A0(id);
            if (t) {
                t->id = 0xFFFF;
                t->f8 = 0;
            }
        }
        func_00148740(&D_00515060[i]);
    }
}

//@ func_001C55F0 0x1C55F0
void func_001C55F0(void) {
    int i;
    ModelInst2 *p;
    ModelInst *q;
    for (p = D_0051DF20, i = 0; i < 12; i++, p++) {
        func_00149670(p, 0, 0x66, 0x2E);
        func_00149960(p, D_00377DF0, D_00377E20, D_00377E50);
        p->used = 0;
    }
    for (i = 0, p = D_00517F80; i < 45; i++, p++) {
        func_00149780(p, 0, 0, 0x4F, 0x2F, 0x2E);
        func_00149960(p, D_00377DF0, D_00377E20, D_00377E50);
        p->used = 0;
    }
    for (i = 0, p = D_00517700; i < 4; i++, p++) {
        func_00149670(p, 0, 10, 8);
        func_00148E80(p, 10);
        p->used = 0;
    }
    for (i = 0, p = D_004FFB10; i < 2; i++, p++) {
        func_00149670(p, 0, 0x66, 0x2E);
        func_00149960(p, D_00377DF0, D_00377E20, D_00377E50);
        p->used = 0;
    }
    for (i = 0, q = D_00504950; i < 183; i++, q++) {
        func_0014FC80(q, 0);
        q->used = 0;
    }
    for (i = 0, p = D_00501650; i < 24; i++, p++) {
        func_00149670(p, 0, 0x14, 8);
        func_00149960(p, D_00377DF0, D_00377E20, D_00377E50);
        p->used = 0;
    }
    for (i = 0, q = D_004FE410; i < 16; i++, q++) {
        func_0014FC80(q, 0);
        q->used = 0;
    }
    for (i = 0, p = D_004FD310; i < 8; i++, p++) {
        func_00149670(p, 0, 0x14, 8);
        func_00149960(p, D_00377DF0, D_00377E20, D_00377E50);
        p->used = 0;
    }
    for (i = 0, q = D_004FFF50; i < 16; i++, q++) {
        func_0014FC80(q, 0);
        q->used = 0;
    }
}

//@ func_001C5940 0x1C5940
ModelInst2 *func_001C5940(void) {
    int i;
    ModelInst2 *p;
    for (i = 0, p = D_0051DF20; i < 12; i++, p++) {
        if (!p->used) {
            return p;
        }
    }
    return NULL;
}

//@ func_001C5990 0x1C5990
ModelInst2 *func_001C5990(void) {
    int i;
    ModelInst2 *p;
    for (i = 0, p = D_00517F80; i < 45; i++, p++) {
        if (!p->used) {
            return p;
        }
    }
    return NULL;
}

//@ func_001C59E0 0x1C59E0
ModelInst2 *func_001C59E0(void) {
    int i;
    ModelInst2 *p;
    for (i = 0, p = D_004FFB10; i < 2; i++, p++) {
        if (!p->used) {
            return p;
        }
    }
    return NULL;
}

//@ func_001C5A30 0x1C5A30
ModelInst *func_001C5A30(void) {
    int i;
    ModelInst *p;
    for (i = 0, p = D_00504950; i < 183; i++, p++) {
        if (!p->used) {
            return p;
        }
    }
    return NULL;
}

//@ func_001C5A80 0x1C5A80
ModelInst2 *func_001C5A80(void) {
    int i;
    ModelInst2 *p;
    for (i = 0, p = D_00501650; i < 24; i++, p++) {
        if (!p->used) {
            return p;
        }
    }
    return NULL;
}

//@ func_001C5AD0 0x1C5AD0
ModelInst *func_001C5AD0(void) {
    int i;
    ModelInst *p;
    for (i = 0, p = D_004FE410; i < 16; i++, p++) {
        if (!p->used) {
            return p;
        }
    }
    return NULL;
}

//@ func_001C5B20 0x1C5B20
ModelInst2 *func_001C5B20(void) {
    int i;
    ModelInst2 *p;
    for (i = 0, p = D_004FD310; i < 8; i++, p++) {
        if (!p->used) {
            return p;
        }
    }
    return NULL;
}

//@ func_001C5B70 0x1C5B70
ModelInst *func_001C5B70(void) {
    int i;
    ModelInst *p;
    for (i = 0, p = D_004FFF50; i < 16; i++, p++) {
        if (!p->used) {
            return p;
        }
    }
    return NULL;
}

//@ func_001C5BC0 0x1C5BC0
ModelInst2 *func_001C5BC0(void) {
    int i;
    ModelInst2 *p;
    for (i = 0, p = D_00517700; i < 4; i++, p++) {
        if (!p->used) {
            return p;
        }
    }
    return NULL;
}

//@ func_001C5C10 0x1C5C10
float func_001C5C10(float a, float b) {
    float x;
    float r;
    float t;
    x = MAX(0.0f, a);
    t = 128.0f * D_0039C0E8 / (b - D_0039C0E4);
    t *= x;
    r = 255.0f - t;
    r *= 1.1f;
    r = (255.0f > r) ? r : 255.0f;
    return MAX(0.0f, r);
}

//@ func_001C5CC0 0x1C5CC0
u16 func_001C5CC0(int i) {
    return D_003636B0[i].f0;
}

//@ func_001C5CE0 0x1C5CE0
u16 func_001C5CE0(int i) {
    return D_003636B0[i].f2;
}

//@ func_001C5D00 0x1C5D00
int func_001C5D00(int i) {
    return D_003636B0[i].f4;
}

//@ func_001C5D20 0x1C5D20
int func_001C5D20(int i) {
    return D_003636B0[i].f8;
}

//@ func_001C5D40 0x1C5D40
u16 func_001C5D40(int i) {
    return D_003636B0[i].fC;
}

//@ func_001C5D60 0x1C5D60
u8 func_001C5D60(int i) {
    return D_003636B0[i].fE;
}

//@ func_001C5D80 0x1C5D80
u8 func_001C5D80(int i) {
    return D_003636B0[i].fF;
}

//@ func_001C5DA0 0x1C5DA0
MdlDesc2 *func_001C5DA0(int i) {
    return &D_00363AB0[i];
}

//@ func_001C5DC0 0x1C5DC0
u16 func_001C5DC0(int i) {
    return D_00363AB0[i].fE;
}
