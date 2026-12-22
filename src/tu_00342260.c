/* tu_00342260: a C unit since batch 173 (written from scratch in staging, batch 174). The file map's row
   0x342260-0x343710 (15 functions); boundary: docs/notes/batch174.md, "Unit boundary".

   The stage's weather / sky layer: the per-stage switch table D_0036F370 (167 four-byte
   entries, indexed by the stage id kept in D_0039C2F4; 0xA7 = none) picks which of the
   three effect systems run - byte 2 != 1: tu_00348540 (func_003488E0 / 89A0 / 8A30 / 9590),
   byte 1 != 2: tu_00346AD0 (func_00346ED0 / 7570 / 7600 / 8050), byte 0 != 6: this unit's
   own screen layer (func_00342A70 / 2A80 set its kind D_0039C2F0; func_00342A90 /
   func_00342FA0 draw it, the second with the z buffer). func_00342260 places a point
   30000 units from the camera along the stage's direction vector D_0036E8C0[f2].

   Data: D_0036E800 / D_0036E8C0 / D_0036F330 / D_0036F370 (the unit's .data row
   0x36E800-0x36F610, game tables) stay extern; the two .sdata words D_0039C2F0 / D_0039C2F4
   (0x39C2F0-0x39C2F8) are defined here with their values. */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* QVec, Rec240 D_004C4130, Info64 D_004C7844, stg_cur, D_004E2DC0, D_004E2F70, func_00106D10 */
#include "tu_00342260.h"    /* this unit's functions other units call (batch 173) */
#include "tu_00346AD0.h"    /* func_00346ED0 / 7570 / 7600 / 8050 (batch 179) */
#include "tu_00348540.h"    /* func_003488E0 / 89A0 / 8A30 / 9590 (batch 179) */
#include "vu0.h"

/* ---- data ---- */

/* one byte per effect system, 1 / 2 / 6 = off (see the header); f3 unused here */
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} T342Stg;

/* the screen layer's quads per kind (D_0039C2F0): two entries of 0x10 */
typedef struct {
    f32 size;           /* 0x0 half size of the quad */
    u8 rgba[4];         /* 0x4 colour */
    u8 pad8[8];
} T342Ent;
typedef struct {
    T342Ent e[2];
} T342Kind;

extern T342Kind D_0036E800[];    /* .data per kind (func_003423D0) */
extern QVec D_0036E8C0[];       /* .data stage direction vectors (Info64.f2 picks one) */
extern u32 D_0036F330[4][4];   /* .data the ST words of the four corners */
extern T342Stg D_0036F370[];    /* .data 0xA7 entries */
extern u64 D_003689F0[];        /* .data TEX0 per texture id (effect.c) */
extern int D_0039C3F0;          /* .sbss tu_00100DE0_gs_dma: odd field (tu_00234E40.c) */

int D_0039C2F0 = 6;             /* .sdata screen layer kind */
int D_0039C2F4 = 0xA7;          /* .sdata current stage id (0xA7 = none) */

/* ---- callees ---- */

float func_001FA700(void *p);   /* SecretsScene.c: ground height under p */
/* tu_00348540: start (gets the kind byte: 343410 loads it into $a0), end, step, draw (gets
   the caller's first argument: 3435A0 keeps it in $a0 over the test) - include/tu_00348540.h;
   tu_00346AD0: the same four for the second system - include/tu_00346AD0.h (batch 179) */

/* ---- this unit ---- */

void func_00342260(int side, QVec *out);
static void func_003423D0(void);
static void func_00342A70(int k);
static void func_00342A80(void);
static void func_00342A90(void);
static void func_00342FA0(void);
/* func_00343150 / 31D0 / 3290 / 33F0 (batch 179) and func_00343410 / 34B0 / 3530 / 35A0 /
   3660: include/tu_00342260.h */

/* packet steps (as tu_00234E40.c) */
static inline u64 *t342_ad(u64 *q, u64 d, u64 a) {
    q[0] = d;
    q[1] = a;
    return q + 2;
}

static inline u32 *t342_w2(u32 *p, u32 a, u32 b) {
    p[0] = a;
    p[1] = b;
    return p + 2;
}

/* a clip-space point outside -w..w on any axis (the second test as !(x <= w): c.le.s;
   `w < x` gives c.lt.s / bc1f) */
