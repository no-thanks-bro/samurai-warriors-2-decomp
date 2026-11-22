#include "common.h"
#include "types.h"
#include "vu0.h"

typedef QVec Vec;  /* include/types.h */
typedef struct { f32 m[4][4]; } __attribute__((aligned(16))) MmMat;

int func_0016ABA0(Chara *p, Chara *o, int k, int m);
void func_00169C30(Chara *p, Chara *o, int k, Vec *pos, s16 *out, int m);

inline int act_busy(Chara *p) {
    u32 f = p->m.f30->f18;
    if (f & 0x100000) {
        return 1;
    }
    if (f & 0x20) {
        return 1;
    }
    if (f & 0x40) {
        return 1;
    }
    if (f & 0x8000000) {
        return 1;
    }
    if (p->b19F_3) {
        return 1;
    }
    return 0;
}

//@ func_001713B0 0x1713b0
int func_001713B0(Chara *o, Chara *p, int k) {
    Vec v;
    s16 t;
    u8 a;
    if (act_busy(p)) {
        return 0;
    }
    a = p->f154;
    if (o->f154 != a) {
        return 0;
    }
    if (func_0016ABA0(p, o, k, -1)) {
        return 0;
    }
    if (o->b19C_5 && !p->b19C_5) {
        return 0;
    }
    vu0CopyVector(&v, &o->f90);
    func_00169C30(p, o, k, &v, &t, -1);
    p->b19F_3 = 1;
    vu0SubVector(&p->f80, &p->f90, &p->f40);
    return 1;
}

//@ func_00171540 0x171540
int func_00171540(Chara *o, Chara *p, int k) {
    Vec v;
    s16 t;
    u8 a;
    if (p->m.f30->f18 & 0x40) {
        return 0;
    }
    a = p->f154;
    if (o->f154 == a) {
        return 0;
    }
    if (func_0016ABA0(p, o, k, -1)) {
        return 0;
    }
    if (p->f118 == 0x3C) {
        p = p->m.fAC;
        if (!p) {
            return 0;
        }
    }
    vu0CopyVector(&v, &o->f90);
    func_00169C30(p, o, k, &v, &t, -1);
    p->b19F_3 = 1;
    vu0SubVector(&p->f80, &p->f90, &p->f40);
    return 1;
}

extern u8 D_00378680[];     /* .rodata table (StateDemo.c: StageTbl) */
void func_002DCFC0(Chara *p, Chara *q, int k, int m);

//@ func_00171650 0x171650
int func_00171650(Chara *o, Chara *p, int k) {
    Vec v;
    s16 t;
    Chara *q;
    u8 a;
    if (act_busy(p) || !(q = o->m.fAC)) {
        return 0;
    }
    a = p->f154;
    if (q->f154 == a) {
        return 0;
    }
    if (func_0016ABA0(p, q, k, o->f14E + 0x40)) {
        return 0;
    }
    if (p->f154 != o->f154) {
        int r = 0;
        u8 *b = D_00378680 + o->f180 * 2;
        u8 c = b[0x1D07];
        if (c < 3) {
            if (p->f1BA < 4) {
                r = 1;
            }
        } else if (c < 4) {
            if (p->f1BA < 2) {
                r = 1;
            }
        }
        if (r) {
            return 1;
        }
    }
    vu0CopyVector(&v, &o->f90);
    func_00169C30(p, q, k, &v, &t, o->f14E + 0x40);
    func_002DCFC0(p, q, k, o->f14E + 0x40);
    p->b19F_3 = 1;
    vu0SubVector(&p->f80, &p->f90, &p->f40);
    return 0;
}

//@ func_00171860 0x171860
f32 func_00171860(f32 a) {
    f32 s, c;
    vu0Micro20(a, &s, &c);
    s *= 45.0f;
    c *= 140.0f;
    return vu0Sqrt(c * c + s * s);
}

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_001718D0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00172790);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00172CD0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00172DD0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00173380);

/* |a| through the EE abs.s instruction (as tu_00151020.c / StgTexture.c fabsf_ee) */
inline float fabsf_ee(float a) {
    float r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(a));
    return r;
}

