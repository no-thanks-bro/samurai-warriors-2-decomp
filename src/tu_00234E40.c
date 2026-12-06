/* tu_00234E40 -- 0x234E40-0x236970 (18 functions). Staging file (batch 100).
   Full-screen flash / fade effects and their GS packets, called from effect.c and the hit
   effect units:
   - two effect records D_00598E20[2] (SfRec, 0x160): alloc func_00234F80, free / repeat
     func_00235000, start func_002350A0 from a row of the .data table D_00369FD0[0x1F] (SfTbl,
     0x40; colour, growth, times, texture id), step func_00235320 (the rectangle grows, the
     alpha fades in the buffer of the other frame), init func_002359A0, start by id
     func_00235B70 (tu_00257480 and four more units), step all func_00235C00, is id running
     func_00235E10;
   - the draw func_00235C60 (effect.c): the screen tint quad D_00598CA0 / D_00598D60 (SfQuad,
     0x60, two per buffer) with its pulsing alpha D_0039C68C (func_00235670, mode D_0039C108 1 /
     2; set by func_00236940 / func_00236950), then per active record a texture set-up
     func_00235E60 and eight 64-pixel scissor strips func_00235530;
   - packet builders for effect.c's func_001D02B0: func_00235E60 (with func_00234E40 /
     func_00234EC0, the FRAME / XYOFFSET blocks), func_00236320, func_00236560.
   Notes: docs/notes/batch100.md. */

#include "common.h"
#include "types.h"          /* D_004E2F70, func_00118BC0 */
#include "macros.h"         /* SPR, SCE_GS_SET_SCISSOR */
#include "vu0.h"            /* wrap_h */
#include "MotionManager.h"  /* D_004C45A0 */
#include "tu_00234E40.h"

/* ---- types ---- */

/* a row of the effect table D_00369FD0[0x1F] (.data, 0x40) */
typedef struct {
    int rgba[4];        /* 0x00 colour, alpha at 0x0C */
    int f10;            /* 0x10 passed to func_00235E60 (not used there) */
    int z;              /* 0x14 */
    int dx, dy;         /* 0x18 / 0x1C start growth per step */
    int ddx, ddy;       /* 0x20 / 0x24 growth change per step */
    f32 fin;            /* 0x28 fade start (part of len) */
    f32 len;            /* 0x2C length in seconds */
    int rep;            /* 0x30 repeat */
    f32 rlen;           /* 0x34 repeat for this long */
    int f38;
    int tex;            /* 0x3C texture id (D_003689F0), 0x6F = none */
} SfTbl;

/* a sprite vertex: UV, RGBAQ, XYZ2 (PACKED) */
typedef struct {
    int uv[4];          /* 0x00 */
    int rgba[4];        /* 0x10 */
    int xyz[4];         /* 0x20 */
} SfVtx;

/* one frame's packet of a record (DIRECT 9 qwords, sent by func_00235530) */
typedef struct {
    u64 tag[2];         /* 0x00 GIF tag, A+D */
    u64 tex0[2];        /* 0x10 TEX0_1 */
    u64 tag2[2];        /* 0x20 GIF tag of the sprite */
    SfVtx v[2];         /* 0x30 */
} SfBuf;                /* 0x90 */

/* an effect record (D_00598E20[2], 0x160) */
typedef struct {
    int used;           /* 0x00 */
    u32 idx;            /* 0x04 own index */
    f32 t;              /* 0x08 0 -> 1 */
    f32 step;           /* 0x0C per frame */
    f32 fin;            /* 0x10 fade start */
    f32 fade;           /* 0x14 alpha step */
    int x0, y0, x1, y1; /* 0x18 rectangle */
    int dx, dy;         /* 0x28 growth */
    SfTbl *tbl;         /* 0x30 */
    int id;             /* 0x34 */
    int rep;            /* 0x38 */
    f32 rt;             /* 0x3C repeat time */
    SfBuf buf[2];       /* 0x40 per frame (SPR 0x150) */
} SfRec;                /* 0x160 */