static inline int t342_out(QVec *v) {
    f32 w = v->w;
    if (v->x < -w || !(v->x <= w)) {
        return 1;
    }
    if (v->y < -w || !(v->y <= w)) {
        return 1;
    }
    if (v->z < -w || !(v->z <= w)) {
        return 1;
    }
    return 0;
}

/* DMA packet write pointer at SPR 0x158 (as StgTexture.c / MotionManager.c) */
#define PKT_SP SPR(u32 *, 0x158)
#define PKT32(v) (*PKT_SP++ = (v))
#define PKTDMA(w0, w1) do { u32 *_p = PKT_SP; _p[0] = (w0); _p[1] = (w1); PKT_SP = _p + 2; } while (0)
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) ((u64)(zbp) | ((u64)(psm) << 24) | ((u64)(zmsk) << 32))

/* the eye point (camera side + 0x1C0) as the ground point under it, moved 30000 along the
   stage's direction; the source address in two steps (a two-definition local) so that &e is
   formed after side is used and takes $a0 for the copy and the call (batch 173) */
//@ func_00342260 0x342260
void func_00342260(int side, QVec *out) {
    QVec e;
    QVec s;
    QVec n;
    int st;
    u8 *p;
    p = (u8 *)&D_004C4130[side];
    p += 0x1C0;
    vu0CopyVector(&e, p);
    e.y = func_001FA700(&e);
    st = stg_cur();
    if (D_004DEAB0.f4310 == 2) {
        st = 0x54;
    } else if (D_004DEAB0.f4310 == 3) {
        st = 0x55;
    }
    {
        Info64 *r = &D_004C7844[0][st];
        vu0Normalize(&n, &D_0036E8C0[r->f2]);
    }
    vu0ScaleVector(&s, &n, 30000.0f);
    vu0AddVector(out, &e, &s);
}

/* the screen layer: two camera-facing quads (sizes / colours of kind D_0039C2F0) at the
   ground point 30000 along the stage's direction (func_00342260's computation, here for
   the current camera), as triangle strips; a vertex whose last three points include one
   outside the clip volume gets the ADC bit. Locals declared from the highest frame slot
   down; j, vq, tp, p, k declared in that order give their registers; `p += 12` in both
   branches of the ADC store (batch 173) */
