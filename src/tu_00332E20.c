#include "common.h"
#include "types.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) T33Vec;
typedef struct { T33Vec r[4]; } T33Mat;

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00332E20);

typedef struct { T33Mat m; T33Vec pad; } T33Ent;        /* 0x50 */
typedef struct { T33Vec scale; T33Ent e[1]; } T33Tbl;   /* .data 0x36E650 */
extern T33Tbl D_0036E650;
extern T33Vec *func_002106B0(int id);
//@ func_00332E70 0x332E70
void func_00332E70(u16 *id, u8 k, T33Mat *out) {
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

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00332F90);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00333310);

typedef struct { u16 f0; } T33Y;
typedef struct T33O { u8 pad[0x14]; T33Mat *f14; T33Y *f18; f32 f1C; } T33O;
extern void func_00332F90(T33O *, T33Mat *);
extern void func_002065B0(T33Mat *, int, T33Mat *, f32);
//@ func_003334C0 0x3334c0
void func_003334C0(T33O *o) {
    T33Mat m;
    T33Mat *a = o->f14;
    T33Y *y = o->f18;
    func_00332F90(o, &m);
    vu0MulMatrix(&m, a, &m);
    func_002065B0(a, y->f0, &m, o->f1C);
}

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00333560);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_003335A0);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00333620);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00333640);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00333720);

typedef struct { T33Mat m; f32 f40; int f44; u8 pad48[8]; T33Mat m50; f32 f90; void *f94; } T33Cam;
/* object with a matrix at 0 (passed to vu0 matrix helpers) */
typedef struct { u8 pad[0x54]; u16 f54; u8 pad56[0x69 - 0x56]; u8 f69; } O33;
typedef struct { u8 pad[0x10]; T33Cam *f10; O33 *f14; } T33Own;
extern T33Cam *D_0039C2C8;
extern int func_002081D0(int id);
int func_0024F210(O33 *o, int i);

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
            func_002065B0((T33Mat *)o, *e, &t, c->f40);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00333910);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00333950);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_003340D0);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_003340F0);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00334510);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00334550);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00334DD0);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00334DF0);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_003351A0);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_003351F0);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00335220);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00335370);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00335570);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00335590);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_003355B0);

/* PARKED: nonmatching/tu_00332E20/func_00335830.c (80%, VU0 exact; FPR colouring) */
INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00335830);

extern f32 D_00399150[];
//@ func_003358B0 0x3358b0
f32 func_003358B0(f32 x) {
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

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00335A40);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00335A50);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00335E90);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00335EE0);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00335F20);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00335F70);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00335F90);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00335FE0);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00336700);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00336730);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00336760);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00336790);

typedef struct { int a[8]; } Blk;
extern Blk D_00399280;
extern void func_00335FE0(Blk *, int, int, int);
//@ func_003367C0 0x3367c0
void func_003367C0(int a, int b, int c, int d, int e) {
    func_00335FE0(&D_00399280, a, c, e);
}

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_003367F0);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00336820);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00336860);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_003368A0);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00336D60);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00336DB0);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00336DE0);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00336E60);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00336F10);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00336F40);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_003372D0);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_003376F0);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_003379F0);

INCLUDE_ASM("asm/nonmatchings/tu_00332E20", func_00337D00);