/* the screen tint quad (D_00598CA0[2] / D_00598D60[2], 0x60, DIRECT 6) */
typedef struct {
    u64 tag[2];         /* 0x00 GIF tag (sprite, RGBAQ UV XYZ2 UV XYZ2) */
    int rgba[4];        /* 0x10 */
    int uv0[4];         /* 0x20 */
    int xyz0[4];        /* 0x30 */
    int uv1[4];         /* 0x40 */
    int xyz1[4];        /* 0x50 */
} SfQuad;               /* 0x60 */

/* ---- data (all of it this unit's own) ---- */

extern SfTbl D_00369FD0[];          /* .data 0x369FD0-0x36A790: 0x1F rows */
extern u8 D_0036A790[];             /* .data 0x36A790: 2 qwords, DMA ref of func_00235C60 */
extern u8 D_0036A7B0[];             /* .data 0x36A7B0: 4 qwords, DMA ref of func_00235C60 */
extern int D_0039C104;              /* .sdata free records */
extern int D_0039C108;              /* .sdata tint mode, 3 = off */
extern u32 D_0039C688;              /* .sbss first free record */
extern f32 D_0039C68C;              /* .sbss tint alpha 0..48 */
extern f32 D_0039C690;              /* .sbss tint angle */
extern SfQuad D_00598CA0[];         /* .bss [2] */
extern SfQuad D_00598D60[];         /* .bss [2] */
extern SfRec D_00598E20[];          /* .bss [2] */

/* ---- other units ---- */

extern u64 D_003689F0[];            /* .data TEX0 per texture id (effect.c) */
extern int D_0039C3F0;              /* .sbss tu_00100DE0_gs_dma: odd field */
extern int D_0039C568;              /* .sbss (effect.c) */
int func_00100F80(void);            /* screen width (MotionManager.c, MiniMap.c) */
int func_00100F90(void);            /* screen height */
int func_00106D10(int n);           /* tu_00106C10_gs: log2 of n rounded up */

/* ---- packet steps (each return advances the pointer by its own add) ---- */

static inline u32 *sf_w4(u32 *p, u32 a, u32 b, u32 c, u32 d) {
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    return p + 4;
}
static inline u32 *sf_w2(u32 *p, u32 a, u32 b) {
    p[0] = a;
    p[1] = b;
    return p + 2;
}
static inline u64 *sf_ad(u64 *q, u64 d, u64 a) {
    q[0] = d;
    q[1] = a;
    return q + 2;
}
static inline u64 *sf_adv(u64 *q) { return q + 2; }

static int func_002350A0(int id, SfTbl *t);
u32 *func_00235E60(u32 *p, int a, int tex);

/* FRAME_1 / XYOFFSET_1 for the 512 x 128 work frame */
//@ func_00234E40 0x234E40
static u32 *func_00234E40(u32 *p) {
    u64 *q;
    p[0] = 0x10000003;
    p[1] = 0;
    p[2] = 0x11000000;
    p[3] = 0x50000003;
    q = (u64 *)(p + 4);
    q = sf_ad(q, 0x1000000000008002, 0xE);
    q = sf_ad(q, 0x40099, 0x4C);
    q = sf_ad(q, 0x00007C0000007800, 0x18);
    return (u32 *)q;
}

/* FRAME_1 / XYOFFSET_1 back to the screen (y offset by the field) */
//@ func_00234EC0 0x234EC0
static u32 *func_00234EC0(u32 *p) {
    u64 *q;
    p[0] = 0x10000003;
    p[1] = 0;
    p[2] = 0x11000000;
    p[3] = 0x50000003;
    q = (u64 *)(p + 4);
    q = sf_ad(q, 0x1000000000008002, 0xE);
    q = sf_ad(q, 0x80040, 0x4C);
    if (D_0039C3F0) {   /* the result through the parameter p (a0, then `daddu v0, a0`) */
        p = (u32 *)sf_ad(q, 0x0000790800007000, 0x18);
    } else {
        p = (u32 *)sf_ad(q, 0x0000790000007000, 0x18);
    }
    return p;
}

