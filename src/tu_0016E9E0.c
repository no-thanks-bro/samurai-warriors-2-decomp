#include "common.h"
#include "vu0.h"

/* tu_0016E9E0.c - 0x16E9E0-0x16F7D0: the weapon blade trail points and the blade glow quads
 * (batch 217; the last one, func_0016ED30, in batch 313). */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec r[4]; } Mat;
#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)

/* the current camera (MotionManager.c's struct MmCam): the clip matrix at 0xC0, the screen
   matrix at 0x100, eye / target at 0x1C0 / 0x1D0 */
typedef struct {
    u8 pad000[0xC0];
    Mat mC0;            /* 0x0C0 */
    Mat m100;           /* 0x100 */
    u8 pad140[0x80];
    Vec eye;            /* 0x1C0 */
    Vec at;             /* 0x1D0 */
} T16ECam;
extern T16ECam *D_0039C4C0;     /* .sbss the current camera (types.h: void *) */

/* a blade record (Weapon.c WpRec; tu_00167600.c T167Rec) */
typedef struct {
    u8 pad00[0x20];
    Vec cur[2];         /* 0x20 base / tip */
    Vec old[2];         /* 0x40 the previous frame's */
    s8 b60_0 : 1;       /* 0x60 */
    s8 b60_1 : 1;       /*      lit */
} T16ERec;

/* a weapon (Weapon.c Wp; tu_00167600.c T167Wpn) */
typedef struct {
    u8 pad00[0x44];
    void *f44;          /* 0x44 model instance */
    u8 f48;             /* 0x48 weapon kind */
    u8 pad49[3];
    s8 b4C_0 : 1;       /* 0x4C */
    s8 b4C_1 : 1;
    s8 b4C_2 : 1;       /*      f44 is a ModelInst2 */
    s8 b4C_3 : 1;
    s8 b4C_4 : 1;
    s8 b4C_5 : 1;
    s8 b4C_6 : 1;       /*      restart the blade (old = cur) */
    s8 b4C_7 : 1;       /*      hidden */
    u8 pad4D[0xB];
    T16ERec *r58[2];    /* 0x58 */
} T16EWpn;

extern f32 D_00362FC0[];        /* .data per weapon kind: the blade's base x */
extern f32 D_00362FE0[];        /* .data per weapon kind: the blade's tip x */
extern Vec D_00363040[4];       /* .data the glow quad's (s, t) per corner */

void func_0014F4B0(void *p, u8 alpha);  /* tu_00147B30.c (T147Inst2 *) */
void func_0014FD40(void *p);            /* tu_00147B30.c (T147Inst *) */

/* 1 = v is outside the clip volume */
static inline int t16e_out(Vec *v) {
    if (v->x < -v->w || v->x > v->w) {
        return 1;
    }
    if (v->y < -v->w || v->y > v->w) {
        return 1;
    }
    if (v->z < -v->w || v->z > v->w) {
        return 1;
    }
    return 0;
}

static inline u32 *t16e_w2(u32 *p, u32 a, u32 b) { p[0] = a; p[1] = b; return p + 2; }
static inline u32 *t16e_d2(u32 *p, u64 a, u64 b) { ((u64 *)p)[0] = a; ((u64 *)p)[1] = b; return p + 4; }
static inline u32 *t16e_w4(u32 *p, u32 a, u32 b, u32 c, u32 d) { p[0] = a; p[1] = b; p[2] = c; p[3] = d; return p + 4; }

