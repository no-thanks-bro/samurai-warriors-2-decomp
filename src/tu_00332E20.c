/* tu_00332E20: 0x332310-0x337D30 (65 functions). Six functions from early batches, batch
   142's group (the functions under 0x400, written in staging), merged into the build in
   batch 143 (docs/notes/batch142.md, docs/notes/batch143.md); the unit starts at 0x332310
   since batch 145 (the file map's rows tu_00332310 / tu_00332390 / tu_00332500 /
   tu_00332CF0 joined: func_00332310 is a static callee, the class tables mix the rows -
   docs/notes/batch143.md "Unit boundary"). Parked attempts: nonmatching/tu_00332E20/.

   Object tasks of the stage objects (Obj70): func_0024EB20 / func_0024EB50 (tu_0024EDC0)
   start a task for an object with a class (.rodata 0x398FD0-0x399350: init / free / update /
   draw ... function tables of this unit) and an argument; the task record (T33Own) keeps the
   class's data in f10 and the object in f14. The classes' data come from this unit's free
   lists (.sbss 0x39C7D8-0x39C7F0, .bss 0x5EC810-0x5F2B30) and the single camera slot
   D_0039C2C8 (.sdata).

   Data of this unit (all extern):
     .data   0x36E650            the part table T33Tbl (scale, then 0x50-byte entries)
     .rodata 0x398FD0..0x399400  the class tables (function addresses), parameter blocks
                                 of func_00335FE0 (0x40 each), floats
     .sdata  0x39C2C8            the camera record slot
     .sbss   0x39C7D8..0x39C7EC  free lists
     .bss    0x5EC810..          the records of the free lists */

#include "common.h"
#include "macros.h"
#define T_2081B0_U16     /* func_002081B0 takes a u16 id here (types.h) */
#include "types.h"
#include "vu0.h"
#include "tu_0024EDC0.h"   /* the task functions func_0024EB20 / EB50, func_0024F210, func_002504F0, func_00250D20 (batch 147) */
#include "tu_002F3C20.h"   /* func_002F50B0 (batch 163) */
#include "tu_00204B00.h"   /* func_002065B0 (batch 167) */
#include "tu_002081B0.h"   /* func_002084D0 (batch 181) */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) T33Vec;
typedef struct { T33Vec r[4]; } T33Mat;

/* the stage object (types.h's Obj70: matrix at 0, id f54, f5A, f68, flags f69) */
typedef Obj70 O33;

/* a task record of tu_0024EDC0 (func_0024EB50): f10 the class's data, f14 the object */
typedef struct { u8 pad[0x10]; void *f10; O33 *f14; } T33Own;

/* a timer record of class D_00399000 (D_005EF930[0x20], 0x10; free list D_0039C7E8): f04 time,
   f08 the entry, f0C / f0D the old / new part number (1-based) */
typedef struct T33Tm {
    struct T33Tm *next;     /* 0x00 */
    f32 f04;                /* 0x04 */
    int f08;                /* 0x08 */
    u8 f0C;                 /* 0x0C */
    u8 f0D;                 /* 0x0D */
    u8 pad0E[2];
} T33Tm;

/* the physics body of tu_00300360's func_003013E0 / func_00301530 / func_00301510
   (tu_00300360.c's T305Phys, 0x130) */
typedef struct {
    T33Mat m00;         /* 0x000 */
    T33Mat m40;         /* 0x040 */
    T33Vec f80;         /* 0x080 */
    T33Mat m90;         /* 0x090 */
    T33Mat mD0;         /* 0x0D0 */
    T33Vec *pos;        /* 0x110 pos, rot, v, spin */
    void *box;          /* 0x114 */
    void *f118;         /* 0x118 material */
    void **fn;          /* 0x11C */
    f32 f120;           /* 0x120 gravity */
    f32 f124;           /* 0x124 */
    f32 f128;           /* 0x128 */
    int f12C;           /* 0x12C */
} T33Phys; /* 0x130 */

/* the parameters of a flying part (T33R50.fC) */
typedef struct {
    f32 f0;             /* 0x0 gravity (T33Phys.f120) */
    f32 f4;             /* 0x4 life time */
    void *f8;           /* 0x8 material (T33Phys.f118) */
    void **fC;          /* 0xC callbacks (T33Phys.fn) */
} T33Prm;

/* a flying part (D_005ED130[0x80], 0x50; free list D_0039C7E4) */
typedef struct T33R50 {
    struct T33R50 *next;    /* 0x00 */
    u16 f4;                 /* 0x04 part id */
    u8 pad06[2];
    f32 f8;                 /* 0x08 time */
    T33Prm *fC;             /* 0x0C */
    T33Vec f10;             /* 0x10 pos, rot, v, spin */
    T33Vec f20;
    T33Vec f30;
    T33Vec f40;
} T33R50;

/* the argument of func_003335A0 */
typedef struct { T33Prm *f0; u16 *f4; } T33A50;

/* records of the free lists D_0039C7E0 (0xE0) and D_0039C7DC (0xC0) */
typedef struct T33RE0 { u8 pad[0xDC]; struct T33RE0 *next; } T33RE0;
typedef struct T33RC0 { u8 pad[0xBC]; struct T33RC0 *next; } T33RC0;

/* a timed call (D_005EC810[0x20], 0x10; free list D_0039C7D8): fn(object) after lim */
typedef struct T33R10 {
    struct T33R10 *next;    /* 0x0 */
    f32 t;                  /* 0x4 */
    f32 lim;                /* 0x8 (copied from the argument: D_00399300 / D_00399308) */
    void (*fn)(O33 *o);     /* 0xC */
} T33R10;

/* tu_0024EDC0's free list D_0039C6B8 */
typedef struct T33R6B8 { struct T33R6B8 *next; int f4; } T33R6B8;

/* ---- data ---- */

extern T33R50 *D_0039C7E4;          /* .sbss */
extern T33RE0 *D_0039C7E0;          /* .sbss */
extern T33RC0 *D_0039C7DC;          /* .sbss */
extern T33R10 *D_0039C7D8;          /* .sbss */
extern T33R6B8 *D_0039C6B8;         /* .sbss (tu_0024EDC0) */
extern T33R50 D_005ED130[0x80];     /* .bss */
extern T33RE0 D_005ECDB0[4];        /* .bss */
extern T33RC0 D_005ECAB0[4];        /* .bss */
extern T33R10 D_005EC810[0x20];     /* .bss */
extern u8 D_00399000[];             /* .rodata class tables */
extern u8 D_00399020[];             /* .rodata class: a flying part (func_003335A0 ...) */
extern u8 D_00399040[];
extern u8 D_00399070[];
extern u8 D_003990B0[];
extern u8 D_003990F0[];
extern u8 D_00399160[];
extern u8 D_00399300[];             /* .rodata {0.2f, func_003376F0} */
extern u8 D_00399308[];             /* .rodata {0.5f, func_003379F0} */
extern u8 D_00399350[];

/* ---- functions of other units ---- */

void func_00301A30(void *pq, T33Mat *out);
void func_003013E0(T33Phys *c, f32 dt);
int func_00301530(T33Phys *c, T33Vec *n, f32 dt);
void func_00301510(T33Phys *c, f32 dt);

