/* tu_00300360 front: 0x3003E0-0x301FC0 (23 functions). Staging file (batch 118).
   The unit tu_00300360 (0x300360-0x30B0B0, one source file, batch 107) is in the build as
   src/tu_00300360.c; this file holds the 23 functions of its front that are still
   INCLUDE_ASM lines there (between the C functions func_00300360, func_003004E0,
   func_00300B40, func_00301A30, func_00301AA0, func_00301B30, which stay as they are) and goes
   in place of those lines at the promotion (docs/notes/batch118.md, promotion list). Types,
   data and helpers marked "from src/tu_00300360.c" are copies of the unit's own (the promotion
   drops them).
   The front is a small rigid-body library:
   - quaternions / matrices: func_00300590 (quaternion -> rotation matrix), func_003006E0 (->
     the matrix and its transpose), func_003008A0 (rotation vector -> quaternion), func_00300980
     (rotation matrix -> quaternion), func_00301FC0 (rotate a matrix by a rotation vector);
   - the physics body T305Phys (its state record pos / rot / v / spin at c->pos, the shape's
     box, the material c->f118 and a callback table c->fn): cached mass func_00300C80, shape
     inertia func_00300CE0, world inertia func_00300D30 and its inverse func_00300E50, the
     impulse factor func_00300B80, the contact response func_00300F80, the step func_003013E0,
     gravity func_00301510, the ground contact func_00301530 (the impact effect
     func_003003E0), stop at a point func_00301760, apply an impulse func_00301810;
   - the shape callbacks of the two .rodata tables (fn[0] radius, fn[1] mass, fn[2] inertia,
     fn[3] contact depth): D_003981B0 = {func_00301AA0, func_00301B30, func_00301B80,
     func_00301C40} (a box), D_003981A0 = {func_00301E50, func_00301EA0, func_00301F00,
     func_00305AE0} (round shapes); func_00301D80 is the distance of a point to a box. */

#include "common.h"
#include "types.h"          /* QVec */
#include "vu0.h"
#include "macros.h"         /* SPR */
#include "effect.h"         /* func_001CE720 */

/* ---- types ---- */

/* from src/tu_00300360.c */
typedef QVec Vec;
typedef struct { Vec r[4]; } Mat;

/* from src/tu_00300360.c: the object's size box (batch 106) */
typedef struct { QVec a; QVec b; } T305Box;

/* from src/tu_00300360.c, with the members of 0x000-0x10F and f128 / f12C named: the physics
   body of func_003013E0 / func_00301530 / func_00301510 (tu_00300B80's Obj301: f114 / f118) */
typedef struct {
    Mat m00;            /* 0x000 the body's rotation (func_003006E0 from the quaternion) */
    Mat m40;            /* 0x040 its transpose */
    QVec f80;           /* 0x080 the shape's inertia (fn[2], func_00300CE0) */
    Mat m90;            /* 0x090 world inertia (func_00300D30) */
    Mat mD0;            /* 0x0D0 its inverse (func_00300E50) */
    QVec *pos;          /* 0x110 the state: pos, rot (quaternion), v, spin */
    T305Box *box;       /* 0x114 */
    QVec *f118;         /* 0x118 material: x density, y static / z sliding friction, w bounce */
    void **fn;          /* 0x11C D_003981A0 / D_003981B0 */
    f32 f120;           /* 0x120 gravity */
    f32 f124;           /* 0x124 impact effect scale (func_003003E0) */
    f32 f128;           /* 0x128 mass (func_00300C80) */
    int f12C;           /* 0x12C 1 = f128, 2 = f80, 4 = m90, 8 = mD0 are valid */
} T305Phys; /* 0x130 */

/* the callbacks of c->fn (fn[0] f32 radius (T301Size) is not called here) */
typedef f32 (*T301Mass)(T305Phys *c);
typedef void (*T301Inertia)(T305Phys *c, QVec *out);
typedef f32 (*T301Contact)(T305Phys *c, QVec *n, QVec *out);

