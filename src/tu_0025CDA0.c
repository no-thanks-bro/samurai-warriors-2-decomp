/* tu_0025CDA0: written from scratch in staging (batch 176), promoted in batch 175. The file
   map's row 0x25CDA0-0x260250 (23 functions); boundary: docs/notes/batch176.md, "Unit
   boundary".

   The three "secret" duel scenes of SecretsScene.c: its dispatchers func_001FA210 (start),
   func_001FA2B0 (end), func_001FA370 (step) and func_001FA470 (draw) call one handler per
   mode (s->mode 0 / 1 / 2) with the scene block D_00582DE0 (T25CScene: SecretsScene.c's
   SecretScene, 0xD0, plus the two effect records D_00582EB0 / D_00582FD0 that follow it):
     mode 0: func_0025DF00 / func_0025E020 / func_0025E070 / func_0025E580
     mode 1: func_0025E710 / func_0025E810 / func_0025E8B0 / func_0025ED60
     mode 2: func_0025ED70 / func_0025EFB0 / func_0025F040 / func_0025FFA0
   The rest are the unit's own helpers: a work camera D_005BDC60[k] (func_0025CDA0), camera
   keys relative to a character's matrix (func_0025CF00 / func_0025CDC0), the pick of a free
   camera key by ray tests (func_0025DD20 / func_0025D2A0), and the two-character moves
   (func_0025D030 turns a character about its partner, func_0025D480 pushes two apart).

   Data: .bss 0x5BDC00-0x5BE0E0 is this unit's (D_005BDC00 the default key, D_005BDC20[2]
   the saved cameras, D_005BDC60[2] the work cameras), all extern. .data D_0036C750 /
   D_0036C790 / D_0036C7A0 and .rodata D_00377F90 / D_00378000 / D_00378020 / D_00378040
   (inside effect.c's .rodata row) are read through their labels. */

#include "common.h"
#include "types.h"          /* Chara, QVec, Rec240 D_004C4130, D_004DEAB0, SecHit, D_0039C4C0, D_00484300 */
#include "macros.h"         /* SPR */
#include "vu0.h"
#include "effect.h"         /* func_001CEB30 / 0x1CEE10 / 0x1CEF70 / 0x1CF1F0 / 0x1CFCC0, D_0057E0A0 */
#include "model.h"          /* MdlObj20, func_00147B70 */
#include "MotionManager.h"  /* func_00179EC0, MmCam */
#include "SecretsScene.h"   /* func_001FA700, func_001FAA80 */
#include "tu_001D5740.h"    /* func_001D7530 */
#include "tu_00258A10.h"    /* func_0025C020 */

/* ---- types ---- */

/* a camera (D_004C4130[k]: types.h Rec240, tu_00161620.c's T161Cam; the work cameras
   D_005BDC60[k]), 0x240 */
typedef struct {
    QVec m[4];          /* 0x000 */
    u8 pad040[0x180];
    QVec eye;           /* 0x1C0 */
    QVec at;            /* 0x1D0 */
    u8 pad1E0[0x40];
    f32 roll;           /* 0x220 */
    f32 fov;            /* 0x224 */
    u8 pad228[0x18];
} T25CCam; /* 0x240 */

/* a camera key relative to a character (tu_00161620.c's T161Key), 0x20 */
typedef struct {
    f32 eye[3];         /* 0x00 */
    f32 at[3];          /* 0x0C */
    f32 fov;            /* 0x18 */
    f32 roll;           /* 0x1C */
} T25CKey;

/* a 2D image part (func_00217D00): u, v, w, h of two corners */
typedef struct {
    f32 f[8];
} T25CImg; /* 0x20 */

/* a moving 2D element of tu_002179F0 (its O217), 0x30 */
typedef struct {
    QVec a;             /* 0x00 */
    QVec b;             /* 0x10 */
    f32 t;              /* 0x20 */
} T25CEl;

/* the scene's file (LINKDATA BNS 0x891): offsets of its parts */
typedef struct {
    int f0;             /* 0x0 */
    int keys;           /* 0x4 camera keys: 10 per character (0x140) */
    int imgs;           /* 0x8 image parts: 3 per variant (0x60) */
    int mdl;            /* 0xC model */
} T25CFile;