static inline f32 t33_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 t33_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* |x| as a volatile abs.s: the second operand's load stays after the first abs.s (0x334550) */
static inline f32 t33_fabs(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

typedef struct { T33Mat m; T33Vec f40; } T33Ent;        /* 0x50 */
typedef struct { T33Vec scale; T33Ent e[1]; } T33Tbl;   /* .data 0x36E650 */
extern T33Tbl D_0036E650;

/* the stage's random number (the LCG at SPR 0x15C) */
static inline u32 t33_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

extern T33Vec *func_002106B0(u16 id);   /* tu_002105B0.h has QVec *: this unit's own vector view */
u8 func_002081B0(u16 id, int k);   /* tu_002081B0 (asm); u16 here, int in types.h */
void func_0024F2C0(O33 *o, int i, u8 k);     /* tu_0024EDC0 (int k there; 0x332D30 needs u8 here - batch 147, local) */

/* a random float lo..hi (called by func_00335FE0 and func_003372D0 only) */
//@ func_00332310 0x332310
static f32 func_00332310(f32 lo, f32 hi) {
    return lo + (hi - lo) * (f32)t33_rand() / 65535.0f;
}

/* the parameter block of a spark (T33A50.f0 of class D_00398FE0; the blocks D_00399180 ..
   of func_00335FE0, 0x40 each) */
typedef struct {
    f32 f0;             /* 0x00 gravity */
    f32 f4;             /* 0x04 the spin's damping */
    f32 f8;             /* 0x08 the bounce */
    f32 fC;             /* 0x0C the friction */
    f32 f10;            /* 0x10 */
    f32 f14;            /* 0x14 life time; the speed of a spark */
    u8 pad18[8];
    f32 f20;            /* 0x20 */
    f32 f24;            /* 0x24 the spread across the hit */
    f32 f28;            /* 0x28 */
    f32 f2C;            /* 0x2C the drop of the speed */
    f32 f30;            /* 0x30 the spin */
    u8 pad34[0xC];
} T33SpkPrm;

/* a spark of class D_00398FE0 (D_005EFB30[0x80], 0x60; free list D_0039C7EC) */
typedef struct T33Spk {
    struct T33Spk *next;    /* 0x00 */
    u16 f4;                 /* 0x04 part id */
    u8 f6;                  /* 0x06 kind: 0 / 1 */
    u8 f7;                  /* 0x07 */
    T33SpkPrm *f8;          /* 0x08 */
    f32 fC;                 /* 0x0C time */
    f32 f10;                /* 0x10 */
    f32 f14;                /* 0x14 */
    f32 f18;                /* 0x18 */
    u8 pad1C[4];
    T33Vec f20;             /* 0x20 pos */
    T33Vec f30;             /* 0x30 rot */
    T33Vec f40;
    T33Vec f50;
} T33Spk;

/* func_001FAED0's hit record (StgTexture.c; types.h's SecHit is 0x30, the callbacks keep a
   0x40-byte one on the stack): two point pointers (from, to), the character, radius, height;
   the result: f18 the flags (bit 0x4000; the low byte = hit), f20 the point, f30 the normal */
typedef struct {
    void *f0;           /* 0x00 */
    void *f4;           /* 0x04 */
    void *f8;           /* 0x08 */
    f32 fC;             /* 0x0C */
    f32 f10;            /* 0x10 */
    u8 pad14[4];
    union { u32 w; u8 b; } f18;     /* 0x18 */
    u8 pad1C[4];
    f32 f20[4];         /* 0x20 */
    f32 f30[4];         /* 0x30 */
} T33Hit;
void func_001FAED0(T33Hit *s, int c);

/* the ground probe of func_001FA780 (SecretsScene.c's HitObj, ItemModel.c's ImGnd; 0x40) */
typedef struct {
    void *f0;           /* 0x00 the point */
    u8 f4;              /* 0x04 the ground kind */
    u8 pad5[0xB];
    f32 f10;            /* 0x10 */
    f32 f14;            /* 0x14 the ground height */
    u8 pad18[0x18];
    f32 f30[4];         /* 0x30 the ground normal */
} T33Gnd;
void func_001FA780(T33Gnd *g);                  /* SecretsScene.c */
void func_003003E0(int kind, T33Vec *pos, f32 e);   /* tu_00300360.c: the impact effect */

extern T33Spk *D_0039C7EC;          /* .sbss */
extern T33Spk D_005EFB30[0x80];     /* .bss */
extern T33Tm *D_0039C7E8;           /* .sbss */
extern T33Tm D_005EF930[0x20];      /* .bss */

//@ func_00332390 0x332390
void func_00332390(void) {
    int n;
    T33Spk *p;
    p = D_005EFB30;
    n = 0x80;
    D_0039C7EC = p;
    while (--n) {
        p->next = p + 1;
        p = p + 1;
    }
    p->next = NULL;
}

typedef enum { T33_NO, T33_YES } T33Bool;

//@ func_003323D0 0x3323d0
T33Spk *func_003323D0(T33Own *w, T33A50 *a) {
    T33Vec d;
    T33Spk *p = D_0039C7EC;
    if (p != NULL) {
        T33SpkPrm *m = (T33SpkPrm *)a->f0;
        u16 id = *a->f4;
        T33Vec *r = func_002106B0(id);
        if (r == NULL) {
            p = NULL;
        } else {
            T33Bool f;
            D_0039C7EC = p->next;
            p->f4 = id;
            p->f8 = m;
            p->fC = 0;
            vu0SubVector(&d, &r[1], r);
            p->f10 = m->f10 * d.x * d.y * d.z;
            if (!(d.y < d.z)) f = T33_NO; else f = T33_YES; p->f6 = f;
            p->f14 = t33_max(1.0f, 0.5f * d.y);
            p->f18 = t33_max(1.0f, 0.5f * t33_min(d.x, d.z));
            p->f7 = 0;
        }
    }
    return p;
}

//@ func_003324E0 0x3324E0
void func_003324E0(T33Own *w) {
    T33Spk *p = w->f10;
    p->next = D_0039C7EC;
    D_0039C7EC = p;
}

/* the angle wrap to -pi..pi as an expression (vu0.h's wrap_h is an inline): the compare's
   constant is built before the angle is loaded (0x332500's second wrap; the inline gives
   another register for the constant) */
#define T33_WRAP(a) ((3.1415927f < (a)) ? (a) - 6.2831855f : ((-3.1415927f >= (a)) ? 6.2831855f + (a) : (a)))

//@ func_00332500 0x332500
int func_00332500(T33Own *w, f32 dt) {
    f32 *pa[2];
    f32 *pb[2];
    T33Vec sv;
    T33Hit s;
    T33Gnd g;
    T33Vec q;
    T33Vec b;
    T33Vec a;
    T33Vec n;
    T33Spk *p = w->f10;
    T33SpkPrm *m = p->f8;
    int hit;
    f32 top;
    f32 h;
    f32 y0;
    p->fC += dt;
    if (!(p->fC < m->f14)) {
        return 1;
    }
    hit = 0;
    switch (p->f6) {
    case 0:
        pa[0] = &p->f30.x;
        pa[1] = &p->f30.y;
        break;
    case 1:
        pa[0] = &p->f30.z;
        pa[1] = &p->f30.y;
        break;
    }
    switch (p->f6) {
    case 0:
        pb[0] = &p->f50.x;
        pb[1] = &p->f50.y;
        break;
    case 1:
        pb[0] = &p->f50.z;
        pb[1] = &p->f50.y;
        break;
    }
    vu0CopyVector(&n, (void *)0x700000C0);
    y0 = p->f20.y;
    p->f40.y += m->f0 * dt;
    vu0ScaleVectorXYZ(&sv, &p->f40, dt);
    vu0AddVector(&b, &p->f20, &sv);
    vu0CopyVector(&a, &p->f20);
    a.y += p->f14;
    b.y += p->f14;
    {
        f32 sn;
        f32 cs;
        vu0Micro20(*pa[0], &sn, &cs);
        q.z = p->f14 * cs;
        q.x = p->f18 * sn;
    }
    {
        f32 dd = vu0DistanceXZ(&q, (void *)0x700000C0);
        s.f4 = &b;
        s.f0 = &a;
        s.f8 = NULL;
        s.fC = dd;
        s.f10 = 2.0f * p->f14;
    }
    func_001FAED0(&s, 0);
    if (p->f7 == 1 || !(s.f18.w & 0x4000)) {
        if (s.f18.b != 0) {
            hit = 1;
            vu0AddVector(&n, &n, s.f30);
            vu0CopyVector(&p->f20, s.f20);
        } else {
            vu0CopyVector(&p->f20, &b);
        }
        p->f20.y -= p->f14;
        p->f7 = 1;
    } else {
        vu0ScaleVectorXYZ(&p->f40, &p->f40, -1.0f);
        p->f7 = 1;
    }
    vu0ScaleVectorXYZ(&p->f50, &p->f50, 1.0f - m->f4 * dt);
    *pa[0] += 3.1415927f * (*pb[0] * dt) / 180.0f;
    *pa[1] += 3.1415927f * (*pb[1] * dt) / 180.0f;
    *pa[0] = T33_WRAP(*pa[0]);
    *pa[1] = T33_WRAP(*pa[1]);
    h = p->f14 * t33_fabs(vu0Micro10(*pa[0]));
    top = 10.0f + (p->f20.y + h);
    g.f0 = &p->f20;
    func_001FA780(&g);
    if (y0 < g.f14 && g.f14 <= top) {
        T33Vec v;
        f32 k = (top - y0) / dt;
        f32 e = p->f10 * (k * k);
        f32 c = 1.0f - p->fC / m->f14;
        vu0CopyVector(&v, &p->f20);
        v.y = g.f14;
        func_003003E0(g.f4, &v, e * c);
    }
    if (!(top < g.f10)) {
        hit = 1;
        vu0AddVector(&n, &n, g.f30);
        p->f20.y = g.f10 - h - 10.0f;
    }
    if (hit) {
        T33Vec u;
        T33Vec t;
        f32 d2 = vu0Distance2(&n, (void *)0x700000C0);
        f32 ip = vu0InnerProduct(&n, &p->f40);
        vu0ScaleVector(&u, &n, ip / d2);
        vu0SubVector(&t, &p->f40, &u);
        vu0ScaleVector(&u, &u, -m->f8);
        vu0ScaleVector(&t, &t, m->fC);
        vu0AddVector(&p->f40, &t, &u);
        *pb[0] *= 0.3f;
        *pb[1] *= 0.5f;
        if (0.0f < *pa[0]) {
            *pb[0] += 500.0f * (1.5707964f - *pa[0]);
        } else {
            *pb[0] -= 500.0f * (1.5707964f + *pa[0]);
        }
    }
    return 0;
}

//@ func_00332BF0 0x332BF0
void func_00332BF0(T33Own *w) {
    T33Mat m;
    T33Spk *p = w->f10;
    f32 t = 1.0f - p->fC / p->f8->f14;
    t = 0.8f * (t * t);
    if (t != 0.0f) {
        vu0Micro60(&m, (void *)0x70000000, p->f30.x);
        vu0Micro70(&m, &m, p->f30.y);
        vu0TransMatrix(&m, &m, &p->f20);
        func_002065B0((Obj70 *)w->f14, p->f4, &m, t);
    }
}

//@ func_00332CF0 0x332CF0
void func_00332CF0(void) {
    int n;
    T33Tm *p;
    p = D_005EF930;
    n = 0x20;
    D_0039C7E8 = p;
    while (--n) {
        p->next = p + 1;
        p = p + 1;
    }
    p->next = NULL;
}

//@ func_00332D30 0x332d30
T33Tm *func_00332D30(T33Own *w, int *a) {
    O33 *o = w->f14;
    T33Tm *p = D_0039C7E8;
    int i = *a;
    u8 k = func_0024F210(o, i);
    int n = k;
    if (k < 2) {
        n = (u8)(k + 1);
    }
    if (p == NULL) {
        func_0024F2C0(o, i, n);
    } else {
        D_0039C7E8 = p->next;
        p->f08 = i;
        p->f0C = k;
        p->f0D = n;
        func_0024F2C0(o, i, 3);
    }
    o->f68 = 2;
    return p;
}

//@ func_00332DE0 0x332de0
void func_00332DE0(T33Own *w) {
    T33Tm *p = w->f10;
    func_0024F2C0(w->f14, p->f08, *(volatile u8 *)&p->f0D);
    p->next = D_0039C7E8;
    D_0039C7E8 = p;
}

//@ func_00332E20 0x332e20
int func_00332E20(T33Own *w, f32 dt) {
    T33Tm *p = w->f10;
    T33Ent *e = &D_0036E650.e[(u8)(p->f0D - 1)];
    p->f04 += dt;
    return p->f04 >= e->f40.z;
}

//@ func_00332E70 0x332E70
static void func_00332E70(u16 *id, u8 k, T33Mat *out) {
    T33Vec t;
    T33Vec d;
    vu0UnitMatrix(out);
    if (k != 0) {
        T33Tbl *const tb = &D_0036E650;
        T33Ent *e;
        T33Vec *r;
        u8 i;
        i = k - 1;
        e = &tb->e[i];
        r = func_002106B0(*id);
        if (r == NULL) {
            vu0CopyVector(&t, (void *)0x700000C0);
        } else {
            T33Vec *q = &r[1];
            vu0SubVector(&d, q, r);
            vu0MulVector(&t, &d, &tb->scale);
        }
        vu0SubVector(&out->r[3], &out->r[3], &t);
        vu0TransMatrix(out, &e->m, &t);
    }
}

/* the task record of class D_00399000 (f18 = the record entry: u16 id, then vectors) */
typedef struct { u16 f0; } T33Y;
typedef struct T33O { u8 pad[0x10]; T33Tm *f10; T33Mat *f14; T33Y *f18; f32 f1C; } T33O;

//@ func_00332F90 0x332f90
static void func_00332F90(T33O *o, T33Mat *out) {
    T33Vec t;
    T33Mat m;
    T33Vec d;
    T33Y *y = o->f18;
    T33Tm *p = o->f10;
    T33Tbl *tb;
    T33Ent *e;
    T33Ent *cur;
    T33Mat *prev;
    T33Vec *r;
    f32 a;
    f32 k;
    u8 i;
    func_002106B0(y->f0);
    tb = &D_0036E650;
    i = p->f0D - 1;
    e = &tb->e[i];
    r = func_002106B0(y->f0);
    if (r == NULL) {
        vu0CopyVector(&t, (void *)0x700000C0);
    } else {
        T33Vec *s = &r[1];
        vu0SubVector(&d, s, r);
        vu0MulVector(&t, &d, &tb->scale);
    }
    vu0UnitMatrix(out);
    vu0SubVector(&out->r[3], &out->r[3], &t);
    if (p->f0C == 0) {
        prev = (T33Mat *)0x70000000;
    } else {
        prev = &tb->e[p->f0D - 2].m;
    }
    cur = &tb->e[p->f0D - 1];
    a = 6.2831855f * e->f40.x * p->f04;
    a = a - 6.2831855f * (f32)(int)(0.5f + a / 6.2831855f);
    a = t33_max(a, -3.1415927f);
    a = t33_min(a, 3.1415927f);
    if (p->f0C == p->f0D) {
        k = 1.0f + e->f40.y * vu0Micro00(a) * vu0Sqrt(p->f04 / e->f40.z);
    } else {
        k = (1.0f + e->f40.y * vu0Micro00(a)) * vu0Sqrt(p->f04 / e->f40.z);
    }
    vu0InterVector(&m.r[0], &cur->m.r[0], &prev->r[0], k);
    vu0InterVector(&m.r[1], &cur->m.r[1], &prev->r[1], k);
    vu0InterVector(&m.r[2], &cur->m.r[2], &prev->r[2], k);
    vu0InterVector(&m.r[3], &cur->m.r[3], &prev->r[3], k);
    vu0TransMatrix(out, &m, &t);
    vu0TransMatrix(out, out, (u8 *)y + 0x10);
}

//@ func_00333310 0x333310
void func_00333310(O33 *o, f32 dt) {
    T33Mat m;
    u16 id = o->f54;
    Rec2081F0 *q = func_002081F0(func_002081D0(id));
    u32 n = q->f4;
    u16 *e = q->e;
    u32 i;
    for (i = 0; i < n; i++, e = func_002082B0(e)) {
        u8 k = func_0024F210(o, i);
        if (k != 3) {
            func_00332E70(e, k, &m);
            vu0TransMatrix(&m, &m, (u8 *)e + 0x10);
            vu0MulMatrix(&m, o, &m);
            func_002065B0((Obj70 *)o, *e, &m, dt);
        }
    }
    if (!(o->f69 & 0x10)) {
        int b = o->f5A;
        if (b != 0xFF) {
            u16 c = ((u16 *)func_002081F0(id))[1];
            while (c > 0) {
                func_002F50B0(b, 2, dt);
                c--;
                b++;
            }
        }
    }
    func_00250D20(o, dt);
}

static void func_00332F90(T33O *, T33Mat *);
//@ func_003334C0 0x3334c0
void func_003334C0(T33O *o) {
    T33Mat m;
    T33Mat *a = o->f14;
    T33Y *y = o->f18;
    func_00332F90(o, &m);
    vu0MulMatrix(&m, a, &m);
    func_002065B0((Obj70 *)a, y->f0, &m, o->f1C);
}

//@ func_00333560 0x333560
void func_00333560(void) {
    int n;
    T33R50 *p;
    p = D_005ED130;
    n = 0x80;
    D_0039C7E4 = p;
    while (--n) {
        p->next = p + 1;
        p = p + 1;
    }
    p->next = NULL;
}

//@ func_003335A0 0x3335a0
T33R50 *func_003335A0(T33Own *w, T33A50 *a) {
    T33R50 *p = D_0039C7E4;
    if (p != NULL) {
        T33Prm *m = a->f0;
        u16 id = *a->f4;
        if (func_002106B0(id) == NULL) {
            p = NULL;
        } else {
            D_0039C7E4 = p->next;
            p->f4 = id;
            p->fC = m;
            p->f8 = 0;
        }
    }
    return p;
}

//@ func_00333620 0x333620
void func_00333620(T33Own *w) {
    T33R50 *p = w->f10;
    p->next = D_0039C7E4;
    D_0039C7E4 = p;
}

//@ func_00333640 0x333640
int func_00333640(T33Own *w, f32 dt) {
    T33Phys c;
    T33R50 *p = w->f10;
    T33Prm *m = p->fC;
    p->f8 += dt;
    if (!(p->f8 < m->f4)) {
        return 1;
    }
    c.pos = &p->f10;
    c.box = func_002106B0(p->f4);
    c.f118 = m->f8;
    c.fn = m->fC;
    c.f124 = 1.0f - p->f8 / m->f4;
    c.f120 = m->f0;
    c.f12C = 0;
    func_003013E0(&c, dt);
    func_00301530(&c, NULL, dt);
    func_00301510(&c, dt);
    return 0;
}

//@ func_00333720 0x333720
void func_00333720(T33Own *w) {
    T33Mat m;
    T33R50 *p = w->f10;
    f32 t = 1.0f - p->f8 / p->fC->f4;
    if (!(t <= 0.0f)) {
        func_00301A30(&p->f10, &m);
        func_002065B0((Obj70 *)w->f14, p->f4, &m, 0.8f * (t * t));
    }
}

typedef struct { T33Mat m; f32 f40; int f44; u8 pad48[8]; T33Mat m50; f32 f90; void *f94; } T33Cam;
extern T33Cam *D_0039C2C8;

//@ func_003337C0 0x3337c0
void func_003337C0(T33Own *w) {
    T33Mat t;
    T33Mat m;
    O33 *o;
    T33Cam *c = w->f10;
    u32 bits;
    Rec2081F0 *q;
    u32 n;
    u32 i;
    u16 *e;
    o = w->f14;
    bits = c->f44;
    q = func_002081F0(func_002081D0(o->f54));
    n = q->f4;
    for (i = 0, e = q->e; i < n; i++, e = func_002082B0(e)) {
        if (bits & (1 << i)) {
            func_00332E70(e, func_0024F210(o, i), &m);
            vu0TransMatrix(&t, &m, (u8 *)e + 0x10);
            vu0MulMatrix(&t, c, &t);
            func_002065B0((Obj70 *)o, *e, &t, c->f40);
        }
    }
}

//@ func_00333910 0x333910
void func_00333910(void) {
    int n;
    T33RE0 *p;
    p = D_005ECDB0;
    n = 4;
    D_0039C7E0 = p;
    while (--n) {
        p->next = p + 1;
        p = p + 1;
    }
    p->next = NULL;
}

/* the box record of an object (func_002081F0(o->f54)): two corners */
typedef struct { u8 pad[0x10]; T33Vec lo; T33Vec hi; } T33BoxP;
void func_00300980(T33Vec *d, T33Mat *m);
void func_00300B40(void *m, T33Vec *v, T33Vec *out);
void func_003004E0(T33Vec *d, T33Vec *a, T33Vec *b);
void func_00301760(T33Phys *c, T33Vec *r);
void func_0024F8B0(u16 id, T33Vec *pos);    /* tu_0024EDC0 (int id there; int here moves 0x3340F0 / 0x334DF0 - batch 147, local) */
void func_0024F9B0(u16 id, T33Vec *pos);    /* tu_0024EDC0 (int id there) */

/* the parameters of a T33Swing (its fD8): the parts' parameters and the time limit */
typedef struct { T33Prm *f0; f32 f4; } T33SwArg;

/* the data of class D_00399040 (func_00336DE0 starts it; update callback func_003340F0): a
   swinging part pulled to a target point (0xE0, free list D_0039C7E0; the next pointer at
   0xDC is T33RE0's) */
typedef struct {
    T33Mat m;           /* 0x00 the matrix (m.r[3] the position) */
    f32 f40;            /* 0x40 */
    u32 f44;            /* 0x44 parts still on (bit per entry) */
    u8 pad48[8];
    T33Vec f50;         /* 0x50 the pivot in the part */
    T33Vec f60;         /* 0x60 the pulled point in the part */
    T33Vec f70;
    T33Vec f80;         /* 0x80 the target of f60 */
    T33Vec f90;         /* 0x90 the body: pos, rot, v, spin (T33Phys.pos) */
    T33Vec fA0;
    T33Vec fB0;
    T33Vec fC0;
    f32 fD0;            /* 0xD0 time */
    T33Vec *fD4;        /* 0xD4 the hinge axis */
    T33SwArg *fD8;      /* 0xD8 */
} T33Swing;

/* the argument of class D_00399040 (func_00333950 reads f0 as a T33SwArg *, f14 / f18 as
   vectors: the hit's origin and the target point) */
typedef struct {
    void *f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    void *f14;
    int f18;
} T33A40;

f32 func_001FA700(void *p);                 /* (SecretsScene.c) the ground height under p */
f32 func_00301D80(T33Vec *h, T33Vec *p);    /* (tu_00300360) the distance of p to the box h */
void func_003006E0(T33Phys *c, T33Mat *m, T33Vec *rot);    /* (tu_00300360) */
void func_00301810(T33Phys *c, T33Vec *a, T33Vec *b);      /* (tu_00300360) an impulse */
void func_003008A0(T33Vec *d, T33Vec *v);
typedef void (*T33PhysFn)(T33Phys *c, T33Vec *a, T33Vec *b);

/* the start of class D_00399040 (a T33Swing from the free list D_0039C7E0): the body, its
   hinge axis and target, and for every entry of the object's record near enough to the target
   a flying part (class D_00399020) with an impulse; the others stay on (f44). k is declared at
   function scope and `a = {0}` in an inner block (k s1, id s0); func_00301D80 takes &r too
   (a1 kept from the ApplyMatrix before it) */
//@ func_00333950 0x333950
T33Swing *func_00333950(T33Own *w, T33A40 *g) {
    T33Mat u;
    T33Vec t;
    T33Vec d;
    T33Vec sv;
    T33Vec q;
    T33Vec tmp;
    T33Vec r;
    T33Vec dv;
    T33Vec s1;
    T33Vec s2;
    T33Vec n;                       /* the direction origin -> target */
    T33Phys c;
    T33Vec b[4];                    /* a part's body: pos, rot, v, spin */
    T33Mat m;
    T33Vec q2;
    T33Vec v;
    T33Swing *p = (T33Swing *)D_0039C7E0;
    T33Vec *pos;
    T33Vec *tgt;
    u16 k;
    if (p != NULL) {
        D_0039C7E0 = ((T33RE0 *)p)->next;
    }
    tgt = (T33Vec *)g->f18;
    pos = g->f14;
    if (p != NULL) {
        O33 *o = w->f14;
        u16 id = o->f54;
        k = func_002081D0(id);
        {
            T33A50 a = {0};
            T33BoxP *h0;
            Rec2081F0 *h;
            T33Vec *ax;
            T33Vec *ax2;
            f32 s;
            u16 *e;
            int cnt;
            u32 i;
            u32 mask;
            a.f0 = ((T33SwArg *)g->f0)->f0;
            h0 = func_002081F0(id);
            h = func_002081F0(k);
            s = o->f50;
            vu0SubVector(&d, &h0->hi, &h0->lo);
            ax = d.x >= d.z ? (T33Vec *)o : (T33Vec *)o + 2;
            ax2 = d.x >= d.z ? (T33Vec *)o + 2 : (T33Vec *)o;
            p->fD4 = ax;
            vu0InterVector(&p->f50, &h0->lo, &h0->hi, 0.5f);
            vu0ApplyMatrix(&t, o, &p->f50);
            vu0CopyVector(&p->f60, (void *)0x700000C0);
            p->f60.y = func_001FA700(&t) - t.y - g->fC;
            vu0ApplyMatrix(&p->f60, o, &p->f60);
            vu0AddVector(&p->f70, &p->f60, &p->f50);
            p->f60.w = 1.0f;
            vu0ApplyMatrix(&p->f80, o, &p->f70);
            vu0ScaleVector(&sv, (void *)0x70000010, s);
            func_003008A0(&q, &sv);
            vu0CopyVector(&p->f90, &t);
            vu0CopyVector(&p->fA0, &q);
            vu0CopyVector(&p->fB0, (void *)0x700000C0);
            vu0CopyVector(&p->fC0, (void *)0x700000C0);
            vu0SubVector(&dv, tgt, pos);
            vu0Normalize(&n, &dv);
            vu0InnerProduct(&n, tgt);
            vu0ScaleVectorXYZ(&s1, &n, g->f4);
            if (vu0InnerProduct(&n, ax2) >= 0.0f) {
                vu0ScaleVectorXYZ(&s2, ax2, g->f8);
            } else {
                vu0ScaleVectorXYZ(&s2, ax2, -g->f8);
            }
            c.pos = &p->f90;
            c.box = &h0->lo;
            c.f118 = a.f0->f8;
            c.fn = a.f0->fC;
            c.f124 = 0.0f;
            c.f120 = a.f0->f0;
            c.f12C = 0;
            func_003006E0(&c, &c.m40, c.pos + 1);
            vu0SubVector(&r, tgt, &p->f50);
            func_00301810(&c, (void *)0x700000C0, &s2);
            {
                f32 f;
                f = vu0InnerProduct(&p->fC0, ax);
                vu0ScaleVectorXYZ(&p->fC0, ax, f);
                f = vu0InnerProduct(&p->fB0, ax);
                vu0ScaleVectorXYZ(&tmp, ax, f);
                vu0SubVector(&p->fB0, &p->fB0, &tmp);
            }
            func_00301760(&c, &p->f60);
            mask = 0;
            for (i = 0, cnt = h->f4, e = h->e; i < cnt; i++, e = func_002082B0(e)) {
                T33Vec *bx = func_002106B0(*e);
                if (bx != NULL) {
                    u8 kk = func_0024F210(o, i);
                    vu0SubVector(&d, bx + 1, bx);
                    vu0ScaleVector(&d, &d, 0.5f);
                    func_00332E70(e, kk, &m);
                    func_00300980(&q2, &m);
                    vu0AddVector(&v, (u8 *)e + 0x10, &m.r[3]);
                    v.w = 1.0f;
                    vu0ApplyMatrix(&b[0], o, &v);
                    vu0SubVector(&r, tgt, &b[0]);
                    func_003004E0(&b[1], &q, &q2);
                    c.pos = b;
                    c.box = bx;
                    c.f12C = 0;
                    func_003006E0(&c, &c.m40, c.pos + 1);
                    vu0ApplyMatrix(&r, &c.m40, &r);
                    if (func_00301D80(&d, &r) < g->f10) {
                        T33R50 *rr;
                        a.f4 = e;
                        rr = (T33R50 *)func_0024EB20(o, (T24Class *)D_00399020, &a);
                        if (rr != NULL) {
                            vu0CopyVector(&b[2], (void *)0x700000C0);
                            vu0CopyVector(&b[3], (void *)0x700000C0);
                            ((T33PhysFn)c.fn[3])(&c, &n, &r);
                            func_00301810(&c, &r, &s1);
                            func_00118E30(&rr->f10, b, 0x40);
                        }
                    } else {
                        mask |= 1 << i;
                    }
                }
            }
            p->fD0 = 0.0f;
            p->f40 = 0.8f;
            p->f44 = mask;
            p->fD8 = g->f0;
            func_00301A30(&p->f90, (T33Mat *)p);
            vu0UnitMatrix(&u);
            vu0SubVector(&u.r[3], &u.r[3], &p->f50);
            u.r[3].w = 1.0f;
            vu0MulMatrix(p, p, &u);
        }
    }
    return p;
}

//@ func_003340D0 0x3340D0
void func_003340D0(T33Own *w) {
    T33RE0 *p = w->f10;
    p->next = D_0039C7E0;
    D_0039C7E0 = p;
}

/* func_00334DF0's sibling: after the time limit the parts fly off (class D_00399020) and 1 is
   returned; before it the body swings about its axis and is pulled half-way to f80. `o` read
   before `p` (s5 / s4), `a = {0}` declared after them (the clear loop after their loads), and
   c.f124 stored before c.f120 */
//@ func_003340F0 0x3340F0
int func_003340F0(T33Own *w, f32 dt) {
    T33Vec q;
    T33Vec v;
    T33Mat m2;
    T33Phys c;
    T33Mat m;
    T33Mat u;
    T33Vec tmp;
    T33Vec w2;
    T33Vec d;
    O33 *o = w->f14;
    T33Swing *p = w->f10;
    T33SwArg *g = p->fD8;
    u16 id = o->f54;
    T33A50 a = {0};
    a.f0 = g->f0;
    p->fD0 += dt;
    if (!(p->fD0 <= g->f4)) {
        u16 k;
        Rec2081F0 *h;
        u32 i;
        u16 *e;
        int n;
        u32 mask;
        k = func_002081D0(id);
        h = func_002081F0(k);
        for (i = 0, n = h->f4, mask = p->f44, e = h->e; i < n; i++, e = func_002082B0(e)) {
            if (mask & (1 << i)) {
                T33R50 *r;
                a.f4 = e;
                r = (T33R50 *)func_0024EB20(o, (T24Class *)D_00399020, &a);
                if (r != NULL) {
                    func_00332E70(e, func_0024F210(o, i), &m2);
                    func_00300980(&q, &m2);
                    vu0AddVector(&v, (u8 *)e + 0x10, &m2.r[3]);
                    v.w = 0.0f;
                    vu0ApplyMatrix(&v, p, &v);
                    func_00300B40(&p->f90, &v, &r->f30);
                    vu0CopyVector(&r->f40, (void *)0x700000C0);
                    vu0AddVector(&r->f10, &p->m.r[3], &v);
                    func_003004E0(&r->f20, &p->fA0, &q);
                }
            }
        }
        func_0024F8B0(k, &p->m.r[3]);
        func_0024F9B0(k, &p->m.r[3]);
        return 1;
    }
    {
        T33Vec *ax;
        f32 f;
        T33BoxP *h = func_002081F0(id);
        ax = p->fD4;
        c.pos = &p->f90;
        c.box = &h->lo;
        c.f118 = a.f0->f8;
        c.fn = a.f0->fC;
        c.f124 = 0.0f;
        c.f120 = a.f0->f0;
        c.f12C = 0;
        func_003013E0(&c, dt);
        func_00301510(&c, dt);
        func_00301A30(&p->f90, &m);
        vu0UnitMatrix(&u);
        vu0SubVector(&u.r[3], &u.r[3], &p->f50);
        u.r[3].w = 1.0f;
        vu0MulMatrix(p, &m, &u);
        f = vu0InnerProduct(&p->fC0, ax);
        vu0ScaleVector(&p->fC0, ax, f);
        f = vu0InnerProduct(&p->fB0, ax);
        vu0ScaleVector(&tmp, ax, f);
        vu0SubVector(&p->fB0, &p->fB0, &tmp);
        vu0ApplyMatrix(&w2, &m, &p->f60);
        vu0SubVector(&d, &p->f80, &w2);
        vu0ScaleVectorXYZ(&d, &d, 0.5f);
        vu0AddVector(&p->f90, &p->f90, &d);
        func_00301760(&c, &p->f60);
        return 0;
    }
}

//@ func_00334510 0x334510
void func_00334510(void) {
    int n;
    T33RC0 *p;
    p = D_005ECAB0;
    n = 4;
    D_0039C7DC = p;
    while (--n) {
        p->next = p + 1;
        p = p + 1;
    }
    p->next = NULL;
}

/* the data of class D_00399070 (a swinging part: a gate or door wing, 0xC0, free list
   D_0039C7DC); the free list's next pointer is at 0xBC (T33RC0) */
typedef struct {
    T33Mat m;           /* 0x00 the matrix (m.r[3] the position) */
    f32 f40;            /* 0x40 */
    u32 f44;            /* 0x44 parts still on (bit per entry) */
    u8 pad48[8];
    T33Vec f50;         /* 0x50 the pivot in the part */
    T33Vec f60;         /* 0x60 */
    T33Vec f70;         /* 0x70 the body: pos, rot, v, spin (T33Phys.pos) */
    T33Vec f80;
    T33Vec f90;
    T33Vec fA0;
    f32 fB0;            /* 0xB0 time */
    T33Vec *fB4;        /* 0xB4 the hinge axis */
} T33Gate;

/* the argument of class D_00399070 (func_00336DB0's int[2]): the target point, the hit's origin */
typedef struct { T33Vec *f0; T33Vec *f4; } T33A70;

extern T33A50 D_0039C2B0;           /* .sdata: the argument of the parts (prm, entry) */
extern void *const D_00399098;      /* .rodata: the material of the body */
extern void **const D_0039909C;     /* .rodata: the body's callbacks */
extern const f32 D_00399090;        /* .rodata: the gravity (D_00399090 .. 0x39909C: a T33Prm) */

/* |x| (volatile: the second operand's lwc1 stays after the first abs.s) */
/* the start of class D_00399070 (a T33Gate from the free list D_0039C7DC): the wing turns about
   the object's x or z axis, the one the hit's origin is less in line with (in the object's
   space, from the pivot); the entries in front of the hit plane and above the target fly off
   (class D_00399020), the others stay on (f44). func_00333950's sibling */
//@ func_00334550 0x334550
T33Gate *func_00334550(T33Own *w, T33A70 *g) {
    T33Mat inv;
    T33Mat u;
    T33Vec l;
    T33Vec wv;
    T33Vec d;
    T33Vec sv;
    T33Vec q;
    T33Vec tmp;
    T33Vec u2;
    T33Vec e;
    T33Vec t;
    T33Vec r;
    T33Vec dv;
    T33Vec s1;
    T33Vec s2;
    T33Vec n;
    T33Vec nx;
    T33Phys c;
    T33Vec v;
    T33Mat m;
    T33Vec q2;
    T33Gate *p = (T33Gate *)D_0039C7DC;
    T33Vec *pos;
    T33Vec *tgt;
    if (p != NULL) {
        D_0039C7DC = ((T33RC0 *)p)->next;
    }
    tgt = g->f0;
    pos = g->f4;
    if (p != NULL) {
        O33 *o = w->f14;
        u16 id = o->f54;
        u16 k = func_002081D0(id);
        T33A50 a = D_0039C2B0;
        T33BoxP *h0;
        Rec2081F0 *h;
        T33Vec *ax;
        f32 s;
        f32 dist;
        u16 *ee;
        int cnt;
        u32 i;
        u32 mask;
        h0 = func_002081F0(id);
        h = func_002081F0(k);
        s = o->f50;
        vu0InterVector(&p->f50, &h0->lo, &h0->hi, 0.5f);
        vu0SubVector(&d, &h0->hi, &h0->lo);
        vu0InversMatrix(&inv, o);
        vu0SubVector(&inv.r[3], &inv.r[3], &p->f50);
        inv.r[3].w = 1.0f;
        vu0ApplyMatrix(&l, &inv, pos);
        vu0CopyVector(&e, (void *)0x70000030);
        e.y = p->f50.y;
        if (!(t33_fabs(l.x) < t33_fabs(l.z))) {
            e.z = p->f50.z;
            ax = (T33Vec *)o + 2;
            if (!(l.x <= 0.0f)) {
                e.x = h0->lo.x;
                vu0CopyVector(&nx, o);
            } else {
                e.x = h0->hi.x;
                vu0ScaleVector(&nx, o, -1.0f);
            }
        } else {
            e.x = p->f50.x;
            ax = (T33Vec *)o;
            if (!(l.z <= 0.0f)) {
                e.z = h0->lo.z;
                vu0CopyVector(&nx, (T33Vec *)o + 2);
            } else {
                e.z = h0->hi.z;
                vu0ScaleVector(&nx, (T33Vec *)o + 2, -1.0f);
            }
        }
        p->fB4 = ax;
        vu0ApplyMatrix(&t, o, &e);
        e.y += func_001FA700(&t) - t.y;
        vu0SubVector(&p->f60, &e, &p->f50);
        vu0ApplyMatrix(&wv, o, &p->f50);
        dist = vu0InnerProduct(&nx, &wv);
        vu0ScaleVector(&sv, (void *)0x70000010, s);
        func_003008A0(&q, &sv);
        vu0CopyVector(&p->f70, &wv);
        vu0CopyVector(&p->f80, &q);
        vu0CopyVector(&p->f90, (void *)0x700000C0);
        vu0CopyVector(&p->fA0, (void *)0x700000C0);
        vu0SubVector(&dv, tgt, pos);
        dv.y = 0.0f;
        vu0Normalize(&n, &dv);
        vu0ScaleVectorXYZ(&s1, &n, 25000.0f);
        vu0ScaleVectorXYZ(&s2, &nx, 0.0f);
        c.pos = &p->f70;
        c.box = &h0->lo;
        c.f118 = D_00399098;
        c.fn = D_0039909C;
        c.f124 = 0.0f;
        c.f120 = D_00399090;
        c.f12C = 0;
        func_003006E0(&c, &c.m40, c.pos + 1);
        vu0SubVector(&r, tgt, &p->f50);
        func_00301810(&c, (void *)0x700000C0, &s2);
        {
            f32 f;
            f = vu0InnerProduct(&p->fA0, ax);
            vu0ScaleVectorXYZ(&p->fA0, ax, f);
            f = vu0InnerProduct(&p->f90, ax);
            vu0ScaleVectorXYZ(&tmp, ax, f);
            vu0SubVector(&p->f90, &p->f90, &tmp);
        }
        vu0ApplyMatrix(&u2, &c, &p->f60);
        func_00301760(&c, &u2);
        mask = 0;
        for (i = 0, cnt = h->f4, ee = h->e; i < cnt; i++, ee = func_002082B0(ee)) {
            T33Vec *bx = func_002106B0(*ee);
            if (bx != NULL) {
                f32 hgt = bx[1].y - bx[0].y;
                func_00332E70(ee, func_0024F210(o, i), &m);
                vu0AddVector(&v, (u8 *)ee + 0x10, &m.r[3]);
                v.w = 1.0f;
                vu0ApplyMatrix(&v, o, &v);
                if (vu0InnerProduct(&nx, &v) >= dist - 100.0f && v.y + 0.5f * hgt >= tgt->y) {
                    T33R50 *rr;
                    a.f4 = ee;
                    rr = (T33R50 *)func_0024EB20(o, (T24Class *)D_00399020, &a);
                    if (rr != NULL) {
                        func_00300980(&q2, &m);
                        vu0CopyVector(&rr->f10, &v);
                        func_003004E0(&rr->f20, &q, &q2);
                        vu0CopyVector(&rr->f30, (void *)0x700000C0);
                        vu0CopyVector(&rr->f40, (void *)0x700000C0);
                        c.pos = &rr->f10;
                        c.box = bx;
                        c.f12C = 0;
                        func_003006E0(&c, &c.m40, c.pos + 1);
                        vu0SubVector(&r, tgt, &rr->f10);
                        ((T33PhysFn)c.fn[3])(&c, &n, &r);
                        func_00301810(&c, &r, &s1);
                    }
                } else {
                    mask |= 1 << i;
                }
            }
        }
        p->fB0 = 0.0f;
        p->f40 = 0.8f;
        p->f44 = mask;
        func_00301A30(&p->f70, (T33Mat *)p);
        vu0UnitMatrix(&u);
        vu0SubVector(&u.r[3], &u.r[3], &p->f50);
        u.r[3].w = 1.0f;
        vu0MulMatrix(p, p, &u);
    }
    return p;
}

//@ func_00334DD0 0x334DD0
void func_00334DD0(T33Own *w) {
    T33RC0 *p = w->f10;
    p->next = D_0039C7DC;
    D_0039C7DC = p;
}

extern T33A50 D_0039C2B8;           /* .sdata: the argument of the parts (prm, entry) */
extern u8 D_00399060[];             /* .rodata: the material of the body */
extern void *D_00398FD0[];          /* .rodata: the body's callbacks */
extern const f32 D_00399090;        /* .rodata: the gravity */

//@ func_00334DF0 0x334DF0
int func_00334DF0(T33Own *w, f32 dt) {
    T33A50 a;
    T33Vec q;
    T33Vec v;
    T33Mat m2;
    T33Phys c;
    T33Vec tmp;
    T33Vec w2;
    T33Mat m;
    T33Mat u;
    O33 *o = w->f14;
    T33Gate *p = w->f10;
    u16 id = o->f54;
    p->fB0 += dt;
    if (!(p->fB0 <= 0.95f)) {
        u16 k;
        Rec2081F0 *h;
        u32 i;
        u16 *e;
        int n;
        u32 mask;
        a = D_0039C2B8;
        k = func_002081D0(id);
        h = func_002081F0(k);
        for (i = 0, n = h->f4, mask = p->f44, e = h->e; i < n; i++, e = func_002082B0(e)) {
            if (mask & (1 << i)) {
                T33R50 *r;
                a.f4 = e;
                r = (T33R50 *)func_0024EB20(o, (T24Class *)D_00399020, &a);
                if (r != NULL) {
                    func_00332E70(e, func_0024F210(o, i), &m2);
                    func_00300980(&q, &m2);
                    vu0AddVector(&v, (u8 *)e + 0x10, &m2.r[3]);
                    v.w = 0.0f;
                    vu0ApplyMatrix(&v, p, &v);
                    func_00300B40(&p->f70, &v, &r->f30);
                    vu0CopyVector(&r->f40, (void *)0x700000C0);
                    vu0AddVector(&r->f10, &p->m.r[3], &v);
                    func_003004E0(&r->f20, &p->f80, &q);
                }
            }
        }
        func_0024F8B0(k, &p->m.r[3]);
        func_0024F9B0(k, &p->m.r[3]);
        return 1;
    }
    {
        T33Vec *ax;
        f32 f;
        T33BoxP *h = func_002081F0(id);
        ax = p->fB4;
        c.pos = &p->f70;
        c.box = &h->lo;
        c.f118 = D_00399060;
        c.fn = D_00398FD0;
        c.f120 = D_00399090;
        c.f124 = 0.0f;
        c.f12C = 0;
        func_003013E0(&c, dt);
        func_00301510(&c, dt);
        func_00301A30(&p->f70, &m);
        vu0UnitMatrix(&u);
        vu0SubVector(&u.r[3], &u.r[3], &p->f50);
        u.r[3].w = 1.0f;
        vu0MulMatrix(p, &m, &u);
        f = vu0InnerProduct(&p->fA0, ax);
        vu0ScaleVector(&p->fA0, ax, f);
        f = vu0InnerProduct(&p->f90, ax);
        vu0ScaleVector(&tmp, ax, f);
        vu0SubVector(&p->f90, &p->f90, &tmp);
        vu0ApplyMatrix(&w2, &m, &p->f60);
        func_00301760(&c, &w2);
        return 0;
    }
}

//@ func_003351A0 0x3351A0
T33R6B8 *func_003351A0(T33Own *w) {
    T33R6B8 *p = D_0039C6B8;
    if (p != NULL) {
        D_0039C6B8 = p->next;
        p->f4 = 0;
    }
    if (p == NULL) {
        return NULL;
    }
    w->f14->f69 &= ~7;
    w->f14->f68 = 1;
    return p;
}

//@ func_003351F0 0x3351F0
void func_003351F0(T33Own *w) {
    T33R6B8 *p;
    w->f14->f69 |= 7;
    p = w->f10;
    p->next = D_0039C6B8;
    D_0039C6B8 = p;
}

/* func_00335220: q needs a copy use (`r = q;` read after the calls) to stay a declared local
   and get s0 / s2 right (batch 286, the colouring capture; applied batch 261) */
void func_003355B0(O33 *o, int k);
//@ func_00335220 0x335220
int func_00335220(T33Own *w, f32 dt) {
    T33Vec v;
    T33Tm *p = w->f10;
    int a;
    f32 t;
    t = *(volatile f32 *)&p->f04 + dt;
    a = 4.0f * p->f04;
    p->f04 = t;
    if (a != (int)(4.0f * t)) {
        func_002EACD0(0x70A, 0, (u8 *)w->f14 + 0x40);
    }
    if (!(t < 2.3f)) {
        u8 *q;
        O33 *o;
        u16 k;
        u8 *r;
        u16 id;
        o = w->f14;
        id = o->f54;
        k = func_002081D0(id);
        q = func_002081F0(id);
        o->f69 |= 7;
        func_003355B0(o, 0x7D);
        r = q;
        vu0InterVector(&v, r + 0x20, r + 0x10, 0.5f);
        vu0ApplyMatrix(&v, o, &v);
        func_0024F9B0(k, &v);
        return 1;
    }
    return 0;
}

//@ func_00335370 0x335370
void func_00335370(T33Own *w) {
    T33Tm *p = w->f10;
    O33 *o = w->f14;
    f32 t = p->f04;
    if (1.0f <= t && t < 2.0f) {
        T33Mat save;
        T33Vec ax;
        T33Vec d;
        u8 *cam = D_0039C4C0;
        u8 *pos = (u8 *)o + 0x40;
        f32 a = 81.68141f * (t - 1.0f);
        f32 r;
        a = a - 6.2831855f * (f32)(int)(0.5f + a / 6.2831855f);
        a = t33_max(a, -3.1415927f);
        a = t33_min(a, 3.1415927f);
        vu0SubVector(&d, cam + 0x1C0, pos);
        vu0Normalize(&d, &d);
        vu0OuterProduct(&ax, (void *)0x70000010, &d);
        r = vu0Micro00(a);
        vu0ScaleVector(&ax, &ax, 2.0f * r);
        vu0CopyMatrix(&save, o);
        vu0TransMatrix(o, o, &ax);
        func_002084D0(o, 1.0f);
        vu0CopyMatrix(o, &save);
    } else {
        func_002084D0(o, 1.0f);
    }
}

//@ func_00335570 0x335570
void func_00335570(T33Own *w) {
    w->f14->f69 |= 7;
}

//@ func_00335590 0x335590
void func_00335590(T33Own *w) {
    w->f14->f69 &= ~7;
}

/* func_003355B0 (tu_00332E20, 0x280) - MATCH, batch 288 (study): the parked file's best version with |len| computed by the fabs asm as a statement (macro T33_FABS) into a declared local ab, and the test as an inline on ab (t33_w): a declared local is numbered before the inline expansions, so |len| (fabs_bits' r, numbered at its nested expansion inside t33_z, after vu0Distance's r) moves ahead of len (tools/regwhatif.py: number r36 first, or r34 after r36). Every declaration place of ab matches; the plain test !(0.0001f <= ab) is not materialised ([flow]); fabs_bits / vu0Distance in wrapper inlines become calls. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00332E20.c --variants staging/fixes/tu_00332E20__func_003355B0.c */
/* func_003355B0 (0x3355B0, 0x280, tu_00332E20) - PARKED, batch 142. 96.9% (5 bad, 160 / 160).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00332E20.c --variants nonmatching/tu_00332E20/func_003355B0.c
 * Spawns the object's flying parts (class D_00399020 = func_003335A0 ...): an effect at the
 * object (func_001776A0 / func_001B3410 with the 0x48-byte record k of D_0039C4F0 + 0x10), then
 * per entry of the object record a part task whose velocity points away from o + 0x40
 * (1800 / distance, or zero when the distance is under 0.0001).
 * Exact: the whole code but two FPRs. Left: the distance (vu0Distance's result) comes out in
 * f1 and its |x| (fabs_bits) in f0; the original has len in f0, |len| in f1 (mtc1 t1 / mfc1 t2 /
 * mtc1 t2 / c.le.s / div.s). Tried without a change (8 runs): the test as an inline returning
 * !(0.0001f <= fabs_bits(x)) (the original materialises it: c.le.s; li 1 / 0; xori; beqz), as
 * an int local, a separate f32 for |len| declared first, len as a reuse of an earlier float
 * variable (o->f50), the test inline with the copy / scale inside (71.9%); the pragma sweep
 * (58 forms) moved nothing. What matched on the way: `u16 id` (no andi; func_002081D0 takes a u16, see 0x334DF0), the
 * record pointer built as base + 0x10 then `fp += k`, `1800.0f`, declaration order v, q, d
 * (stack 0x90 / 0x80 / 0x70), the for increment `e = func_002082B0(e), n--`. */
#include "MotionManager.h"
extern T33A50 D_0039C2C0;
extern u8 D_00399020[];
void func_003008A0(T33Vec *d, T33Vec *v);
void func_001B3410(Eff *e, void *a, void *b, void *c, void *o);
typedef struct { u8 pad[0x48]; } T33Fx48;
static inline int t33_w(f32 a) {
    return !(0.0001f <= a);
}
#define T33_FABS(r, x) __asm__ __volatile__(VU0_NR \
        "mfc1 $t2, %1\n" \
        "lui $t1, 0x7FFF\n" \
        "ori $t1, $t1, 0xFFFF\n" \
        "and $t2, $t2, $t1\n" \
        "mtc1 $t2, %0\n" \
        VU0_RE : "=f"(r) : "f"(x) : "t1", "t2")

