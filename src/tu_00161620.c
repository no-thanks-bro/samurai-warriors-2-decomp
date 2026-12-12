/* tu_00161620: 0x161620-0x164810 (22 functions). The battle camera of a player: the 0xF0
   record D_004C3F50[side] (types.h Rec0F0; seen here as T161Rec) drives its camera
   D_004C4130[side] (types.h Rec240, MotionManager.c's MmCam; seen here as T161Cam).
   func_001645D0 (StateBattle.c, once per frame) picks the mode: the fixed view
   (func_00163BB0), a held character (func_00163D30), an event (func_00164090), a two-point
   view (func_00164400) or the normal follow (func_00163940); func_00162870 moves the
   camera's at / eye towards the wanted points.
   All 22 are C (func_00161920 since batch 179). Batch 135 added func_00162DC0 and
   func_001623E0, both static (all their callers are in this file). */

#include "common.h"
#include "types.h"
#include "vu0.h"
#include "model.h"          /* func_0014D930 */
#include "tu_00161620.h"
#include "tu_00258A10.h"    /* func_0025CD50 */

typedef QVec Vec;  /* include/types.h */

/* ---- types ---- */

/* the camera (D_004C4130[side], 0x240) as this file sees it (typedef in tu_00161620.h) */
struct T161Cam {
    QVec m[4];          /* 0x000 */
    u8 pad040[0x180];
    QVec eye;           /* 0x1C0 */
    QVec at;            /* 0x1D0 */
    u8 pad1E0[0x40];
    f32 f220;           /* 0x220 roll */
    f32 f224;           /* 0x224 field of view */
    u8 pad228[8];
    s8 b230_0 : 1;      /* 0x230 */
    s8 b230_1 : 1;      /* 1 = a special view is active */
    u8 pad231[0xF];
}; /* 0x240 */

/* MotionManager.c's MmObj50: the camera shake (func_0017A950 steps it) */
typedef struct {
    int f0;             /* 0x00 on */
    int f4;             /* 0x04 */
    u8 pad8[8];
    QVec v10;           /* 0x10 */
    QVec v20;           /* 0x20 offset added to the eye */
    QVec v30;           /* 0x30 */
    QVec v40;           /* 0x40 offset added to the at point */
} T161Shake;

/* an event camera (T161Rec.f28): its key list; func_00147D80 interpolates a key at a time */
typedef struct {
    u8 pad0[8];
    u32 n;              /* 0x8 the number of keys */
} T161EvKeys;
typedef struct {
    T161EvKeys *keys;   /* 0x0 */
} T161Ev;

/* one key as func_00147D80 fills it (0x20) */
typedef struct {
    f32 eye[3];         /* 0x00 eye offset */
    f32 at[3];          /* 0x0C at offset */
    f32 fov;            /* 0x18 */
    f32 roll;           /* 0x1C */
} T161Key;

/* D_004C3F50[side] (0xF0; typedef in tu_00161620.h) */
struct T161Rec {
    T161Cam *cam;       /* 0x00 */
    Chara *c;           /* 0x04 the followed character */
    f32 f08;            /* 0x08 yaw */
    f32 f0C;            /* 0x0C distance */
    f32 f10;            /* 0x10 the last eye height */
    f32 f14;            /* 0x14 */
    int f18;            /* 0x18 */
    Act *f1C;           /* 0x1C the action of the last frame */
    Chara *f20;         /* 0x20 two-point view: first */
    Chara *f24;         /* 0x24 two-point view: second */
    T161Ev *f28;        /* 0x28 the running event camera */
    Chara *f2C;         /* 0x2C held character */
    f32 f30;            /* 0x30 its time */
    u8 pad34[2];
    u16 f36;            /* 0x36 */
    f32 f38;            /* 0x38 the pitch offset (func_00161920; batch 179: f32) */
    union {
        int f3C;        /* 0x3C (cleared as a word by func_00161FA0) */
        struct {
            s8 b3C_0 : 1;
            s8 b3C_1 : 1;
            s8 b3C_2 : 1;
        };
    };
    T161Shake shake;    /* 0x40 */
    QVec f90;           /* 0x90 */
    QVec fA0;           /* 0xA0 (func_00164090: the event's frame with f90) */
    QVec fB0;           /* 0xB0 the last at point */
    QVec fC0;           /* 0xC0 the last eye */
    QVec fD0;           /* 0xD0 */
    QVec fE0;           /* 0xE0 */
}; /* 0xF0 */

/* the ray test of func_001FB4C0 (StgTexture, asm) */
typedef struct {
    QVec *a;            /* 0x00 */
    QVec *b;            /* 0x04 */
    int f08;            /* 0x08 */
    f32 f0C;            /* 0x0C */
    f32 f10;            /* 0x10 */
    u8 pad14[4];
    union {
        u32 w;          /* 0x18 result flags */
        u8 b;           /* 0x18 its low byte: hit */
    } f18;
    f32 f1C;            /* 0x1C */
    QVec f20;           /* 0x20 hit point */
    QVec f30;           /* 0x30 hit normal */
} T161Ray; /* 0x40 */

/* the ground probe of func_001FA780 (SecretsScene.c's HitObj, 0x40) */
typedef struct {
    QVec *pos;          /* 0x00 */
    u8 pad04[0x18];
    u8 f1C;             /* 0x1C ground kind */
    u8 pad1D[0x23];
} T161Gnd; /* 0x40 */

typedef struct {
    f32 fov;            /* 0x0 */
    f32 roll;           /* 0x4 */
} T161Lens;