/* record alloc */
//@ func_00234F80 0x234F80
static SfRec *func_00234F80(void) {
    SfRec *r = NULL;
    if (D_0039C688 < 2) {   /* the search on the global itself (a `p = r` IV fills the delay slot) */
        r = &D_00598E20[D_0039C688];
        r->used = 1;
        for (; D_0039C688 < 2; D_0039C688++) {
            if (D_00598E20[D_0039C688].used == 0) {
                D_0039C104--;
                break;
            }
        }
    }
    return r;
}

/* record free; a repeating effect starts again */
//@ func_00235000 0x235000
static void func_00235000(SfRec *r) {
    if (r != NULL) {
        r->used = 0;
        if (D_0039C688 >= r->idx) {
            D_0039C688 = r->idx;
        }
        D_0039C104++;
        if (r->rep && r->rt + r->tbl->len < r->tbl->rlen) {
            func_002350A0(r->id, r->tbl);
            r->rt += r->tbl->len;
        } else {
            r->rt = 0.0f;
        }
    }
}

/* start effect id from its table row: 1 = started */
//@ func_002350A0 0x2350a0
static int func_002350A0(int id, SfTbl *t) {
    int ok = 1;
    SfRec *r = func_00234F80();
    if (r != NULL) {
        u32 j;
        u32 i;
        r->x0 = 0;
        r->y0 = 0;
        r->x1 = 0x1FF;
        r->y1 = 0x1BF;
        r->dx = t->dx;
        r->dy = t->dy;
        r->t = 0.0f;
        r->step = (1.0f / 60.0f) / t->len;
        r->fin = t->fin / t->len;
        r->fade = (f32)t->rgba[3] * (r->step / (1.0f - r->fin));
        r->fade = (int)r->fade + 1;
        r->id = id;
        r->rep = t->rep;
        r->tbl = t;
        r->buf[0].tex0[0] = (u64)func_00106D10(0x100) << 26 | 0x11320 | (u64)func_00106D10(0x80) << 30;
        r->buf[0].tex0[1] = 6;
        r->buf[1].tex0[0] = (u64)func_00106D10(0x100) << 26 | 0x11320 | (u64)func_00106D10(0x80) << 30;
        r->buf[1].tex0[1] = 6;
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 2; i++) {
                if (j == 0) {
                    r->buf[i].v[j].xyz[0] = 0x7000;
                    r->buf[i].v[j].xyz[1] = -0xE00 / SPR(int, 0x154) + 0x8000;
                    r->buf[i].v[j].uv[0] = 0;
                    r->buf[i].v[j].uv[1] = 0;
                } else {
                    r->buf[i].v[j].xyz[0] = 0x8FF0;
                    r->buf[i].v[j].xyz[1] = 0xDF0 / SPR(int, 0x154) + 0x8000;
                    r->buf[i].v[j].uv[0] = 0xFF0;
                    r->buf[i].v[j].uv[1] = 0x7F0;
                }
                r->buf[i].v[j].uv[2] = 0;
                r->buf[i].v[j].uv[3] = 0;
                r->buf[i].v[j].rgba[0] = t->rgba[0];
                r->buf[i].v[j].rgba[1] = t->rgba[1];
                r->buf[i].v[j].rgba[2] = t->rgba[2];
                r->buf[i].v[j].rgba[3] = t->rgba[3];
                r->buf[i].v[j].xyz[2] = t->z << 4;
                r->buf[i].v[j].xyz[3] = 0;
            }
        }
    } else {
        ok = 0;
    }
    return ok;
}