/* from src/tu_00300360.c, with the byte at 0x04: ItemModel.c's ImGnd, the ground probe of
   func_001FA780 (SecretsScene.c's HitObj, 0x40) */
typedef struct {
    QVec *pos;          /* 0x00 the point to probe */
    u8 f04;             /* 0x04 the ground kind (func_001FA780 sets 12; func_003003E0's row) */
    u8 pad05[0xB];
    QVec hit;           /* 0x10 .x = the ground height */
    QVec f20;           /* 0x20 */
    QVec nrm;           /* 0x30 the ground normal */
} T305Gnd; /* 0x40 */

/* ---- data ---- */

extern f32 D_00398070[];            /* .rodata (asm) the three impact levels of func_003003E0 */
extern int D_00398080[][3];         /* .rodata (asm) effect per ground kind and level */
extern int D_0039C4A4;              /* .sbss MotionManager.c */

/* ---- functions of other units ---- */

void func_001FA780(T305Gnd *g);             /* from src/tu_00300360.c: SecretsScene.c */
int func_0024FA50(void);                    /* tu_0024EDC0 (asm) */

/* this unit (C in src/tu_00300360.c) */
void func_003004E0(Vec *d, Vec *a, Vec *b);
void func_00300B40(Mat *m, Vec *v, Vec *out);
/* this unit, defined further down */
f32 func_00300C80(T305Phys *c);
Mat *func_00300E50(T305Phys *c);
void func_00301810(T305Phys *c, QVec *r, QVec *imp);

/* ---- helpers ---- */

#define SPR_C0 ((QVec *)0x700000C0)     /* from src/tu_00300360.c */