/* ---- data ---- */
extern QVec D_00362EE0;             /* .data the forward vector */
extern T161Lens D_00362EF0[3];      /* .data */
extern f32 D_0039C1C8;              /* .sdata the pitch of func_00161920 (k 0) */
extern f32 D_0039C1CC;              /* .sdata (k 1) */
extern f32 D_0039C1D0;              /* .sdata */
extern f32 D_0039C1D4;              /* .sdata */
extern f32 D_0039C1D8;              /* .sdata (k 0, action flag 0x8000000) */
extern f32 D_0039C1DC;              /* .sdata (k 1, action flag 0x8000000) */
extern f32 D_0039C1E0;              /* .sdata */
extern f32 D_0039C1E4;              /* .sdata */
extern f32 D_0039C1E8;              /* .sdata */
extern f32 D_0039C1EC;              /* .sdata */
extern f32 D_0039C1F0;              /* .sdata */
extern f32 D_0039C1F4;              /* .sdata */
extern f32 D_0039C1F8;              /* .sdata */
extern u8 D_0039C1FC;               /* .sdata the eye-drop mode of func_00161920 (k 0) */
extern u8 D_0039C200;               /* .sdata (k 1) */
extern f32 D_0039C744;              /* .sbss */

/* ---- other units ---- */
/* func_0014D930: model.h (batch 135) */
void func_00147D80(T161Ev *e, T161Key *k, f32 t);  /* tu_00147B30 */
void func_00164F30(Chara *c, int k);            /* tu_00164C10 */
void func_00166280(Chara *c);                   /* tu_001652F0 */
void func_00167AD0(Chara *c);                   /* tu_00167600 */
int func_0016B260(Chara *c);                    /* tu_0016B1C0 */
void func_00178240(Chara *c);                   /* MotionManager.c */
void func_0017A7F0(T161Shake *p);               /* MotionManager.c */
void func_0017A950(T161Shake *p);               /* MotionManager.c */
void func_001FA780(T161Gnd *g);                 /* SecretsScene.c */
void func_001FB4C0(T161Ray *r);                 /* StgTexture (asm) */
void func_00203970(int side);                   /* tu_001FEBA0 */
void func_002DBC30(QVec *out, QVec *a, QVec *b, QVec *c, f32 x, f32 y);  /* tu_002DB8E0 */
f32 func_002DBC80(f32 a, f32 b, f32 c, f32 d, f32 e);                   /* tu_002DB8E0 */
f32 func_002DBCD0(f32 a, f32 b, f32 c, f32 d, f32 e);                   /* tu_002DB8E0 */
void func_002DBD20(QVec *v, f32 x, f32 y, f32 z);   /* tu_002DBD20: move each component towards 0 */
f32 func_002DBDE0(QVec *p, int k);              /* tu_002DBD20: ground height */
void func_002DBE10(QVec *m, QVec *axis, f32 a);  /* tu_002DBD20: rotation matrix about an axis */
void func_002DC500(T161Rec *r, f32 dt);         /* tu_002DC210 */
void func_002DC680(T161Rec *r, Chara *o);       /* tu_002DC670 */

/* ---- this file: func_00161920 and two static C functions (batch 135;
   func_00161FA0 calls func_00162DC0 above its definition) ---- */
static int func_00161920(Chara *c, T161Rec *r, QVec *eye, QVec *at, f32 h, int k);
static void func_001623E0(T161Rec *r, QVec *out, f32 a, f32 b, f32 c);
static int func_00162DC0(T161Rec *r, QVec *eye, QVec *at, f32 *h, int k);

