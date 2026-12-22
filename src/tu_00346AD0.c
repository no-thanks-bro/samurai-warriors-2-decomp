/* tu_00346AD0: written from scratch in staging (batch 178, harness only). The file map's row
   0x346AD0-0x348540 (13 functions); boundary: docs/notes/batch178.md, "Unit boundary".

   The second effect system of the stage's weather layer (tu_00342260.c switches it on with
   byte 1 of its stage table D_0036F370; 2 = off): 100 falling particles per player (snow),
   kind D_0039C2F8 (0 or 1) picks the size, speed and the area. func_00346ED0 starts it (kind,
   eight random fall directions D_005F3400, a particle block of 0x12C0 and a packet block of
   2 x 0x660 per player), func_00347570 ends it, func_00347600 steps it (wrap around the camera,
   respawn above the ground; D_0039C7F8[side] = the camera is under a roof), func_00348050
   draws it (the work frame of tu_00342260, the VU1 microprogram D_0035BCA0, one packet per
   tile of the area). func_00346AD0 / 6AE0 (StgAmbient.c) read / set the "on" flag
   D_0039C2FC; func_00347440 (StgAmbient.c) restarts every particle's fade counter.

   Data: the unit's .data (0x36FA90-0x36FBE0), .sdata (0x39C2F8-0x39C30C), .sbss
   (0x39C7F8-0x39C820) and .bss (0x5F3400-0x5F3480) stay extern. */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* QVec, Rec240 D_004C4130, D_0039C4C0, D_004E2F70, func_00191510, func_00106D10 */
#include "linkdata.h"       /* func_00102D80 / func_00102E90 */
#include "tu_00342260.h"    /* func_00343150 / 31D0 / 3290 / 33F0 (batch 179) */
#include "tu_00346AD0.h"    /* this unit's functions other units call (batch 179) */
#include "vu0.h"

/* ---- types ---- */

/* one particle (0x30) */
typedef struct {
    QVec a;             /* 0x00 the head (respawn point) */
    QVec b;             /* 0x10 the current position */
    f32 f20;            /* 0x20 the height it started at */
    f32 f24;            /* 0x24 speed factor */
    int f28;            /* 0x28 its fade-in step (i % 10) */
    int f2C;            /* 0x2C the fade counter (-2 = hidden) */
} T346Pt;

/* one packet of 100 points (0x660): DMA tag + VIF codes, GIF tag, the points */
typedef struct {
    u32 tag[4];         /* 0x00 */
    u64 gif[2];         /* 0x10 */
    QVec v[100];        /* 0x20 */
} T346Pkt;

typedef struct {
    QVec r[4];
} T346Mat;

/* a camera (the 0x240 records of D_004C4130; tu_001DEA00.c's TdeCam) */
typedef struct {
    u8 pad000[0xC0];
    T346Mat mC0;        /* 0x0C0 world -> screen */
    T346Mat m100;       /* 0x100 world -> clip */
    T346Mat m140;       /* 0x140 */
    u8 pad180[0x40];
    QVec eye;           /* 0x1C0 */
    QVec at;            /* 0x1D0 */
    u8 pad1E0[0x60];
} T346Cam;

/* a pair of floats per kind */
typedef struct {
    f32 a;
    f32 b;
} T346Rng;

/* the ray test of func_001FB4C0 (tu_00161620.c's T161Ray) */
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
} T346Ray;

/* ---- data ---- */

extern T346Rng D_0036FA90[2];    /* .data per kind: size, scale {45, 6}, {30, 4} */
extern T346Rng D_0036FAA0[];    /* .data per kind: x range of the fall directions */
extern T346Rng D_0036FAB0[];    /* .data per kind: z range */
extern QVec D_0036FAC0[9];      /* .data kind 0: 4 tile offsets */
extern QVec D_0036FB50[9];      /* .data kind 1: 9 tile offsets */
extern int D_0039C2F8;          /* .sdata kind */
extern int D_0039C2FC;          /* .sdata on */
extern f32 D_0039C300[2];       /* .sdata per kind: speed spread */
extern u8 D_0039C308[4];        /* .sdata per kind: alpha */
extern int D_0039C7F8[2];       /* .sbss per side: under a roof */
extern T346Pt *D_0039C800[2];   /* .sbss per side: the particles */
extern T346Pkt *D_0039C810[2];  /* .sbss per side: the packets (two per side, by frame) */
extern QVec *D_0039C818;        /* .sbss the tile offsets in use */
extern QVec D_005F3400[8];      /* .bss the fall directions */
extern T346Cam *D_0058D380[];   /* .bss ev_config.c's camera pointer (tu_001DEA00.c) */
extern u8 D_0035BCA0[];         /* the VU1 microprogram */