/* one step of a record: grow the rectangle, then fade */
//@ func_00235320 0x235320
static void func_00235320(SfRec *r) {
    if (r != NULL) {
        SfTbl *t = r->tbl;
        u32 j;
        r->dx += t->ddx;
        r->dy += t->ddy;
        r->x0 -= r->dx / 2;
        r->y0 -= r->dy / 4;
        r->x1 += r->dx / 2;
        r->y1 += r->dy / 4;
        r->buf[SPR(int, 0x150)].v[0].xyz[0] = (r->x0 << 4) + 0x7000;
        r->buf[SPR(int, 0x150)].v[0].xyz[1] = (r->y0 << 3) + 0x7900;
        r->buf[SPR(int, 0x150)].v[1].xyz[0] = (r->x1 << 4) + 0x7000;
        r->buf[SPR(int, 0x150)].v[1].xyz[1] = (r->y1 << 3) + 0x7900;
        r->t += r->step;
        if (r->t > 1.0f) {
            func_00235000(r);
        } else if (r->t > r->fin) {
            for (j = 0; j < 2; j++) {
                int k = SPR(int, 0x150);
                int a = r->buf[k ^ 1].v[j].rgba[3] - (int)r->fade;
                r->buf[k].v[j].rgba[3] = (a < 0) ? 0 : a;   /* a select: no pad nop, a3 */
            }
        }
    }
}

/* eight 64-pixel scissor strips, each sending the record's packet of this frame */
//@ func_00235530 0x235530
static u32 *func_00235530(u32 *p, SfRec *r) {
    u32 i;
    u64 *q;
    u64 v;
    for (i = 0; i < 8; i++) {
        p[0] = 0x10000002;
        p[1] = 0;
        p[2] = 0x11000000;
        p[3] = 0x50000002;
        q = (u64 *)(p + 4);
        q[0] = 0x1000000000008001;
        q[1] = 0xE;
        /* the value with the call first: q itself is kept across it, both steps after */
        v = SCE_GS_SET_SCISSOR(i * 0x40, (i + 1) * 0x40 - 1, 0, func_00100F90() - 1);
        q = sf_adv(q);
        q = sf_ad(q, v, 0x40);
        p = sf_w2((u32 *)q, 0x30000009, (u32)&r->buf[SPR(int, 0x150)]);
        p = sf_w2(p, 0x11000000, 0x50000009);
    }
    return p;
}

/* the screen tint: alpha D_0039C68C moves towards 48, the quad grows with it.
   The angle add as its own statement; the volatile read gives the reload of D_0039C68C after
   the clamp; the upper bound is the game-style MIN `(48 > x) ? x : 48` */
//@ func_00235670 0x235670
static u32 *func_00235670(u32 *p) {
    SfQuad *s;
    u32 i;
    f32 d;
    f32 x;
    u64 *q;
    u64 v;
    D_0039C690 += 0.017453292f;
    D_0039C690 = wrap_h(D_0039C690);
    if (D_0039C108 == 1) {
        s = &D_00598D60[SPR(int, 0x150)];
    } else {
        s = &D_00598CA0[SPR(int, 0x150)];
    }
    d = 48.0f - *(volatile f32 *)&D_0039C68C;
    if (d < -1.0f) {
        d = -1.0f;
    } else if (d > 1.0f) {
        d = 1.0f;
    }
    x = D_0039C68C + d;
    x = (48.0f > x) ? x : 48.0f;
    D_0039C68C = MAX(0.0f, x);
    s->rgba[3] = (int)D_0039C68C;
    s->xyz0[0] = ((int)(-0.05f * D_0039C68C) << 4) + 0x7000;
    s->xyz0[1] = ((int)(-0.05f * D_0039C68C) << 4) + 0x7900;
    s->xyz1[0] = ((int)(0.05f * D_0039C68C) << 4) + 0x9000;
    s->xyz1[1] = ((int)(0.05f * D_0039C68C) << 4) + 0x8700;
    for (i = 0; i < 8; i++) {
        p[0] = 0x10000002;
        p[1] = 0;
        p[2] = 0x11000000;
        p[3] = 0x50000002;
        q = (u64 *)(p + 4);
        q[0] = 0x1000000000008001;
        q[1] = 0xE;
        v = SCE_GS_SET_SCISSOR(i * 0x40, (i + 1) * 0x40 - 1, 0, func_00100F90() - 1);
        q = sf_adv(q);
        q = sf_ad(q, v, 0x40);
        p = sf_w2((u32 *)q, 0x30000006, (u32)s);
        p = sf_w2(p, 0x11000000, 0x50000006);
    }
    return p;
}