//@ func_0016E9E0 0x16e9e0
u32 *func_0016E9E0(u32 *p, Vec *a, Vec *b, u8 r, u8 g, u8 bl, u8 al) {
    Vec v[4];
    Vec n;
    Vec d;
    int iv[4];
    int i;
    T16ECam *cam;
    vu0SubVector(&d, b, a);
    cam = D_0039C4C0;
    {
        Vec *e = &cam->eye;
        vu0SubVector(&n, &cam->at, e);
    }
    vu0OuterProduct(&n, &n, &d);
    vu0Normalize(&n, &n);
    vu0CopyVector(&v[0], a);
    vu0CopyVector(&v[1], a);
    vu0CopyVector(&v[2], b);
    vu0CopyVector(&v[3], b);
    vu0ScaleVector(&d, &n, 0.5f);
    vu0AddVector(&v[0], &v[0], &d);
    vu0AddVector(&v[2], &v[2], &d);
    vu0ScaleVector(&d, &n, -0.5f);
    vu0AddVector(&v[1], &v[1], &d);
    vu0AddVector(&v[3], &v[3], &d);
    for (i = 0; i < 4; i++) {
        vu0ApplyMatrix(&d, &cam->mC0, &v[i]);
        if (t16e_out(&d)) {
            return p;
        }
    }
    p = t16e_w2(p, 0x10000006, 0);
    p = t16e_w2(p, 0x13000000, 0x50000006);
    p = t16e_d2(p, 0x5022400000008001, 0x44441);
    p = t16e_w4(p, r, g, bl, al);
    for (i = 0; i < 4; i++) {
        vu0ApplyMatrix(&d, &D_0039C4C0->m100, &v[i]);
        vu0DivVector(&d, &d, d.w);
        vu0FTOI4Vector(iv, &d);
        p[0] = iv[0];
        p[1] = iv[1];
        p[2] = iv[2];
        p[3] = 0;
        p += 4;
    }
    return p;
}

static u32 *func_0016ED30(u32 *p, Vec *a, Vec *b, u8 r, u8 g, u8 bl, u8 al);
/* the textured glow quad between two points, STQ + RGBAQ + XYZ per corner, nothing when a corner
   is outside the clip volume */
//@ func_0016ED30 0x16ed30
static u32 *func_0016ED30(u32 *p, Vec *a, Vec *b, u8 r, u8 g, u8 bl, u8 al) {
    Vec v[4];
    Vec n;
    Vec d;
    int iv[4];
    int i;
    T16ECam *cam;
    vu0SubVector(&d, b, a);
    cam = D_0039C4C0;
    {
        Vec *e = &cam->eye;
        vu0SubVector(&n, &cam->at, e);
    }
    vu0OuterProduct(&n, &n, &d);
    vu0Normalize(&n, &n);
    vu0CopyVector(&v[0], a);
    vu0CopyVector(&v[1], a);
    vu0CopyVector(&v[2], b);
    vu0CopyVector(&v[3], b);
    vu0ScaleVector(&d, &n, 1.0f);
    vu0AddVector(&v[0], &v[0], &d);
    vu0AddVector(&v[2], &v[2], &d);
    vu0ScaleVector(&d, &n, -1.0f);
    vu0AddVector(&v[1], &v[1], &d);
    vu0AddVector(&v[3], &v[3], &d);
    for (i = 0; i < 4; i++) {
        vu0ApplyMatrix(&d, &cam->mC0, &v[i]);
        if (t16e_out(&d)) {
            return p;
        }
    }
    p = t16e_w2(p, 0x1000000D, 0);
    p = t16e_w2(p, 0x13000000, 0x5000000D);
    p = t16e_d2(p, 0x302E400000008004, 0x412);
    for (i = 0; i < 4; i++) {
        f32 q;
        f32 s;
        f32 t;
        Vec *o = &d;
        vu0ApplyMatrix(o, &D_0039C4C0->m100, &v[i]);
        vu0DivVector(o, o, o->w);
        q = 1.0f / o->w;
        vu0ScaleVector(o, o, q);
        vu0FTOI4Vector(iv, o);
        s = q * D_00363040[i].x;
        t = q * D_00363040[i].y;
        p[0] = *(u32 *)&s;
        p[1] = *(u32 *)&t;
        p[2] = *(u32 *)&q;
        p[3] = 0;
        p[4] = r;
        p[5] = g;
        p[6] = bl;
        p[7] = al;
        p[8] = iv[0];
        p[9] = iv[1];
        p[10] = iv[2];
        p[11] = 0;
        p += 12;
    }
    return p;
}

//@ func_0016F0D0 0x16f0d0
void func_0016F0D0(T16EWpn *w, u8 alpha) {
    if (!w->b4C_7) {
        if (w->b4C_2) {
            func_0014F4B0(w->f44, alpha);
        } else {
            func_0014FD40(w->f44);
        }
    }
}

