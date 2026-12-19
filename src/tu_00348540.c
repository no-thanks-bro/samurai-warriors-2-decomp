/* tu_00348540: written from scratch in staging (batch 178, harness only). The file map's row
   0x348540-0x3498E0 (11 functions); boundary: docs/notes/batch178.md, "Unit boundary".

   The third effect system of the stage's weather layer (tu_00342260.c starts it with byte 2
   of its stage table D_0036F370): 120 drops per player in front of the camera (rain), drawn
   by the VU1 microprogram D_0035C3A0 as six quads each (D_0036FC60). func_003488E0 starts it
   (a drop block of 0x1E00 and a packet block of 2 x 0x1680 per player), func_003489A0 ends
   it, func_00348A30 steps it, func_00349590 draws one side.

   Data: the unit's .data (0x36FBE0-0x36FCC0) and .sbss (0x39C820-0x39C840; batch 179: the
   file map's row ended at 0x39C844, but D_0039C840 is tu_0034B300's) stay extern. */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* QVec, Rec240 D_004C4130, D_0039C4C0, D_004E2F70, D_00377170 */
#include "linkdata.h"       /* func_00102D80 / func_00102E90 */
#include "tu_00342260.h"    /* func_003433F0 (batch 179) */
#include "tu_00348540.h"    /* this unit's functions other units call (batch 179) */
#include "vu0.h"

/* ---- types ---- */

/* one drop (0x40) */
typedef struct {
    QVec a;             /* 0x00 the head (respawn point) */
    QVec b;             /* 0x10 the current position */
    QVec d;             /* 0x20 the fall direction (y = 1) */
    f32 f30;            /* 0x30 */
    f32 f34;            /* 0x34 its alpha in the packet */
    f32 f38;            /* 0x38 the height it started at */
    int f3C;            /* 0x3C */
} T348Pt;

/* one point of a packet (0x30): DMA tag + VIF codes, the point, the end codes */
typedef struct {
    u32 tag[4];         /* 0x00 */
    QVec v;             /* 0x10 (w = the drop's alpha) */
    u32 end[4];         /* 0x20 */
} T348Ent;

/* one packet of 120 points (0x1680) */
typedef struct {
    T348Ent e[120];
} T348Pkt;

typedef struct {
    QVec r[4];
} T348Mat;

/* a camera (the 0x240 records of D_004C4130; tu_001DEA00.c's TdeCam) */
typedef struct {
    u8 pad000[0xC0];
    T348Mat mC0;        /* 0x0C0 world -> screen */
    T348Mat m100;       /* 0x100 world -> clip */
    T348Mat m140;       /* 0x140 */
    u8 pad180[0x40];
    QVec eye;           /* 0x1C0 */
    QVec at;            /* 0x1D0 */
    u8 pad1E0[0x60];
} T348Cam;

/* ---- data ---- */

extern QVec D_0036FBE0[4];      /* .data the quad's corners */
extern QVec D_0036FC20[4];      /* .data the quad's texture corners */
extern QVec D_0036FC60[6];      /* .data six quad offsets */
extern u32 D_0039C820[2];       /* .sbss per side: 0..120, +1 while func_00190910(camera target) holds, else -4 (u32: sltiu) */
extern T348Pt *D_0039C828[2];   /* .sbss per side: the drops */
extern T348Pkt *D_0039C830[2];  /* .sbss per side: the packets (two per side, by frame) */
extern u64 D_00368BA0[];        /* .data (in effect.c's .data row) TEX0 of the drop */
extern u8 D_0035C3A0[];         /* the VU1 microprogram */
extern T348Cam *D_0058D380[];   /* .bss ev_config.c's camera pointer (tu_001DEA00.c) */
extern f32 D_004C42F4[];        /* .bss camera 0's eye.y (D_004C4130[0] + 0x1C4; the asm's label,
                                   used by the parked func_00348540) */

/* ---- callees ---- */