//@ func_003423D0 0x3423D0
static void func_003423D0(void) {
    QVec c;
    QVec d;
    QVec m[4];
    QVec w[4];
    QVec v[4];
    QVec quad[2][4];
    QVec t1;
    QVec t2;
    int xyz[4];
    QVec e;
    QVec s;
    QVec n;
        u8 *cam;
        u32 bits;
        int i;
        int st;
        int j;
        QVec *vq;
        u32 *tp;
        u32 *p;
        int k;
    bits = 0;
    cam = D_0039C4C0;
    for (i = 0; i < 2; i++) {
        f32 r = D_0036E800[D_0039C2F0].e[i].size;
        f32 nr = -r;
        quad[i][0].x = nr;
        quad[i][0].y = nr;
        quad[i][0].z = 0.0f;
        quad[i][0].w = 1.0f;
        quad[i][1].x = nr;
        quad[i][1].y = r;
        quad[i][1].z = 0.0f;
        quad[i][1].w = 1.0f;
        quad[i][2].x = r;
        quad[i][2].y = nr;
        quad[i][2].z = 0.0f;
        quad[i][2].w = 1.0f;
        quad[i][3].x = r;
        quad[i][3].y = r;
        quad[i][3].z = 0.0f;
        quad[i][3].w = 1.0f;
    }
    vu0CopyVector(&e, cam + 0x1C0);
    e.y = func_001FA700(&e);
    st = stg_cur();
    if (D_004DEAB0.f4310 == 2) {
        st = 0x54;
    } else if (D_004DEAB0.f4310 == 3) {
        st = 0x55;
    }
    {
        Info64 *r = &D_004C7844[0][st];
        vu0Normalize(&n, &D_0036E8C0[r->f2]);
    }
    vu0ScaleVector(&s, &n, 30000.0f);
    vu0AddVector(&c, &e, &s);
    vu0UnitMatrix(m);
    vu0SubVector(&d, (u8 *)D_0039C4C0 + 0x1D0, (u8 *)D_0039C4C0 + 0x1C0);
    vu0OuterProduct(&m[0], &d, &D_00377170);
    vu0OuterProduct(&m[1], &m[0], &d);
    vu0Normalize(&m[0], &m[0]);
    vu0Normalize(&m[1], &m[1]);
    vu0Normalize(&m[2], &d);
    vu0CopyVector(&m[3], &c);
    vu0MulMatrix(w, cam + 0x100, m);
    vu0MulMatrix(v, cam + 0xC0, m);
    p = SPR(u32 *, 0x158);
    for (j = 0; j < 2; j++) {
        p = t342_w2(p, 0x1000000D, 0);
        p = t342_w2(p, 0x13000000, 0x5000000D);
        p = (u32 *)t342_ad((u64 *)p, 0x302E400000008004, 0x412);
        vq = quad[j];
        tp = D_0036F330[0];
        for (k = 0; k < 4; k++) {
            f32 q = 1.0f;
            vu0ApplyMatrix(&t1, w, vq);
            vu0DivVector(&t1, &t1, t1.w);
            vu0FTOI4Vector(xyz, &t1);
            vu0ApplyMatrix(&t2, v, vq);
            if (t342_out(&t2)) {
                bits |= 1;
            }
            p[0] = tp[0];
            p[1] = tp[1];
            p[2] = *(u32 *)&q;
            p[3] = 0;
            p[4] = D_0036E800[D_0039C2F0].e[j].rgba[0];
            p[5] = D_0036E800[D_0039C2F0].e[j].rgba[1];
            p[6] = D_0036E800[D_0039C2F0].e[j].rgba[2];
            p[7] = D_0036E800[D_0039C2F0].e[j].rgba[3];
            p[8] = xyz[0];
            p[9] = xyz[1];
            p[10] = xyz[2];
                        if (bits & 7) {
                            p[11] = -1;
                            p += 12;
                        } else {
                            p[11] = 0;
                            p += 12;
                        }
            bits <<= 1;
            vq++;
            tp += 4;
        }
    }
    SPR(u32 *, 0x158) = p;
}

//@ func_00342A70 0x342A70
static void func_00342A70(int k) {
    D_0039C2F0 = k;
}

//@ func_00342A80 0x342A80
static void func_00342A80(void) {
    D_0039C2F0 = 6;
}

/* the layer without the z test: z writes masked, three sprite passes (func_00343290) around
   func_003423D0 drawn into the work frame (func_00343150 / func_003431D0), z writes back on */