//@ func_0016F120 0x16f120
void func_0016F120(T16EWpn *w, int on, Mat *ma, Mat *mb, int c) {
    T16ERec *r = w->r58[0];
    Vec t;
    Vec a;
    int i;
    r->b60_1 = on;
    if (on) {
        for (i = 0; i < 2; i++) {
            vu0CopyVector(&r->old[i], &r->cur[i]);
        }
        vu0CopyVector(&a, (Vec *)0x70000030);
        vu0ApplyMatrix(&t, ma, (Vec *)0x70000030);
        vu0DivVector(&r->cur[0], &t, t.w);
        if (c) {
            a.x = D_00362FE0[w->f48];
            vu0ApplyMatrix(&a, mb, &a);
            vu0DivVector(&r->cur[1], &a, a.w);
        } else {
            a.x = D_00362FC0[w->f48];
            vu0ApplyMatrix(&a, mb, &a);
            vu0DivVector(&r->cur[1], &a, a.w);
        }
        if (w->b4C_6) {
            for (i = 0; i < 2; i++) {
                vu0CopyVector(&r->old[i], &r->cur[i]);
            }
        }
        w->b4C_6 = 0;
    }
}

//@ func_0016F330 0x16f330
void func_0016F330(T16EWpn *w, Mat *m0, Mat *m1, Mat *m2) {
    Vec a;
    Vec b;
    Vec c;
    u64 *q;
    vu0CopyVector(&b, (Vec *)0x70000030);
    vu0CopyVector(&c, (Vec *)0x70000030);
    b.x = D_00362FC0[w->f48];
    c.x = D_00362FE0[w->f48];
    vu0ApplyMatrix(&a, m0, (Vec *)0x70000030);
    vu0DivVector(&a, &a, a.w);
    vu0ApplyMatrix(&b, m1, &b);
    vu0DivVector(&b, &b, b.w);
    vu0ApplyMatrix(&c, m2, &c);
    vu0DivVector(&c, &c, c.w);
    PKTDMA(0x10000002, 0);
    PKT32(0x11000000);
    PKT32(0x50000002);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008001;
    q[1] = 0xE;
    q[2] = 0;
    q[3] = 8;
    SPR(u64 *, 0x158) = q + 4;
    PKT_SP = func_0016ED30(PKT_SP, &a, &b, 0x80, 0x80, 0x80, 0x80);
    PKT_SP = func_0016ED30(PKT_SP, &a, &c, 0x80, 0x80, 0x80, 0x80);
}

//@ func_0016F540 0x16f540
void func_0016F540(T16EWpn *w, int on, Mat *ma, Mat *mb) {
    T16ERec *r = w->r58[0];
    Vec a;
    Vec b;
    int i;
    r->b60_1 = on;
    if (on) {
        for (i = 0; i < 2; i++) {
            vu0CopyVector(&r->old[i], &r->cur[i]);
        }
        vu0CopyVector(&a, (Vec *)0x70000030);
        vu0CopyVector(&b, (Vec *)0x70000030);
        a.x = 16.0f;
        b.x = 14.0f;
        vu0ApplyMatrix(&a, ma, &a);
        vu0DivVector(&r->cur[0], &a, a.w);
        vu0ApplyMatrix(&b, mb, &b);
        vu0DivVector(&r->cur[1], &b, b.w);
        if (w->b4C_6) {
            for (i = 0; i < 2; i++) {
                vu0CopyVector(&r->old[i], &r->cur[i]);
            }
        }
        w->b4C_6 = 0;
    }
}

//@ func_0016F6D0 0x16f6d0
void func_0016F6D0(void *unused, Mat *m1, Mat *m2) {
    Vec a;
    Vec b;
    vu0CopyVector(&a, (Vec *)0x70000030);
    vu0CopyVector(&b, (Vec *)0x70000030);
    a.x = 16.0f;
    b.x = 14.0f;
    vu0ApplyMatrix(&a, m1, &a);
    vu0DivVector(&a, &a, a.w);
    vu0ApplyMatrix(&b, m2, &b);
    vu0DivVector(&b, &b, b.w);
    SPR(void *, 0x158) = func_0016E9E0(SPR(void *, 0x158), &a, &b, 0xBE, 0x80, 0x80, 0x42);
}