/* an effect record of effect.c (0x120; struct FxN2) */
typedef struct {
    u8 pad00[0x38];
    u32 f38;            /* 0x38 flags: 8 = end */
    u8 pad3C[0x120 - 0x3C];
} T25CFx;

/* the scene block D_00582DE0 (SecretsScene.c's SecretScene + the two effect records) */
typedef struct {
    int mode;           /* 0x00 0 / 1 / 2 */
    int f04;            /* 0x04 variant 0..3 */
    f32 dt;             /* 0x08 */
    f32 t0;             /* 0x0C */
    f32 t1;             /* 0x10 */
    f32 t2;             /* 0x14 */
    f32 tend;           /* 0x18 */
    u32 step;           /* 0x1C */
    int f20;            /* 0x20 */
    u32 f24;            /* 0x24 the camera key picked by func_0025DD20 (3 = none) */
    Chara *p28;         /* 0x28 */
    Chara *p2C;         /* 0x2C */
    T25CFile *buf;      /* 0x30 */
    f32 f34;            /* 0x34 */
    f32 f38;            /* 0x38 */
    int f3C;            /* 0x3C */
    int f40;            /* 0x40 */
    u8 f44;             /* 0x44 */
    u8 f45;             /* 0x45 */
    u8 pad46[0xA];
    MdlObj20 f50;       /* 0x50 */
    T25CEl e[2];        /* 0x70 */
    T25CFx fx0;         /* 0xD0 = D_00582EB0 */
    T25CFx fx1;         /* 0x1F0 = D_00582FD0 */
} T25CScene; /* 0x310 */

/* the ray test of func_001FB4C0 (tu_00161620.c's T161Ray), 0x40 */
typedef struct {
    QVec *a;            /* 0x00 */
    QVec *b;            /* 0x04 */
    int f08;            /* 0x08 */
    f32 f0C;            /* 0x0C */
    f32 f10;            /* 0x10 */
    u8 pad14[4];
    union {
        u32 w;
        u8 b;           /* 0x18 hit */
    } f18;
    f32 f1C;            /* 0x1C */
    QVec f20;           /* 0x20 */
    QVec f30;           /* 0x30 */
} T25CRay;

/* Chara + 0xD0 (types.h pad0D0): the ground block (MotionManager.c's MmGnd) */
typedef struct {
    QVec *pos;          /* 0xD0 position for func_001FA780 */
    u8 pad04[0xC];
    f32 y;              /* 0xE0 ground height */
    u8 pad14[0x2C];
} T25CGnd;
#define T25C_GND(c) ((T25CGnd *)(c)->pad0D0)

/* ---- data ---- */
extern T25CKey D_005BDC00;          /* .bss the default key */
extern T25CKey D_005BDC20[2];       /* .bss the saved cameras 0 / 1 */
extern T25CCam D_005BDC60[2];       /* .bss the work cameras */
extern QVec D_0036C750[4];          /* .data per variant: the start of e[] */
extern f32 D_0036C790[4];           /* .data per variant: the time of e[] */
extern QVec D_0036C7A0[4];          /* .data per variant: effect direction */
extern u64 D_00368C18[];            /* .data a colour (func_0025E580) */
extern int D_0039C564;              /* .sbss effect.c's mode */
extern u8 D_00378040[];             /* .rodata per character: 1 = the second message */

#define T25C_CAM ((T25CCam *)D_004C4130)

/* ---- other units ---- */
QVec *func_0014FBE0(void *mdl, u8 k);                   /* tu_00147B30 (asm): bone matrix k */
void func_00147D70(void *p, MdlObj20 *m);               /* tu_00147B30 */
void func_00148320(void *r);                            /* tu_00147B30 */
void func_00148340(void *r, int k);                     /* tu_00147B30 (asm) */
void func_00150080(void *cam);                          /* tu_00150080 (asm) */
void func_001501D0(void);
void func_001504B0(int n);
void func_00150660(Chara *c, QVec *d, int k);
void func_0015EE50(Chara *c, f32 a, f32 b);             /* tu_00151020 (asm) */
void func_00168AD0(Chara *c, int k);
void func_001CFDB0(int a, int k);                       /* effect.c */
void func_001FA780(void *g);                            /* SecretsScene.c: ground probe */
void func_001FB4C0(T25CRay *r);                         /* StgTexture (asm) */
void func_00217AE0(T25CEl *e, QVec *src, f32 t);        /* tu_002179F0 (asm) */
void func_00217B20(T25CEl *e, f32 dt);                  /* tu_002179F0 */
void func_00217B70(T25CEl *e, T25CCam *cam, int a, int b);  /* tu_002179F0 (asm) */
void func_00217C60(void);                               /* tu_002179F0 (asm) */
void func_00217CC0(void);                               /* tu_00217CC0 (asm) */
void func_00217D00(T25CEl *e, T25CImg *img, u64 col, f32 x, f32 y);  /* tu_00217CC0 (asm) */
void func_0034B2C0(void);                               /* tu_0034B2C0 (asm) */