/* the fixed words of a tint quad */
#define SF_Q(q, c0, c1, c2) \
        (q).tag[0] = 0x50AF400000008001; \
        (q).tag[1] = 0x43431; \
        (q).rgba[0] = c0; \
        (q).rgba[1] = c1; \
        (q).rgba[2] = c2; \
        (q).uv0[0] = 0; \
        (q).uv0[1] = 0; \
        (q).uv0[2] = 0; \
        (q).uv0[3] = 0; \
        (q).uv1[0] = 0x1FF0; \
        (q).uv1[1] = 0xDF0; \
        (q).uv1[2] = 0; \
        (q).uv1[3] = 0; \
        (q).xyz0[2] = 0; \
        (q).xyz0[3] = 0; \
        (q).xyz1[2] = 0; \
        (q).xyz1[3] = 0

/* init (effect.c). The quad loops index the arrays: one pointer variable reused for both
   loops is a later web numbered after i's and swaps the third loop's counter / IV (t1 / t2) */
//@ func_002359A0 0x2359A0
void func_002359A0(void) {
    u32 i;
    SfRec *r;
    D_0039C688 = 0;
    D_0039C104 = 2;
    for (i = 0, r = D_00598E20; i < 2; i++, r++) {
        func_00118BC0(r, 0x160);
        r->idx = i;
        r->rt = 0.0f;
        r->buf[0].tag[0] = 0x1000000000008001;
        r->buf[0].tag[1] = 0xE;
        r->buf[1].tag[0] = 0x1000000000008001;
        r->buf[1].tag[1] = 0xE;
        r->buf[0].tag2[0] = 0x30AB400000008002;
        r->buf[0].tag2[1] = 0x413;
        r->buf[1].tag2[0] = 0x30AB400000008002;
        r->buf[1].tag2[1] = 0x413;
    }
    for (i = 0; i < 2; i++) {
        SF_Q(D_00598D60[i], 0x80, 0x94, 0x80);
    }
    for (i = 0; i < 2; i++) {
        SF_Q(D_00598CA0[i], 0xC0, 0xC0, 0xC0);
    }
    D_0039C68C = 0.0f;
    D_0039C108 = 3;
    D_0039C690 = 0.0f;
}

/* start effect k (0..0x1E) unless it is running: 1 = started */
//@ func_00235B70 0x235B70
int func_00235B70(int k) {
    int ok = 0;
    if (k < 0x1F && !(D_004E2F70[0] & 2)) {
        u32 i;
        SfRec *r;
        for (i = 0, r = D_00598E20; i < 2; i++, r++) {
            if (r->used && k == r->id) {
                break;
            }
        }
        if (i >= 2) {
            ok = func_002350A0(k, &D_00369FD0[k]);
        }
    }
    return ok;
}

/* step every record (effect.c) */
//@ func_00235C00 0x235C00
void func_00235C00(void) {
    u32 i;
    SfRec *r;
    for (i = 0, r = D_00598E20; i < 2; i++, r++) {
        if (r->used) {
            func_00235320(r);
        }
    }
}