/* ---- callees ---- */

void func_001FB4C0(T346Ray *r);                 /* StgTexture.c */
int func_0018C5C0(void *p);                     /* tu_0018C480 (asm; sc_ubase.c) */
int func_00190910(void *pos, int mask);         /* tu_00190780 (asm; StgAmbient.c) */
QVec *func_001DF460(int c);                     /* tu_001DEA00.c (StgAmbient.c) */
/* func_00343150 / 31D0 / 3290 / 33F0: tu_00342260.h (batch 179) */

/* ---- this unit ---- */

/* func_00346AD0 / 6AE0 / 6ED0 / 7440 / 7570 / 7600 / 8050: include/tu_00346AD0.h */

/* DMA packet write pointer at SPR 0x158 (as StgTexture.c / MotionManager.c) */
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) ((u64)(zbp) | ((u64)(psm) << 24) | ((u64)(zmsk) << 32))

/* the scratchpad LCG (0x7000015C) */
static inline u32 t346_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

#define T346_CAM ((T346Cam *)D_0039C4C0)

//@ func_00346AD0 0x346AD0
int func_00346AD0(void) {
    return D_0039C2FC;
}

//@ func_00346AE0 0x346AE0
void func_00346AE0(int on) {
    D_0039C2FC = on;
}

/* the particles of one side around the camera, and its two packets (func_00346ED0) */
/* func_00346AF0 (tu_00346AD0, 0x3E0) - MATCH, batch 288 Part C (study): the parked best with the first loop written for (e = p, i = 0; ...) (the copies in the original order) and the second loop counting with its own int l (declared after j), for (e = p, l = 0; l < 100; l++, e++) vu0CopyVector(&q->v[l], &e->b); - with i reused there its later web was numbered after e, swapping t5 / t6 (tools/regwhatif.py: number i r56 before e r55). l anywhere after i and e in the declarations matches; a second pointer f instead (i reused) does not. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00346AD0.c --variants staging/fixes/tu_00346AD0__func_00346AF0.c */
//@ func_00346AF0 0x346af0
static void func_00346AF0(T346Pt *p, T346Pkt *k, int kind, f32 r) {
    int i;
    T346Pt *e;
    int j;
    int l;
    u32 n;
    u32 m;
    QVec t;
    
    for (e = p, i = 0; i < 100; i++, e++) {
        e->a.x = (r / 65535.0f) * (t346_rand() % 0xFFFF) - 0.5f * r;
        e->a.z = (r / 65535.0f) * (t346_rand() % 0xFFFF) - 0.5f * r;
        e->a.y = T346_CAM->eye.y - 600.0f;
        e->a.w = 1.0f;
        e->f20 = e->b.y;
        vu0CopyVector(&e->b, &e->a);
        n = 1320.0f / D_0036FA90[kind].a;
        if (n != 0) {
            m = t346_rand() % n;
        } else {
            m = 0;
        }
        vu0ScaleVector(&t, &D_005F3400[i % 8], (f32)m * D_0036FA90[kind].a);
        vu0AddVector(&e->b, &e->b, &t);
        e->f24 = 1.0f + D_0039C300[kind] * ((t346_rand() % 100) / 100.0f);
        e->f28 = i % 10;
        e->f2C = -2;
    }
    for (j = 0; j < 2; j++) {
        T346Pkt *q = &k[j];
        q->tag[0] = 0;
        q->tag[1] = 0;
        q->tag[2] = 0x11000000;
        q->tag[3] = 0x6C650018;
        q->gif[0] = 0x3024C00000008064;
        q->gif[1] = 0x441;
        for (e = p, l = 0; l < 100; l++, e++) {
            vu0CopyVector(&q->v[l], &e->b);
        }
    }
}