//@ func_00342A90 0x342A90
static void func_00342A90(void) {
    u64 *q;
    PKTDMA(0x10000004, 0);
    PKT32(0x13000000);
    PKT32(0x50000004);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008003;
    q[1] = 0xE;
    q[2] = SCE_GS_SET_ZBUF(func_00100FB0(), 0x3A, 1);
    q[3] = 0x4E;
    q[4] = 0x44;
    q[5] = 0x42;
    q[6] = 0x30003;
    q[7] = 0x47;
    SPR(u64 *, 0x158) = q + 8;
    func_00343290(0x146, 0, 0x700, 0x790, 0x900, 0x870, 0, 0, 0, 0);
    PKTDMA(0x10000004, 0);
    PKT32(0x13000000);
    PKT32(0x50000004);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008003;
    q[1] = 0xE;
    q[2] = D_003689F0[0];
    q[3] = 6;
    q[4] = 0x48;
    q[5] = 0x42;
    q[6] = 0x7000D;
    q[7] = 0x47;
    SPR(u64 *, 0x158) = q + 8;
    func_003423D0();
    SPR(u32 *, 0x158) = func_00343150(SPR(u32 *, 0x158));
    PKTDMA(0x10000004, 0);
    PKT32(0x13000000);
    PKT32(0x50000004);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008003;
    q[1] = 0xE;
    q[2] = (u64)func_00106D10(0x200) << 26 | 0x20800 | (u64)func_00106D10(0xE0) << 30 | 0x400000000;
    q[3] = 6;
    q[4] = 0x44;
    q[5] = 0x42;
    q[6] = 0x30003;
    q[7] = 0x47;
    SPR(u64 *, 0x158) = q + 8;
    func_00343290(0x116, 0x80, 0x7C0, 0x7C0, 0x840, 0x840, 0, 0, 0x200, 0xE0);
    PKTDMA(0x10000003, 0);
    PKT32(0x13000000);
    PKT32(0x50000003);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008002;
    q[1] = 0xE;
    q[2] = 0x44;
    q[3] = 0x42;
    q[4] = 0x3000D;
    q[5] = 0x47;
    SPR(u64 *, 0x158) = q + 6;
    SPR(u32 *, 0x158) = func_003431D0(SPR(u32 *, 0x158));
    PKTDMA(0x10000002, 0);
    PKT32(0x13000000);
    PKT32(0x50000002);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008001;
    q[1] = 0xE;
    q[2] = (u64)func_00106D10(0x80) << 26 | 0x9320 | (u64)func_00106D10(0x80) << 30 | 0x400000000;
    q[3] = 6;
    SPR(u64 *, 0x158) = q + 4;
    func_00343290(0x156, 0x80, 0x700, 0x790, 0x900, 0x870, 0, 0, 0x80, 0x80);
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

/* the layer with the z buffer: alpha / TEX0 / z test set, func_003423D0, then restored */
//@ func_00342FA0 0x342FA0
static void func_00342FA0(void) {
    u64 *q;
    PKTDMA(0x10000005, 0);
    PKT32(0x13000000);
    PKT32(0x50000005);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008004;  /* GIF tag: nloop 4, eop, A+D */
    q[1] = 0xE;
    q[2] = D_003689F0[0];
    q[3] = 6;                   /* TEX0_1 */
    q[4] = 0x48;
    q[5] = 0x42;                /* ALPHA_1 */
    q[6] = SCE_GS_SET_ZBUF(func_00100FB0(), 0x3A, 1);
    q[7] = 0x4E;                /* ZBUF_1 */
    q[8] = 0x7000D;
    q[9] = 0x47;                /* TEST_1 */
    SPR(u64 *, 0x158) = q + 10;
    func_003423D0();
    PKTDMA(0x10000004, 0);
    PKT32(0x13000000);
    PKT32(0x50000004);
    q = SPR(u64 *, 0x158);
    q[0] = 0x1000000000008003;  /* GIF tag: nloop 3, eop, A+D */
    q[1] = 0xE;
    q[2] = SCE_GS_SET_ZBUF(func_00100FB0(), 0x3A, 0);
    q[3] = 0x4E;                /* ZBUF_1 */
    q[4] = 0x44;
    q[5] = 0x42;                /* ALPHA_1 */
    q[6] = 0x5000B;
    q[7] = 0x47;                /* TEST_1 */
    SPR(u64 *, 0x158) = q + 8;
}

/* FRAME_1 / XYOFFSET_1 for the work frame */
//@ func_00343150 0x343150
u32 *func_00343150(u32 *p) {
    u64 *q;
    p[0] = 0x10000003;
    p[1] = 0;
    p[2] = 0x13000000;
    p[3] = 0x50000003;
    q = (u64 *)(p + 4);
    q = t342_ad(q, 0x1000000000008002, 0xE);
    q = t342_ad(q, 0x20099, 0x4C);
    q = t342_ad(q, 0x00007C0000007C00, 0x18);
    return (u32 *)q;
}

/* FRAME_1 / XYOFFSET_1 back to the screen (y offset by the field) */
//@ func_003431D0 0x3431D0
u32 *func_003431D0(u32 *p) {
    u64 *q;
    p[0] = 0x10000003;
    p[1] = 0;
    p[2] = 0x13000000;
    p[3] = 0x50000003;
    q = (u64 *)(p + 4);
    q = t342_ad(q, 0x1000000000008002, 0xE);
    q = t342_ad(q, 0x80040, 0x4C);
    if (D_0039C3F0) {
        p = (u32 *)t342_ad(q, 0x0000790800007000, 0x18);
    } else {
        p = (u32 *)t342_ad(q, 0x0000790000007000, 0x18);
    }
    return p;
}

static inline u32 *t342_w4(u32 *p, u32 a, u32 b, u32 c, u32 d) {
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    return p + 4;
}

/* Draws one textured rectangle (x0, y0)-(x1, y1) as eight vertical sprite strips, straight into
   the packet at SPR 0x158 */
//@ func_00343290 0x343290
void func_00343290(u64 prim, u8 a, u32 x0, int y0, u32 x1, int y1, u32 u0, int v0, u32 u1,
                   int v1) {
    u32 dx;
    u32 du;
    u32 *p;
    int i;
    u32 ua;                     /* the strip's left and right edge, 12.4 fixed point */
    u32 xa;
    u32 xb;
    u32 ub;
    u32 du16;
    u32 dx16;

    /* the order of these statements sets the registers */
    p = SPR(u32 *, 0x158);
    dx = (x1 - x0) / 8;
    du = (u1 - u0) / 8;
    xb = x0 + dx;
    i = 0;
    ua = u0 << 4;
    xa = x0 << 4;
    du16 = du << 4;
    dx16 = dx << 4;
    ub = (u0 + du) << 4;
    xb <<= 4;
    for (; i < 8; i++) {
        p = t342_w4(p, 0x10000006, 0, 0, 0x50000006);
        /* GIF tag: nloop 1, eop, PRIM, 5 registers: RGBAQ, UV, XYZ2, UV, XYZ2 */
        p = (u32 *)t342_ad((u64 *)p, (prim << 47) | 0x5000400000008001, 0x43431);
        p[0] = 0x80;
        p[1] = 0x80;
        p[2] = 0x80;
        p[3] = a;
        p[4] = ua;
        p[5] = v0 << 4;
        p[6] = 0;
        p[7] = 0;
        ua += du16;
        p[8] = xa;
        p[9] = y0 << 4;
        p[10] = 0;
        p[11] = 0;
        xa += dx16;
        p[12] = ub;
        p[13] = v1 << 4;
        p[14] = 0;
        p[15] = 0;
        ub += du16;
        p[16] = xb;
        p[17] = y1 << 4;
        p[18] = 0;
        p[19] = 0;
        xb += dx16;
        p += 20;
    }
    SPR(u32 *, 0x158) = p;
}

//@ func_003433F0 0x3433F0
f32 func_003433F0(void *p) {
    return func_001FA700(p);
}

/* stage start: k's effect systems on */
//@ func_00343410 0x343410
void func_00343410(int k) {
    T342Stg *e;
    if (k >= 0xA7 || k < 0) {   /* the early return: `bgez` to the body, `b` to the exit */
        return;
    }
    D_0039C2F4 = k;
    e = &D_0036F370[k];
    if (e->f2 != 1) {
        func_003488E0(e->f2);
    }
    if (e->f1 != 2) {
        func_00346ED0(e->f1);
    }
    func_00343660();
    if (e->f0 != 6) {
        func_00342A70(e->f0);
    }
}

/* stage end */
//@ func_003434B0 0x3434B0
void func_003434B0(void) {
    T342Stg *e = &D_0036F370[D_0039C2F4];
    if (e->f2 != 1) {
        func_003489A0();
    }
    if (e->f1 != 2) {
        func_00347570();
    }
    if (e->f0 != 6) {
        func_00342A80();
    }
    D_0039C2F4 = 0xA7;
}

/* per frame: step by t */
//@ func_00343530 0x343530
void func_00343530(f32 t) {
    T342Stg *e = &D_0036F370[D_0039C2F4];
    if (e->f2 != 1) {
        func_00348A30(t);
    }
    if (e->f1 != 2) {
        func_00347600(t);
    }
}

/* draw */
//@ func_003435A0 0x3435A0
void func_003435A0(int a, int b) {
    T342Stg *e = &D_0036F370[D_0039C2F4];
    if (e->f2 != 1) {
        func_00349590(a);
    }
    if (e->f1 != 2) {
        func_00348050(a);
    }
    if (!b && e->f0 != 6) {
        if (D_004E2F70[0] & 2) {
            func_00342FA0();
        } else {
            func_00342A90();
        }
    }
}

/* run the effects 128 steps ahead (a stage starts with them settled) */
//@ func_00343660 0x343660
void func_00343660(void) {
    T342Stg *e = &D_0036F370[D_0039C2F4];
    int i;
    if (e->f2 != 1) {
        for (i = 0; i < 128; i++) {
            func_00348A30(5.0f);
        }
    }
    if (e->f1 != 2) {
        for (i = 0; i < 128; i++) {
            func_00347600(5.0f);
        }
    }
}