/* draw (effect.c) */
//@ func_00235C60 0x235c60
void func_00235C60(void) {
    u32 *p = SPR(u32 *, 0x158);
    int tex = 0x6F;
    int first = 1;
    u32 i;
    SfRec *r;
    u64 *q;
    u64 v;
    if (D_0039C108 > 0 && D_0039C108 < 3) {
        p[0] = 0x30000004;
        p[1] = (u32)D_0036A7B0;
        p[2] = 0x11000000;
        p[3] = 0x50000004;
        p = func_00235670(p + 4);
    }
    p[0] = 0x30000002;
    p[1] = (u32)D_0036A790;
    p[2] = 0x11000000;
    p[3] = 0x50000002;
    p += 4;
    for (r = D_00598E20, i = 0; i < 2; i++, r++) {
        if (r->used) {
            SfTbl *t = r->tbl;
            if (t->tex != tex || first) {
                tex = ((SfTbl *volatile)t)->tex;
                p = func_00235E60(p, t->f10, tex);
                first = 0;
            }
            p = func_00235530(p, r);
        }
    }
    p[0] = 0x10000002;
    p[1] = 0;
    p[2] = 0x11000000;
    p[3] = 0x50000002;
    q = (u64 *)(p + 4);
    q[0] = 0x1000000000008001;
    q[1] = 0xE;
    v = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() - 1);
    q = sf_adv(q);
    q = sf_ad(q, v, 0x40);
    SPR(u64 *, 0x158) = q;
}

/* 1 = effect id is running (tu_00259B30) */
//@ func_00235E10 0x235E10
int func_00235E10(int id) {
    int on = 0;
    u32 i;
    SfRec *r;
    for (i = 0, r = D_00598E20; i < 2; i++, r++) {
        if (r->used && id == r->id) {
            on = 1;
        }
    }
    return on;
}

/* texture set-up for the work frame: FRAME 512 x 128, TEX0 / RGBAQ / PRIM, four 64-pixel
   strips copied, then texture tex (D_003689F0; 0x6F = none) and its blend; a is not used.
   ST block: S / T through address-taken f32 locals (GPR zero copies, frame +0x10); every block
   ends in its own `p = (u32 *)(q + n)` (a `p += n` folds into the next step's add) */
//@ func_00235E60 0x235e60
u32 *func_00235E60(u32 *p, int a, int tex) {
    u64 *q;
    u64 v;
    u32 i;
    p = func_00234E40(p);
    p = sf_w4(p, 0x10000007, 0, 0x11000000, 0x50000007);
    q = (u64 *)p;
    q = sf_ad(q, 0x1000000000008006, 0xE);
    q = sf_ad(q, 0x3000D, 0x47);
    q[0] = 0x8000000000;
    q[1] = 0x42;
    v = (u64)func_00106D10(0x200) << 26 | 0x20800 | (u64)func_00106D10(0xE0) << 30;
    q = sf_adv(q);
    q = sf_ad(q, v, 6);
    q = sf_ad(q, 0x3F80000080808080, 1);
    q = sf_ad(q, 0x116, 0);
    q = sf_ad(q, 0, 0x3F);
    p = (u32 *)q;
    for (i = 0; i < 4; i++) {
        p = sf_w4(p, 0x10000002, 0, 0x11000000, 0x50000002);
        q = (u64 *)p;
        q = sf_ad(q, 0x1000000000008001, 0xE);
        q = sf_ad(q, SCE_GS_SET_SCISSOR(i * 0x40, (i + 1) * 0x40 - 1, 0, 0x7F), 0x40);
        p = sf_w2((u32 *)q, 0x10000003, 0);
        p = sf_w2(p, 0x11000000, 0x50000003);
        q = sf_ad((u64 *)p, 0x4400000000008001, 0x4343);
        q[0] = 0;
        q[1] = 0x7C007800;
        q[2] = 0x0DF01FF0;
        q[3] = 0x84008800;
        p = (u32 *)(q + 4);
    }
    p = sf_w4(p, 0x10000002, 0, 0x11000000, 0x50000002);
    q = (u64 *)p;
    q = sf_ad(q, 0x1000000000008001, 0xE);
    q = sf_ad(q, SCE_GS_SET_SCISSOR(0, 0xFF, 0, 0x7F), 0x40);
    p = (u32 *)q;
    if (tex != 0x6F) {
        p = sf_w2(p, 0x10000004, 0);
        p = sf_w2(p, 0x11000000, 0x50000004);
        q = (u64 *)p;
        q = sf_ad(q, 0x1000000000008003, 0xE);
        q = sf_ad(q, 0x30003, 0x47);
        q = sf_ad(q, 0x8000000089, 0x42);
        q = sf_ad(q, D_003689F0[tex], 6);
        p = sf_w2((u32 *)q, 0x10000005, 0);
        p = sf_w2(p, 0x11000000, 0x50000005);
        q = sf_ad((u64 *)p, 0x202B400000008002, 0x42);
        p = (u32 *)q;
        {
            f32 s = 0.0f;
            f32 t = 0.0f;
            p[0] = *(u32 *)&s;
            p[1] = *(u32 *)&t;
            ((f32 *)p)[2] = 1.0f;
            p[3] = 0;
            p[4] = 0x7800;
            p[5] = 0x7C00;
            p[6] = 0;
            p[7] = 0;
            ((f32 *)p)[8] = 1.0f;
            ((f32 *)p)[9] = 1.0f;
            ((f32 *)p)[10] = 1.0f;
            p[11] = 0;
            p[12] = 0x8800;
            p[13] = 0x8400;
            p[14] = 0;
            p[15] = 0;
        }
        p = (u32 *)(q + 8);
        p = sf_w2(p, 0x10000004, 0);
        p = sf_w2(p, 0x11000000, 0x50000004);
        q = (u64 *)p;
        q = sf_ad(q, 0x1000000000008003, 0xE);
        q = sf_ad(q, 0x5000D, 0x47);
        q = sf_ad(q, 0x8000000048, 0x42);
        q = sf_ad(q, 0, 0x3F);
        p = (u32 *)q;
    } else {
        p = sf_w2(p, 0x10000004, 0);
        p = sf_w2(p, 0x11000000, 0x50000004);
        q = (u64 *)p;
        q = sf_ad(q, 0x1000000000008003, 0xE);
        q = sf_ad(q, 0x5000D, 0x47);
        q = sf_ad(q, 0x8000000044, 0x42);
        q = sf_ad(q, 0, 0x3F);
        p = (u32 *)q;
    }
    return func_00234EC0(p);
}