/* Starts the snow with kind k: the eight fall directions D_005F3400 (random in the kind's x / z
   ranges, y = 100, normalised; kind 1: the first four turned by 40 degrees, the last four rolled
   again from kind 0's ranges + 20), then per side the particle and packet blocks and their
   set-up. The two `if (0)` blocks: MWCC removes them late, which leaves their loops without
   label padding as in the original; what stood in them is unknown (batch 309). */
//@ func_00346ED0 0x346ed0
void func_00346ED0(int k) {
    T346Mat m;
    int i;
    int n;
    f32 rx;
    f32 rz;
    f32 f;
    D_0039C2F8 = k;
    rx = D_0036FAA0[D_0039C2F8].b - D_0036FAA0[D_0039C2F8].a;
    rz = D_0036FAB0[D_0039C2F8].b - D_0036FAB0[D_0039C2F8].a;
    for (i = 0; i < 8; i++) {
        D_005F3400[i].x = D_0036FAA0[D_0039C2F8].a + (rx / 65535.0f) * (f32)(t346_rand() % 0xFFFF);
        D_005F3400[i].y = 100.0f;
        D_005F3400[i].z = D_0036FAB0[D_0039C2F8].a + (rz / 65535.0f) * (f32)(t346_rand() % 0xFFFF);
        D_005F3400[i].w = 0.0f;
        vu0Normalize(&D_005F3400[i], &D_005F3400[i]);
        if (0) {
            D_005F3400[i].x = 0.0f;
        }
    }
    if (D_0039C2F8 == 1) {
        vu0UnitMatrix(&m);
        vu0Micro70(&m, &m, 0.69813174f);
        for (i = 0; i < 4; i++) {
            vu0ApplyMatrix(&D_005F3400[i], &m, &D_005F3400[i]);
        }
        for (; i < 8; i++) {
            D_005F3400[i].x = 20.0f + (D_0036FAA0[0].a + (rx / 65535.0f) * (f32)(t346_rand() % 0xFFFF));
            D_005F3400[i].y = 100.0f;
            D_005F3400[i].z = 20.0f + (D_0036FAB0[0].a + (rz / 65535.0f) * (f32)(t346_rand() % 0xFFFF));
            D_005F3400[i].w = 0.0f;
            vu0Normalize(&D_005F3400[i], &D_005F3400[i]);
            if (0) {
                D_005F3400[i].x = 0.0f;
            }
        }
    }
    if (D_0039C2F8 == 0) {
        f = 3000.0f;
    } else {
        f = 1000.0f;
    }
    if (D_004E2F70[0] & 2) {
        n = 2;
    } else {
        n = 1;
    }
    for (i = 0; i < n; i++) {
        D_0039C800[i] = func_00102D80(0x10, 0x12C0);
        D_0039C810[i] = func_00102D80(0x10, 0xCC0);
        func_00346AF0(D_0039C800[i], D_0039C810[i], D_0039C2F8, f);
    }
    for (i = 0; i < 2; i++) {
        D_0039C7F8[i] = 0;
    }
}

/* every particle back to its fade-in step */
//@ func_00347440 0x347440
void func_00347440(void) {
    int s;
    int i;
    for (s = 0; s < 2; s++) {
        T346Pt *p = D_0039C800[s];
        if (p) {
            for (i = 0; i < 100; i++) {
                p->f28 = i % 10;
                p->f2C = -2;
                p++;
            }
        }
    }
}

/* stop: free both blocks of each side */
//@ func_00347570 0x347570
void func_00347570(void) {
    int s;
    for (s = 0; s < 2; s++) {
        if (D_0039C800[s]) {
            func_00102E90(D_0039C800[s]);
            D_0039C800[s] = 0;
        }
        if (D_0039C810[s]) {
            func_00102E90(D_0039C810[s]);
            D_0039C810[s] = 0;
        }
        D_0039C7F8[s] = 0;
    }
}