/* ---- this unit (asm here) ---- */
void func_0025D030(Chara *c, f32 a);                    /* parked; called by func_0025D480 */

#define T25C_SPR_PKT SPR(u32 *, 0x158)
#define T25C_PKT32(v) (*T25C_SPR_PKT++ = (v))

static inline u32 t25c_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return SPR(u32, 0x15C) >> 16;   /* no & 0xFFFF: func_0025D2A0 masks with 0x1F only */
}

/* save camera c into k */
static inline void t25c_save(T25CKey *k, T25CCam *c) {
    k->eye[0] = c->eye.x;
    k->eye[1] = c->eye.y;
    k->eye[2] = c->eye.z;
    k->at[0] = c->at.x;
    k->at[1] = c->at.y;
    k->at[2] = c->at.z;
    k->fov = c->fov;
    k->roll = c->roll;
}

/* put saved key k back into camera c */
static inline void t25c_load(T25CCam *c, T25CKey *k) {
    c->eye.x = k->eye[0];
    c->eye.y = k->eye[1];
    c->eye.z = k->eye[2];
    c->eye.w = 1.0f;
    c->at.x = k->at[0];
    c->at.y = k->at[1];
    c->at.z = k->at[2];
    c->at.w = 1.0f;
    c->fov = k->fov;
    c->roll = k->roll;
}

static inline void t25c_fxend(T25CFx *f) {
    if (f != NULL) {
        f->f38 |= 8;
    }
}

static inline void t25c_b198_3(Chara *c, int v) {
    c->b198_3 = v;
}

static inline void t25c_b9C_0(Chara *c, int v) {
    c->m.b9C_0 = v;
}

/* ---- functions ---- */

//@ func_0025CDA0 0x25cda0
static T25CCam *func_0025CDA0(int k) {
    return &D_005BDC60[k];
}

/* key k of camera cam as seen from the matrix m at pos */
//@ func_0025CDC0 0x25cdc0
void func_0025CDC0(T25CKey *k, T25CCam *cam, void *m, QVec *pos) {
    QVec inv[4];
    QVec v;
    vu0InversMatrix(inv, m);
    vu0SubVector(&v, &cam->eye, pos);
    vu0ApplyMatrix(&v, inv, &v);
    k->eye[0] = v.x;
    k->eye[1] = v.y;
    k->eye[2] = v.z;
    vu0SubVector(&v, &cam->at, pos);
    vu0ApplyMatrix(&v, inv, &v);
    k->at[0] = v.x;
    k->at[1] = v.y;
    k->at[2] = v.z;
    k->fov = cam->fov;
    k->roll = cam->roll;
}

/* camera cam from key k (NULL = the default key) of the matrix m at pos */
//@ func_0025CF00 0x25cf00
void func_0025CF00(T25CCam *cam, T25CKey *k, void *m, QVec *pos) {
    QVec v;
    if (k == NULL) {
        k = &D_005BDC00;
    }
    v.x = k->eye[0];
    v.y = k->eye[1];
    v.z = k->eye[2];
    v.w = 0.0f;
    vu0ApplyMatrix(&v, m, &v);
    vu0AddVector(&cam->eye, &v, pos);
    v.x = k->at[0];
    v.y = k->at[1];
    v.z = k->at[2];
    v.w = 0.0f;
    vu0ApplyMatrix(&v, m, &v);
    vu0AddVector(&cam->at, &v, pos);
    cam->fov = k->fov;
    cam->roll = k->roll;
}

//@ func_0025CFE0 0x25cfe0
f32 func_0025CFE0(Chara *c) {
    if (c->f11C) {
        QVec *m = func_0014FBE0((void *)c->f11C, 0xB);
        return c->f90.y - m[3].y;
    }
    return 0.0f;
}

