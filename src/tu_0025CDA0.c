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
#include "tu_00161620.h"    /* func_001645D0, T161Rec (func_0025E070) */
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
    int mkeys;          /* 0x10 camera keys by motion type (0x40 = 2 keys each; func_0025F040) */
} T25CFile;

/* an effect record of effect.c (0x120; struct FxN2) */
typedef struct {
    u8 pad00[0x38];
    u32 f38;            /* 0x38 flags: 8 = end */
    u8 pad3C[0x120 - 0x3C];
} T25CFx;

/* the head of a camera animation's key stream (tu_00147B30.c's T147KeyHdr; MdlObj20.f0) */
typedef struct {
    int f0;
    int f4;
    int len;            /* 0x08 frames */
} T25CAnmHdr;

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
    f32 f3C;            /* 0x3C */
    f32 f40;            /* 0x40 */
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
extern int D_00377F90[];            /* .rodata per character: effect id */
extern const u8 D_00378000[];       /* .rodata per character: 1 = effect at the hands */
extern u8 D_00378020[];             /* .rodata per character: 1 = effect flag 8 */

#define T25C_CAM ((T25CCam *)D_004C4130)

/* ---- other units ---- */
QVec *func_0014FBE0(void *mdl, u8 k);                   /* tu_00147B30.c: bone matrix k */
void func_00147D70(void *p, MdlObj20 *m);               /* tu_00147B30 */
void func_00147D80(MdlObj20 *a, T25CKey *k, f32 t);    /* tu_00147B30: key at time t */
void func_00148320(void *r);                            /* tu_00147B30 */
void func_00148340(void *r, int k);                     /* tu_00147B30.c */
void func_00150080(void *cam);                          /* tu_00150080 (asm) */
/* func_001501D0 / func_001504B0 / func_00150660: model.h (batch 251) */
void func_0015EE50(Chara *c, f32 a, f32 b);             /* tu_00151020 */
void func_00168AD0(Chara *c, int k);
void func_001CFDB0(int a, int k);                       /* effect.c */
void func_001FA780(void *g);                            /* SecretsScene.c: ground probe */
void func_001FB4C0(T25CRay *r);                         /* StgTexture.c */
void func_00217AE0(T25CEl *e, QVec *src, f32 t);        /* tu_002179F0.c */
void func_00217B20(T25CEl *e, f32 dt);                  /* tu_002179F0 */
void func_00217B70(T25CEl *e, T25CCam *cam, int a, int b);  /* tu_002179F0.c */
void func_00217C60(void);                               /* tu_002179F0.c */
void func_00217CC0(void);                               /* tu_00217CC0 */
void func_00217D00(T25CEl *e, T25CImg *img, u64 col, f32 x, f32 y);  /* tu_00217CC0 */
void func_0034B2C0(void);                               /* tu_0034A6A0 */

/* ---- this unit ---- */
static void func_0025D030(Chara *c, f32 a);                    /* called by func_0025D480 */
static int func_0025D480(Chara *a, Chara *b);                  /* called by func_0025F040 */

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

/* key k of camera cam as seen from the matrix m at pos. static: func_0025E710's save block
   before the call keeps out of $v0 only with a static C callee (MWCC knows its registers) */