/* step by t: per side with particles, the camera (D_004E2F70 & 0x100000: ev_config's camera
   D_0058D380), the roof flag D_0039C7F8[side] (a ray from the camera's target along its view,
   then the two func_00190910 tests), the ground height (with the 0x100000 flag func_001DF460's,
   else the ground under the eye); each particle falls along its direction D_005F3400[i % 8], wraps
   around the square of side `range` in front of the camera, and respawns at its head once b.y
   passes f20 + 1200 (the fade counter: down to -2 under a roof, up to f28 with the 0x100000
   flag, else = f28).
   (batch 179: the four bounds as locals before the loop - their registers; the vectors declared
   w, d, v, r for the frame layout; `p->f28 > p->f2C`, `p->f2C > -2` for the load order) */
//@ func_00347600 0x347600
void func_00347600(f32 t) {
    QVec w;
    QVec d;
    QVec v;
    T346Ray r;
    f32 xz[2];
    f32 range;
    f32 y;
    f32 h;
    T346Cam *c;
    T346Pt *p;
    f32 x0, x1, z0, z1;
    int s;
    int i;
    if (D_0039C2F8 == 0) {
        range = 3000.0f;
    } else {
        range = 1000.0f;
    }
    for (s = 0; s < 2; s++) {
        if (D_0039C800[s]) {
            if (D_004E2F70[0] & 0x100000) {
                c = D_0058D380[0] + s;
            } else {
                c = (T346Cam *)&D_004C4130[s];
            }
            vu0SubVector(&v, &c->at, &c->eye);
            vu0AddVector(&v, &c->at, &v);
            func_00191510(xz, &v);
            r.a = &c->at;
            r.b = &v;
            r.f08 = 0;
            r.f0C = 30.0f;
            r.f10 = 100.0f;
            func_001FB4C0(&r);
            if (func_0018C5C0(xz) && !r.f18.b) {
                if (func_00190910(&v, 0x100) && func_00190910(&c->at, 0x100)) {
                    D_0039C7F8[s] = 1;
                } else {
                    D_0039C7F8[s] = 0;
                }
            } else {
                if (func_00190910(&c->at, 0x100)) {
                    D_0039C7F8[s] = 1;
                } else {
                    D_0039C7F8[s] = 0;
                }
            }
            p = D_0039C800[s];
            vu0SubVector(&d, &c->at, &c->eye);
            if (D_004E2F70[0] & 0x100000) {
                y = func_001DF460(s)->y;
            } else {
                y = func_003433F0(&c->eye);
            }
            d.y = 0.0f;
            vu0Normalize(&d, &d);
            vu0ScaleVector(&d, &d, range);
            vu0AddVector(&d, &d, &c->eye);
            h = 0.5f * range;

            x0 = d.x - h;
            x1 = d.x + h;
            z0 = d.z - h;
            z1 = d.z + h;
            for (i = 0; i < 100; i++) {
                vu0ScaleVector(&w, &D_005F3400[i % 8], t * (p->f24 * D_0036FA90[D_0039C2F8].a));
                vu0AddVector(&p->b, &p->b, &w);
                if (p->a.x < x0) {
                    p->a.x += range;
                } else if (!(p->a.x <= x1)) {
                    p->a.x -= range;
                }
                if (p->a.z < z0) {
                    p->a.z += range;
                } else if (!(p->a.z <= z1)) {
                    p->a.z -= range;
                }
                if (p->b.x < x0) {
                    p->b.x += range;
                } else if (!(p->b.x <= x1)) {
                    p->b.x -= range;
                }
                if (p->b.z < z0) {
                    p->b.z += range;
                } else if (!(p->b.z <= z1)) {
                    p->b.z -= range;
                }
                p->a.y = y - 1200.0f;
                if (!(p->b.y <= 1200.0f + p->f20)) {
                    vu0CopyVector(&p->b, &p->a);
                    p->f20 = p->b.y;
                    if (D_0039C7F8[s]) {
                        if (p->f2C > -2) {
                            p->f2C--;
                        }
                    } else if (D_004E2F70[0] & 0x100000) {
                        if (p->f28 > p->f2C) {
                            p->f2C++;
                        }
                    } else {
                        p->f2C = p->f28;
                    }
                }
                p++;
            }
        }
    }
}