//@ func_003355B0 0x3355b0
void func_003355B0(O33 *o, int k) {
    T33Vec v;
    T33Vec q;
    T33Vec d;
    T33A50 a = D_0039C2C0;
    u16 id = o->f54;
    Rec2081F0 *h;
    u8 *pos;
    T33Fx48 *fp;
    Eff *fx;
    u16 *e;
    int n;
    f32 len;
    func_002081F0(id);
    h = func_002081F0(func_002081D0(id));
    pos = (u8 *)o + 0x40;
    fp = (T33Fx48 *)((u8 *)D_0039C4F0 + 0x10); fp += k;
    fx = func_001776A0();
    vu0ScaleVector(&v, (void *)0x70000010, o->f50);
    func_003008A0(&q, &v);
    if (fx != NULL) {
        func_001B3410(fx, fp, pos, (void *)0x70000020, NULL);
    }
    n = h->f4;
    for (e = h->e; n != 0; e = func_002082B0(e), n--) {
        T33R50 *r;
        a.f4 = e;
        r = (T33R50 *)func_0024EB20(o, (T24Class *)D_00399020, &a);
        if (r != NULL) {
            vu0ApplyMatrix(&r->f10, o, (u8 *)e + 0x10);
            vu0SubVector(&d, &r->f10, pos);
            {
                f32 ab;
                f32 len = vu0Distance(&d, (void *)0x700000C0);
                T33_FABS(ab, len);
                if (t33_w(ab)) {
                    vu0CopyVector(&r->f30, (void *)0x700000C0);
                } else {
                    vu0ScaleVector(&r->f30, &d, 1800.0f / len);
                }
            }
            vu0CopyVector(&r->f20, &q);
            vu0CopyVector(&r->f40, (void *)0x700000C0);
        }
    }
}