/* characters near a box: list filled by func_0017D2C0 (count after the array) */
typedef struct {
    Chara *e[160];
    u32 n;
} ChList;
extern u8 D_004C2120[];
void func_0017D2C0(void *grid, ChList *l, f32 *box);

//@ func_00173C10 0x173c10
Chara *func_00173C10(Chara *o, int side, f32 r, f32 h) {
    Vec d;
    ChList l;
    f32 box[4];
    u32 i;
    f32 rr = r * r;
    f32 e = h + o->f114->f80.z;
    box[0] = o->f40.x - e;
    box[1] = o->f40.x + e;
    box[2] = o->f40.z - e;
    box[3] = o->f40.z + e;
    l.n = 0;
    func_0017D2C0(D_004C2120, &l, box);
    for (i = 0; i < l.n; i++) {
        Chara *c = l.e[i];
        if (c->b198_1 && c->f11C && c != o && side == c->f155 &&
            fabsf_ee(o->f40.y - c->f40.y) <= h) {
            vu0SubVector(&d, &o->f40, &c->f40);
            if (!(rr <= vu0Distance2XZ(&d, (void *)0x700000C0))) {
                return c;
            }
        }
    }
    return NULL;
}

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00173DA0);

extern u8 D_004C02F0[];

//@ func_00173EB0 0x173eb0
int func_00173EB0(Vec *a, Vec *b, f32 w) {
    ChList l;
    f32 box[4];
    MmMat m;
    MmMat rot;
    Vec p;
    int n = 0;
    u32 i;
    f32 dx = 0.5f * (b->x - a->x);
    f32 dz = 0.5f * (b->z - a->z);
    f32 ang = vu0Micro30(dx, dz);
    f32 ra;
    f32 len;
    f32 cx, cz;
    ra = -1.0f * ang;
    len = vu0Sqrt(dx * dx + dz * dz);
    cx = dx + a->x;
    cz = dz + a->z;
    l.n = 0;
    box[0] = cx - len;
    box[1] = cx + len;
    box[2] = cz - len;
    box[3] = cz + len;
    func_0017D2C0(D_004C02F0, &l, box);
    vu0Micro70(&rot, (void *)0x70000000, ra);
    vu0UnitMatrix(&m);
    m.m[3][0] = -1.0f * a->x;
    m.m[3][2] = -1.0f * a->z;
    vu0MulMatrix(&m, &rot, &m);
    for (i = 0; i < l.n; i++) {
        Chara *c = l.e[i];
        if (c->b198_1) {
            vu0ApplyMatrix(&p, &m, &c->f40);
            p.x /= p.w;
            if (p.x > -w && w > p.x && p.z >= -50.0f && 2.0f * len > p.z) {
                n++;
            }
        }
    }
    return n;
}

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00174150);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00174ED0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_001769A0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_001776A0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00177750);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00177990);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00177A20);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00177C30);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00177CB0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00178240);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00178440);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00178AA0);

/* ---- s07: 0x178ca0, non-leaf wrapper */
extern void func_00178CC0(int);
//@ func_00178CA0 0x178ca0
void func_00178CA0(void) {
    func_00178CC0(0);
}

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00178CC0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_001798F0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_001799A0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00179AD0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00179BE0);

//@ func_00179C60 0x179C60
static void func_00179C60(MmMat *m, f32 a, f32 b, f32 c, f32 d, f32 e) {
    vu0UnitMatrix(m);
    m->m[0][0] = c / a;
    m->m[1][1] = c / b;
    m->m[2][2] = (e + d) / (e - d);
    m->m[3][2] = (-2.0f * (e * d)) / (e - d);
    m->m[2][3] = 1.0f;
    m->m[3][3] = 0.0f;
}

//@ func_00179CE0 0x179CE0
static void func_00179CE0(MmMat *m, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h) {
    vu0UnitMatrix(m);
    m->m[0][0] = a * c;
    m->m[1][1] = b * d;
    m->m[2][2] = 0.5f * (-h + g);
    m->m[3][2] = 0.5f * (h + g);
    m->m[3][0] = e;
    m->m[3][1] = f;
}