/* one-instruction EE FPU min (as fminf_ee in SecretsScene.c) */
static inline f32 t161_fmin(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* move *p towards 0 by s */
static inline void t161_decay(f32 *p, f32 s) {
    if (s < *p) {
        *p -= s;
    } else if (-s > *p) {
        *p += s;
    } else {
        *p = 0.0f;
    }
}

/* one-instruction EE FPU max */
static inline f32 t161_fmax(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* abs.s (volatile: it stays first in its block, so it fills the branch's delay slot) */
static inline f32 t161_fabs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline f32 t161_wrap(f32 a) {
    a += 3.1415927f;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    }
    return a;
}

//@ func_00161620 0x161620
static int func_00161620(QVec *out, Chara *c) {
    f32 y = c->f114->f80.x;
    vu0CopyVector(out, &c->f90);
    if (c->m.f30->f18 & 0x8000000) {
        Chara *h = c->m.fA8;
        if (h != NULL && h->f11C != 0 && h->b198_1) {
            return 1;
        }
        return 0;
    }
    if (c->m.f30->f18 & 0x80) {
        out->y = c->f40.y - y;
    }
    return 1;
}

//@ func_001616B0 0x1616b0
void func_001616B0(QVec *v, Chara *c) {
    QVec t = D_00362EE0;
    if (c->f11C != 0) {
        vu0ApplyMatrix(v, func_00169350(c, 0), &t);
        v->y = 0.0f;
        vu0Normalize(v, v);
    } else {
        vu0Micro20(c->f50.y, &v->x, &v->z);
        v->y = 0.0f;
        v->w = 0.0f;
    }
}

//@ func_00161790 0x161790
static f32 func_00161790(void *p) {
    Vec t;
    func_001616B0(&t, p);
    return vu0Micro30(t.x, t.z);
}

//@ func_001617E0 0x1617e0
static void func_001617E0(QVec *a, QVec *b, f32 *lo, f32 *h) {
    QVec step;
    QVec p;
    int i;
    f32 f;
    *h = func_002DBDE0(b, 1);
    vu0SubVector(&step, a, b);
    step.y = 0.0f;
    vu0ScaleVector(&step, &step, 0.25f);
    vu0CopyVector(&p, b);
    p.y = *h;
    *lo = 100000.0f;
    for (i = 0; i < 4; i++) {
        vu0AddVector(&p, &p, &step);
        p.y = a->y;
        p.y = func_002DBDE0(&p, 0);
        f = *h + 4.0f * ((p.y - *h) / (f32)(i + 1));
        if (*lo > f) {
            *lo = f;
        }
    }
}

/* func_00161920 (batch 179): limit the camera's pitch. Rotates the eye about the at point by
   the pitch r->f38 (moved by at most 0.1 degree per call towards the slope of the ground
   between them) plus the action's pitch, keeps the eye 50 above the lowest ground, raises the
   at point by r->f14 and drops both by h for the eye-drop mode. Returns 1 when the eye was
   pushed up. Matched with #pragma opt_returnloopdepthinstatementvalue on: without it k and ret
   swap s0 / s5 and the epilogue restores f20 one slot early (97.9%). */
//@ func_00161920 0x161920
#pragma push
#pragma opt_returnloopdepthinstatementvalue on
static int func_00161920(Chara *c, T161Rec *r, QVec *eye, QVec *at, f32 h, int k) {
    f32 hh;
    f32 lo;
    QVec n;
    QVec d;
    QVec e;
    QVec m[4];
    QVec u;
    f32 a;
    f32 t;
    f32 x;
    int ret;
    int m0;
    int m1;
    ret = 0;
    if (h > 0.9f) {
        h = 0.9f;
    }
    eye->y = at->y;
    func_001617E0(eye, at, &lo, &hh);
    if (k) {
        if (c->m.f30->f18 & 0x8000000) {
            a = D_0039C1DC;
        } else {
            a = D_0039C1CC;
        }
    } else {
        if (c->m.f30->f18 & 0x8000000) {
            a = D_0039C1D8;
        } else {
            a = D_0039C1C8;
        }
    }
    if (D_004E2F70[0] & 2) {
        a = a * 0.5f;
    }
    if (c->m.f30->f1C & 1) {
        a += 0.34906587f;
    } else if (c->m.f30->f1C & 0x40000) {
        a -= 0.08726647f;
    }
    vu0SubVector(&d, at, eye);
    d.y = 0.0f;
    vu0OuterProduct(&n, &d, &D_00377170);
    vu0Normalize(&n, &n);
    t = vu0DistanceXZ(&d, (QVec *)0x700000C0);
    t = vu0Micro30(hh - lo, t);
    t = D_0039C1F0 * t - r->f38;
    if (t < 0.0017453293f) {
        r->f38 = r->f38 - 0.0017453293f;
    } else if (t > 0.0017453293f) {
        r->f38 = r->f38 + 0.0017453293f;
    } else {
        r->f38 = r->f38 + t;
    }
    x = r->f38 + a;
    x = (0.0f > x) ? 0.0f : x;
    x = (1.5707964f > x) ? x : 1.5707964f;
    func_002DBE10(m, &n, -1.0f * x);
    vu0SubVector(&e, eye, at);
    vu0ApplyMatrix(&e, m, &e);
    vu0AddVector(eye, &e, at);
    if (eye->y > lo - 50.0f) {
        eye->y = lo - 50.0f;
        ret = 1;
    }
    at->y = at->y + r->f14;
    if (c->m.f30->f1C & 0x40000) {
        at->y = at->y - 120.0f;
    }
    if (c->m.f30->f18 & 0x8000000) {
        m0 = 0;
        m1 = 0;
    } else {
        m0 = D_0039C1FC;
        m1 = D_0039C200;
    }
    if (r->b3C_1) {
        eye->y = r->cam->eye.y;
        vu0SubVector(&u, eye, at);
        vu0Normalize(&u, &u);
        vu0ScaleVector(&u, &u, D_0039C1D0);
        vu0AddVector(eye, at, &u);
    } else if (!(t161_fabs(h) <= 0.0001f)) {
        if (k) {
            if (m1 == 0) {
                eye->y = eye->y - D_0039C1D0 * h;
            } else if (m1 == 1) {
                eye->y = eye->y - 100.0f * h;
                at->y = at->y - 100.0f * h;
                at->y = t161_fmax(at->y, eye->y);
            } else {
                eye->y = eye->y - 300.0f * h;
            }
        } else {
            if (m0 == 0) {
                eye->y = eye->y - D_0039C1D0 * h;
            } else if (m0 == 1) {
                eye->y = eye->y - 100.0f * h;
                at->y = at->y - 100.0f * h;
                if (!(c->m.f30->f1C & 0x40000)) {
                    at->y = t161_fmax(at->y, eye->y);
                }
            } else {
                eye->y = eye->y - 300.0f * h;
            }
        }
    }
    return ret;
}
#pragma pop

//@ func_00161F20 0x161f20
static f32 func_00161F20(Chara *c, int k, f32 x) {
    f32 t;
    f32 d;
    if (c->m.f30->f18 & 0x8000000) {
        t = D_0039C1E0;
    } else {
        t = D_0039C1D0;
    }
    if (k) {
        return t;
    }
    d = t - x;
    if (d < -1.0f) {
        d = -1.0f;
    } else if (d > 1.0f) {
        d = 1.0f;
    }
    return x + d;
}

//@ func_00161FA0 0x161fa0
void func_00161FA0(T161Rec *r, Chara *c, T161Cam *cam) {
    
    Chara *h = c->m.fA8;
    QVec eye;
    QVec pos;
    QVec dir;
    f32 hh;
    f32 t;
    f32 k;
    int i;
    if (h != NULL && c->b198_1) {
        func_00164F30(h, 1);
        func_00178240(h);
        func_00166280(h);
        func_00178240(h);
        func_00167AD0(h);
        if (h->f11C) {
            func_0014D930((ModelInst2 *)h->f11C, 1, 0x3C);
        }
    }
    func_00178240(c);
    func_00166280(c);
    func_00178240(c);
    func_00167AD0(c);
    if (c->f11C) {
        func_0014D930((ModelInst2 *)c->f11C, 0, 0x3C);
    }
    vu0CopyVector(&pos, &c->f40);
    pos.y -= c->f114->f80.x;
    if (c->m.f30->f18 & 0x8000000) {
        t = D_0039C1D4;
    } else {
        t = D_0039C744;
    }
    if (D_004E2F70[0] & 2) {
        t += 50.0f;
    }
    pos.y -= t;
    r->f0C = func_00161F20(c, 1, 0.0f);
    vu0CopyVector(&eye, &pos);
    func_001616B0(&dir, c);
    k = -r->f0C;
    eye.x = eye.x + dir.x * k;
    eye.y = eye.y + dir.y * k;
    eye.z = eye.z + dir.z * k;
    eye.w = 1.0f;
    t = D_0039C1F4;
    if (D_004E2F70[0] & 2) {
        t *= 0.3f;
    }
    r->f14 = -1.0f * t;
    r->f18 = 0;
    r->cam = cam;
    r->c = c;
    r->f1C = NULL;
    r->f36 = 0;
    r->f3C = 0;
    r->f38 = 0;
    r->b3C_2 = 0;
    func_00162DC0(r, &eye, &pos, &hh, 0);
    func_00161920(c, r, &eye, &pos, hh, 0);
    vu0CopyVector(&cam->eye, &eye);
    vu0CopyVector(&cam->at, &pos);
    vu0CopyVector(&r->f90, &pos);
    vu0CopyVector(&r->fB0, &pos);
    vu0CopyVector(&r->fC0, &eye);
    r->f10 = eye.y;
    r->f28 = NULL;
    r->f30 = 0.0f;
    r->f2C = NULL;
    r->f20 = NULL;
    r->f24 = NULL;
    func_0017A7F0(&r->shake);
    for (i = 0; i < 30; i++) {
        func_001645D0(r, 1.0f, 60.0f);
    }
}

//@ func_001622C0 0x1622c0
void func_001622C0(T161Rec *r) {
    Chara *c = r->c;
    r->f18 = 0x1E;
    if (c->m.f30->f1C & 8) {
        r->f08 = t161_wrap(c->f50.y);
    } else if (r->c->m.f30->f18 & 0x8000000) {
        r->f08 = t161_wrap(c->f50.y);
    } else {
        r->f08 = t161_wrap(func_00161790(c));
    }
}

//@ func_001623E0 0x1623e0
static void func_001623E0(T161Rec *r, QVec *out, f32 a, f32 b, f32 c) {
    T161Cam *cam = r->cam;
    QVec vF0;
    QVec vE0;
    QVec vD0;
    QVec m90[4];
    QVec m50[4];
    QVec v40;
    QVec v30;
    f32 t;
    Act *act;
    f32 yaw;

    if (!func_00161620(out, r->c)) {
        vu0CopyVector(out, &r->cam->at);
    }
    if (r->c->m.f30->f18 & 0x8000000) {
        t = D_0039C1D4;
    } else {
        t = D_0039C744;
    }
    if (D_004E2F70[0] & 2) {
        t += 50.0f;
    }
    out->y -= t;
    if (r->c->m.f30->f14 ? r->c->m.f30->f14->f1C & 0x800 : 0) {
        a = 150.0f;
        b = 70.0f;
        c = 50.0f;
    }
    if (r->b3C_2) {
        b = 100.0f;
    }
    vu0SubVector(&v40, out, &cam->at);
    vu0SubVector(&v30, &cam->at, &cam->eye);
    act = r->c->m.f30;
    if (act->f14 != NULL || (act->f18 & 0x40) || (act->f18 & 0x400)) {
        t161_decay(&r->f14, 2.0f * D_0039C1F8);
    } else if (1.0f < vu0Distance2XZ(&v40, (QVec *)0x700000C0) && (act->f18 & 0x80)) {
        v40.y = 0.0f;
        v30.y = 0.0f;
        vu0Normalize(&v40, &v40);
        vu0Normalize(&v30, &v30);
        r->f14 = r->f14 - (f32)(D_0039C1F8 * vu0InnerProduct(&v40, &v30));
        r->f14 = 0.0f > r->f14 ? r->f14 : 0.0f;
        t = D_0039C1F4;
        if (D_004E2F70[0] & 2) {
            t *= 0.3f;
        }
        r->f14 = -t > r->f14 ? -t : r->f14;
    }
    vu0SubVector(&vE0, &cam->at, &cam->eye);
    vu0SubVector(&vF0, out, &r->f90);
    yaw = vu0Micro30(vE0.x, vE0.z);
    vu0Micro70(m90, (void *)0x70000000, -1.0f * yaw);
    vu0Micro70(m50, (void *)0x70000000, yaw);
    vu0ApplyMatrix(&vD0, m90, &vF0);
    func_002DBD20(&vD0, a, b, c);
    vu0ApplyMatrix(&vD0, m50, &vD0);
    vu0AddVector(&r->f90, &r->f90, &vD0);
    vu0CopyVector(out, &r->f90);
}

//@ func_00162870 0x162870
static void func_00162870(T161Rec *r, QVec *at, QVec *eye, f32 ka, f32 ke, f32 ky, f32 dt) {
    T161Cam *cam = r->cam;
    QVec ne;
    QVec na;
    func_002DBC30(&na, at, &r->fB0, &cam->at, ka, dt);
    func_002DBC30(&ne, eye, &r->fC0, &cam->eye, ke, dt);
    if (vu0Distance2XZ(&na, &ne) > 10000.0f) {
        ne.y = func_002DBC80(eye->y, r->f10, cam->eye.y, ky, dt);
    }
    vu0CopyVector(&r->fB0, at);
    vu0CopyVector(&r->fC0, eye);
    r->f10 = eye->y;
    vu0CopyVector(&cam->eye, &ne);
    vu0CopyVector(&cam->at, &na);
}

//@ func_001629D0 0x1629d0
static int func_001629D0(T161Rec *r, QVec *a, QVec *b) {
    QVec d;
    QVec s;
    QVec p;
    QVec e;
    QVec q;
    T161Ray r2;
    T161Ray r1;
    f32 l;
    vu0SubVector(&d, b, a);
    l = vu0Distance(&d, (QVec *)0x700000C0);
    vu0ScaleVector(&s, &r->c->f70, -1.0f * l);
    vu0AddVector(&p, &s, b);
    r1.a = b;
    r1.b = &p;
    r1.f08 = 0;
    r1.f0C = 30.0f;
    r1.f10 = 100.0f;
    func_001FB4C0(&r1);
    if (r1.f18.b == 0) {
        vu0CopyVector(&r->fD0, &s);
        vu0AddVector(&q, &r->fD0, b);
        r2.a = &q;
        r2.b = a;
        r2.f08 = 0;
        r2.f0C = 30.0f;
        r2.f10 = 100.0f;
        func_001FB4C0(&r2);
        if (r2.f18.b == 0) {
            r->f36 = 0xF;
            return 1;
        }
    } else {
        vu0OuterProduct(&e, &d, &r1.f30);
        vu0OuterProduct(&s, &e, &r1.f30);
        vu0Normalize(&s, &s);
        vu0ScaleVector(&s, &s, l);
        vu0AddVector(&p, &s, b);
        r1.a = b;
        r1.b = &p;
        r1.f08 = 0;
        r1.f0C = 30.0f;
        r1.f10 = 100.0f;
        func_001FB4C0(&r1);
        if (r1.f18.b == 0) {
            vu0CopyVector(&r->fD0, &s);
            vu0AddVector(&q, &r->fD0, b);
            r2.a = &q;
            r2.b = a;
            r2.f08 = 0;
            r2.f0C = 30.0f;
            r2.f10 = 100.0f;
            func_001FB4C0(&r2);
            if (r2.f18.b == 0) {
                r->f36 = 0xF;
                return 1;
            }
        }
    }
    r->f36 = 0;
    return 0;
}

//@ func_00162C90 0x162c90
static void func_00162C90(T161Rec *r, QVec *eye, QVec *at, T161Ray *ray, f32 *res) {
    f32 m = func_00161F20(r->c, 0, r->f0C);
    f32 d;
    f32 s;
    vu0CopyVector(eye, &ray->f20);
    d = vu0DistanceXZ(at, eye);
    d = 1.0f - d / m;
    d = (1.0f > d) ? d : 1.0f;
    *res = (0.0f > d) ? 0.0f : d;
    s = 5.0f;
    t161_decay(&r->f14, s);
}

//@ func_00162DC0 0x162dc0
static int func_00162DC0(T161Rec *r, QVec *eye, QVec *at, f32 *h, int k) {
    T161Ray ray;
    QVec p;
    QVec q;
    QVec d;
    QVec v1;
    QVec v2;
    f32 l;
    f32 x;

    *h = 0.0f;
    if (r->b3C_1) {
        r->f36 = 0;
        return 0;
    }
    if (!func_00161620(&p, r->c)) {
        vu0CopyVector(&p, &r->cam->at);
    }
    ray.a = &p;
    ray.b = at;
    ray.f08 = 0;
    ray.f0C = 30.0f;
    ray.f10 = 100.0f;
    func_001FB4C0(&ray);
    if ((ray.f18.w & 0xFF) && !(ray.f18.w & 0x8000)) {
        vu0CopyVector(at, &p);
    }
    if (!k) {
        r->f36 = 0;
    }
    if (r->f36) {
        vu0AddVector(&q, &r->fD0, at);
        vu0SubVector(&d, &q, eye);
        l = vu0DistanceXZ(&d, (QVec *)0x700000C0);
        if (l > 60.0f) {
            vu0DivVector(&d, &d, l);
            vu0ScaleVector(&d, &d, 60.0f);
            vu0AddVector(eye, &d, eye);
        } else {
            vu0CopyVector(eye, &q);
        }
        ray.a = at;
        ray.b = eye;
        ray.f08 = 0;
        ray.f0C = 30.0f;
        ray.f10 = 100.0f;
        func_001FB4C0(&ray);
        if (ray.f18.b == 0) {
            r->f36--;
        }
        vu0SubVector(&v1, at, &q);
        vu0SubVector(&v2, at, eye);
        x = vu0Micro30(v1.x, v1.z) - vu0Micro30(v2.x, v2.z);
                if (x > 3.1415927f) {
                    x -= 6.2831855f;
                } else if (x < -3.1415927f) {
                    x += 6.2831855f;
                }
        if (0.034906585f > t161_fabs(x)) {
            r->f36 = 0;
            return 1;
        }
    }
    if (0.0001f > vu0Distance2(eye, at)) {
        return 0;
    }
    ray.a = at;
    ray.b = eye;
    ray.f08 = 0;
    ray.f0C = 30.0f;
    ray.f10 = 100.0f;
    func_001FB4C0(&ray);
    if (!(ray.f18.w & 0xFF) || (ray.f18.w & 0x8000)) {
        return 0;
    }
    if (k && func_001629D0(r, eye, at)) {
        return 1;
    }
    func_00162C90(r, eye, at, &ray, h);
    return 1;
}

//@ func_001631E0 0x1631e0
static void func_001631E0(T161Rec *r, f32 dt) {
    T161Cam *cam = r->cam;
    int k = 0;
    f32 h;
    QVec eye;
    QVec at;
    QVec d;
    QVec m[4];
    f32 yaw;
    f32 t;
    f32 diff;
    func_001623E0(r, &at, D_0039C1E4, D_0039C1E8, D_0039C1EC);
    vu0SubVector(&d, &cam->eye, &cam->at);
    yaw = vu0Micro30(d.x, d.z);
    t = func_002DBCD0(r->f08, r->f08, yaw, 4.0f, dt);
    diff = r->f08 - yaw;
    if (diff > 3.1415927f) {
        diff -= 6.2831855f;
    } else if (diff < -3.1415927f) {
        diff += 6.2831855f;
    }
    {
        f32 a = t - yaw;
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        vu0Micro70(m, (void *)0x70000000, a);
    }
    vu0ApplyMatrix(&d, m, &d);
    vu0Normalize(&d, &d);
    vu0ScaleVector(&d, &d, r->f0C);
    vu0AddVector(&eye, &at, &d);
    if (func_00162DC0(r, &eye, &at, &h, 0)) {
        k = 1;
    }
    if (k | func_00161920(r->c, r, &eye, &at, h, 0)) {
        func_00162870(r, &at, &eye, 6.0f, 6.0f, 3.0f, dt);
    } else {
        func_00162870(r, &at, &eye, 6.0f, 6.0f, 1.0f, dt);
    }
    if (t161_fabs(diff) < 0.08726647f) {
        r->f18 = 0;
    } else {
        r->f18--;
    }
}

//@ func_00163510 0x163510
static void func_00163510(T161Rec *r, f32 dt) {
    T161Cam *cam = r->cam;
    int hit = 0;
    QVec eye;
    QVec at;
    QVec d;
    f32 h;
    f32 l;
    f32 k;
    r->f0C = func_00161F20(r->c, 0, r->f0C);
    func_001623E0(r, &at, D_0039C1E4, D_0039C1E8, D_0039C1EC);
    vu0SubVector(&d, &at, &cam->eye);
    d.y = 0.0f;
    l = vu0Distance(&at, &cam->eye);
    if (l > 0.0001f) {
        vu0DivVector(&d, &d, l);
    }
    k = r->f0C;
    if (r->c->m.f30->f1C & 1) {
        k *= 1.25f;
    }
    vu0ScaleVector(&eye, &d, -1.0f * k);
    vu0AddVector(&eye, &eye, &at);
    eye.w = 1.0f;
    if (func_00162DC0(r, &eye, &at, &h, 1)) {
        hit = 1;
    }
    if (hit | func_00161920(r->c, r, &eye, &at, h, 0)) {
        func_00162870(r, &at, &eye, 5.0f, 5.0f, 3.0f, dt);
    } else if (r->c->m.f30->f18 & 0x8000000) {
        func_00162870(r, &at, &eye, 4.0f, 4.0f, 1.0f, dt);
    } else {
        func_00162870(r, &at, &eye, 2.5f, 2.5f, 1.0f, dt);
    }
}

//@ func_00163780 0x163780
static void func_00163780(T161Rec *r, f32 dt) {
    Chara *c = r->c;
    int hit = 0;
    QVec eye;
    QVec at;
    QVec dir;
    f32 h;
    f32 k;
    r->f0C = func_00161F20(c, 0, r->f0C);
    func_001623E0(r, &at, D_0039C1E4, D_0039C1E8, D_0039C1EC);
    t161_decay(&r->f14, 2.0f * D_0039C1F8);
    func_001616B0(&dir, c);
    k = -r->f0C;
    eye.x = at.x + dir.x * k;
    eye.y = at.y + dir.y * k;
    eye.z = at.z + dir.z * k;
    eye.w = 1.0f;
    if (func_00162DC0(r, &eye, &at, &h, 0)) {
        hit = 1;
    }
    if (hit | func_00161920(r->c, r, &eye, &at, h, 1)) {
        func_00162870(r, &at, &eye, 5.0f, 5.0f, 3.0f, dt);
    } else {
        func_00162870(r, &at, &eye, 2.5f, 2.5f, 0.5f, dt);
    }
}

//@ func_00163940 0x163940
static void func_00163940(T161Rec *r, f32 dt) {
    T161Cam *cam = r->cam;
    Act *act;
    u8 k;
    QVec save;
    T161Ray ray;
    QVec p;
    T161Gnd g;
    vu0CopyVector(&save, &cam->eye);
    act = r->c->m.f30;
    if (!(act->f1C & 0x8000)) {
        if (r->f18) {
            func_001631E0(r, dt);
        } else if (act != NULL && (act->f1C & 8)) {
            func_001622C0(r);
        } else if (act != NULL && ((act->f18 & 0x20000) || (act->f18 & 0x100))) {
            if (r->f1C != NULL && ((r->f1C->f18 & 0x20000) || (r->f1C->f18 & 0x100))) {
                func_00163780(r, dt);
            } else {
                func_001622C0(r);
            }
        } else {
            func_00163510(r, dt);
        }
    }
    if (D_004E2F70[0] & 2) {
        cam->f224 = 0.17453294f;
    } else {
        cam->f224 = 0.2617994f;
    }
    cam->f220 = 0.0f;
    r->f1C = act;
    if (r->b3C_1 && !(act->f18 & 0x20)) {
        r->b3C_1 = 0;
    }
    ray.a = &save;
    ray.b = &cam->eye;
    ray.f08 = 0;
    ray.f0C = 30.0f;
    ray.f10 = 100.0f;
    r->b3C_2 = 0;
    func_001FB4C0(&ray);
    if (ray.f18.w & 0x100) {
        vu0CopyVector(&p, &cam->eye);
        p.y += 100.0f;
        g.pos = &p;
        func_001FA780(&g);
        k = g.f1C;
        g.pos = &cam->at;
        func_001FA780(&g);
        if (k == g.f1C) {
            cam->eye.y = t161_fmin(save.y + 5.0f, ray.f1C);
        }
        r->b3C_2 = 1;
    }
}

//@ func_00163BB0 0x163bb0
static void func_00163BB0(T161Rec *r, f32 dt) {
    T161Cam *cam = r->cam;
    QVec d;
    QVec eye;
    QVec pos;
    T161Ray ray;
    f32 h;
    vu0CopyVector(&pos, &r->c->f90);
    vu0SubVector(&d, &cam->eye, &pos);
    d.y = 0.0f;
    vu0Normalize(&d, &d);
    vu0ScaleVector(&d, &d, 300.0f);
    vu0AddVector(&eye, &pos, &d);
    eye.y = cam->eye.y;
    h = func_002DBDE0(&eye, 0);
    eye.y = pos.y - 200.0f;
    if (h - 50.0f < eye.y) {
        eye.y = h - 50.0f;
    }
    func_00162870(r, &pos, &eye, 0.25f, 0.25f, 0.25f, dt);
    ray.a = &cam->at;
    ray.b = &cam->eye;
    ray.f08 = 0;
    ray.f0C = 30.0f;
    ray.f10 = 100.0f;
    func_001FB4C0(&ray);
    if (ray.f18.b) {
        vu0CopyVector(&cam->eye, &ray.f20);
    }
}

//@ func_00163D30 0x163d30
static void func_00163D30(T161Rec *r, f32 dt) {
    T161Cam *cam = r->cam;
    Chara *c = r->c;
    Chara *o = r->f2C;
    QVec d;
    QVec mid;
    QVec side;
    QVec p1;
    QVec p2;
    QVec eye;
    T161Ray ray1;
    T161Ray ray2;
    T161Ray ray3;
    
    f32 h;
    
    vu0SubVector(&d, &c->f90, &o->f90);
    vu0ScaleVector(&d, &d, 0.5f);
    vu0AddVector(&mid, &d, &o->f90);
    
    mid.y = func_002DBDE0(&mid, 1) - 100.0f;
    vu0OuterProduct(&side, &d, &D_00377170);
    vu0Normalize(&side, &side);
    vu0ScaleVector(&p1, &side, 400.0f);
    vu0AddVector(&p1, &p1, &mid);
    vu0ScaleVector(&p2, &side, -400.0f);
    vu0AddVector(&p2, &p2, &mid);
    if (vu0Distance2XZ(&p1, &cam->eye) < vu0Distance2XZ(&p2, &cam->eye)) {
        ray1.a = &mid;
        ray1.b = &p1;
        ray1.f08 = 0;
        ray1.f0C = 30.0f;
        ray1.f10 = 100.0f;
        func_001FB4C0(&ray1);
        if (ray1.f18.b) {
            vu0CopyVector(&eye, &p2);
        } else {
            vu0CopyVector(&eye, &p1);
        }
    } else {
        ray2.a = &mid;
        ray2.b = &p2;
        ray2.f08 = 0;
        ray2.f0C = 30.0f;
        ray2.f10 = 100.0f;
        func_001FB4C0(&ray2);
        if (ray2.f18.b) {
            vu0CopyVector(&eye, &p1);
        } else {
            vu0CopyVector(&eye, &p2);
        }
    }
    ray3.a = &mid;
    ray3.b = &eye;
    ray3.f08 = 0;
    ray3.f0C = 30.0f;
    ray3.f10 = 100.0f;
    func_001FB4C0(&ray3);
    if (ray3.f18.b) {
        vu0CopyVector(&eye, &cam->eye);
    }
    h = func_002DBDE0(&eye, 1);
    if (eye.y > h - 50.0f) {
        eye.y = h - 50.0f;
    }
    func_00162870(r, &mid, &eye, 1.0f, 1.0f, 1.0f, dt);
}

//@ func_00164090 0x164090
static void func_00164090(T161Rec *r, f32 dt) {
    T161Cam *cam = r->cam;
    int hit = 0;
    QVec v;
    T161Key key;
    QVec m[4];
    QVec at;
    QVec eye;
    T161Ray ray;
    f32 h;
    vu0CopyVector(&at, &cam->at);
    vu0CopyVector(&eye, &cam->eye);
    func_00147D80(r->f28, &key, r->f30);
    vu0Micro50(m, &r->fA0, &r->f90);
    v.x = key.eye[0];
    v.y = key.eye[1];
    v.z = key.eye[2];
    v.w = 0.0f;
    vu0ApplyMatrix(&v, m, &v);
    vu0AddVector(&cam->eye, &v, &r->f90);
    v.x = key.at[0];
    v.y = key.at[1];
    v.z = key.at[2];
    v.w = 0.0f;
    vu0ApplyMatrix(&v, m, &v);
    vu0AddVector(&cam->at, &v, &r->f90);
    cam->f224 = key.fov;
    cam->f220 = key.roll;
    func_002DC500(r, dt);
    h = func_002DBDE0(&cam->eye, 1) - 50.0f;
    if (h < cam->eye.y) {
        cam->eye.y = h;
    }
    if (r->c != NULL) {
        ray.a = &r->c->f90;
        ray.b = &cam->at;
        ray.f08 = 0;
        ray.f0C = 30.0f;
        ray.f10 = 0.0f;
        func_001FB4C0(&ray);
        if (ray.f18.b) {
            hit = 1;
            if (D_004E2F70[0] & 2) {
                cam->f224 = 0.17453293f;
            } else {
                cam->f224 = 0.2617994f;
            }
            cam->f220 = 0.0f;
            vu0CopyVector(&cam->at, &at);
            vu0CopyVector(&cam->eye, &eye);
        }
        ray.a = &r->c->f90;
        ray.b = &cam->eye;
        ray.f08 = 0;
        ray.f0C = 30.0f;
        ray.f10 = 0.0f;
        func_001FB4C0(&ray);
        if (ray.f18.b) {
            hit = 1;
            if (D_004E2F70[0] & 2) {
                cam->f224 = 0.17453293f;
            } else {
                cam->f224 = 0.2617994f;
            }
            cam->f220 = 0.0f;
            vu0CopyVector(&cam->at, &at);
            vu0CopyVector(&cam->eye, &eye);
        }
        r->c->b199_3 = 1;
        if (r->c->m.f90 != NULL) {
            r->c->m.f90->b199_3 = 1;
        }
    }
    r->f30 += dt;
    if (hit || (f32)(r->f28->keys->n - 1) < r->f30) {
        r->f28 = NULL;
        r->f30 = 0.0f;
    }
}

//@ func_00164400 0x164400
static void func_00164400(T161Rec *r, f32 unused, f32 dt) {
    T161Cam *cam = r->cam;
    QVec at;
    int k;
    if (r->f20 == NULL || r->f24 == NULL) {
        return;
    }
    if (r->b3C_0) {
        vu0CopyVector(&at, &r->f24->f90);
    } else {
        vu0SubVector(&at, &r->f20->f90, &r->f24->f90);
        vu0ScaleVector(&at, &at, 0.5f);
        vu0AddVector(&at, &at, &r->f24->f90);
    }
    func_00162870(r, &at, &r->fE0, 0.25f, 1.0f, 1.0f, dt);
    if (160000.0f < vu0Distance2XZ(&at, &cam->at)) {
        vu0CopyVector(&cam->at, &at);
        vu0CopyVector(&r->fB0, &at);
    }
    vu0CopyVector(&cam->eye, &r->fE0);
    if (!r->b3C_0) {
        k = (int)r->f24 % 3;
        cam->f224 = D_00362EF0[k].fov;
        cam->f220 = D_00362EF0[k].roll;
    }
}

//@ func_001645D0 0x1645d0
void func_001645D0(T161Rec *r, f32 a, f32 b) {
    QVec *v;
    if (r->shake.f0) {
        v = &r->shake.v20;
        vu0SubVector(&r->cam->eye, &r->cam->eye, v);
        v = &r->shake.v40;
        vu0SubVector(&r->cam->at, &r->cam->at, v);
    }
    if (func_0016B260(r->c)) {
        D_0039C4A8 = 0;
        func_0025CD50();
        func_00163BB0(r, b);
        r->cam->b230_1 = 1;
    } else if (r->f2C != NULL) {
        D_0039BF80 = 8;
        D_0039C4C8 = 0;
        func_00163D30(r, b);
        r->cam->b230_1 = 1;
        if (!r->f2C->m.b9C_2) {
            func_002DC680(r, NULL);
            if (r->c != NULL) {
                func_00203970(r->c->f14E);
            }
        }
    } else if (r->f28) {
        D_0039BF80 = 8;
        D_0039C4C8 = 0;
        func_00164090(r, a);
        r->cam->b230_1 = 1;
    } else if (D_0039C4A8) {
        D_0039BF80 = 8;
        D_0039C4C8 = 0;
        func_00164400(r, a, b);
        r->cam->b230_1 = 1;
    } else {
        func_00163940(r, b);
        r->cam->b230_1 = 0;
    }
    if (r->shake.f0) {
        func_0017A950(&r->shake);
        v = &r->shake.v20;
        vu0AddVector(&r->cam->eye, &r->cam->eye, v);
        v = &r->shake.v40;
        vu0AddVector(&r->cam->at, &r->cam->at, v);
    }
}