/* func_00335830 (tu_00332E20, 0x80) - MATCH, batch 288 Part C (study): the parked best (a standalone file) with the vcallms 0x30 block written as an asm statement into a declared local, T33_M30(t, u, s); return t; instead of return vu0Micro30(u, s); (the same instructions as the inline). tools/regwhatif.py: u (coalesced with vu0Micro30's parameter a, r39) must be numbered before vu0Sqrt's values r36 / r37 - with the second inline gone, u keeps its declared number. Every declaration order of u / s / t matches; vu0Sqrt as a statement macro too (with or without the Micro30 macro) gives no change; vu0Micro30(u, vu0Sqrt(...)) makes vu0Sqrt a call. D_00399150 is declared again here because the unit's extern stands below this function. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00332E20.c --variants staging/fixes/tu_00332E20__func_00335830.c */
extern f32 D_00399150[];
#ifndef T33_M30
#define T33_M30(r, a, b) __asm__ __volatile__(VU0_NR \
        "mfc1 $9, %1\n" \
        "qmtc2.ni $9, $vf1\n" \
        "mfc1 $9, %2\n" \
        "qmtc2.ni $9, $vf2\n" \
        "vcallms 0x30\n" \
        "qmfc2.i $9, $vf1\n" \
        "mtc1 $9, %0\n" \
        VU0_RE : "=f"(r) : "f"(a), "f"(b) : "$9")
