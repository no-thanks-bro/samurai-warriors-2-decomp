/* tu_002DBD20: written from scratch as a staging file (batch 254). The file map's row
   tu_002DBD20 (0x2DBD20-0x2DC210, 4 functions). Boundary: docs/notes/batch254.md, "Unit
   boundary: tu_002DBD20".

   Helpers of the battle camera: move each component of a vector towards 0 (func_002DBD20;
   tu_00161620.c's func_001623E0), the ground height under a point (func_002DBDE0, the two
   probes of SecretsScene.c), the rotation matrix about an axis (func_002DBE10) and the
   camera's eye turned about its at point by the right stick, kept above the ground and out of
   the walls (func_002DBF60; StateBattle.c's func_001D8B50, tu_0034CB00).

   Data: none of its own; D_00377170 (.rodata, the up vector) is types.h's shared extern. */

#include "common.h"
#include "types.h"          /* QVec, D_00377170 */
#include "vu0.h"
#include "SecretsScene.h"   /* func_001FA700 */
#include "tu_002DBD20.h"    /* this unit's functions other units call; T2DBCam's typedef */

/* ---- types ---- */

/* the camera (D_004C4130[side], 0x240; tu_00161620.c's T161Cam) as this file reads it */
struct T2DBCam {
    u8 pad000[0x1C0];
    QVec eye;           /* 0x1C0 */
    QVec at;            /* 0x1D0 */
};

/* the ray test of func_001FB4C0 (StgTexture; tu_00161620.c's T161Ray) */
typedef struct {
    QVec *a;            /* 0x00 */
    QVec *b;            /* 0x04 */
    int f08;            /* 0x08 */
    f32 f0C;            /* 0x0C */
    f32 f10;            /* 0x10 */
    u8 pad14[4];
    u32 f18;            /* 0x18 result flags */
    f32 f1C;            /* 0x1C */
    QVec f20;           /* 0x20 hit point */
    QVec f30;           /* 0x30 hit normal */
} T2DBRay; /* 0x40 */

/* the ground probe of func_001FA780 (SecretsScene.c's HitObj; tu_00161620.c's T161Gnd) */
typedef struct {
    QVec *pos;          /* 0x00 */
    u8 pad04[0x18];
    u8 f1C;             /* 0x1C ground kind */
    u8 pad1D[0x23];
} T2DBGnd; /* 0x40 */

/* ---- other units ---- */
f32 func_001FA740(void *p);                     /* SecretsScene.c */
void func_001FA780(T2DBGnd *g);                 /* SecretsScene.c */
void func_001FB4C0(T2DBRay *r);                 /* StgTexture (asm) */

/* ---- functions ---- */

/* move *p towards 0 by s (tu_00161620.c's t161_decay) */
static inline void t2dbd_decay(f32 *p, f32 s) {
    if (s < *p) {
        *p -= s;
    } else if (-s > *p) {
        *p += s;
    } else {
        *p = 0.0f;
    }
}

/* EE FPU min (min.s) */
static inline f32 t2dbd_fmin(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

//@ func_002DBD20 0x2DBD20
void func_002DBD20(QVec *v, f32 x, f32 y, f32 z) {
    t2dbd_decay(&v->x, x);
    t2dbd_decay(&v->y, y);
    t2dbd_decay(&v->z, z);
}

//@ func_002DBDE0 0x2DBDE0
f32 func_002DBDE0(QVec *p, int k) {
    if (k) {
        return func_001FA700(p);
    }
    return func_001FA740(p);
}

/* m = the rotation by a about the unit axis v */
//@ func_002DBE10 0x2DBE10
void func_002DBE10(QVec *m, QVec *v, f32 a) {
    f32 c = vu0Micro10(a);
    f32 s = vu0Micro00(a);

    m[0].x = v->x * v->x + c * (1.0f - v->x * v->x);
    m[0].y = (1.0f - c) * (v->x * v->y) + v->z * s;
    m[0].z = (1.0f - c) * (v->x * v->z) - v->y * s;
    m[0].w = 0.0f;
    m[1].x = (1.0f - c) * (v->x * v->y) - v->z * s;
    m[1].y = v->y * v->y + c * (1.0f - v->y * v->y);
    m[1].z = (1.0f - c) * (v->y * v->z) + v->x * s;
    m[1].w = 0.0f;
    m[2].x = (1.0f - c) * (v->x * v->z) + v->y * s;
    m[2].y = (1.0f - c) * (v->y * v->z) - v->x * s;
    m[2].z = v->z * v->z + c * (1.0f - v->z * v->z);
    m[2].w = 0.0f;
    m[3].x = 0.0f;
    m[3].y = 0.0f;
    m[3].z = 0.0f;
    m[3].w = 1.0f;
}

/* turn the eye of cam about its at point by the stick v (x: yaw, z: pitch, in degrees) */
//@ func_002DBF60 0x2DBF60
void func_002DBF60(T2DBCam *cam, QVec *v) {
    QVec d;
    QVec side;
    QVec e;
    QVec mat[4];
    QVec p;
    QVec old;
    T2DBRay ray;
    T2DBGnd g;
    QVec q;
    f32 h;
    u8 kind;

    vu0CopyVector(&old, &cam->eye);
    vu0SubVector(&d, &cam->eye, &cam->at);
    vu0SubVector(&e, &cam->at, &cam->eye);
    e.y = 0.0f;
    vu0OuterProduct(&side, &e, &D_00377170);
    vu0OuterProduct(&e, &D_00377170, &side);
    vu0Normalize(&side, &side);
    vu0Normalize(&e, &e);
    func_002DBE10(mat, &side, -0.017453292f * v->z);
    vu0Micro70(mat, mat, 0.034906585f * v->x);
    vu0ApplyMatrix(&d, mat, &d);
    vu0AddVector(&p, &cam->at, &d);
    h = func_002DBDE0(&p, 0);
    if (p.y > h - 60.0f) {
        p.y = h - 60.0f;
    }
    ray.a = &old;
    ray.b = &p;
    ray.f08 = 0;
    ray.f0C = 30.0f;
    ray.f10 = 100.0f;
    func_001FB4C0(&ray);
    if (ray.f18 & 0x100) {
        vu0CopyVector(&q, &p);
        g.pos = &q;
        q.y += 100.0f;
        func_001FA780(&g);
        kind = g.f1C;
        g.pos = &cam->at;
        func_001FA780(&g);
        if (kind == g.f1C) {
            p.y = t2dbd_fmin(5.0f + old.y, ray.f1C);
        }
    }
    vu0CopyVector(&cam->eye, &p);
}