//@ func_00179D50 0x179d50
static void func_00179D50(MmMat *m, Vec *pos, Vec *dir, Vec *up) {
    Vec x;
    MmMat t;
    vu0UnitMatrix(m);
    vu0OuterProduct(&x, up, dir);
    vu0Normalize(m, &x);
    vu0Normalize(&m->m[2], dir);
    vu0OuterProduct(&m->m[1], &m->m[2], m);
    vu0TransMatrix(&t, m, pos);
    vu0InversMatrix(m, &t);
}

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_00179EC0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017A020);

/* camera object (the D_0039C4C0 kind): view / projection matrices, eye, target */
typedef struct {
    MmMat m00;          /* 0x000 view */
    MmMat m40;          /* 0x040 */
    MmMat m80;          /* 0x080 */
    MmMat mC0;          /* 0x0C0 = m40 * m00 */
    MmMat m100;         /* 0x100 = m80 * mC0 */
    MmMat m140;         /* 0x140 */
    MmMat m180;         /* 0x180 */
    Vec eye;            /* 0x1C0 */
    Vec at;             /* 0x1D0 */
    Vec dir;            /* 0x1E0 */
    u8 pad1F0[0x10];
    f32 f200;           /* 0x200 */
    f32 f204;
    f32 f208;
    f32 f20C;
    f32 f210;
    f32 f214;
    f32 f218;
    f32 f21C;
    f32 f220;           /* 0x220 roll angle */
    f32 f224;           /* 0x224 field of view */
    f32 f228;           /* 0x228 */
    f32 f22C;           /* 0x22C */
} MmCam;
extern Vec D_00377170;  /* .rodata (tu_001E2F60.c) */
f32 func_00136FF0(f32 a);

//@ func_0017A1F0 0x17a1f0
void func_0017A1F0(MmCam *c) {
    Vec d;
    Vec up;
    vu0SubVector(&d, &c->at, &c->eye);
    d.w = 0.0f;
    vu0Normalize(&c->dir, &d);
    vu0ScaleVector(&up, &D_00377170, -1.0f);
    func_00179D50(&c->m00, &c->eye, &d, &up);
    c->f228 = c->f22C / func_00136FF0(0.5f * c->f224);
    vu0Micro80(c, c, c->f220);
    func_00179C60(&c->m40, c->f218, c->f21C, c->f228, c->f210, c->f214);
    func_00179CE0(&c->m80, c->f218, c->f21C, c->f208, c->f20C, c->f200, c->f204, 0.0f, 65525.0f);
    if (D_004E2F70[0] & 2) {
        func_00179C60(&c->m140, 415.0f, 300.0f, c->f228, 64.0f, 4500.0f);
        func_00179C60(&c->m180, c->f218, c->f21C, c->f228, c->f210, 4200.0f);
    } else {
        func_00179C60(&c->m140, 415.0f, 400.0f, c->f228, 32.0f, 10000.0f);
        func_00179C60(&c->m180, c->f218, c->f21C, c->f228, c->f210, c->f214);
    }
    vu0MulMatrix(&c->mC0, &c->m40, c);
    vu0MulMatrix(&c->m100, &c->m80, &c->mC0);
    vu0MulMatrix(&c->m140, &c->m140, c);
    vu0MulMatrix(&c->m180, &c->m180, c);
}

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017A530);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017A7F0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017A840);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) MmVec;
extern void func_0017A530();
//@ func_0017A890 0x17a890
void func_0017A890(MmVec *a, MmVec *p, f32 s, f32 t) {
    MmVec tmp;
    vu0ScaleVector(&tmp, a, s * t);
    vu0AddVector(p, p, &tmp);
    vu0ScaleVector(p, p, t);
    if (vu0Distance2(p, (void *)0x700000C0) > 25.0f) {
        func_0017A530();
    }
}

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017A950);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017AA40);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017AB00);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017ABC0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017ACE0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017AD60);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017ADF0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017AEF0);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017B090);

INCLUDE_ASM("asm/nonmatchings/MotionManager", func_0017B140);