#endif

//@ func_00335830 0x335830
f32 func_00335830(f32 x) {
    f32 u;
    f32 s;
    f32 t;
    u = x * (D_00399150[0] + 0.5f * D_00399150[1] * x);
    s = vu0Sqrt(1.0f - u * u);
    T33_M30(t, u, s);
    return t;
}

extern f32 D_00399150[];
/* static: its only caller func_00335A50 keeps a1 / v1 across the call (batch 143) */
//@ func_003358B0 0x3358b0
static f32 func_003358B0(f32 x) {
    f32 t = D_00399150[0] + D_00399150[1] * x;
    f32 s = vu0Sqrt(1.0f - t * t);
    return vu0Micro30(t, s);
}

//@ func_00335920 0x335920
T33Cam *func_00335920(T33Own *w) {
    T33Cam *p = D_0039C2C8;
    if (p) {
        D_0039C2C8 = NULL;
    }
    if (p) {
        O33 *o = w->f14;
        u8 *q = (u8 *)func_002081F0(func_002081D0(o->f54)) + 0x30;
        p->f94 = q;
        {
            u8 *v = q + 0x10;
            vu0TransMatrix(&p->m50, (void *)0x70000000, v);
        }
        vu0MulMatrix(&p->m50, o, &p->m50);
        vu0CopyMatrix(p, o);
        p->f90 = -D_00399150[3];
        p->f44 = -2;
        p->f40 = 1.0f;
    }
    return p;
}