/* the points of this frame's packet: hidden ones far away (the SPR vector 0xC0, y = 1e6) */
//@ func_00347B30 0x347B30
static void func_00347B30(int s) {
    int i;
    T346Pt *p = D_0039C800[s];
    T346Pkt *q = D_0039C810[s];
    for (i = 0; i < 100; i++, p++) {
        if (p->f2C < 0 || p->f2C < p->f28) {
            vu0CopyVector(&q[SPR(int, 0x150)].v[i], (void *)0x700000C0);
            q[SPR(int, 0x150)].v[i].y = 1000000.0f;
        } else {
            vu0CopyVector(&q[SPR(int, 0x150)].v[i], &p->b);
        }
    }
}

/* the VU1 microprogram */
//@ func_00347C30 0x347C30
static void func_00347C30(void) {
    PKTDMA(0x50000000, (u32)D_0035BCA0);
    PKT32(0x13000000);
    PKT32(0);
}

/* the fall directions, the colour and the size to VU1 */
//@ func_00347C80 0x347C80
static void func_00347C80(u8 a) {
    QVec *v;
    f32 *f;
    int i;
    PKTDMA(0x1000000A, 0);
    PKT32(0x13000000);
    PKT32(0x6C0A0000);
    v = SPR(QVec *, 0x158);
    for (i = 0; i < 8; i++) {
        vu0CopyVector(v, &D_005F3400[i]);
        v++;
    }
    SPR(QVec *, 0x158) = v;
    PKT32(0xFF);
    PKT32(0xFF);
    PKT32(0xFF);
    PKT32(a);
    f = SPR(f32 *, 0x158);
    f[0] = D_0036FA90[D_0039C2F8].a * D_0036FA90[D_0039C2F8].b;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[3] = 0.0f;
    SPR(f32 *, 0x158) = f + 4;
}

/* two matrices to VU1 */
//@ func_00347D90 0x347D90
static void func_00347D90(T346Mat *a, T346Mat *b) {
    T346Mat *m;
    PKTDMA(0x10000008, 0);
    PKT32(0x13000000);
    PKT32(0x6C080010);
    m = SPR(T346Mat *, 0x158);
    vu0CopyMatrix(m, a);        /* the increments as statements (MotionManager.c's m++ in */
    m++;                        /* the argument forms each end pointer before the copy) */
    vu0CopyMatrix(m, b);
    m++;
    SPR(T346Mat *, 0x158) = m;
}

/* two words of a DMA tag; as an inline its arguments are computed before the SPR read */
static inline void t346_dma(u32 w0, u32 w1) {
    u32 *p = PKT_SP;
    p[0] = w0;
    p[1] = w1;
    PKT_SP = p + 2;
}

/* one draw per tile of the area: the camera matrices moved by the tile's offset, then this
   frame's packet of side s (the tile pointer as its own local keeps the register order) */
//@ func_00347E30 0x347E30
static void func_00347E30(int s) {
    T346Mat m;
    T346Mat a;
    T346Mat b;
    QVec t;
    f32 f;
    int i;
    int n;
    if (D_0039C2F8 == 0) {
        f = 3000.0f;
        D_0039C818 = D_0036FAC0;
        n = 4;
    } else {
        f = 1000.0f;
        D_0039C818 = D_0036FB50;
        n = 9;
    }
    for (i = 0; i < n; i++) {
        QVec *o = &D_0039C818[i];
        vu0ScaleVector(&t, o, f);
        vu0UnitMatrix(&m);
        vu0AddVector(&m.r[3], &m.r[3], &t);
        vu0MulMatrix(&a, &T346_CAM->mC0, &m);
        vu0MulMatrix(&b, &T346_CAM->m100, &m);
        func_00347D90(&b, &a);
        t346_dma(0x30000066, (u32)&D_0039C810[s][SPR(int, 0x150)]);
        PKT32(0);
        PKT32(0);
        PKTDMA(0x10000000, 0);
        PKT32(0x11000000);
        PKT32(0x14000000);
    }
}