//@ func_0025CDC0 0x25cdc0
static void func_0025CDC0(T25CKey *k, T25CCam *cam, void *m, QVec *pos) {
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

/* camera cam from key k (NULL = the default key) of the matrix m at pos. static: func_0025E8B0
   reuses $a3 (pos) after the call, which MWCC does only for a static C callee above it */
//@ func_0025CF00 0x25cf00
static void func_0025CF00(T25CCam *cam, T25CKey *k, void *m, QVec *pos) {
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
static f32 func_0025CFE0(Chara *c) {
    if (c->f11C) {
        QVec *m = func_0014FBE0((void *)c->f11C, 0xB);
        return c->f90.y - m[3].y;
    }
    return 0.0f;
}

/* turn c to the direction a, about its partner point f90 */
//@ func_0025D030 0x25d030
static void func_0025D030(Chara *c, f32 a) {
    f32 d, px, x, z, pz, s, co, dx, dz;
    d = a - c->f50.y;
    c->m.f58 = wrap_h(a);
    t25c_b9C_0(c, 0);
    a = wrap_h(a);
    c->f50.y = a;
    pz = c->f90.z;
    px = c->f90.x;
    x = c->f40.x;
    z = c->f40.z;
    s = vu0Micro00(wrap_h(d));
    co = vu0Micro10(wrap_h(d));
    dx = x - px;
    dz = z - pz;
    c->f40.x = co * dx + s * dz;
    c->f40.z = co * dz - s * dx;
    c->f40.x += px;
    c->f40.z += pz;
    T25C_GND(c)->pos = &c->f90;
    func_001FA780(T25C_GND(c));
    c->f40.y = T25C_GND(c)->y;
    c->f90.y = c->f40.y + c->f80.y;
    vu0CopyVector(&c->fB0, &c->f90);
    vu0CopyVector(&c->fA0, &c->f40);
}

/* how free the view from a to b is: 1..32 at random, +100000 when the ray hits, +100000
   when the ground on the way rises more than 50 above a's; returned as -1 - that */
//@ func_0025D2A0 0x25d2a0
static u32 func_0025D2A0(QVec *a, QVec *b) {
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

/* the hit record of func_0025D480: 0x40 bytes (types.h's SecHit is 0x30) */
typedef struct {
    void *f0;
    void *f4;
    Chara *f8;
    f32 fC;
    f32 f10;
    f32 f14;
    union { u32 w; u8 b; } f18;
    u8 pad1C[4];
    QVec f20;
    QVec f30;
} T25CHit;
static inline f32 t25c_rad(Chara *c) {
    return c->f114->f80.z;
}

/* pushes b out of a by their radii (f114->f80.z) and turns both; 0 = blocked */
//@ func_0025D480 0x25d480
static int func_0025D480(Chara *a, Chara *b) {
    f32 ang, d2;
    f32 r;
    QVec d;
    QVec n;
    T25CHit h;
    r = t25c_rad(a) + t25c_rad(b);
    vu0SubVector(&d, &a->f90, &b->f90);
    vu0Normalize(&n, &d);
    vu0ScaleVector(&n, &n, -r);
    vu0AddVector(&d, &d, &n);
    vu0AddVector(&n, &d, &b->f90);
    h.f4 = &n;
    h.f0 = &a->f90;
    h.f8 = b;
    h.fC = b->f114->f80.z;
    h.f10 = b->f114->f80.y - 50.0f;
    func_001FAA80((SecHit *)&h);
    if (h.f18.b) {
        return 0;
    }
    vu0AddVector(&b->f90, &b->f90, &d);
    vu0AddVector(&b->f40, &b->f40, &d);
    ang = vu0Micro30(d.x, d.z);
    d2 = ang - a->f50.y;
    if (d2 > 3.1415927f) {
        d2 -= 6.2831855f;
    } else if (d2 < -3.1415927f) {
        d2 += 6.2831855f;
    }
    func_0025D030(a, a->f50.y + d2);
    func_0025D030(b, 3.1415927f + a->f50.y);
    return 1;
}

/* the motion set's type byte (StateBattle.c's BtlMot f1C); 0x3E without a set. The if/else
   form with a local (the ternary keeps an extra register copy, 94.6%) */
typedef struct {
    u8 pad[0x1C];
    u8 f1C;             /* 0x1C motion type */
} T25CMot;
static inline u8 t25c_mot(Chara *c) {
    u8 k;
    if (c->f110) {
        k = ((T25CMot *)c->f110)->f1C;
    } else {
        k = 0x3E;
    }
    return k;
}
static inline f32 t25c_fabs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* the best of six camera spots around the pair (0.785 rad steps), scored by func_0025D2A0 and
   two ray tests; none good enough (best < 0xFFFE795F) = the fixed key D_005BDC20 */
//@ func_0025D680 0x25d680
static void func_0025D680(T25CScene *s, T25CCam *cam) {
    QVec d;
    QVec mid;
    QVec p;
    QVec bestp;
    T25CRay ray;
    u32 best;
    u32 v;
    int i;
    Chara *a;
    Chara *b;
    f32 dist;
    f32 fov;
    f32 lim;
    f32 ang;
    f32 t;
    f32 r;
    f32 co;
    f32 sn;
    f32 px;
    f32 pz;
    f32 m;
    f32 fa;
    f32 fb;
    a = s->p28;
    b = s->p2C;
    best = 0;
    func_00179EC0((MmCam *)cam);
    vu0AddVector(&mid, &a->f90, &b->f90);
    vu0ScaleVector(&mid, &mid, 0.5f);
    vu0SubVector(&d, &b->f90, &mid);
    dist = 2.0f * vu0DistanceXZ(&d, (void *)0x700000C0);
    d.y = 0.0f;
    if (t25c_mot(a) == 0xB || t25c_mot(b) == 0xB || t25c_mot(a) == 0x14 || t25c_mot(b) == 0x14 ||
        t25c_mot(b) == 0x22) {
        lim = 380.0f;
    } else {
        lim = 260.0f;
    }
    fov = 0.9f * cam->fov;
    for (i = 0; i < 6; i++) {
        if (i < 3) {
            ang = 0.7853982f * (f32)(i + 1);
        } else {
            ang = 3.1415927f - 0.7853982f * (f32)(i + 2);
        }
        t = t25c_fabs(ang);
        if (1.5707964f < t) {
            t = t - fov;
        } else {
            t = 3.1415927f - fov - t;
        }
        r = 0.5f * (dist * vu0Micro00(t)) / vu0Micro00(fov);
        r = (r > lim) ? r : lim;
        vu0Normalize(&p, &d);
        vu0ScaleVector(&p, &p, r);
        ang = wrap_h(ang);
        co = vu0Micro10(ang);
        sn = vu0Micro00(ang);
        px = p.x;
        pz = p.z;
        p.x = co * px + sn * pz;
        p.z = co * pz - sn * px;
        vu0AddVector(&p, &p, &mid);
        p.y = func_001FA700(&p) - 65.0f;
        v = func_0025D2A0(&mid, &p);
        ray.b = &p;
        ray.a = &a->f90;
        ray.f08 = 0;
        ray.f0C = 30.0f;
        ray.f10 = 0.0f;
        func_001FB4C0(&ray);
        if (ray.f18.b) {
            v -= 0x21;
            if (b->f14E >= 2) {
                v -= 100000;
            }
        }
        ray.b = &p;
        ray.a = &b->f90;
        ray.f08 = 0;
        ray.f0C = 30.0f;
        ray.f10 = 0.0f;
        func_001FB4C0(&ray);
        if (ray.f18.b) {
            v -= 0x21;
        }
        if (170.0f < t25c_fabs(mid.y - p.y)) {
            v -= 100000;
        }
        if (best < v) {
            best = v;
            vu0CopyVector(&bestp, &p);
        }
    }
    if (best < 0xFFFE795F) {
        {
            T25CKey *k = (T25CKey *)(u8 *)&D_005BDC20;
            cam->eye.x = k->eye[0];
            cam->eye.y = k->eye[1];
            cam->eye.z = k->eye[2];
            cam->eye.w = 1.0f;
            cam->at.x = k->at[0];
            cam->at.y = k->at[1];
            cam->at.z = k->at[2];
            cam->at.w = 1.0f;
        }
        return;
    }
    if (a->f11C && b->f11C) {
        m = (s->f3C > s->f40) ? s->f3C : s->f40;
        mid.y = mid.y - 2.5f * (m - 40.0f);
    } else {
        fb = b->f114->f80.y;
        fa = a->f114->f80.y;
        m = (fa > fb) ? fa : fb;
        mid.y = mid.y - 0.5f * (m - 170.0f);
    }
    vu0CopyVector(&cam->at, &mid);
    vu0CopyVector(&cam->eye, &bestp);
}

/* the camera key k (0..2) of the scene's character c, or NULL */
static inline T25CKey *t25c_key(T25CScene *s, int base, u32 k, int ofs) {
    if (k < 3) {
        return (T25CKey *)((u8 *)s->buf + s->buf->keys + base + k * 0x20 + ofs);
    }
    return NULL;
}

/* the freest of the three camera keys (3 = none is free) */
//@ func_0025DD20 0x25dd20
static u32 func_0025DD20(T25CScene *s) {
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
static void func_0025DE90(T25CScene *s) {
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

/* func_0025E070: mode 0 step - both cameras from the keys while step < 4, the message ids by
   c->f182, then a six-case switch on s->step (jtbl_0038BBE0, cases in table order). Matched in
   batch 177: the side byte read through s->p28 and c = s->p28 assigned after the fl test (c
   assigned first: the four s-registers permuted, 81.2%). */
extern T25CFx D_0057E7D0[];         /* .bss effect.c's per-side records (tu_00151020.c's Rec120) */

//@ func_0025E070 0x25e070
int func_0025E070(T25CScene *s) {
    Chara *c;
    u32 side;
    int fl;
    f32 sp;
    int k;
    int a;
    int b;
    int d;
    side = s->p28->f14E;
    if (side == 0) {
        fl = 0x40;
    } else {
        fl = 0x80;
    }
    c = s->p28;
    if (s->step < 4) {
        int base = ((GameState *)&D_004DEAB0)->pl[side].chara * 0x140;
        func_0025CF00(func_0025CDA0(0), (T25CKey *)((u8 *)s->buf + s->buf->keys + base + s->f04 * 0x20), c, &c->f40);
        func_0025CF00(T25C_CAM, t25c_key(s, base, s->f24, 0x80), c, &c->f40);
    }
    sp = s->dt;
    k = c->f182;
    if (k == 2) {
        a = 0x159;
        b = 0x160;
        d = 0x15B;
    } else if (k == 1) {
        a = 0x154;
        b = 0x15F;
        d = 0x156;
    } else {
        a = 0x14F;
        b = 0x15E;
        d = 0x151;
    }
    if (D_00378040[((GameState *)&D_004DEAB0)->pl[c->f14E].chara]) {
        a++;
    }
    if (c->b19D_5) {
        b = 0x161;
    }
    switch (s->step) {
    case 0:
        SPR(int, 0xD60) = 5;
        func_001CEE10((struct FxN2 *)&D_0057E7D0[c->f14E], a, (u8 *)D_0039C4C0 + 0x1C0, 0, fl | 0x324);
        s->f45 = 1;
        s->step++;
        s->t0 = 0.0f;
        break;
    case 1:
        if (25.0f <= s->t0) {
            s->step++;
            s->t0 = 0.0f;
        }
        break;
    case 2:
        SPR(int, 0xD60) = 7;
        func_001CEE10((struct FxN2 *)&s->fx0, b, (u8 *)D_0039C4C0 + 0x1C0, (int)&D_0036C7A0[s->f04], fl | 0x221);
        s->step++;
        s->t0 = 0.0f;
        break;
    case 3:
        sp *= 0.054545455f;
        func_00217B20(&s->e[0], s->dt);
        if (55.0f <= s->t0) {
            s->step++;
            s->t0 = 0.0f;
        }
        break;
    case 4:
        t25c_load(&T25C_CAM[0], &D_005BDC20[0]);
        s->f45 = 0;
        D_0039BF80 = 8;
        SPR(int, 0xD60) = 0;
        func_001CEF70(d, c, 10, fl | 0x208);
        func_0025C020(4, c);
        if (k == 2) {
            int g = fl | 0x325;
            SPR(int, 0xD60) = 9;
            D_0057E0A0[c->f14E][0] = func_001CEB30(0x163, (u8 *)D_0039C4C0 + 0x1C0, 0, g);
            D_0057E0A0[c->f14E][1] = func_001CEB30(0x163, (u8 *)D_0039C4C0 + 0x1C0, 0, g);
        } else if (k == 1) {
            SPR(int, 0xD60) = 9;
            D_0057E0A0[c->f14E][0] = func_001CEB30(0x162, (u8 *)D_0039C4C0 + 0x1C0, 0, fl | 0x325);
            D_0057E0A0[c->f14E][1] = 0;
        }
        s->step++;
        s->t0 = 0.0f;
        break;
    case 5:
        func_001645D0((T161Rec *)D_004C3F50, s->dt, 60.0f);
        break;
    }
    func_00150660(c, (QVec *)0x700000C0, 0);
    func_0015EE50(c, sp, 1.0f);
    func_00217B70(&s->e[0], func_0025CDA0(0), 0, 0);
    func_001CF1F0();
    return 1;
}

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

/* mode 1 start: the model on, camera 0 saved, the default key built */
//@ func_0025E710 0x25e710
void func_0025E710(T25CScene *s) {
    Chara *c = s->p28;
    func_0025DE90(s);
    s->tend = 70.0f;
    func_00147B70(&s->f50);
    func_00147D70((u8 *)s->buf + s->buf->mdl, &s->f50);
    t25c_save(&D_005BDC20[0], &T25C_CAM[0]);
    func_0025CDC0(&D_005BDC00, &T25C_CAM[0], c, &c->f40);
    D_0039C564 = 3;
}

//@ func_0025E810 0x25e810
void func_0025E810(T25CScene *s) {
    D_0039C564 = 0;
    t25c_load(&T25C_CAM[0], &D_005BDC20[0]);
}

/* key k copied member by member (the else arm of func_0025E8B0's key pick; the k arm is a
   struct copy) */
static inline void t25c_kcpy(T25CKey *d, T25CKey *k) {
    d->eye[0] = k->eye[0];
    d->eye[1] = k->eye[1];
    d->eye[2] = k->eye[2];
    d->at[0] = k->at[0];
    d->at[1] = k->at[1];
    d->at[2] = k->at[2];
    d->fov = k->fov;
    d->roll = k->roll;
}

/* the camera animation a still runs at time t (as an inline: the compare's t is loaded
   before the conversion and again for the call) */
static inline int t25c_anm(MdlObj20 *a, f32 t) {
    return t <= (f32)(u32)(((T25CAnmHdr *)a->f0)->len - 1);
}

/* mode 1 step: the camera from the picked key (moved by the camera animation), at step 0
   the character's effect at the hands or at the camera */
//@ func_0025E8B0 0x25e8b0
int func_0025E8B0(T25CScene *s) {
    QVec pos;
    T25CKey key;
    T25CKey cam;
    QVec m[4];
    QVec v;
    f32 sp;
    Chara *c;
    int ch;
    int fl;
    T25CKey *k;
    u8 e;               /* read before the SPR store: its own statement */
    sp = s->dt;
    c = s->p28;
    ch = ((GameState *)&D_004DEAB0)->pl[c->f14E].chara;
    if (c->f14E == 0) {
        fl = 0x40;
    } else {
        fl = 0x80;
    }
    k = t25c_key(s, ch * 0x140, s->f24, 0xE0);
    if (k != NULL) {
        key = *k;
    } else {
        t25c_kcpy(&key, &D_005BDC00);
    }
    if (t25c_anm(&s->f50, s->t2)) {
        func_00147D80(&s->f50, &cam, s->t2);
        v.x = cam.at[0];
        v.y = cam.at[1];
        v.z = cam.at[2];
        v.w = 0.0f;
        vu0Micro80(m, (void *)0x70000000, key.roll);
        vu0ApplyMatrix(&v, m, &v);
        key.at[0] += v.x;
        key.at[1] += v.y;
        key.at[2] += v.z;
    }
    func_0025CF00(T25C_CAM, &key, c, &c->f40);
    switch (s->step) {
    case 0:
        s->f45 = 1;
        sp = 0.0f;
        e = D_00378000[ch];
        SPR(int, 0xD60) = 0;
        if (e) {
            if (c->f11C) {
                QVec *m7 = func_00169350(c, 7);
                QVec *m6 = func_00169350(c, 6);
                vu0SubVector(&pos, &m6[3], &m7[3]);
                vu0ScaleVector(&pos, &pos, 0.5f);
                vu0AddVector(&pos, &pos, &m7[3]);
            } else {
                vu0CopyVector(&pos, &c->f40);
            }
            if (D_00378020[ch]) {
                fl |= 8;
            }
            SPR(int, 0xD60) = 9;
            func_001CE720(D_00377F90[ch], &pos, NULL, fl | 0x220);
        } else {
            SPR(int, 0xD60) = 9;
            func_001CEB30(D_00377F90[ch], (u8 *)D_0039C4C0 + 0x1C0, NULL, fl | 0x228);
        }
        s->step++;
        s->t0 = 0.0f;
        s->step++;
        s->t0 = 0.0f;
        break;
    case 1:
        if (10.0f <= s->t0) {
            s->step++;
            s->t0 = 0.0f;
        }
        break;
    case 2:
        sp = 0.0f;
        if (50.0f <= s->t0) {
            s->step++;
            s->t0 = 0.0f;
        }
        break;
    case 3:
        break;
    }
    func_00150660(c, (QVec *)0x700000C0, 0);
    func_0015EE50(c, sp, 1.0f);
    func_001CF1F0();
    return 1;
}

//@ func_0025ED60 0x25ed60
void func_0025ED60(T25CScene *s) {
}

/* save camera i (its elements as arguments / through pointer locals: the two give other code) */
static inline void t25c_save_n(int i) {
    t25c_save(&D_005BDC20[i], &T25C_CAM[i]);
}
static inline void t25c_save_p(int i) {
    T25CCam *c = &T25C_CAM[i];
    T25CKey *k = &D_005BDC20[i];
    t25c_save(k, c);
}

/* mode 2 start: cameras 0 and 1 saved, the two characters' headings kept, both moving elements
   begun */
//@ func_0025ED70 0x25ed70
void func_0025ED70(T25CScene *s) {
    func_0025DE90(s);
    func_0034B2C0();
    t25c_save(&D_005BDC20[0], &T25C_CAM[0]);
    s->tend = 500.0f;
    s->f20 = 8;
    func_00179EC0((MmCam *)func_0025CDA0(0));
    func_00179EC0((MmCam *)func_0025CDA0(1));
    t25c_save_n(0);
    t25c_save_p(1);
    s->f34 = s->p28->f50.y;
    s->f38 = s->p2C->f50.y;
    s->f3C = 0;
    s->f40 = 0;
    s->f04 = 0;
    /* the index read back from s->f04 right after its store */
    func_00217AE0(&s->e[0], &D_0036C750[s->f04], D_0036C790[s->f04]);
    s->f04 = 1;
    func_00217AE0(&s->e[1], &D_0036C750[s->f04], D_0036C790[s->f04]);
    D_0039C564 = 1;
}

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

/* mode 2 step: both characters' cameras and two switches (s->step for a, s->f20 for b) */
static inline void t25c_b19D_5(Chara *c, int v) {
    c->b19D_5 = v;
}
/* the motion type's key set: 0x1A..0x23 = 0..9, 0x26 = 10, 0x2A = 11 */
static inline u8 t25c_mk(u8 m) {
    if (m >= 0x1A && m <= 0x23) {
        m -= 0x1A;
    } else if (m == 0x26) {
        m = 10;
    } else if (m == 0x2A) {
        m = 11;
    }
    return m;
}
extern QVec D_004C42F0;             /* .bss camera 0's eye (T25C_CAM[0].eye) */
/* the motion type as a conditional expression (tu_00240CE0.c's t240_id form) */
static inline u8 t25c_mt(Chara *c) {
    return c->f110 ? ((T25CMot *)c->f110)->f1C : 0x3E;
}

#pragma push
#pragma opt_rebuildconditionals off
/* mode 2's step of SecretsScene, the two-character duel (a = s->p28, b = s->p2C) */
//@ func_0025F040 0x25f040
int func_0025F040(T25CScene *s) {
    QVec pos;
    Chara *a;
    Chara *b;
    int ch;
    int k;
    int side;
    int d;
    int e2;
    int e1;
    int fl;
    int i;
    Chara *c;
    f32 spa;
    f32 spb;
    f32 sp;
    a = s->p28;
    b = s->p2C;
    ch = ((GameState *)&D_004DEAB0)->pl[a->f14E].chara;
    if (s->step < 5) {
        T25CKey *key;
        s->f04 = 0;
        key = (T25CKey *)((u8 *)s->buf + s->buf->keys + ch * 0x140 + s->f04 * 0x20);
        func_0025CF00(func_0025CDA0(0), key, a, &a->f40);
        s->f04 = 1;
        if (b->f14E <= 1) {
            int cb = ((GameState *)&D_004DEAB0)->pl[b->f14E].chara;
            key = (T25CKey *)((u8 *)s->buf + s->buf->keys + cb * 0x140 + s->f04 * 0x20);
        } else {
            u8 t;
            if (b->f110) {
                t = ((T25CMot *)b->f110)->f1C;
            } else {
                t = 0x3E;
            }
            key = (T25CKey *)((u8 *)s->buf + s->buf->mkeys + t25c_mk(t) * 0x40 + s->f04 * 0x20);
        }
        func_0025CF00(func_0025CDA0(1), key, b, &b->f40);
    }
    spa = s->dt;
    k = a->f182;
    spb = spa;
    if (k == 2) {
        d = 0x15B;
    } else if (k == 1) {
        d = 0x156;
    } else {
        d = 0x151;
    }
    e2 = 0x142;
    e1 = 0x161;
    if (s->f44) {
        s->f20 = 0;
        s->f44 = 0;
    }
    s->f04 = 0;
    side = a->f14E;
    if (side == 0) {
        fl = 0x40;
    } else {
        fl = 0x80;
    }
    switch (s->step) {
    case 0:
        s->step++;
        s->t0 = 0.0f;
        break;
    case 1:
        if (25.0f <= s->t0) {
            s->step++;
            s->t0 = 0.0f;
        }
        break;
    case 2:
        if (b->f14E <= 1) {
            SPR(int, 0xD60) = 7;
            func_001CEE10((struct FxN2 *)&s->fx0, 0x161, &T25C_CAM[a->f14E].eye, (int)&D_0036C7A0[s->f04], fl | 0x221);
            SPR(int, 0xD60) = 8;
            func_001CEE10((struct FxN2 *)&D_0057E7D0[a->f14E], 0x142, &T25C_CAM[a->f14E].eye, 0, fl | 0x324);
        } else {
            SPR(int, 0xD60) = 7;
            func_001CEE10((struct FxN2 *)&s->fx0, 0x161, &D_004C42F0, (int)&D_0036C7A0[s->f04], 0x40 | 0x221);
            SPR(int, 0xD60) = 8;
            func_001CEE10((struct FxN2 *)&D_0057E7D0[0], 0x142, &D_004C42F0, 0, 0x40 | 0x324);
        }
        s->step++;
        s->t0 = 0.0f;
        break;
    case 3:
        spa *= 0.054545455f;
        func_00217B20(&s->e[0], s->dt);
        if (55.0f <= s->t0) {
            s->step++;
            s->t0 = 0.0f;
        }
        break;
    case 4:
        spa = 0.0f;
        if (s->f20 == 4) {
            s->f3C = func_0025CFE0(a);
            s->f40 = func_0025CFE0(b);
            func_0025D480(a, b);
            func_0025D680(s, T25C_CAM);
            s->f45 = 1;
            if (D_00378000[ch]) {
                QVec *m7 = func_00169350(a, 7);
                QVec *m6 = func_00169350(a, 6);
                vu0SubVector(&pos, &m6[3], &m7[3]);
                vu0ScaleVector(&pos, &pos, 0.5f);
                vu0AddVector(&pos, &pos, &m7[3]);
                SPR(int, 0xD60) = 9;
                func_001CE720(D_00377F90[ch], &pos, NULL, 0x220);
                m7 = func_00169350(b, 7);
                m6 = func_00169350(b, 6);
                vu0SubVector(&pos, &m6[3], &m7[3]);
                vu0ScaleVector(&pos, &pos, 0.5f);
                vu0AddVector(&pos, &pos, &m7[3]);
                func_001CE720(D_00377F90[ch], &pos, NULL, 0x220);
            } else {
                SPR(int, 0xD60) = 9;
                func_001CEB30(D_00377F90[ch], &D_004C42F0, NULL, 0x228);
            }
            s->step++;
            s->t0 = 0.0f;
        } else if (25.0f <= s->t0 && s->f20 == 8) {
            t25c_b19D_5(a, 0);
            s->step++;
            s->t0 = 0.0f;
            s->step++;
            s->t0 = 0.0f;
        }
        break;
    case 5:
        spa = 0.0f;
        if (60.0f <= s->t0) {
            s->step++;
            s->t0 = 0.0f;
        }
        break;
    case 6:
        s->tend = 15.0f + s->t2;
        if (D_004E2F70[0] & 2) {
            func_0017A020((MmCam *)T25C_CAM, 0);
        } else {
            func_00179EC0((MmCam *)T25C_CAM);
        }
        t25c_load(&T25C_CAM[0], &D_005BDC20[0]);
        s->f45 = 0;
        D_0039BF80 = 8;
        func_0025D030(a, s->f34);
        SPR(int, 0xD60) = 0;
        func_001CEF70(d, a, 10, fl | 0x208);
        func_0025C020(4, a);
        if (k == 2) {
            int g = fl | 0x325;
            SPR(int, 0xD60) = 9;
            D_0057E0A0[a->f14E][0] = func_001CEB30(0x163, (u8 *)D_0039C4C0 + 0x1C0, 0, g);
            D_0057E0A0[a->f14E][1] = func_001CEB30(0x163, (u8 *)D_0039C4C0 + 0x1C0, 0, g);
        } else if (k == 1) {
            SPR(int, 0xD60) = 9;
            D_0057E0A0[a->f14E][0] = func_001CEB30(0x162, (u8 *)D_0039C4C0 + 0x1C0, 0, fl | 0x325);
            D_0057E0A0[a->f14E][1] = 0;
        }
        s->step++;
        s->t0 = 0.0f;
        D_004E2F70[0] &= ~0x200;
        break;
    case 7:
        func_001645D0((T161Rec *)&D_004C3F50[side], s->dt, 60.0f);
        break;
    }
    s->f04 = 1;
    side = b->f14E;
    if (side == 0) {
        fl = 0x40;
    } else {
        fl = 0x80;
    }
    switch (s->f20) {
    case 0:
        s->f20++;
        s->t1 = 0.0f;
        break;
    case 1:
        if (25.0f <= s->t1) {
            s->f20++;
            s->t1 = 0.0f;
        }
        break;
    case 2:
        if (side <= 1) {
            SPR(int, 0xD60) = 7;
            func_001CEE10((struct FxN2 *)&s->fx1, e1, &T25C_CAM[b->f14E].eye, (int)&D_0036C7A0[s->f04], fl | 0x221);
            SPR(int, 0xD60) = 8;
            func_001CEE10((struct FxN2 *)&D_0057E7D0[b->f14E], e2, &T25C_CAM[b->f14E].eye, 0, fl | 0x324);
        } else {
            SPR(int, 0xD60) = 7;
            func_001CEE10((struct FxN2 *)&s->fx1, e1, &D_004C42F0, (int)&D_0036C7A0[s->f04], 0x80 | 0x221);
            SPR(int, 0xD60) = 8;
            func_001CEE10((struct FxN2 *)&D_0057E7D0[1], e2, &D_004C42F0, 0, 0x80 | 0x324);
        }
        s->f20++;
        s->t1 = 0.0f;
        break;
    case 3:
        spb *= 0.054545455f;
        func_00217B20(&s->e[1], s->dt);
        if (s->e[1].t <= 0.0f) {
            D_004E2F70[0] |= 0x200;
        }
        if (55.0f <= s->t1) {
            s->f20++;
            s->t1 = 0.0f;
        }
        break;
    case 4:
        s->f20++;
        s->t1 = 0.0f;
        spb = 0.0f;
        break;
    case 5:
        spb = 0.0f;
        if (60.0f <= s->t1) {
            s->f20++;
            s->t1 = 0.0f;
        }
        break;
    case 6:
        SPR(int, 0xD60) = 0;
        func_001CEF70(d, b, 10, fl | 0x208);
        func_0025C020(4, b);
        if (b->f14E <= 1) {
            if (k == 2) {
                int g = fl | 0x325;
                SPR(int, 0xD60) = 9;
                D_0057E0A0[b->f14E][0] = func_001CEB30(0x163, (u8 *)D_0039C4C0 + 0x1C0, 0, g);
                D_0057E0A0[b->f14E][1] = func_001CEB30(0x163, (u8 *)D_0039C4C0 + 0x1C0, 0, g);
            } else if (k == 1) {
                SPR(int, 0xD60) = 9;
                D_0057E0A0[b->f14E][0] = func_001CEB30(0x162, (u8 *)D_0039C4C0 + 0x1C0, 0, fl | 0x325);
                D_0057E0A0[b->f14E][1] = 0;
            }
        }
        func_0025D030(b, s->f38);
        s->f20++;
        s->t1 = 0.0f;
        break;
    case 7:
        if (side <= 1) {
            func_001645D0((T161Rec *)&D_004C3F50[side], s->dt, 60.0f);
        }
        break;
    default:
        spb = 0.0f;
        break;
    }
    func_00150660(a, (QVec *)0x700000C0, 0);
    func_0015EE50(a, spa, 1.0f);
    if (b->f14E <= 1) {
        func_001769A0(b->f14E);
        b->f13C &= 4;
    }
    func_0015EE50(b, spb, 1.0f);
    if (t25c_mt(a) == 4) {
        sp = spa;
        c = a;
    } else if (t25c_mt(b) == 4) {
        sp = spb;
        c = b;
    } else {
        c = NULL;
    }
    if (c != NULL) {
        for (i = 0; i < 3; i++) {
            Chara *o = &D_00484350[i + (c->f14E * 3 + 0x89)];
            if (o != NULL && o->b198_1 && o->f15A == 3) {
                func_0015EE50(o, sp, 1.0f);
            }
        }
    }
    func_00217B70(&s->e[0], func_0025CDA0(0), a->f14E, 1);
    func_00217B70(&s->e[1], func_0025CDA0(1), b->f14E, 1);
    func_001CF1F0();
    return 1;
}
#pragma pop

/* draw one half of the split screen */
//@ func_0025FEB0 0x25feb0
static void func_0025FEB0(Chara *c, T25CEl *e, T25CImg *img, T25CCam *cam, int fx, int k) {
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

static inline int t25c_hidden(T25CScene *s) {
    return s->f20 == 5 || s->f20 == 6;
}
/* the clear colour's packet (func_0025E580's) */
static inline void t25c_pkt(void) {
    u32 *q = T25C_SPR_PKT;
    *q++ = 0x10000001;
    *q++ = 0;
    T25C_SPR_PKT = q;
    T25C_PKT32(0);
    T25C_PKT32(0x6C010001);
    D_00484300.w = 255.0f;
    vu0FTOI4Vector(T25C_SPR_PKT, &D_00484300);
    T25C_SPR_PKT += 4;
}
typedef enum { T25K_0, T25K_1 } T25K;   /* an enum keeps the if / else arms of `k` */

/* mode 2 draw: the split screen, each half (character, element, work camera) through
   func_0025FEB0 */
//@ func_0025FFA0 0x25ffa0
void func_0025FFA0(T25CScene *s) {
    Chara *a;
    Chara *b;
    Chara *c;
    T25CEl *e;
    T25CCam *cam;
    volatile T25CImg img;
    T25CImg *im;
    T25K k;
    c = s->p28;
    b = s->p2C;
    a = c;
    if (s->step < 6) {
        switch (t25c_hidden(s)) {
        case 0:
            break;
        default:
            return;
        }
        if (c->f14E == 0) {
            e = &s->e[0];
            cam = func_0025CDA0(0);
        } else {
            c = b;
            e = &s->e[1];
            cam = func_0025CDA0(1);
        }
        t25c_pkt();
        /* the upper half */
        im = (T25CImg *)&img;
        im->f[0] = 0.0f;
        im->f[1] = 0.0f;
        im->f[2] = 512.0f;
        im->f[3] = 0.0f;
        im->f[4] = 0.0f;
        im->f[5] = 224.0f;
        im->f[6] = 512.0f;
        im->f[7] = 224.0f;
        D_0039C4C0 = &D_004C4130[0];
        if (b->f14E < 2) {
            k = (a->f14E == 0) ? T25K_0 : T25K_1;
            func_0025FEB0(c, e, (T25CImg *)&img, cam, 0, k);
        } else {
            func_0025FEB0(c, e, im, cam, 0, 2);
        }
        if (a->f14E == 1) {
            c = a;
            e = &s->e[0];
            cam = func_0025CDA0(0);
        } else {
            c = b;
            e = &s->e[1];
            cam = func_0025CDA0(1);
        }
        /* the lower half */
        im = (T25CImg *)&img;
        im->f[0] = 0.0f;
        im->f[1] = 224.0f;
        im->f[2] = 512.0f;
        im->f[3] = 224.0f;
        im->f[4] = 0.0f;
        im->f[5] = 448.0f;
        im->f[6] = 512.0f;
        im->f[7] = 448.0f;
        if (b->f14E < 2) {
            D_0039C4C0 = &D_004C4130[1];
            k = (a->f14E == 1) ? T25K_0 : T25K_1;
            func_0025FEB0(c, e, (T25CImg *)&img, cam, 1, k);
        } else {
            D_0039C4C0 = &D_004C4130[0];
            func_0025FEB0(c, e, im, cam, 1, 2);
        }
        if (b->f14E >= 2) {
            D_0039C4C0 = &D_004C4130[0];
            func_001CFDB0(0, 2);
            func_001CFDB0(1, 3);
        }
    }
}