//@ func_00335A40 0x335A40
void func_00335A40(T33Own *w) {
    D_0039C2C8 = w->f10;
}

extern T33Vec D_00399130;           /* .rodata: the hinge point of the swinging part */
extern T33Vec D_00399140;           /* .rodata: its axis */
extern T33A50 D_0039C2D0;           /* .sdata: the argument of the parts (prm, entry) */
f32 func_00335830(f32 t);           /* the swing angle at time t (parked, asm) */
void func_003008A0(T33Vec *d, T33Vec *v);
void func_00300590(T33Mat *m, T33Vec *v);

/* the update callback of class D_003990F0 (T33Cam): the part swings about D_00399130 /
   D_00399140 by func_00335830's angle; from time D_00399150[2] on its parts fly off (class
   D_00399020) and 1 is returned. func_003358B0 must be static: the original keeps r (a1) and
   &r->f30 (v1) across its `jal` (62.9% with it global). The two early `return 0`s are nested
   ifs (`bc1t` to the returns at the end) */
//@ func_00335A50 0x335A50
int func_00335A50(T33Own *w, f32 dt) {
    T33A50 a;
    T33Vec b;
    T33Vec av;
    T33Vec c;
    T33Mat m;
    T33Vec t;
    T33Vec d;
    T33Vec g;
    T33Vec k;
    T33Cam *p = w->f10;
    O33 *o = w->f14;
    p->f90 += dt;
    if (!(p->f90 < 0.0f)) {
        vu0ScaleVectorXYZ(&av, &D_00399130, -1.0f);
        vu0TransMatrix(p, (void *)0x70000000, &av);
        vu0ScaleVector(&b, &D_00399140, func_00335830(p->f90));
        func_003008A0(&c, &b);
        func_00300590(&m, &c);
        vu0MulMatrix(p, &m, p);
        vu0TransMatrix(p, p, &D_00399130);
        vu0MulMatrix(p, o, p);
        vu0CopyMatrix(&p->m50, o);
        vu0CopyVector(&p->m50.r[3], (void *)0x70000030);
        vu0ApplyMatrix(&t, p, (u8 *)p->f94 + 0x10);
        vu0TransMatrix(&p->m50, &p->m50, &t);
        if (!(p->f90 < D_00399150[2])) {
            Rec2081F0 *h;
            u16 *e;
            int n;
            a = D_0039C2D0;
            h = func_002081F0(func_002081D0(o->f54));
            n = h->f4;
            e = h->e;
            vu0ScaleVector(&b, (void *)0x70000010, o->f50);
            func_003008A0(&d, &b);
            func_003004E0(&g, &d, &c);
            while (n--) {
                T33R50 *r;
                a.f4 = e;
                r = (T33R50 *)func_0024EB20(o, (T24Class *)D_00399020, &a);
                if (r != NULL) {
                    vu0ApplyMatrix(&r->f10, p, (u8 *)e + 0x10);
                    if (e == p->f94) {
                        vu0CopyVector(&r->f20, &d);
                    } else {
                        vu0CopyVector(&r->f20, &g);
                    }
                    vu0CopyVector(&k, (u8 *)e + 0x10);
                    k.w = 0.0f;
                    vu0ApplyMatrix(&k, p, &k);
                    vu0SubVector(&k, (u8 *)e + 0x10, &D_00399130);
                    vu0OuterProduct(&r->f30, &k, &D_00399140);
                    vu0ScaleVectorXYZ(&r->f30, &r->f30, func_003358B0(p->f90));
                    vu0CopyVector(&r->f40, (void *)0x700000C0);
                }
                e = func_002082B0(e);
            }
            return 1;
        }
        return 0;
    }
    return 0;
}