/* eight 64-pixel strips of a black sprite (effect.c's func_001D02B0) */
//@ func_00236320 0x236320
u32 *func_00236320(u32 *p) {
    u32 i;
    u64 *q;
    u64 v;
    for (i = 0; i < 8; i++) {
        p[0] = 0x10000002;
        p[1] = 0;
        p[2] = 0x11000000;
        p[3] = 0x50000002;
        q = (u64 *)(p + 4);
        q[0] = 0x1000000000008001;
        q[1] = 0xE;
        v = SCE_GS_SET_SCISSOR(i * 0x40, (i + 1) * 0x40 - 1, 0, func_00100F90() - 1);
        q = sf_adv(q);
        q = sf_ad(q, v, 0x40);
        p = sf_w4((u32 *)q, 0x10000003, 0, 0x11000000, 0x50000003);
        q = (u64 *)p;
        q[0] = 0x1000000000008002;
        q[1] = 0xE;
        q[2] = 0x31001;
        q[3] = 0x47;
        q[4] = 0x8000000040;
        q[5] = 0x42;
        p = (u32 *)(q + 6);
        p = sf_w4(p, 0x10000004, 0, 0x11000000, 0x50000004);
        q = sf_ad((u64 *)p, 0x3027400000008001, 0x441);
        p = (u32 *)q;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0x7000;
        p[5] = 0x7900;
        p[6] = 0;
        p[7] = 0;
        p[8] = 0x8FF0;
        p[9] = 0x86F8;
        p[10] = 0;
        p[11] = 0;
        p = (u32 *)(q + 6);
    }
    p[0] = 0x10000002;
    p[1] = 0;
    p[2] = 0x11000000;
    p[3] = 0x50000002;
    q = (u64 *)(p + 4);
    q[0] = 0x1000000000008001;
    q[1] = 0xE;
    v = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() - 1);
    q = sf_adv(q);
    q = sf_ad(q, v, 0x40);
    return (u32 *)q;
}

