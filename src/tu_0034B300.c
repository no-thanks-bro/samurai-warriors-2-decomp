/* tu_0034B300: written from scratch as a staging file (batch 278). The file map's rows
   tu_0034B300 (0x34B300-0x34CB00, 8 functions) and tu_0034CB00 (0x34CB00-0x34D1E0, 2
   functions) as one file (0x34B300-0x34D1E0): they share the camera block D_005F3BB0
   (types.h SpbCam) and the view object D_005F3C70 (types.h SpbObj, MotionManager's MmCam).
   Boundary: docs/notes/batch278.md, "Unit boundary: tu_0034B300".

   The pre-battle camera (StatePreBattle.c and tu_0023C8C0.c call it): func_0034BED0 sets the
   view object up from the stage tables (D_00399xxx), func_0034BE10 / func_0034BB30 store the
   start / goal direction of the turn record SpbCam.f50 (T34BRot: a direction, its length
   and elevation, the turn angle about the vertical), func_0034B300 steps one turn,
   func_0034C150 picks the step count, func_0034CB00 steps the pan (SpbCam fA0..fB4 into the
   object's f200 / f204), func_0034C130 builds the view matrices.

   Data: none from C. The stage tables D_00399710 / 0x399860 / 0x3999B0 / 0x399B00 /
   0x399C50 / 0x399DA0 / 0x399EA0 (.rodata, the file map's row tu_0034CB00 0x399714-0x399F50)
   are types.h externs (StatePreBattle.c, tu_0023C8C0.c read them too); the .data row
   0x36FCC0-0x36FD00 belongs to func_0034B680; .bss / .sbss extern.

   MWCC's runtime calls: (double) conversions and compares call fptodp (the game's
   func_00124CC8, libc) and _dpfle (the game's func_00143B50, staging/tu_00143B50.c) -
   func_0034C150 compares a float as a double. */

#include "common.h"
#include "types.h"          /* QVec, SpbCam D_005F3BB0, SpbObj D_005F3C70, D_0039C4C0, the stage tables */
#include "macros.h"         /* MAX */
#include "vu0.h"            /* vu0ScaleVector, vu0DistanceXZ, vu0Micro30, vu0OuterProduct, vu0Normalize, vu0ApplyMatrix, vu0AddVector */
#include "MotionManager.h"  /* MmCam, func_00179EC0, func_0017A1F0 */
#include "tu_002DBD20.h"    /* func_002DBE10 */

/* ---- types ---- */

/* the turn record at SpbCam.f50 (func_0034BE10 / func_0034BB30 / func_0034C150 take it as
   `void *`): the start and goal directions, their lengths and elevations, the turn about
   the vertical and three step counters */
typedef struct {
    QVec from;          /* 0x00 start direction */
    QVec to;            /* 0x10 goal direction */
    f32 lenA;           /* 0x20 start length */
    f32 lenB;           /* 0x24 goal length */
    f32 angA;           /* 0x28 start elevation */
    f32 angB;           /* 0x2C goal elevation */
    f32 dang;           /* 0x30 turn about the vertical (-pi..pi) */
    u32 f34;            /* 0x34 step of the turn (= SpbCam.f84) */
    u32 f38;            /* 0x38 its steps (= SpbCam.f88) */
    u32 f3C;            /* 0x3C */
    u32 f40;            /* 0x40 steps for the angle */
    u32 f44;            /* 0x44 step of the length */
    u32 f48;            /* 0x48 its steps */
    u8 pad4C[4];
} T34BRot; /* 0x50 */

/* the matrix template of func_0034B680 (guide's "shape B": a 4-aligned vector union and the
   matrix of its rows; ScenePreBattle.c's PbMB) */
typedef struct { f32 x, y, z, w; } T34BV4u;
typedef union { f32 v[4]; T34BV4u a; T34BV4u b; } T34BVec;
typedef union {
    f32 m[4][4];
    struct { T34BVec r0, r1, r2, r3; } r;
    struct { T34BV4u x, y, z, w; } e;
} T34BMat;

/* the whole view object D_005F3C70 (MotionManager.c's struct MmCam, 0x240: a copy is the
   lq / sq loop of 0x12 x 0x20 bytes) */