/* turn c to the direction a, about its partner point f90 */
/* func_0025D030: NON-MATCHING (95.5% (FPU colouring of the rotation; needs opt_common_subs off)), best attempt in nonmatching/tu_0025CDA0/func_0025D030.c */
INCLUDE_ASM("asm/nonmatchings/tu_0025CDA0", func_0025D030);

/* how free the view from a to b is: 1..32 at random, +100000 when the ray hits, +100000
   when the ground on the way rises more than 50 above a's; returned as -1 - that */
//@ func_0025D2A0 0x25d2a0
u32 func_0025D2A0(QVec *a, QVec *b) {
    u32 r;
    f32 h0, m, h;
    T25CRay ray;
    QVec p;
    QVec d;
    r = (t25c_rand() & 0x1F) + 1;
    ray.b = b;
    ray.a = a;
    ray.f08 = 0;
    ray.f0C = 30.0f;
    ray.f10 = 0.0f;
    func_001FB4C0(&ray);
    if (ray.f18.b) {
        r += 100000;
    }
    h0 = func_001FA700(a);
    vu0SubVector(&d, a, b);
    vu0ScaleVector(&d, &d, 0.25f);
    vu0CopyVector(&p, b);
    h = func_001FA700(&p);
    m = (h0 > h) ? h : h0;          /* `>`: c.le.s + bc1t to the else arm */
    vu0AddVector(&p, &p, &d);
    h = func_001FA700(&p);
    if (m > h) {
        m = h;
    }
    vu0AddVector(&p, &p, &d);
    h = func_001FA700(&p);
    if (m > h) {
        m = h;
    }
    vu0AddVector(&p, &p, &d);
    h = func_001FA700(&p);
    if (50.0f < h0 - ((m > h) ? h : m)) {
        r += 100000;
    }
    return -1 - r;
}

/* push b out of a (their radii f114->f80.z); 0 = blocked */
/* func_0025D480: NON-MATCHING (88.3% ($v0 / $v1 swapped)), best attempt in nonmatching/tu_0025CDA0/func_0025D480.c */
INCLUDE_ASM("asm/nonmatchings/tu_0025CDA0", func_0025D480);

INCLUDE_ASM("asm/nonmatchings/tu_0025CDA0", func_0025D680);

/* the camera key k (0..2) of the scene's character c, or NULL */
static inline T25CKey *t25c_key(T25CScene *s, int base, u32 k, int ofs) {
    if (k < 3) {
        return (T25CKey *)((u8 *)s->buf + s->buf->keys + base + k * 0x20 + ofs);
    }
    return NULL;
}

/* the freest of the three camera keys (3 = none is free) */
//@ func_0025DD20 0x25dd20
u32 func_0025DD20(T25CScene *s) {
    T25CCam cam;
    u32 best;       /* declared before c: c in s2, i in s3 */
    u32 bv;
    u32 i;
    Chara *c;
    int base;
    best = 0;
    bv = 0;
    c = s->p28;
    func_00179EC0((MmCam *)&cam);
    /* the cast view keeps 0x4340 in the lw (plain D_004DEAB0.pl[] folds it into %lo) */
    base = ((GameState *)&D_004DEAB0)->pl[c->f14E].chara * 0x140;
    for (i = 0; i < 3; i++) {
        T25CKey *k;
        u32 v;
        if (s->mode == 1) {
            k = t25c_key(s, base, i, 0xE0);
        } else {
            k = t25c_key(s, base, i, 0x80);
        }
        func_0025CF00(&cam, k, c, &c->f40);
        v = func_0025D2A0(&c->fB0, &cam.eye);
        if (bv < v) {
            bv = v;
            best = i;
        }
    }
    if (bv < 0xFFFE795F) {
        best = 3;
    }
    return best;
}

//@ func_0025DE90 0x25de90
void func_0025DE90(T25CScene *s) {
    s->f04 = t25c_rand() & 3;
    s->f24 = func_0025DD20(s);
    s->step = 0;
    s->t0 = 0.0f;
    s->f20 = 0;
    s->t1 = 0.0f;
    s->t2 = 0.0f;
    s->f45 = 0;
}