/* draw side s: the work frame of tu_00342260 (func_00343150 / func_003431D0) with a sprite
   pass, the particles' points (func_00347B30) and one pass per tile, then (single screen) a
   second sprite pass with the tile passes again at the kind's alpha; z writes back on */
//@ func_00348050 0x348050
void func_00348050(int a) {
    u64 *q;
    if (D_0039C2FC) {
        SPR(u32 *, 0x158) = func_00343150(SPR(u32 *, 0x158));
        PKTDMA(0x10000005, 0);
        PKT32(0x13000000);
        PKT32(0x50000005);
        q = SPR(u64 *, 0x158);
        q[0] = 0x1000000000008004;
        q[1] = 0xE;
        q[2] = (u64)func_00106D10(0x200) << 26 | 0x20800 | (u64)func_00106D10(0xE0) << 30 | 0x400000000;
        q[3] = 6;
        q[4] = SCE_GS_SET_ZBUF(func_00100FB0(), 0x3A, 1);
        q[5] = 0x4E;
        q[6] = 0x44;
        q[7] = 0x42;
        q[8] = 0x30003;
        q[9] = 0x47;
        SPR(u64 *, 0x158) = q + 10;
        func_00343290(0x116, 0x80, 0x7C0, 0x7C0, 0x840, 0x840, 0, 0, 0x200, 0xE0);
        SPR(u32 *, 0x158) = func_003431D0(SPR(u32 *, 0x158));
        PKTDMA(0x10000003, 0);
        PKT32(0x13000000);
        PKT32(0x50000003);
        q = SPR(u64 *, 0x158);
        q[0] = 0x1000000000008002;
        q[1] = 0xE;
        q[2] = 0x40;
        q[3] = 0x42;
        q[4] = 0x31001;
        q[5] = 0x47;
        SPR(u64 *, 0x158) = q + 6;
        func_00343290(0x46, 0, 0x700, 0x790, 0x900, 0x870, 0, 0, 0, 0);
        func_00347B30(a);
        func_00347C30();
        func_00347C80(0x80);
        func_00347E30(a);
        if (!(D_004E2F70[0] & 2)) {
            PKTDMA(0x10000004, 0);
            PKT32(0x13000000);
            PKT32(0x50000004);
            q = SPR(u64 *, 0x158);
            q[0] = 0x1000000000008003;
            q[1] = 0xE;
            q[2] = (u64)func_00106D10(0x80) << 26 | 0x9320 | (u64)func_00106D10(0x80) << 30 | 0x400000000;
            q[3] = 6;
            q[4] = 0x44;
            q[5] = 0x42;
            q[6] = 0x3C003;
            q[7] = 0x47;
            SPR(u64 *, 0x158) = q + 8;
        }
        func_00343290(0x156, 0x80, 0x700, 0x790, 0x900, 0x870, 0, 0, 0x80, 0x80);
        PKTDMA(0x10000003, 0);
        PKT32(0x13000000);
        PKT32(0x50000003);
        q = SPR(u64 *, 0x158);
        q[0] = 0x1000000000008002;
        q[1] = 0xE;
        q[2] = 0x44;
        q[3] = 0x42;
        q[4] = 0x30003;
        q[5] = 0x47;
        SPR(u64 *, 0x158) = q + 6;
        func_00347C80(D_0039C308[D_0039C2F8]);
        func_00347E30(a);
        PKTDMA(0x10000004, 0);
        PKT32(0x13000000);
        PKT32(0x50000004);
        q = SPR(u64 *, 0x158);
        q[0] = 0x1000000000008003;
        q[1] = 0xE;
        q[2] = SCE_GS_SET_ZBUF(func_00100FB0(), 0x3A, 0);
        q[3] = 0x4E;
        q[4] = 0x44;
        q[5] = 0x42;
        q[6] = 0x5000B;
        q[7] = 0x47;
        SPR(u64 *, 0x158) = q + 8;
    }
}