typedef struct {
    u8 pad0[0x1C0];
    QVec eye;           /* 0x1C0 */
    QVec at;            /* 0x1D0 */
    u8 pad1E0[0x60];
} T34BCam; /* 0x240 */

#define T34B_ROT ((T34BRot *)D_005F3BB0.f50)

/* ---- data ---- */

/* members of D_005F3BB0 / D_005F3C70 that types.h's SpbCam / SpbObj views leave out, as
   their splat labels (a cast of the record folds no %lo: func_0034C150 needs the label) */
extern u32 D_005F3C40[];            /* SpbCam + 0x90 = the turn record's f40 */
extern u32 D_005F3C3C[];            /* SpbCam + 0x8C = f3C (func_0034C1E0) */
extern u32 D_005F3C44[];            /* SpbCam + 0x94 = f44 */
extern u32 D_005F3C48[];            /* SpbCam + 0x98 = f48 */
extern f32 D_005F3C30[];            /* SpbCam + 0x80 = dang */
extern T34BMat D_0036FCC0;          /* .data the unit matrix (func_0034B680) */
extern void *D_0039C840;            /* .sbss the camera pointer before func_0034BED0 (StatePreBattle.c) */


/* ---- this unit ---- */

/* abs.s (volatile: a plain asm is scheduled after the next constant; StgTexture.c fabsf_ee) */
static inline f32 t34b_fabs(f32 x)
{
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* the stage word (StatePreBattle.c spb_dd) */
static inline int t34b_dd(void)
{
    if (D_004E2DC0[0] != 2) {
        return D_004E2DDC[0];
    }
    return D_004E2DDC[D_004E2FA8[0] % 5];
}

/* ======== tu_0034B300 (0x34B300-0x34CB00) ======== */

/* one step of the turn: out = the start direction turned by the step's share of dang about
   the axis (from x vertical), with the step's length; 1 while steps are left */
//@ func_0034B300 0x34b300
static int func_0034B300(T34BRot *r, QVec *out)
{
    f32 len;
    f32 a;
    f32 t;
    QVec m[4];
    QVec ax;
    QVec n;

    if (r->f44 >= r->f48) {
        len = r->lenB;
    } else {
        /* lenA read before lenB (the loads' registers); the angle's difference a statement
           of its own (madd / mul.s operand order) */
        f32 a0 = r->lenA;
        f32 b = r->lenB;
        len = a0 + (b - a0) * ((f32)r->f44 / (f32)r->f48);
    }
    if (r->f34 >= r->f38) {
        a = r->angB - r->angA;
        vu0ScaleVector(&n, &r->from, -1.0f);
        vu0OuterProduct(&ax, &n, &D_00377170);
        vu0Normalize(&ax, &ax);
        func_002DBE10(m, &ax, a);
        vu0ApplyMatrix(out, m, &r->from);
        vu0Normalize(out, out);
        vu0ScaleVector(out, out, len);
        return 0;
    }
    t = (f32)r->f34 / (f32)r->f38;
    a = r->angB - r->angA;
    a = a * t;
    vu0ScaleVector(&n, &r->from, -1.0f);
    vu0OuterProduct(&ax, &n, &D_00377170);
    vu0Normalize(&ax, &ax);
    func_002DBE10(m, &ax, a);
    vu0ApplyMatrix(out, m, &r->from);
    vu0Normalize(out, out);
    vu0ScaleVector(out, out, len);
    r->f34++;
    return 1;
}

/* one step of the turn about the vertical: out turned by the step's share of dang, with the
   step's length; 1 while steps are left */
//@ func_0034B680 0x34b680
static int func_0034B680(T34BRot *r, QVec *out)
{
    T34BMat m = D_0036FCC0;
    /* an unused vector whose address is taken keeps the original's 0x10 frame slot under m
       (frame 0x50; any unused local without it is dropped) */
    QVec v;
    QVec *p = &v;
    f32 len;
    f32 a;

    if (r->f44 >= r->f48) {
        len = r->lenB;
    } else {
        len = r->lenA + (r->lenB - r->lenA) * ((f32)r->f44 / (f32)r->f48);
    }
    if (r->f3C >= r->f40) {
        a = r->dang;
        vu0Micro70(&m, &m, a);
        vu0ApplyMatrix(out, &m, out);
        vu0Normalize(out, out);
        vu0ScaleVector(out, out, len);
        return 0;
    }
    a = r->dang * ((f32)r->f3C / (f32)r->f40);
    vu0Micro70(&m, &m, a);
    vu0ApplyMatrix(out, &m, out);
    vu0Normalize(out, out);
    vu0ScaleVector(out, out, len);
    r->f3C++;
    return 1;
}

/* the goal of the turn: direction t times v, its elevation and the turn about the vertical
   from the start (wrapped to -pi..pi); a: the steps (at least 2 per quarter turn) */
//@ func_0034BB30 0x34bb30
void func_0034BB30(void *p, void *t, int a, f32 v)
{
    T34BRot *r = p;
    QVec *d = t;
    f32 h;
    f32 e;
    f32 g;
    f32 k;
    u32 n;
    QVec l;

    r->to = *d;
    r->lenB = v;
    h = t34b_fabs(d->y * v);
    vu0ScaleVector(&l, d, v);
    e = vu0DistanceXZ(&l, (void *)0x700000C0);
    r->angB = vu0Micro30(e, h);
    g = vu0Micro30(r->from.x, r->from.z);
    k = vu0Micro30(d->x, d->z);
    k = k - g;
    if (k > 3.1415927f) {
        k -= 6.2831855f;
    } else if (k < -3.1415927f) {
        k += 6.2831855f;
    }
    r->dang = k;
    /* MAX evaluates the count twice; the second time reads dang back (the first takes the
       register just stored) */
    n = MAX((u32)(2.0f * ((f32)(u32)a * t34b_fabs(r->dang)) / 3.1415927f), (u32)a);
    if (D_005F3BB0.fB8 == 0) {
        r->f38 = n;
        r->f48 = n;
        D_005F3BB0.f38 = n;
    } else {
        r->f38 = a;
        r->f48 = a;
    }
    r->f40 = n;
}

/* the start of the turn: direction t times v and its elevation; the counters cleared */
//@ func_0034BE10 0x34be10
void func_0034BE10(void *p, void *t, f32 v)
{
    T34BRot *r = p;
    QVec *d = t;
    f32 h;
    f32 e;
    QVec l;

    r->f34 = 0;
    r->f3C = 0;
    r->f44 = 0;
    r->from = *d;
    r->lenA = v;
    h = t34b_fabs(d->y * v);
    vu0ScaleVector(&l, d, v);
    e = vu0DistanceXZ(&l, (void *)0x700000C0);
    r->angA = vu0Micro30(e, h);
}

/* set the view object up for the stage (the old camera pointer saved in D_0039C840) */
//@ func_0034BED0 0x34bed0
void func_0034BED0(void)
{
    QVec v;

    D_0039C840 = D_0039C4C0;
    func_00179EC0((MmCam *)&D_005F3C70);
    D_005F3C70.f200 = D_00399EA0[t34b_dd()].x;
    D_005F3C70.f204 = D_00399EA0[t34b_dd()].y;
    D_0039C4C0 = &D_005F3C70;
    /* lq / sq through the helper: a struct copy is a store that does not make the next
       t34b_dd() read the mode word again */
    vu0CopyVector(&D_005F3C70.f1D0, &D_00399B00[t34b_dd()]);
    vu0ScaleVector(&v, &D_00399710[t34b_dd()], D_00399DA0[t34b_dd()].f0);
    vu0AddVector(&D_005F3C70.f1C0, &D_005F3C70.f1D0, &v);
    ((f32 *)&D_005F3C70)[0x84] = 3000.0f;
    ((f32 *)&D_005F3C70)[0x85] = 1000000.0f;
}

/* the view matrices of the object */
//@ func_0034C130 0x34c130
void func_0034C130(void)
{
    func_0017A1F0((MmCam *)&D_005F3C70);
}

/* the step count: a turn of at most a quarter keeps the angle's steps (mode 0), a larger
   one the steps of func_0034BB30 with mode k */
//@ func_0034C150 0x34c150
void func_0034C150(void *p, int k)
{
    if ((double)t34b_fabs(((T34BRot *)p)->dang) <= (double)0.7853982f) {
        D_005F3BB0.fB8 = 0;
        D_005F3BB0.f88 = D_005F3C40[0];
        D_005F3BB0.f38 = D_005F3C40[0];
    } else {
        D_005F3BB0.fB8 = k;
        D_005F3BB0.f38 = D_005F3BB0.f88;
    }
}

extern T34BVec D_005F3BC0;          /* SpbCam + 0x10 = the at point's goal f10 */
/* a component between a (t = 0) and b (t = 1) */
static inline f32 t34b_lerp(f32 b, f32 a, f32 t)
{
    f32 d = b - a;
    return a + d * t;
}
/* the share of n steps that is left after k */
static inline f32 t34b_left(u32 k, u32 n)
{
    return (f32)(n - k) / (f32)n;
}
/* the at point's step from SpbCam f00 to f10 (f34 of f38); 1 while steps are left */
static inline int t34b_at(T34BVec *o)
{
    if ((u32)D_005F3BB0.f34 > (u32)D_005F3BB0.f38) {
        /* copied twice, each time with loads of its own: the second copy has to be the member's */
        *(T34BV4u *)o = *(T34BV4u *)&D_005F3BC0;
        o->a = D_005F3BC0.a;
        return 0;
    }
    if (D_005F3BB0.f34 == D_005F3BB0.f38) {
        *(T34BV4u *)o = *(T34BV4u *)&D_005F3BC0;
        o->a = D_005F3BC0.a;
    } else {
        f32 t = (f32)(u32)D_005F3BB0.f34 / (f32)(u32)D_005F3BB0.f38;
        o->a.x = t34b_lerp(D_005F3BB0.f10.x, D_005F3BB0.f00.x, t);
        o->a.y = t34b_lerp(D_005F3BB0.f10.y, D_005F3BB0.f00.y, t);
        o->a.z = t34b_lerp(D_005F3BB0.f10.z, D_005F3BB0.f00.z, t);
        o->a.w = t34b_lerp(D_005F3BB0.f10.w, D_005F3BB0.f00.w, t);
    }
    D_005F3BB0.f34++;
    return 1;
}
/* the length's step count (the turn record's f44 of f48); 1 while steps are left */
static inline int t34b_len(void)
{
    if (D_005F3C44[0] >= D_005F3C48[0]) {
        return 0;
    }
    D_005F3C44[0]++;
    return 1;
}

/* one camera step by mode (SpbCam fB8): 0 the turn, the length and the at point together, 1 the
   turn first and the rest once little of it is left, 2 the at point and the length first; the
   eye = at + the turned direction; 1 while anything moves */
//@ func_0034C1E0 0x34c1e0
int func_0034C1E0(void)
{
    SpbObj *o = &D_005F3C70;
    int r = 0;
    T34BVec at;
    QVec d;

    switch (D_005F3BB0.fB8) {
    case 0:
        r = t34b_len() || r;
        r = func_0034B300(T34B_ROT, &d) || r;
        r = func_0034B680(T34B_ROT, &d) || r;
        r = t34b_at(&at) || r;
        o->f1D0 = *(QVec *)&at;
        break;
    case 1:
        r = func_0034B300(T34B_ROT, &d) || r;
        r = func_0034B680(T34B_ROT, &d) || r;
        if (r && !((double)t34b_fabs(D_005F3C30[0] * t34b_left(D_005F3C3C[0], D_005F3C40[0])) <= (double)0.7853982f)) {
            break;
        }
        r = t34b_len() || r;
        r = t34b_at(&at) || r;
        o->f1D0 = *(QVec *)&at;
        break;
    case 2:
        r = t34b_at(&at);
        o->f1D0 = *(QVec *)&at;
        r = t34b_len() || r;
        r = func_0034B300(T34B_ROT, &d) || r;
        if (!r) {
            r = func_0034B680(T34B_ROT, &d) || r;
        }
        break;
    }
    /* through the global, not o: the addresses are the labels' own */
    vu0AddVector(&D_005F3C70.f1C0, &D_005F3C70.f1D0, &d);
    return r;
}

/* ======== tu_0034CB00 (0x34CB00-0x34D1E0) ======== */

/* one step of the pan (SpbCam fA0 / fA4 -> fA8 / fAC over fB4 steps) into the object's
   f200 / f204; 1 while steps are left */
//@ func_0034CB00 0x34cb00
int func_0034CB00(void)
{
    f32 x;
    f32 y;
    int r;

    if ((u32)D_005F3BB0.fB0 >= (u32)D_005F3BB0.fB4) {
        x = D_005F3BB0.fA8;
        y = D_005F3BB0.fAC;
        r = 0;
    } else {
        /* the differences as locals give madd.s's (difference, t) operand order */
        f32 t = (f32)(u32)D_005F3BB0.fB0 / (f32)(u32)D_005F3BB0.fB4;
        f32 dx = D_005F3BB0.fA8 - D_005F3BB0.fA0;
        f32 dy = D_005F3BB0.fAC - D_005F3BB0.fA4;
        x = D_005F3BB0.fA0 + dx * t;
        y = D_005F3BB0.fA4 + dy * t;
        D_005F3BB0.fB0++;
        r = 1;
    }
    D_005F3C70.f200 = x;
    D_005F3C70.f204 = y;
    return r;
}

int func_0011BAB0(int x);           /* abs (owner asm; StateBattle.c) */

typedef struct { u8 b[4]; u8 rx; u8 ry; u8 pad6[0x62]; } T34BRd; /* 0x68: a pad record seen from its rd (+4) */
/* the pads, read through a pointer (MotionManager.c's MMP_PAD) */
#define T34B_PAD ((Pad68 *)(u8 *)D_0043FA00)
/* is pad k read? */
static inline int t34b_ok(int k)
{
    if (T34B_PAD[k].f64 & 1) {
        return (T34B_PAD[k].f65 & 1) == 1;
    }
    return 0;
}
/* a stick byte as it was read; it has to go through an inline as a value: read
   directly, the 0x80 default comes out as addiu, not daddiu */
static inline u8 t34b_byte(u8 v) { return v; }
/* the right stick; 0x80 = centre, also when the pad is not read */
static inline u8 t34b_sx(int k)
{
    if (t34b_ok(k) == 0) {
        return 0x80;
    }
    return t34b_byte(((T34BRd *)D_0043FA00[0].rd)[k].rx);
}
static inline u8 t34b_sy(int k)
{
    if (t34b_ok(k) == 0) {
        return 0x80;
    }
    return t34b_byte(((T34BRd *)D_0043FA00[0].rd)[k].ry);
}

/* moves the pre-battle camera with pad k's right stick */
//@ func_0034CC10 0x34cc10
void func_0034CC10(int k)
{
    T34BCam *o = (T34BCam *)&D_005F3C70;
    f32 h;
    int x;
    int z;
    QVec d;
    QVec e;

    h = MAX(D_00399710[t34b_dd()].y * D_00399DA0[t34b_dd()].f0,
            D_00399860[t34b_dd()].y * D_00399DA0[t34b_dd()].f4);
    x = -(t34b_sx(k) - 0x80);
    z = -(t34b_sy(k) - 0x80);
    if (func_0011BAB0(x) > 0x40) {
        QVec v = {0};
        v.x = (f32)x / 128.0f;
        func_002DBF60((T2DBCam *)o, &v);
    }
    if (func_0011BAB0(z) > 0x40) {
        QVec v = {0};
        T34BCam c = *o;
        v.z = (f32)z / 128.0f;
        vu0SubVector(&d, &o->at, &o->eye);
        if (!(vu0Distance2XZ(&v, (void *)0x700000C0) <= 0.0001f)) {
            func_002DBF60((T2DBCam *)&c, &v);
            vu0SubVector(&e, &c.at, &c.eye);
            if (!(d.x * e.x <= 0.0f) && !(e.y + h <= 0.0f)) {
                *o = c;
            }
        }
    }
}