//@ func_00335E90 0x335e90
void func_00335E90(T33Own *w) {
    O33 *o = w->f14;
    T33Cam *c = w->f10;
    func_003337C0(w);
    func_002065B0((Obj70 *)o, *(u16 *)c->f94, &c->m50, c->f40);
}

//@ func_00335EE0 0x335EE0
void func_00335EE0(void) {
    int n;
    T33R10 *p;
    p = D_005EC810;
    n = 0x20;
    D_0039C7D8 = p;
    while (--n) {
        p->next = p + 1;
        p = p + 1;
    }
    p->next = NULL;
}

//@ func_00335F20 0x335F20
T33R10 *func_00335F20(T33Own *w, void *arg) {
    T33R10 *p = D_0039C7D8;
    if (p != NULL) {
        D_0039C7D8 = p->next;
        p->t = 0;
        func_00118E30(&p->lim, arg, 8);
    }
    return p;
}

//@ func_00335F70 0x335F70
void func_00335F70(T33Own *w) {
    T33R10 *p = w->f10;
    p->next = D_0039C7D8;
    D_0039C7D8 = p;
}

//@ func_00335F90 0x335F90
int func_00335F90(T33Own *w, f32 dt) {
    T33R10 *p = w->f10;
    p->t += dt;
    if (!(p->t < p->lim)) {
        p->fn(w->f14);
        return 1;
    }
    return 0;
}

extern u8 D_00398FE0[];             /* .rodata class: a spark (func_003323D0 ...) */

/* a random value -1..1 in 1/180 steps */
static inline f32 t33_sgn(void) {
    return 2.0f * ((f32)(t33_rand() % 361) / 360.0f) - 1.0f;
}

/* sparks from every entry of the object's record, thrown away from the hit point v across the
   object (block b: speed f14, spread f24, push f20 / f28, drop f2C, spin f30); the T33_START
   family below calls it. pp (the position row) is a local set once: as an expression in the
   loop MWCC recomputes it and fp is not used */
//@ func_00335FE0 0x335fe0
static void func_00335FE0(T33SpkPrm *b, O33 *o, void *v, u16 id) {
    T33A50 a = {(T33Prm *)b};
    f32 *p[2];
    T33Vec d;
    T33Vec u;
    T33Vec w;
    T33Vec nn;
    T33Vec c;
    T33Vec vv;
    T33Vec f;
    T33Vec ev;
    T33Vec dv;
    T33Vec cv;
    T33BoxP *h0;
    Rec2081F0 *h;
    u16 *e;
    T33Spk *r;
    u32 i;
    int n;
    int m;
    f32 s;
    u8 k;
    T33Vec *pp;
    k = func_002081B0(id, 7);
    m = k == 0 ? 40 : k - 1;
    h0 = func_002081F0(o->f54);
    h = func_002081F0(id);
    s = o->f50;
    pp = (T33Vec *)o + 3;
    vu0SubVector(&d, &h0->hi, &h0->lo);
    vu0InterVector(&c, &h0->hi, &h0->lo, 0.5f);
    vu0ApplyMatrix(&c, o, &c);
    vu0SubVector(&nn, &c, v);
    nn.y = 0.0f;
    vu0Normalize(&u, &nn);
    vu0OuterProduct(&w, (void *)0x70000010, &u);
    vu0Normalize(&w, &w);
    n = h->f4;
    e = h->e;
    for (i = 0; i < n; i++, e = func_002082B0(e)) {
        a.f4 = e;
        r = (T33Spk *)func_0024EB20(o, (T24Class *)D_00398FE0, &a);
        if (r != NULL) {
            f32 x;
            f32 ip1;
            f32 ip2;
            vu0ApplyMatrix(&r->f20, o, (u8 *)e + 0x10);
            vu0ScaleVector(&r->f30, (void *)0x70000010, s);
            vv.x = t33_sgn();
            vv.y = t33_sgn();
            vv.z = t33_sgn();
            vv.w = 0.0f;
            vu0ScaleVector(&r->f40, &vv, b->f14);
            r->f40.y -= b->f2C;
            vu0SubVector(&ev, &r->f20, pp);
            x = func_00332310(-b->f24, b->f24);
            vu0ScaleVector(&dv, &w, x);
            ip1 = vu0InnerProduct(&ev, &w);
            ip2 = vu0InnerProduct(&d, &w);
            vu0ScaleVector(&cv, &w, 2.0f * b->f20 * ip1 / t33_fabs(ip2));
            vu0AddVector(&f, &u, &dv);
            vu0AddVector(&f, &f, &cv);
            vu0Normalize(&f, &f);
            vu0ScaleVectorXYZ(&vv, &f, b->f28);
            vu0AddVector(&r->f40, &r->f40, &vv);
            r->f30.x = 0.0f;
            r->f30.y = s;
            r->f30.z = 0.0f;
            r->f30.w = 0.0f;
            vu0CopyVector(&vv, (void *)0x700000C0);
            switch (r->f6) {
            case 0:
                p[0] = &vv.x;
                p[1] = &vv.y;
                break;
            case 1:
                p[0] = &vv.z;
                p[1] = &vv.y;
                break;
            }
            *p[0] = t33_sgn();
            *p[1] = t33_sgn();
            vu0ScaleVector(&r->f50, &vv, b->f30);
            if (m < 40) {
                r->f10 = 0.0f;
            }
        }
    }
}

typedef T33SpkPrm Blk;
extern Blk D_00399180;
extern Blk D_003991C0;
extern Blk D_00399200;
extern Blk D_00399240;
extern Blk D_00399280;
extern Blk D_003992C0;

/* start a part task with the parameter block tb (b and d are not used) */
#define T33_START(name, tb) void name(O33 *o, int b, void *v, int d, u16 id) { func_00335FE0(&tb, o, v, id); }

//@ func_00336700 0x336700
T33_START(func_00336700, D_00399180)

//@ func_00336730 0x336730
T33_START(func_00336730, D_003991C0)

//@ func_00336760 0x336760
T33_START(func_00336760, D_00399200)

//@ func_00336790 0x336790
T33_START(func_00336790, D_00399240)

//@ func_003367C0 0x3367c0
T33_START(func_003367C0, D_00399280)

//@ func_003367F0 0x3367F0
T33_START(func_003367F0, D_003992C0)

//@ func_00336820 0x336820
void func_00336820(O33 *o, int b, void *v, int d, u16 id) {
    func_00336790(o, b, v, d, id);
    func_0024EB20(o, (T24Class *)D_00399160, D_00399300);
}

//@ func_00336860 0x336860
void func_00336860(O33 *o, int b, void *v, int d, u16 id) {
    func_00336760(o, b, v, d, id);
    func_0024EB20(o, (T24Class *)D_00399160, D_00399308);
}

extern T33A50 D_0039C2D8;           /* .sdata: the argument of class D_00398FE0 (prm, entry) */
extern f32 D_00399324[];            /* .rodata (an array: a plain f32 is read through gp) */
/* sparks from every entry of the object's record (count limit: func_002081B0(id, 7) - 1) */
//@ func_003368A0 0x3368a0
void func_003368A0(O33 *o) {
    T33A50 a = D_0039C2D8;
    f32 *p[2];                      /* the two axes to randomise (on the stack: 0xB0 / 0xB4) */
    T33Vec v;
    Rec2081F0 *h;
    u16 *e;
    T33Spk *r;
    u32 i;
    int n;
    int m;
    f32 s;
    u16 id = o->f54;
    u8 k = func_002081B0(id, 7);
    m = k == 0 ? 40 : k - 1;
    func_002081F0(id);
    h = func_002081F0(func_002081D0(id));
    n = h->f4;
    s = o->f50;
    e = h->e;
    for (i = 0; i < n; i++, e = func_002082B0(e)) {
        a.f4 = e;
        r = (T33Spk *)func_0024EB20(o, (T24Class *)D_00398FE0, &a);
        if (r != NULL) {
            vu0ApplyMatrix(&r->f20, o, (u8 *)e + 0x10);
            vu0ScaleVector(&r->f30, (void *)0x70000010, s);
            v.x = t33_sgn();
            v.y = t33_sgn();
            v.z = t33_sgn();
            v.w = 0.0f;
            vu0ScaleVector(&r->f40, &v, 4.0f * D_00399324[0]);
            r->f40.y -= 300.0f;
            r->f30.x = 0.0f;
            r->f30.y = s;
            r->f30.z = 0.0f;
            r->f30.w = 0.0f;
            vu0CopyVector(&v, (void *)0x700000C0);
            switch (r->f6) {
            case 0:
                p[0] = &v.x;
                p[1] = &v.y;
                break;
            case 1:
                p[0] = &v.z;
                p[1] = &v.y;
                break;
            }
            *p[0] = t33_sgn();
            *p[1] = t33_sgn();
            vu0ScaleVector(&r->f50, &v, 1800.0f);
            if (m < 40) {
                r->f10 = 0.0f;
            }
        }
    }
}

