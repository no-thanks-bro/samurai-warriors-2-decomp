/* func_0016ED30 (0x16ED30, 0x3A0, tu_0016E9E0) - PARKED, batch 217.
 * best 88.9% (30 bad, orig 232 / comp 234), class: loop-body stores (register allocation).
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/tu_0016E9E0/func_0016ED30.c --diff)
 * The glow quad of func_0016E9E0's twin (STQ + RGBAQ + XYZ per corner, 0x30 bytes each).
 * Everything up to the second loop matches here. The original's loop stores the 12 words at
 * p+0x0..0x2C and adds 0x30 once (as in plain p[0..11]; p += 12), but that plain body moves
 * the whole function's register colouring (61.6%: g's copy in v1 not t3, loop counter v0
 * not v1). This version writes the three quadwords through the t16e_w4 hop helper, which
 * keeps the colouring of the rest but chains p (+0x10 three times) in the loop.
 * Tried (8 runs): body as p[0..11] / o = p; p += 12 / iv first / rgba + iv after one w4 /
 * a vtx helper (returning and void); s, t, q at function or loop scope; i or j for the
 * second loop; params u8 or int with (u8) casts; declaration order of i / cam.
 */
#include "common.h"
#include "vu0.h"

/* tu_0016E9E0.c - 0x16E9E0-0x16F7D0: the weapon blade trail points and the blade glow quads
 * (batch 217: the unit in C but func_0016ED30, parked). */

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

//@ func_0016ED30 0x16ed30
u32 *func_0016ED30(u32 *p, Vec *a, Vec *b, u8 r, u8 g, u8 bl, u8 al) {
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
        vu0ApplyMatrix(&d, &D_0039C4C0->m100, &v[i]);
        vu0DivVector(&d, &d, d.w);
        q = 1.0f / d.w;
        vu0ScaleVector(&d, &d, q);
        vu0FTOI4Vector(iv, &d);
        s = q * D_00363040[i].x;
        t = q * D_00363040[i].y;
        p = t16e_w4(p, *(u32 *)&s, *(u32 *)&t, *(u32 *)&q, 0);
        p = t16e_w4(p, r, g, bl, al);
        p = t16e_w4(p, iv[0], iv[1], iv[2], 0);
    }
    return p;
}