//@ func_0025DF00 0x25df00
void func_0025DF00(T25CScene *s) {
    Chara *c = s->p28;
    func_0025DE90(s);
    s->tend = 95.0f;
    func_00179EC0((MmCam *)func_0025CDA0(0));
    t25c_save(&D_005BDC20[0], &T25C_CAM[0]);
    func_0025CDC0(&D_005BDC00, &T25C_CAM[0], c, &c->f40);
    func_00217AE0(&s->e[0], &D_0036C750[s->f04], D_0036C790[s->f04]);
    D_0039C564 = 1;
}

//@ func_0025E020 0x25e020
void func_0025E020(T25CScene *s) {
    func_001D7530(s->p28);
    t25c_fxend(&s->fx0);
    D_0039C564 = 2;
}

INCLUDE_ASM("asm/nonmatchings/tu_0025CDA0", func_0025E070);

//@ func_0025E580 0x25e580
void func_0025E580(T25CScene *s) {
    Chara *c = s->p28;
    u64 col = D_00368C18[0];    /* an array: an 8-byte scalar would be read through $gp */
    T25CEl *e = &s->e[0];
    T25CImg *img;
    u32 *q;
    if (s->step == 5) {
        return;
    }
    img = (T25CImg *)((u8 *)s->buf + s->buf->imgs + s->f04 * 0x60);
    func_00217C60();
    func_00217D00(e, img, 0, 0.0f, 0.0f);
    func_00217D00(e, img + 1, col, 0.03125f, 1.0f);
    func_00217D00(e, img + 2, col, 0.03125f, 1.0f);
    func_00217CC0();
    func_001CFCC0(0);
    q = T25C_SPR_PKT;
    *q++ = 0x10000001;
    *q++ = 0;
    T25C_SPR_PKT = q;
    T25C_PKT32(0);
    T25C_PKT32(0x6C010001);
    D_00484300.w = 255.0f;
    vu0FTOI4Vector(T25C_SPR_PKT, &D_00484300);
    T25C_SPR_PKT += 4;
    func_00150080(func_0025CDA0(0));
    func_001501D0();
    func_001504B0(100);
    func_00148320(c->f130);
    func_00168AD0(c, 0);
}

/* func_0025E710: NON-MATCHING (51.6% (scheduling of the camera save block)), best attempt in nonmatching/tu_0025CDA0/func_0025E710.c */
INCLUDE_ASM("asm/nonmatchings/tu_0025CDA0", func_0025E710);

//@ func_0025E810 0x25e810
void func_0025E810(T25CScene *s) {
    D_0039C564 = 0;
    t25c_load(&T25C_CAM[0], &D_005BDC20[0]);
}

INCLUDE_ASM("asm/nonmatchings/tu_0025CDA0", func_0025E8B0);

//@ func_0025ED60 0x25ed60
void func_0025ED60(T25CScene *s) {
}

/* func_0025ED70: NON-MATCHING (58.0% (MWCC keeps the 2-trip 8-float save loop rolled)), best attempt in nonmatching/tu_0025CDA0/func_0025ED70.c */
INCLUDE_ASM("asm/nonmatchings/tu_0025CDA0", func_0025ED70);

//@ func_0025EFB0 0x25efb0
void func_0025EFB0(T25CScene *s) {
    func_001D7530(s->p28);
    if (s->p2C && s->p2C->b19C_1) {
        func_001D7530(s->p2C);
    }
    t25c_fxend(&s->fx0);
    t25c_fxend(&s->fx1);
    D_0039C564 = 2;
}

INCLUDE_ASM("asm/nonmatchings/tu_0025CDA0", func_0025F040);

/* draw one half of the split screen */
//@ func_0025FEB0 0x25feb0
void func_0025FEB0(Chara *c, T25CEl *e, T25CImg *img, T25CCam *cam, int fx, int k) {
    func_00217C60();
    func_00217D00(e, img, 0, 0.0f, 0.0f);
    func_00217CC0();
    func_001CFCC0(fx);
    t25c_b198_3(c, 0);
    func_00150080(cam);
    func_001501D0();
    func_001504B0(100);
    func_00148340(c->f130, c->f14F);
    func_00168AD0(c, 0);
    if (k < 2) {
        func_001CFDB0(fx, k);
    }
}

/* func_0025FFA0: NON-MATCHING (71.8% (argument registers over the static callee, branch shapes)), best attempt in nonmatching/tu_0025CDA0/func_0025FFA0.c */
INCLUDE_ASM("asm/nonmatchings/tu_0025CDA0", func_0025FFA0);