/* eight 64-pixel strips of the work frame (512 x 128) back onto the screen
   (effect.c's func_001D02B0); id is not used */
//@ func_00236560 0x236560
u32 *func_00236560(u32 *p, int id) {
    u32 i;
    u64 *q;
    u64 v;
    for (i = 0; i < 8; i++) {
        p[0] = 0x10000002;
        p[1] = 0;
        p[2] = 0x11000000;
        p[3] = 0x50000002;
        q = (u64 *)(p + 4);
        q[0] = 0x1000000000008001;
        q[1] = 0xE;
        v = SCE_GS_SET_SCISSOR(i * 0x40, (i + 1) * 0x40 - 1, 0, func_00100F90() - 1);
        q = sf_adv(q);
        q = sf_ad(q, v, 0x40);
        p = sf_w4((u32 *)q, 0x10000004, 0, 0x11000000, 0x50000004);
        q = (u64 *)p;
        q[0] = 0x1000000000008003;
        q[1] = 0xE;
        q[2] = 0x3C003;
        q[3] = 0x47;
        q[4] = 0x8000000000;
        q[5] = 0x42;
        q[6] = (u64)func_00106D10(0x100) << 26 | 0x11320 | (u64)func_00106D10(0x80) << 30;
        q[7] = 6;
        p = (u32 *)(q + 8);
        p = sf_w4(p, 0x10000006, 0, 0x11000000, 0x50000006);
        q = sf_ad((u64 *)p, 0x50AF400000008001, 0x43431);
        p = (u32 *)q;
        p[0] = 0x80;
        p[1] = 0x80;
        p[2] = 0x80;
        p[3] = 0x80;
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
        p[7] = 0;
        p[8] = 0x7000;
        p[9] = 0x7900;
        p[10] = 0;
        p[11] = 0;
        p[12] = 0xFF0;
        p[13] = 0x7F0;
        p[14] = 0;
        p[15] = 0;
        p[16] = 0x8FF0;
        p[17] = 0x86F8;
        p[18] = 0;
        p[19] = 0;
        p = (u32 *)(q + 10);
    }
    p[0] = 0x10000002;
    p[1] = 0;
    p[2] = 0x11000000;
    p[3] = 0x50000002;
    if (D_004C45A0.b0) {
        /* the plain macro: the y1 term (it holds the division) is evaluated first and kept
           across the func_00100F80 call, `or x1, y1` (a temporary for y1 swaps the or) */
        if (D_0039C568 == 0) {
            q = (u64 *)(p + 4);
            q[0] = 0x1000000000008001;
            q[1] = 0xE;
            v = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() / 2 - 1);
            q = sf_adv(q);
            q = sf_ad(q, v, 0x40);
        } else {
            q = (u64 *)(p + 4);
            q[0] = 0x1000000000008001;
            q[1] = 0xE;
            v = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, func_00100F90() / 2, func_00100F90() - 1);
            q = sf_adv(q);
            q = sf_ad(q, v, 0x40);
        }
    } else {
        q = (u64 *)(p + 4);
        q[0] = 0x1000000000008001;
        q[1] = 0xE;
        v = SCE_GS_SET_SCISSOR(0, func_00100F80() - 1, 0, func_00100F90() - 1);
        q = sf_adv(q);
        q = sf_ad(q, v, 0x40);
    }
    return (u32 *)q;
}

/* tint mode k (tu_0025A2A0) */
//@ func_00236940 0x236940
void func_00236940(int k) {
    D_0039C108 = k;
    D_0039C68C = 0.0f;
    D_0039C690 = 0.0f;
}

/* tint off (tu_001D5740, tu_0025A2A0) */
//@ func_00236950 0x236950
void func_00236950(void) {
    D_0039C68C = 0.0f;
    D_0039C690 = 0.0f;
    D_0039C108 = 3;
}