int func_00190910(void *pos, int mask);         /* tu_00190780 (asm; StgAmbient.c) */
QVec *func_001DF460(int c);                     /* tu_001DEA00.c (StgAmbient.c) */
/* func_003433F0: tu_00342260.h (batch 179) */

/* ---- this unit ---- */

void func_00348540(T348Pt *p, T348Pkt *k);
/* func_003488E0 / 89A0 / 8A30 / 9590: include/tu_00348540.h */

/* DMA packet write pointer at SPR 0x158 (as StgTexture.c / MotionManager.c) */
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) ((u64)(zbp) | ((u64)(psm) << 24) | ((u64)(zmsk) << 32))

/* the scratchpad LCG (0x7000015C) */
static inline u32 t348_rand(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* two words of a DMA tag; as an inline its arguments are computed before the SPR read */
static inline void t348_dma(u32 w0, u32 w1) {
    u32 *p = PKT_SP;
    p[0] = w0;
    p[1] = w1;
    PKT_SP = p + 2;
}

#define T348_CAM ((T348Cam *)D_0039C4C0)

/* the drops of one side in front of camera 0, and its two packets (func_003488E0) */
/* func_00348540: NON-MATCHING (97.8% (register numbering: two hoisted temps)), best attempt in nonmatching/tu_00348540/func_00348540.c */
/* func_00348540 (tu_00348540, 0x3A0) - MATCH, batch 288 (study): the parked file's best version with a u32 local r that holds two rolls - the d.x roll (`r = t348_rand() % 0xFFFF; e->d.x = (20.0f / 65535.0f) * r;`) and the 0xF4 roll in its own statement before the scale (`r = t348_rand() % 0xF4; vu0ScaleVector(&t, &e->d, 4.5f * r);`): with two definitions r is not substituted back into the argument, so the hoisted 0xF4 is numbered (and hoisted) before &t (tools/regwhatif.py: r110 after r115). Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00348540.c --variants staging/fixes/tu_00348540__func_00348540.c */
/* func_00348540 (0x348540, 0x3A0, tu_00348540) - PARKED, batch 178: best 97.8% (5 bad, 229 /
 * 229; batch 231 wrote in study 232's form - the inner loop's n / q / f declared at the function
 * head, n first and the outer counter j last; the older form `b178` below: 94.3%, 13 bad).
 * Left (study 232, docs/notes/batch232.md): the 0xF4 divisor and &t (t6 / t5 in the original,
 * swapped here), both hoisted out of the first loop - compiler temps; the roll as its own
 * u32 / f32 statement, t in the loop body, a `QVec *tp = &t` pointer and i / e / t orders
 * gave 97.8% at best.
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00348540.c --variants nonmatching/tu_00348540/func_00348540.c
 * Diff class: register numbering of two pairs (no instruction differs otherwise). The
 * original keeps the 0xF4 divisor in t6 and &t in t5 (here swapped) and the packet loop's j in
 * t3 and its counter in t6 (here swapped). Study 224 (docs/notes/batch224.md, member 7; written
 * in here in batch 223): the first loop as `for (e = p, i = 0; ...)` fixes the third pair (the
 * original copies e = p before i = 0) for 12 declaration orders: 93.4% -> 94.3%; the second
 * loop's counter as a reuse of i (a later web) gave 90.0%. What made it 93.4%: camera 0's eye.y read
 * through the label D_004C42F4 (`extern f32 D_004C42F4[]`; the cast of D_004C4130 hoists the
 * whole address, 57%), the packet loop over a T348Ent pointer (q->e[i] with a 0x30 stride is
 * not strength-reduced, 83.6%), and a second drop pointer and counter for that loop (e reused
 * gave 92.1%). Tried as well: 120 declaration orders, an inline packet writer, the 0xF4 roll
 * in its own statement (f32 / u32 local), `e = p, i = 0` in either loop (batch 178, with other
 * declaration orders); the pragma sweep (57
 * settings) moved nothing upward. */


//@ func_00348540 0x348540
void func_00348540(T348Pt *p, T348Pkt *k) {
    int i;
    T348Pt *e;
    int n;          /* the inner loop's locals at the head, n first ... */
    T348Ent *q;
    T348Pt *f;
    int j;          /* ... and the outer counter last (study 232) */
    QVec t;
    u32 r;
    for (e = p, i = 0; i < 120; i++, e++) {
        e->a.x = (1000.0f / 65535.0f) * (t348_rand() % 0xFFFF) - 500.0f;
        e->a.z = (1000.0f / 65535.0f) * (t348_rand() % 0xFFFF) - 500.0f;
        e->a.y = D_004C42F4[0] - 500.0f;
        e->a.w = 1.0f;
        vu0CopyVector(&e->b, &e->a);
        e->f38 = e->a.y;
        r = t348_rand() % 0xFFFF;
        e->d.x = (20.0f / 65535.0f) * r;
        e->d.z = (10.0f / 65535.0f) * (t348_rand() % 0xFFFF) - 5.0f;
        e->d.y = 50.0f;
        e->d.w = 0.0f;
        vu0Normalize(&e->d, &e->d);
        e->d.y = 1.0f;
        r = t348_rand() % 0xF4;
        vu0ScaleVector(&t, &e->d, 4.5f * r);
        vu0AddVector(&e->b, &e->b, &t);
        e->f30 = 0.0f;
    }
    for (j = 0; j < 2; j++) {
        q = k[j].e;
        f = p;
        for (n = 0; n < 120; n++, f++, q++) {
            q->tag[0] = 0;
            q->tag[1] = 0;
            q->tag[2] = 0x13000000;
            q->tag[3] = 0x6C010017;
            vu0CopyVector(&q->v, &f->b);
            q->end[0] = 0;
            q->end[1] = 0;
            q->end[2] = 0;
            q->end[3] = 0x14000000;
        }
    }
}

/* start: a drop block and a packet block per side (two sides in split screen) */
//@ func_003488E0 0x3488E0
void func_003488E0(int k) {
    int n;
    int s;
    if (D_004E2F70[0] & 2) {
        n = 2;
    } else {
        n = 1;
    }
    for (s = 0; s < n; s++) {
        D_0039C828[s] = func_00102D80(0x10, 0x1E00);
        D_0039C830[s] = func_00102D80(0x10, 0x2D00);
        func_00348540(D_0039C828[s], D_0039C830[s]);
        D_0039C820[s] = 0;
    }
}

/* stop: free both blocks of each side */
//@ func_003489A0 0x3489A0
void func_003489A0(void) {
    int s;
    for (s = 0; s < 2; s++) {
        if (D_0039C828[s]) {
            func_00102E90(D_0039C828[s]);
            D_0039C828[s] = 0;
        }
        if (D_0039C830[s]) {
            func_00102E90(D_0039C830[s]);
            D_0039C830[s] = 0;
        }
        D_0039C820[s] = 0;
    }
}

/* step by t (the twin of tu_00346AD0.c's func_00347600): per side with drops, the camera, the
   counter D_0039C820[side] (up to 120 while func_00190910 holds for the camera's target, else
   down by 4) sets the alpha limit `a`; the ground height as there; each drop falls along its
   direction (x / z half again), wraps around the 1000-unit square in front of the camera
   (x / z of its position: f30 = 0), respawns at its head once b.y passes f38 + 1000 (f30 = 0;
   else f30 += t), and gets its alpha
   f34 from its age f30 and its distance to the ground, clamped to [0, a].
   (batch 179: `int s;` declared before `T348Pt *p;` for their s-registers; the clamps as
   `x = (x > k) ? k : x` - the store before the test and again at the join) */
//@ func_00348A30 0x348A30
void func_00348A30(f32 t) {
    QVec w;
    QVec d;
    T348Cam *c;
    int s;
    T348Pt *p;
    f32 a;
    f32 y;
    f32 m;
    f32 x0, x1, z0, z1;
    int i;
    for (s = 0; s < 2; s++) {
        p = D_0039C828[s];
        if (p) {
            if (D_004E2F70[0] & 0x100000) {
                c = D_0058D380[0] + s;
            } else {
                c = (T348Cam *)&D_004C4130[s];
            }
            if (func_00190910(&c->at, 0x100)) {
                D_0039C820[s]++;
                D_0039C820[s] = (D_0039C820[s] > 120) ? 120 : D_0039C820[s];
            } else if (D_0039C820[s]) {
                if (D_0039C820[s] > 4) {
                    D_0039C820[s] -= 4;
                } else {
                    D_0039C820[s] = 0;
                }
            }
            if (D_0039C820[s]) {
                a = 128.0f * (1.0f - (f32)D_0039C820[s] / 120.0f);
            } else {
                a = 128.0f;
            }
            vu0SubVector(&d, &c->at, &c->eye);
            if (D_004E2F70[0] & 0x100000) {
                y = func_001DF460(s)->y;
            } else {
                y = func_003433F0(&c->eye);
            }
            d.y = 0.0f;
            vu0Normalize(&d, &d);
            vu0ScaleVector(&d, &d, 1000.0f);
            vu0AddVector(&d, &d, &c->eye);
            x0 = d.x - 500.0f;
            x1 = 500.0f + d.x;
            z0 = d.z - 500.0f;
            z1 = 500.0f + d.z;
            for (i = 0; i < 120; i++) {
                vu0ScaleVector(&w, &p->d, 4.5f * t);
                w.x += 1.5f * (p->d.x * t);
                w.z += 1.5f * (p->d.z * t);
                vu0AddVector(&p->b, &p->b, &w);
                if (p->a.x < x0) {
                    p->a.x += 1000.0f;
                } else if (!(p->a.x <= x1)) {
                    p->a.x -= 1000.0f;
                }
                if (p->a.z < z0) {
                    p->a.z += 1000.0f;
                } else if (!(p->a.z <= z1)) {
                    p->a.z -= 1000.0f;
                }
                if (p->b.x < x0) {
                    p->b.x += 1000.0f;
                    p->f30 = 0.0f;
                } else if (!(p->b.x <= x1)) {
                    p->b.x -= 1000.0f;
                    p->f30 = 0.0f;
                }
                if (p->b.z < z0) {
                    p->b.z += 1000.0f;
                    p->f30 = 0.0f;
                } else if (!(p->b.z <= z1)) {
                    p->b.z -= 1000.0f;
                    p->f30 = 0.0f;
                }
                p->a.y = y - 1000.0f;
                m = 1000.0f + p->f38;
                if (!(p->b.y <= m)) {
                    vu0CopyVector(&p->b, &p->a);
                    p->f38 = p->b.y;
                    p->f30 = 0.0f;
                } else {
                    p->f30 += t;
                }
                p->f34 = 128.0f * (p->f30 / 16.0f);
                p->f34 = (p->f34 > 128.0f) ? 128.0f : p->f34;
                if (50.0f > m - p->b.y) {
                    p->f34 = 128.0f * ((m - p->b.y) / 50.0f);
                    p->f34 = (p->f34 > 128.0f) ? 128.0f : p->f34;
                }
                p->f34 = (0.0f > p->f34) ? 0.0f : p->f34;
                p->f34 = (a > p->f34) ? p->f34 : a;
                p++;
            }
        }
    }
}

/* the points of this frame's packet, with each drop's alpha as w */
//@ func_00348F70 0x348f70
static void func_00348F70(int s) {
    int i;
    T348Pt *p;
    T348Pkt *q;
    p = D_0039C828[s];
    q = D_0039C830[s];
    for (i = 0; i < 120; i++, p++) {
        vu0CopyVector(&q[SPR(int, 0x150)].e[i].v, &p->b);
        q[SPR(int, 0x150)].e[i].v.w = p->f34;
    }
}

/* the VU1 microprogram */
//@ func_00349010 0x349010
static void func_00349010(void) {
    PKTDMA(0x50000000, (u32)D_0035C3A0);
    PKT32(0x13000000);
    PKT32(0);
}

/* the quad's corners and texture corners, the colour, the GIF tag to VU1 */
//@ func_00349060 0x349060
static void func_00349060(void) {
    QVec *v;
    u64 *q;
    int i;
    PKTDMA(0x1000000A, 0);
    PKT32(0x13000000);
    PKT32(0x6C0A0000);
    v = SPR(QVec *, 0x158);
    for (i = 0; i < 4; i++) {
        vu0CopyVector(v++, &D_0036FBE0[i]);
    }
    SPR(QVec *, 0x158) = v;
    for (i = 0; i < 4; i++) {
        vu0CopyVector(v++, &D_0036FC20[i]);
    }
    SPR(QVec *, 0x158) = v;
    PKT32(0x80);
    PKT32(0x80);
    PKT32(0x80);
    PKT32(0x80);
    q = SPR(u64 *, 0x158);
    q[0] = 0x302E400000008004;
    q[1] = 0x412;
    SPR(u64 *, 0x158) = q + 2;
}

/* three matrices to VU1 */
//@ func_00349190 0x349190
static void func_00349190(T348Mat *a, T348Mat *b, T348Mat *c) {
    T348Mat *m;
    PKTDMA(0x1000000C, 0);
    PKT32(0x13000000);
    PKT32(0x6C0C000B);
    m = SPR(T348Mat *, 0x158);
    vu0CopyMatrix(m, a);
    m++;
    vu0CopyMatrix(m, b);
    m++;
    vu0CopyMatrix(m, c);
    m++;
    SPR(T348Mat *, 0x158) = m;
}

/* one quad offset to VU1 */
//@ func_00349260 0x349260
static void func_00349260(QVec *v) {
    QVec *q;
    PKTDMA(0x10000001, 0);
    PKT32(0x13000000);
    PKT32(0x6C01000A);
    q = SPR(QVec *, 0x158);
    vu0CopyVector(q++, v);
    SPR(QVec *, 0x158) = q;
}

/* the 120 points of this frame's packet, one DMA reference each */
//@ func_003492C0 0x3492C0
static void func_003492C0(T348Pt *p, T348Pkt *k) {
    int i;
    for (i = 0; i < 120; i++) {
        t348_dma(0x30000003, (u32)&k[SPR(int, 0x150)].e[i]);
        PKT32(0);
        PKT32(0);
    }
}

/* draw side s: z test and the drop's texture, the camera's view turned to face the drops,
   the microprogram, then the 120 points once per quad offset; z writes back on */
//@ func_00349590 0x349590
void func_00349590(int s) {
    T348Mat m;
    QVec d;
    u64 *q;
    int i;
    PKTDMA(0x10000005, 0);
    PKT32(0x13000000);
    PKT32(0x50000005);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008004;
    q[1] = 0xE;
    q[2] = SCE_GS_SET_ZBUF(func_00100FB0(), 0x3A, 1);
    q[3] = 0x4E;
    q[4] = D_00368BA0[0];
    q[5] = 6;
    q[6] = 0x48;
    q[7] = 0x42;
    q[8] = 0x5000B;
    q[9] = 0x47;
    SPR(u64 *, 0x158) = q + 10;
    func_00348F70(s);
    vu0SubVector(&d, &T348_CAM->at, &T348_CAM->eye);
    vu0UnitMatrix(&m);
    vu0OuterProduct(&m.r[0], &d, &D_00377170);
    vu0OuterProduct(&m.r[1], &m.r[0], &d);
    vu0Normalize(&m.r[0], &m.r[0]);
    vu0Normalize(&m.r[1], &m.r[1]);
    vu0Normalize(&m.r[2], &d);
    func_00349010();
    func_00349060();
    func_00349190(&m, &T348_CAM->m100, &T348_CAM->m140);
    for (i = 0; i < 6; i++) {
        func_00349260(&D_0036FC60[i]);
        func_003492C0(D_0039C828[s], D_0039C830[s]);
    }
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