/* from src/tu_00300360.c: EE abs.s / max.s through one-instruction inline asm */
static inline f32 fabsf_ee(f32 x)
{
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
static inline f32 t302_max(f32 a, f32 b)
{
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* (new) vu0.h's vu0Micro20 (sin / cos of x) as a statement macro: through the inline, s and c
   come back in each other's FPR (len in f2, c in f1; func_003008A0, func_00301FC0) */
#define T301_MICRO20(x, s, c) __asm__ __volatile__(VU0_NR \
        "mfc1 $9, %2\n" \
        "qmtc2.ni $9, $vf1\n" \
        "vcallms 0x20\n" \
        "qmfc2.i $9, $vf1\n" \
        "mtc1 $9, %0\n" \
        "qmfc2.ni $9, $vf2\n" \
        "mtc1 $9, %1\n" \
        VU0_RE : "=f"(s), "=f"(c) : "f"(x) : "$9")

/* ---- functions ---- */

/* the impact effect of func_00301530: the level is the number of D_00398070 levels e reaches */
//@ func_003003E0 0x3003E0
void func_003003E0(int kind, QVec *pos, f32 e)
{
    int i;
    int id;

    for (i = 0; i < 3; i++) {
        if (e < D_00398070[i]) {
            break;
        }
    }
    i--;
    if (i >= 0) {
        id = D_00398080[kind][i];
        if (id < 0x17E) {
            if (D_004E2F70[0] & 0x100000) {
                SPR(int, 0xD60) = 11;
            } else {
                if (D_0039C4A4 != 0 || !func_0024FA50()) {
                    return;
                }
                SPR(int, 0xD60) = 0;
            }
            func_001CE720(id, pos, NULL, 0);
        }
    }
}

/* quaternion q -> rotation matrix m */
//@ func_00300590 0x300590
void func_00300590(void *m, QVec *q)
{
    f32 t2[4];
    f32 t1[4];
    f32 t0[4];
    f32 (*a)[4] = m;
    u32 i, j, k;

    for (i = 0; i < 3; i++) {
        t2[i] = 2.0f * (&q->x)[i] * (&q->x)[i];
        t1[i] = 2.0f * q->w * (&q->x)[i];
        t0[i] = 2.0f * (&q->x)[i] * (&q->x)[(i + 1) % 3];
    }
    vu0UnitMatrix(m);
    for (i = 0; i < 3; i++) {
        j = (i + 1) % 3;
        k = (i + 2) % 3;
        a[i][i] -= t2[j] + t2[k];
        a[j][i] = t0[i] - t1[k];
        a[k][i] = t0[k] + t1[j];
    }
}

/* quaternion q -> rotation matrix m and its transpose mt */
//@ func_003006E0 0x3006E0
void func_003006E0(void *m, void *mt, QVec *q)
{
    f32 t2[4];
    f32 t1[4];
    f32 t0[4];
    f32 (*a)[4] = m;
    f32 (*b)[4] = mt;
    u32 i, j, k;

    for (i = 0; i < 3; i++) {
        t2[i] = 2.0f * (&q->x)[i] * (&q->x)[i];
        t1[i] = 2.0f * q->w * (&q->x)[i];
        t0[i] = 2.0f * (&q->x)[i] * (&q->x)[(i + 1) % 3];
    }
    vu0UnitMatrix(m);
    vu0UnitMatrix(mt);
    for (i = 0; i < 3; i++) {
        j = (i + 1) % 3;
        k = (i + 2) % 3;
        a[i][i] -= t2[j] + t2[k];
        a[j][i] = t0[i] - t1[k];
        a[k][i] = t0[k] + t1[j];
        b[i][i] -= t2[j] + t2[k];
        b[j][i] = t0[i] + t1[k];
        b[k][i] = t0[k] - t1[j];
    }
}

/* rotation vector v (axis * angle) -> quaternion d */
//@ func_003008A0 0x3008A0
void func_003008A0(QVec *d, QVec *v)
{
    f32 len;
    f32 s, c;

    len = vu0Distance(v, SPR_C0);
    if (0.0f == len) {
        vu0CopyVector(d, (QVec *)0x70000030);
    } else {
        T301_MICRO20(0.5f * len, s, c);
        vu0ScaleVectorXYZ(d, v, s / len);
        d->w = c;
    }
}

/* rotation matrix m -> quaternion d */
//@ func_00300980 0x300980
void func_00300980(QVec *d, void *m)
{
    QVec q;
    f32 (*a)[4] = m;
    f32 t;
    f32 s;

    t = 1.0f + a[0][0] + a[1][1] + a[2][2];
    if (t > 0.0f) {
        q.x = a[1][2] - a[2][1];
        q.y = a[2][0] - a[0][2];
        q.z = a[0][1] - a[1][0];
        q.w = t;
    } else if (a[0][0] > a[1][1] && a[0][0] > a[2][2]) {
        t = 1.0f + a[0][0] - a[1][1] - a[2][2];
        q.x = t;
        q.y = a[1][0] + a[0][1];
        q.z = a[2][0] + a[0][2];
        q.w = a[2][1] - a[1][2];
    } else if (a[1][1] > a[2][2]) {
        t = 1.0f - a[0][0] + a[1][1] - a[2][2];
        q.x = a[1][0] + a[0][1];
        q.y = t;
        q.z = a[2][1] + a[1][2];
        q.w = a[2][0] - a[0][2];
    } else {
        /* the original repeats the y case's sum here */
        t = 1.0f - a[0][0] + a[1][1] - a[2][2];
        q.x = a[2][0] + a[0][2];
        q.y = a[2][1] + a[1][2];
        q.z = t;
        q.w = a[1][0] - a[0][1];
    }
    s = vu0Sqrt(t);
    s = 0.5f / s;
    vu0ScaleVector(&q, &q, s);
    vu0CopyVector(d, &q);
}

/* the impulse factor of a push along n at the offset r: 1 / (1 / m + n . ((I^-1 (r x n)) x r)) */
//@ func_00300B80 0x300B80
f32 func_00300B80(T305Phys *c, QVec *r, QVec *n)
{
    f32 im;
    f32 one = 1.0f;
    Mat *ii;
    QVec t;

    im = 1.0f / func_00300C80(c);
    ii = func_00300E50(c);
    vu0OuterProduct(&t, r, n);
    vu0ApplyMatrix(&t, ii, &t);
    vu0OuterProduct(&t, &t, r);
    return one / (im + vu0InnerProduct(n, &t));
}

/* the mass (fn[1], at least 1), cached */
//@ func_00300C80 0x300C80
f32 func_00300C80(T305Phys *c)
{
    if (!(c->f12C & 1)) {
        c->f128 = t302_max(1.0f, ((T301Mass)c->fn[1])(c));
        c->f12C |= 1;
    }
    return c->f128;
}

/* the shape's inertia (fn[2]), cached */
//@ func_00300CE0 0x300CE0
QVec *func_00300CE0(T305Phys *c)
{
    if (!(c->f12C & 2)) {
        ((T301Inertia)c->fn[2])(c, &c->f80);
        c->f12C |= 2;
    }
    return &c->f80;
}

/* the world inertia R diag(f80) R^T, cached */
//@ func_00300D30 0x300D30
Mat *func_00300D30(T305Phys *c)
{
    QVec *v;
    Mat m;

    if (!(c->f12C & 4)) {
        v = func_00300CE0(c);
        vu0UnitMatrix(&m);
        m.r[0].x = v->x;
        m.r[1].y = v->y;
        m.r[2].z = v->z;
        vu0MulMatrix(&c->m90, &m, &c->m40);
        vu0MulMatrix(&c->m90, &c->m00, &c->m90);
        c->f12C |= 4;
    }
    return &c->m90;
}

/* its inverse R diag(1 / f80) R^T, cached */
//@ func_00300E50 0x300E50
Mat *func_00300E50(T305Phys *c)
{
    QVec *v;
    Mat m;

    if (!(c->f12C & 8)) {
        v = func_00300CE0(c);
        vu0UnitMatrix(&m);
        m.r[0].x = 1.0f / v->x;
        m.r[1].y = 1.0f / v->y;
        m.r[2].z = 1.0f / v->z;
        vu0MulMatrix(&c->mD0, &m, &c->m40);
        vu0MulMatrix(&c->mD0, &c->m00, &c->mD0);
        c->f12C |= 8;
    }
    return &c->mD0;
}

/* the contact response at the offset r from the centre, ground normal n: a bounce force
   against the normal speed, then static / sliding friction on the tangent speed and the spin */
//@ func_00300F80 0x300F80
void func_00300F80(T305Phys *c, QVec *r, QVec *n, f32 dt)
{
    QVec v;
    QVec vn;
    QVec vt;
    QVec f;
    QVec imp;
    QVec td;
    QVec ft;
    QVec dw;
    QVec iw;
    QVec rd;
    f32 fn;
    f32 idt;
    f32 d;
    f32 len;
    f32 k;
    f32 a;
    Mat *ii;

    idt = 1.0f / dt;
    func_00300C80(c);
    func_00300B40((Mat *)c->pos, r, &v);
    d = vu0InnerProduct(&v, n);
    vu0ScaleVector(&vn, n, d);
    vu0SubVector(&vt, &v, &vn);
    if (d < 0.0f) {
        k = func_00300B80(c, r, n);
        vu0ScaleVector(&f, &vn, idt * (-(1.0f + c->f118->w) * k));
    } else {
        vu0CopyVector(&f, SPR_C0);
    }
    len = vu0Distance(&vt, SPR_C0);
    fn = vu0InnerProduct(&f, n);
    if (fn > 0.0f) {
        ii = func_00300D30(c);
        vu0Normalize(&td, &vt);
        vu0ScaleVector(&td, &td, -1.0f);
        k = func_00300B80(c, r, &td);
        if (len * k > dt * (c->f118->y * fn)) {
            vu0ScaleVector(&ft, &td, c->f118->z * fn);
        } else {
            vu0ScaleVector(&ft, &vt, -idt * k);
        }
        vu0AddVector(&f, &f, &ft);
        vu0Normalize(&rd, r);
        a = vu0InnerProduct(&c->pos[3], &rd);
        if (a < 0.0f) {
            vu0ScaleVector(&rd, &rd, -1.0f);
            a = -a;
        }
        vu0ApplyMatrix(&iw, ii, &rd);
        k = vu0InnerProduct(&iw, &rd);
        if (a > k * (dt * (c->f118->y * fn))) {
            vu0ScaleVector(&dw, &rd, k * (dt * (-c->f118->z * fn)));
        } else {
            vu0ScaleVector(&dw, &rd, -a);
        }
        vu0AddVector(&c->pos[3], &c->pos[3], &dw);
    }
    vu0ScaleVector(&imp, &f, dt);
    func_00301810(c, r, &imp);
}

/* one step: move by v, turn the quaternion by spin, normalize it, rebuild the matrices */
//@ func_003013E0 0x3013E0
void func_003013E0(T305Phys *c, f32 dt)
{
    QVec dv;
    QVec w;
    QVec dq;
    Mat cp;
    QVec sq;
    QVec *q;
    f32 len;

    func_00118E30(&cp, c->pos, 0x40);
    vu0ScaleVector(&dv, &cp.r[2], dt);
    vu0AddVector(c->pos, &cp.r[0], &dv);
    vu0ScaleVector(&w, &cp.r[3], dt);
    func_003008A0(&dq, &w);
    func_003004E0(&c->pos[1], &dq, &cp.r[1]);
    q = &c->pos[1];
    vu0MulVector(&sq, q, q);
    len = sq.x + sq.y + sq.z + sq.w;
    len = vu0Sqrt(len);
    vu0DivVector(q, q, len);
    func_003006E0(c, &c->m40, &c->pos[1]);
}

/* gravity */
//@ func_00301510 0x301510
void func_00301510(T305Phys *c, f32 dt)
{
    c->pos[2].y += c->f120 * dt;
}

/* the ground contact: 1 (and the ground normal in n) when the body is in the ground */
/* func_00301530: asm -- PARKED 92.0% (FPR numbering: dt / dep / d / vn), staging/nonmatching/tu_00300360/func_00301530.c */

/* stop the body's motion at the offset r */
//@ func_00301760 0x301760
void func_00301760(T305Phys *c, QVec *r)
{
    QVec v;
    QVec n;
    QVec imp;

    func_00300B40((Mat *)c->pos, r, &v);
    vu0Normalize(&n, &v);
    vu0ScaleVector(&imp, &v, -func_00300B80(c, r, &n));
    func_00301810(c, r, &imp);
}

/* apply the impulse imp at the offset r (speed and spin clamped) */
//@ func_00301810 0x301810
void func_00301810(T305Phys *c, QVec *r, QVec *imp)
{
    Mat *ii;
    f32 m;
    f32 len;
    QVec dv;
    QVec t;
    QVec dw;

    ii = func_00300E50(c);
    m = func_00300C80(c);
    vu0DivVector(&dv, imp, m);
    vu0AddVector(&c->pos[2], &c->pos[2], &dv);
    len = vu0Distance(&c->pos[2], SPR_C0);
    if (len > 7500000.0f) {
        vu0ScaleVector(&c->pos[2], &c->pos[2], 7500000.0f / len);
    }
    vu0OuterProduct(&t, r, imp);
    vu0ApplyMatrix(&dw, ii, &t);
    vu0AddVector(&c->pos[3], &c->pos[3], &dw);
    len = vu0Distance(&c->pos[3], SPR_C0);
    if (len > 376.99112f) {
        vu0ScaleVector(&c->pos[3], &c->pos[3], 376.99112f / len);
    }
}

/* D_003981B0 fn[2]: the inertia of a box */
//@ func_00301B80 0x301B80
void func_00301B80(T305Phys *c, QVec *out)
{
    QVec d;

    vu0SubVector(&d, &c->box->b, &c->box->a);
    vu0ScaleVectorXYZ(&d, &d, 0.5f);
    d.x = d.x * d.x;
    d.y = d.y * d.y;
    d.z = d.z * d.z;
    out->x = d.y + d.z;
    out->y = d.z + d.x;
    out->z = d.x + d.y;
    vu0ScaleVectorXYZ(out, out, func_00300C80(c) / 0.3f);
}

/* D_003981B0 fn[3]: the box corner deepest along -n (into out) and its height over the plane n */
//@ func_00301C40 0x301C40
f32 func_00301C40(T305Phys *c, QVec *n, QVec *out)
{
    QVec h;
    QVec ln;
    QVec p;
    u32 i;

    vu0SubVector(&h, &c->box->b, &c->box->a);
    vu0ScaleVectorXYZ(&h, &h, 0.5f);
    vu0ApplyMatrix(&ln, &c->m40, n);
    for (i = 0; i < 3; i++) {
        if ((&ln.x)[i] > 0.0f) {
            (&out->x)[i] = -(&h.x)[i];
        } else if ((&ln.x)[i] < 0.0f) {
            (&out->x)[i] = (&h.x)[i];
        } else {
            (&out->x)[i] = 0.0f;
        }
    }
    out->w = 0.0f;
    vu0ApplyMatrix(out, &c->m00, out);
    vu0AddVector(&p, c->pos, out);
    return vu0InnerProduct(n, &p) - n->w;
}

/* the squared distance of the point p to the box of half size h (both about the origin) */
//@ func_00301D80 0x301D80
f32 func_00301D80(QVec *h, QVec *p)
{
    QVec d;
    u32 i;

    for (i = 0; i < 3; i++) {
        (&d.x)[i] = fabsf_ee((&p->x)[i]);
    }
    vu0SubVector(&d, &d, h);
    for (i = 0; i < 3; i++) {
        if ((&d.x)[i] < 0.0f) {
            (&d.x)[i] = 0.0f;
        }
    }
    return vu0Distance2(&d, SPR_C0);
}

/* D_003981A0 fn[0]: the radius (half the largest side of the box) */
//@ func_00301E50 0x301E50
f32 func_00301E50(T305Phys *c)
{
    QVec d;

    vu0SubVector(&d, &c->box->b, &c->box->a);
    return 0.5f * t302_max(t302_max(d.x, d.y), d.z);
}

/* D_003981A0 fn[1]: the mass */
//@ func_00301EA0 0x301EA0
f32 func_00301EA0(T305Phys *c)
{
    QVec d;

    vu0SubVector(&d, &c->box->b, &c->box->a);
    return 33.510323f * c->f118->x * d.x * d.y * d.z;
}

/* D_003981A0 fn[2]: the inertia of a round shape */
//@ func_00301F00 0x301F00
void func_00301F00(T305Phys *c, QVec *out)
{
    QVec d;

    vu0SubVector(&d, &c->box->b, &c->box->a);
    vu0ScaleVectorXYZ(&d, &d, 0.5f);
    d.x = d.x * d.x;
    d.y = d.y * d.y;
    d.z = d.z * d.z;
    out->x = d.y + d.z;
    out->y = d.z + d.x;
    out->z = d.x + d.y;
    vu0ScaleVectorXYZ(out, out, 0.2f * func_00300C80(c));
}

/* d = the rotation by the rotation vector axis (axis * angle) applied to m */
//@ func_00301FC0 0x301FC0
void func_00301FC0(void *d, void *m, QVec *axis)
{
    f32 r[4][4];
    f32 q[4];
    f32 t2[4];
    f32 t1[4];
    f32 t0[4];
    f32 len;
    f32 s, c;
    f32 x2;
    u32 i, j, k;

    len = vu0Distance(axis, SPR_C0);
    if (0.0f != len) {
        T301_MICRO20(0.5f * len, s, c);
        vu0ScaleVectorXYZ(q, axis, s / len);
        q[3] = c;
        for (i = 0; i < 3; i++) {
            x2 = 2.0f * q[i];
            t2[i] = x2 * q[i];
            t1[i] = 2.0f * q[3] * q[i];
            t0[i] = x2 * q[(i + 1) % 3];
        }
        vu0UnitMatrix(r);
        for (i = 0; i < 3; i++) {
            j = (i + 1) % 3;
            k = (i + 2) % 3;
            r[i][i] -= t2[j] + t2[k];
            r[j][i] = t0[i] - t1[k];
            r[k][i] = t0[k] + t1[j];
        }
        vu0MulMatrix(d, r, m);
    }
}