//@ func_00336D60 0x336d60
void func_00336D60(O33 *o) {
    u8 *f = &o->f69;
    *f &= ~1;
    if (!func_0024EB20(o, (T24Class *)D_003990B0, NULL)) {
        *f |= 1;
    }
}

//@ func_00336DB0 0x336DB0
void func_00336DB0(O33 *o, int a, int b) {
    int t[2];
    t[0] = a;
    t[1] = b;
    func_0024EB20(o, (T24Class *)D_00399070, t);
}

//@ func_00336DE0 0x336de0
void func_00336DE0(O33 *o, u8 *b, int c) {
    T33A40 a;
    a.f0 = D_00399350;
    a.f4 = 25000.0f;
    a.f8 = 10000000.0f;
    a.fC = 50.0f;
    a.f10 = 10000.0f;
    a.f14 = b == NULL ? (u8 *)0x700000C0 : b + 0x90;
    a.f18 = c;
    func_0024EB20(o, (T24Class *)D_00399040, &a);
}

//@ func_00336E60 0x336e60
void func_00336E60(O33 *o, u8 *b, int c) {
    u16 id = o->f54;
    if (func_002081B0(id, 10) == 0x66) {
        func_003355B0(o, 0x33);
        func_002504F0(o);
    } else {
        u16 k = func_002081D0(id);
        func_00336700(o, c, b == NULL ? (u8 *)0x700000C0 : b + 0x90, 0, k);
    }
}

//@ func_00336F10 0x336F10
void func_00336F10(O33 *o) {
    func_0024EB20(o, (T24Class *)D_003990F0, NULL);
}

extern T33A50 D_0039C2E0;   /* .sdata: the argument of the parts below (prm, entry) */
void func_003008A0(T33Vec *d, T33Vec *v);
void func_00300590(T33Mat *m, T33Vec *v);

//@ func_00336F40 0x336F40
void func_00336F40(O33 *o) {
    T33A50 a = D_0039C2E0;
    T33Vec v;
    T33Mat m;
    Rec2081F0 *h;
    u16 *e;
    T33R50 *r;
    u32 i;
    int n;
    f32 s;
    h = func_002081F0(func_002081D0(o->f54));
    n = h->f4;
    s = o->f50;
    e = h->e;
    for (i = 0; i < n; i++, e = func_002082B0(e)) {
        a.f4 = e;
        r = (T33R50 *)func_0024EB20(o, (T24Class *)D_00399020, &a);
        if (r != NULL) {
            vu0ApplyMatrix(&r->f10, o, (u8 *)e + 0x10);
            vu0ScaleVector(&v, (void *)0x70000010, s);
            func_003008A0(&r->f20, &v);
            func_00300590(&m, &r->f20);
            vu0ScaleVectorXYZ(&r->f30, (void *)0x70000020, 2000.0f + 1600.0f * (f32)t33_rand() / 65535.0f);
            if (!(i & 1)) {
                vu0ScaleVectorXYZ(&r->f30, &r->f30, -1.0f);
            }
            r->f30.y = -800.0f;
            vu0ApplyMatrix(&r->f30, &m, &r->f30);
            r->f40.x = 6.2831855f * (f32)t33_rand() / 65535.0f;
            r->f40.y = 6.2831855f * (f32)t33_rand() / 65535.0f;
            r->f40.z = 6.2831855f * (f32)t33_rand() / 65535.0f;
            r->f40.w = 0.0f;
        }
    }
}

/* func_003372D0 (tu_00332E20, 0x420) - MATCH, batch 288 Part C (study): the parked best with the first length test written as the fabs asm statement T33_FABS(ab, l) into a declared local ab and the test as an inline on ab (t33_s, the if / return 0 / return 1 form of t33_small); the second test stays t33_small(l). tools/regwhatif.py: the length web r34 after the fabs result r46 - the declared local is numbered before the nested inline expansion. Both tests in the new form match too; the !(0.0001f <= a) inline loses the branch layout ([flow]). T33_FABS is the same macro as in the func_003355B0 fix (guarded here). Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00332E20.c --variants staging/fixes/tu_00332E20__func_003372D0.c */
/* func_003372D0 (0x3372D0, 0x414, tu_00332E20) - PARKED, batches 143 / 145. 98.1% (5 bad, 261 / 261)
 * Batch 288 (regwhatif: renumber - the first length's FPR web r34 = t33_small's x after the fabs
 * result r46; 2 forms, 14 versions, nothing moved): a local for the fabs inside the inline, a
 * copy of x, the fabs as the inline's argument, a ternary / no inline, a fabs local with two
 * definitions (both tests).
 * with func_00332310 as the static C function above it in src/tu_00332E20.c (since batch 145,
 * when the unit was widened to start at 0x332310); with it extern it was 49.6%.
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00332E20.c --variants nonmatching/tu_00332E20/func_003372D0.c
 *
 * The parts of an object fly off from a character's hit (class D_00399020): per entry of the
 * object record a part task at the entry's point turned by c's bone 0 (vu0Micro70 by pi, then
 * c's matrix), a random direction scaled to 300 (or SPR 0x20 * 300 when it is near zero) and a
 * random spin of length 0..2pi.
 *
 * The original keeps r in a1 and the second length in f2 across `jal func_00332310` (a random
 * float lo..hi, static, the unit's first function) - batch 80's rule, solved by the boundary
 * change of batch 145 (docs/notes/batch143.md "Unit boundary").
 *
 * Exact: everything but the first length test's two FPRs: the original has the length in f1 and
 * its fabs_bits in f2 (mtc1 t1,f1 / mfc1 t2,f1 / mtc1 t2,f2 / c.le.s f0,f2 / div.s f0,f0,f1),
 * ours f2 / f1 (the second test matches: f2 / f1). The same class as the parked 0x3355B0. Tried
 * (4 runs + the pragma sweep, 58 forms, nothing moved): the test inline as if / return,
 * `return !(..)`, `<`, with a local for the fabs; the first length as its own variable declared
 * before / after `l`, as a later web of a variable that held pi or a random value, the block as
 * an inline. Matched on the way: declaration order m, q, a (stack 0x70 / 0x60 / 0xB8), the for
 * increment `e = func_002082B0(e), i++`, the test inline `if (0.0001f <= fabs_bits(x)) return 0;
 * return 1;` (the b / li 0 / li 1 layout).
 * Batch 145 (1 run, 72 forms, all 98.1% or worse): the first length as its own variable (block
 * or function scope, declared first / last), the fabs result as a declared local (before / after
 * the length) passed to an inline `if (0.0001f <= fa)`, the length re-used through `fa = l;
 * fa = fabs_bits(fa)`, the inline taking `f32 *` (96.6%) - the two FPRs never moved. */
extern T33A50 D_0039C2E8;   /* .sdata: the argument of the parts below (prm, entry) */
void *func_00169370(Chara *c, u8 k);                 /* tu_00167600 (asm): matrix of c's bone k */
static inline int t33_small(f32 x) {
    if (0.0001f <= fabs_bits(x)) {
        return 0;
    }
    return 1;
}
static inline int t33_s(f32 a) {
    if (0.0001f <= a) {
        return 0;
    }
    return 1;
}
#ifndef T33_FABS
#define T33_FABS(r, x) __asm__ __volatile__(VU0_NR \
        "mfc1 $t2, %1\n" \
        "lui $t1, 0x7FFF\n" \
        "ori $t1, $t1, 0xFFFF\n" \
        "and $t2, $t2, $t1\n" \
        "mtc1 $t2, %0\n" \
        VU0_RE : "=f"(r) : "f"(x) : "t1", "t2")
#endif

//@ func_003372D0 0x3372d0
void func_003372D0(O33 *o, Chara *c) {
    T33Mat m;
    T33Vec q;
    T33A50 a;
    Rec2081F0 *h;
    u32 i;
    int n;
    u16 *e;
    f32 l;
    f32 ab;
    a = D_0039C2E8;
    h = func_002081F0(func_002081D0(o->f54));
    n = h->f4;
    e = h->e;
    i = 0;
    vu0Micro70(&m, func_00169370(c, 0), 3.1415927f);
    vu0MulMatrix(&m, c, &m);
    func_00300980(&q, &m);
    for (; i < n; e = func_002082B0(e), i++) {
        T33R50 *r;
        a.f4 = e;
        r = (T33R50 *)func_0024EB20(o, (T24Class *)D_00399020, &a);
        if (r != NULL) {
            vu0ApplyMatrix(&r->f10, &m, (u8 *)e + 0x10);
            vu0CopyVector(&r->f20, &q);
            r->f30.x = func_00332310(-1.0f, 1.0f);
            r->f30.y = func_00332310(-1.0f, 1.0f);
            r->f30.z = func_00332310(-1.0f, 1.0f);
            r->f30.w = 0.0f;
            l = vu0Distance(&r->f30, (void *)0x700000C0);
            T33_FABS(ab, l);
            if (t33_s(ab)) {
                vu0ScaleVector(&r->f30, (void *)0x70000020, 300.0f);
            } else {
                vu0ScaleVector(&r->f30, &r->f30, 300.0f / l);
            }
            r->f40.x = func_00332310(-1.0f, 1.0f);
            r->f40.y = func_00332310(-1.0f, 1.0f);
            r->f40.z = func_00332310(-1.0f, 1.0f);
            r->f40.w = 0.0f;
            l = vu0Distance(&r->f40, (void *)0x700000C0);
            if (!t33_small(l)) {
                vu0ScaleVector(&r->f40, &r->f40, func_00332310(0.0f, 6.2831855f) / l);
            }
        }
    }
}


/* func_003376F0: NON-MATCHING (97.9%, o->f54 loaded into v0 and copied into a0 in the delay slot), best attempt in nonmatching/tu_00332E20/func_003376F0.c */
INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_003376F0);
void func_003376F0(O33 *o);

/* func_003379F0: NON-MATCHING (97.9%, the same first-argument copy as 0x3376F0), best attempt in nonmatching/tu_00332E20/func_003379F0.c */
INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_003379F0);
void func_003379F0(O33 *o);

//@ func_00337D00 0x337D00
void func_00337D00(O33 *o, int a, int b) {
    int t = b;
    func_0024EB50(o, (void *)a, (T24Class *)D_00399000, &t);
}
