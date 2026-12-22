/* cmnparts.c -- 0x1AE940-0x1B2E80 (40 functions, 0x4540 bytes): the common UI-parts drawing API
   (sprites of pack images, glyphs with outlines, texture handles). Batch 50: 26 of 40 in C; batch 52: 30; batch 241: 34; batch 303: 38; batch 311: 39;
   batch 313: all 40.
   Functions tagged "//@ name 0xADDR" for tools/mwcc_try.py; docs/notes/batch50.md, batch52.md.

   Data of this unit (all still owned by the asm side / splat):
     .bss    0x4E2FE0-0x4E3090  the work block D_004E2FE0 (CpWork below)
     .rodata 0x377D30           "cmnparts.c" (D_00377D30; also used by asm functions -> extern)
     .data   0x363610-0x3636B0  tables of func_001B0250 / func_001B0B10 */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "macros.h"     /* SCE_GS_SET_RGBAQ / UV / XYZ */
#include "tu_00104290.h"  /* the packet functions (batch 257) */
#include "cmnparts.h"
#include "vu0.h"         /* the VU0 vector inlines (func_001AF990 / func_001B04F0) */

/* the unit's .bss work block, 0x4E2FE0-0x4E3090 */
typedef struct {
    u64 h[3];       /* 0x90 D_004E3070 / 0x98 D_004E3078 / 0xA0 D_004E3080: texture handles */
    int f18;        /* 0xA8 D_004E3088 */
    u8 *buf;        /* 0xAC D_004E308C: 0x87 images of 0x1600 bytes (func_001AE940) */
} CpTex;
/* interpolator of Bullet.c's func_001B4EF0 (Bullet.c: BulletLerp): cur[] moves towards tgt[],
   alpha a0 towards a1, over len frames; time counts frames */
typedef struct {
    s16 cur[4];     /* x, y, w, h */
    s16 tgt[4];
    u8 a0;          /* 0x10 */
    u8 a1;          /* 0x11 */
    u8 len;         /* 0x12 */
    u8 time;        /* 0x13 */
} CpLerp;
typedef struct {
    u8 f00[0x28];   /* 0x00 D_004E2FE0 (not used by the functions in C) */
    CpLerp lerp[5]; /* 0x28-0x8B D_004E3008..: four window parts (func_001B2660) + one image
                       (func_001B2840 / func_001B29D0), drawn by func_001B2AA0 */
    u8 f8C;         /* 0x8C D_004E306C */
    u8 f8D;         /* 0x8D D_004E306D */
    u8 pad8E[2];
    CpTex tex;      /* 0x90 D_004E3070 */
} CpWork;
extern CpWork D_004E2FE0;

extern char D_00377D30[]; /* "cmnparts.c" */

void func_00104720(void *p, int a);
void func_00104560(void *p);                       /* packet set-up (func_001AEAF0) */
int func_001B04F0(u64 *p, int a, QVec *v, int col, int alpha, f32 sx, f32 sy, int e, u32 *out);
static f32 func_001AF990(u64 *p, int id, QVec *pos, int col, int alpha, f32 sx, f32 sy, int f);
int func_0019CDF0(int a);
int func_001B4EF0(CpLerp *l, s16 *out, u8 *outb, int linear, f32 scale); /* Bullet.c */
extern int D_0039C3C8; /* .sbss: 1 = the texture goes to VRAM 0x1320 instead of 0x1D00 */

/* interpolator set-up as func_001B2660 / func_001B2840 write it (the store order MWCC
   schedules from depends on this statement order: all FROMs, then all TOs, parts 0, 2, 1, 3) */
#define CP_LERP_FROM(l, x, y, w, h, a) \
    (l).cur[0] = (x);                  \
    (l).cur[1] = (y);                  \
    (l).cur[2] = (w);                  \
    (l).cur[3] = (h);                  \
    (l).time = 0;                      \
    (l).a0 = (a)
#define CP_LERP_TO(l, x, y, w, h, b, n) \
    (l).tgt[0] = (x);                   \
    (l).tgt[1] = (y);                   \
    (l).tgt[2] = (w);                   \
    (l).tgt[3] = (h);                   \
    (l).a1 = (b);                       \
    (l).len = (n)

/* .data of the asm side (0x361E70.., the font state; 0x363610-0x3636B0 this unit) */
typedef struct {
    u64 tex;        /* 0x00 D_00361E70: texture handle */
    u64 tex2;       /* 0x08 D_00361E78: second texture handle (-1 = none) */
    u16 (*cell)[2]; /* 0x10 per-glyph texel position {u, v} (flagged codes) */
    int f14;
    u8 *width;      /* 0x18 D_00361E88: glyph widths */
    u16 tw;         /* 0x1C texture width */
    u16 th;         /* 0x1E texture height */
    u16 cw;         /* 0x20 cell width */
    u16 ch;         /* 0x22 cell height */
    u16 f24;
    u16 f26;
    u16 cols;       /* 0x28 D_00361E98: cells per row */
    u16 rows;       /* 0x2A D_00361E9A */
} CpFont;
extern CpFont D_00361E70;
extern u64 D_00361E78[];
extern u16 D_00361E98[];
extern u16 D_00361E9A[];
/* the template vectors as a 3-member union: copied by name, lq/sq + two lwc1/swc1 copies
   (guide section 6, template double copy; batch 68) */
typedef struct { f32 x, y, z, w; } CpV4u;
typedef union { f32 a[4]; QVec q; CpV4u s; } __attribute__((aligned(16))) CpVU;
extern CpVU D_00363610; /* template vector (func_001B0250) */
typedef struct {
    int x;
    int y;
} CpOfs;
extern CpOfs D_00363620[8]; /* outline offsets (func_001B03C0) */
extern CpVU D_00363660; /* template vector (func_001B0B10) */
extern CpOfs D_00363670[8]; /* outline offsets (func_001B0C70) */

/* Copies the 0x87 images of pack 1/8 (0x1600 bytes each, after a 0x40-byte header) into one
   buffer. The original recomputes i * 0x1600 and &e[i] in every iteration: the (u32)
   conversion of i in both does that (batch 90; it replaced opt_strength_reduction off); the
   first store is written to the global directly
   (through w it uses the base register), the loop reads w->buf. */
//@ func_001AE940 0x1ae940
static void func_001AE940(void) {
    CpTex *w = &D_004E2FE0.tex;
    CpBuf *p;
    int i;
    CpEnt *e;

    D_004E2FE0.tex.buf = func_00102D80(0x10, 0xBBBC0);
    p = func_001026A0(1, 8, NULL, 1, 0, 0, D_00377D30, 0x4A1);
    e = p->e;
    for (i = 0; i < 0x87; i++) {
        func_00118E30(w->buf + (u32)i * 0x1600, (u8 *)p + p->size * e[(u32)i].idx + 0x40, 0x1600);
    }
    func_00102E90(p);
}

//@ func_001AEA20 0x1aea20
static void func_001AEA20(void) {
    func_00102E90(D_004E2FE0.tex.buf);
}

//@ func_001AEA40 0x1aea40
CpObj *func_001AEA40(int a, int b, int c, int d, int e, int f, int g, int h) {
    CpObj *o = func_00104290(0x170);
    func_001AEAF0(o, a, b, c, d, e, f, g, h);
    return o;
}

/* the parts object's sprite (o->f120 packet words 4-8: RGBAQ, UV, XYZ2, UV, XYZ2) at x, y,
   depth z, size w x h, alpha a; U0 / V0 .. U1 / V1 the texel corners (f != 0: mirrored).
   y is scaled 640 / 480 * 448 / 512 like func_001B0E20's; YF the screen form: CP_YN (g != 0)
   or CP_YD (through the divisor at scratchpad 0x154, like func_001B0E20). The constant UV
   words go before both XYZ words (batch 241: the order of the original's stores) */
#define CP_YS(v) ((v) * 640 / 480 * 448 / 512)
#define CP_YN(v) (((v) << 3) + 0x7900)
#define CP_YD(v) (((v) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000)
#define CP_SPR(U0, V0, U1, V1, YF)                                                           \
    o->f120[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);                          \
    o->f120[5] = SCE_GS_SET_UV(U0, V0);                                                      \
    o->f158 = SCE_GS_SET_UV(U1, V1);                                                         \
    o->f150 = SCE_GS_SET_XYZ((x << 4) + 0x7000, YF(CP_YS(y)), 0xFFFE - z);                   \
    o->f160 = SCE_GS_SET_XYZ(((w + x) << 4) + 0x7000, YF(CP_YS(h) + CP_YS(y)), 0xFFFE - z)

/* parts object set-up (func_001AEA40): both packets, the texture header (GIF tag by g) and
   the sprite (batch 241: MATCH in 1 run) */
//@ func_001AEAF0 0x1aeaf0
void func_001AEAF0(CpObj *o, int x, int y, int z, int w, int h, int a, int f, int g) {
    func_00104560(o);
    func_00104560(o->f90);
    if (f == 0) {
        if (g != 0) {
            func_00105910(o->f120, 0x20026405D9309324, 0);
            CP_SPR(8, 8, 0x408, 0x478, CP_YN);
        } else {
            func_00105910(o->f120, 0x2003A005D9309D04, 0);
            CP_SPR(8, 8, 0x408, 0x478, CP_YD);
        }
    } else {
        if (g != 0) {
            func_00105910(o->f120, 0x20026405D9309324, 0);
            CP_SPR(0x3F8, 8, 8, 0x478, CP_YN);
        } else {
            func_00105910(o->f120, 0x2003A005D9309D04, 0);
            CP_SPR(0x3F8, 8, 8, 0x478, CP_YD);
        }
    }
}

void func_00104640(void *p, void *img, u32 size, int dbp, int dpsm, int dbw, int x, int y, int w, int h);

/* Points the two uploads of a parts object at the image and the palette of glyph c */
//@ func_001AF1F0 0x1af1f0
void func_001AF1F0(CpObj *o, u16 c, int sel) {
    CpTex *w = &D_004E2FE0.tex;
    int k = (u8)c;
    int hi = (u8)(c >> 8);
    u8 *img;

    if (k < 0x1A) {
        k = hi + k * 4;
    } else {
        k += 0x4E;
    }
    img = w->buf + k * 0x1600;
    if (sel) {
        func_00104640(o, img, 0x1200, 0x1324, 0x13, 2, 0, 0, 0x40, 0x48);
        func_00104640(o->f90, (void *)((int)img + 0x1200), 0x400, 0x1320, 0, 0x10, 0, 0, 0x10, 0x10);
    } else {
        func_00104640(o, img, 0x1200, 0x1D04, 0x13, 2, 0, 0, 0x40, 0x48);
        func_00104640(o->f90, (void *)((int)img + 0x1200), 0x400, 0x1D00, 0, 0x10, 0, 0, 0x10, 0x10);
    }
}

/* the sprite of func_001AEAF0 again, without the packet set-up (batch 241: MATCH in 2 runs) */
//@ func_001AF330 0x1af330
void func_001AF330(CpObj *o, int x, int y, int z, int w, int h, int a, int f, int g) {
    if (f == 0) {
        if (g != 0) {
            CP_SPR(8, 8, 0x408, 0x478, CP_YN);
        } else {
            CP_SPR(8, 8, 0x408, 0x478, CP_YD);
        }
    } else {
        if (g != 0) {
            CP_SPR(0x3F8, 8, 8, 0x478, CP_YN);
        } else {
            CP_SPR(0x3F8, 8, 8, 0x478, CP_YD);
        }
    }
}

//@ func_001AF920 0x1af920
void func_001AF920(CpObj *o) {
    o->f150 = 0;
    o->f160 = 0;
}

//@ func_001AF930 0x1af930
void func_001AF930(CpObj *o, int a) {
    if (o->f150 != 0) {
        func_00104720(o, a);
        func_00104720(o->f90, a);
        func_00105A20(o->f120, a);
    }
}

typedef struct { int x, y, z, w; } __attribute__((aligned(16))) CpIVec;
extern u8 D_00376C80[][4]; /* .rodata: glyph colours (r, g, b, -) */
/* GS ST word from two floats' bits (stack locals read back with lwu; as im_manager.c) */
#define CP_ST(s, t) ((u64)*(u32 *)&(s) | ((u64)*(u32 *)&(t) << 32))
/* the font texture for character code c (bit 31 set: c & 0x7FFFFFFF indexes the cell table;
   below 0x191 they are in the first texture) */
static inline u64 cp_font_tex(u32 c) {
    int n = D_00361E98[0] * D_00361E9A[0];
    if (c & 0x80000000) {
        if ((c & 0x7FFFFFFF) < 0x191) {
            return D_00361E70.tex;
        }
    } else {
        if (D_00361E78[0] == -1) {
            return D_00361E70.tex;
        }
        if (c < n) {
            return D_00361E70.tex;
        }
    }
    return D_00361E78[0];
}
/* the XYZ2 word of a screen vector through the VU0 (12.4 fixed point) */
static inline u64 cp_xyz(QVec *q) {
    CpIVec i;
    vu0FTOI4Vector(&i, q);
    i.z >>= 4;
    return SCE_GS_SET_XYZ(i.x, i.y, i.z);
}

/* p[3] texture, p[4] RGBAQ, p[5] / p[7] ST, p[6] / p[8] XYZ2; pos = top left, col = index into
   D_00376C80; f != 0: integer XYZ with the 640/480 * 448/512 y scale, else cp_xyz. The advance is
   sx * width / 20, 0 for id >= 0x298. */
//@ func_001AF990 0x1af990
static f32 func_001AF990(u64 *p, int id, QVec *pos, int col, int alpha, f32 sx, f32 sy, int f) {
    f32 s, t;
    f32 w = 0.0f;
    u32 c;
    QVec va, vb;
    int tu, tv;
    CpFont *fn = &D_00361E70;

    if (id < 0x298) {
        w = sx * fn->width[id] / 20.0f;
    }
    vu0CopyVector(&va, pos);
    vu0CopyVector(&vb, pos);
    if (f != 0) {
        vb.x += w;
        vb.y += sy;
    } else {
        vb.x += 0.8f * w;
        vb.y += 0.5f * sy;
    }
    c = id | 0x80000000;
    p[3] = cp_font_tex(c);
    p[4] = SCE_GS_SET_RGBAQ(D_00376C80[col][0], D_00376C80[col][1], D_00376C80[col][2], alpha,
                            0x3F800000);
    c = id | 0x80000000; /* set again: the second web gives the original's registers */
    if (c & 0x80000000) {
        u16 *g = (u16 *)((u8 *)fn->cell + (c & 0x7FFFFFFF) * 4);
        tu = g[0];
        tv = g[1];
    } else if (fn->tex2 == -1) {
        tu = fn->cw * (c % fn->cols);
        tv = fn->ch * (c / fn->cols);
    } else {
        u32 r = c % (fn->cols * fn->rows);
        tu = fn->cw * (r % fn->cols);
        tv = fn->ch * (r / fn->cols);
    }
    s = (f32)tu / (int)fn->tw + 0.001f;
    t = (f32)(tv + 1) / (int)fn->th;
    p[5] = CP_ST(s, t);
    s = (f32)(tu + fn->width[id]) / (int)fn->tw;
    t = (f32)(tv + fn->ch) / (int)fn->th - 0.001f;
    p[7] = CP_ST(s, t);
    if (f != 0) {
        p[6] = SCE_GS_SET_XYZ(((int)va.x << 4) + 0x7000,
                              CP_YD((int)va.y * 640 / 480 * 448 / 512),
                              (int)(65534.0f - va.z));
        p[8] = SCE_GS_SET_XYZ(((int)vb.x << 4) + 0x7000,
                              CP_YD((int)vb.y * 640 / 480 * 448 / 512),
                              (int)(65534.0f - vb.z));
    } else {
        p[6] = cp_xyz(&va);
        p[8] = cp_xyz(&vb);
    }
    return w;
}

/* Writes the glyphs b and, when it differs, a into the packet p, moving pos[0] on; returns their
   number, the advance goes to *out */
//@ func_001AFF60 0x1aff60
int func_001AFF60(u64 *p, int a, int b, f32 *pos, int col, int alpha, f32 sx, f32 sy, int f,
                  u32 *out) {
    f32 x0 = pos[0];
    f32 r = func_001AF990(p, b, (QVec *)pos, col, alpha, sx, sy, f);
    if (f != 0) {
        pos[0] += r + (int)(8.0f * sx / 20.0f);
    } else {
        pos[0] += (int)(8.0f * sx / 20.0f) + 0.8f * r;
    }
    if (a != b) {
        pos[0] += func_001AF990(p + 10, func_0019CDF0(a), (QVec *)pos, col, alpha, sx, sy, f);
    }
    if (out != NULL) {
        *out = pos[0] - x0;
    }
    return a != b ? 2 : 1;
}

/* Draws the glyph id at pos in a packet of its own, queued at depth k; returns its advance */
//@ func_001B0150 0x1b0150
static f32 func_001B0150(int id, void *pos, int k, int col, int alpha, int f, f32 sx, f32 sy) {
    u64 *p;
    f32 r;
    int n = D_00361E98[0] * D_00361E9A[0];
    u64 t = D_00361E78[0];
    if (t == -1) {
        t = D_00361E70.tex;
    } else if (n != 0) {
        t = D_00361E70.tex;
    }
    p = func_00105980(t, 1);
    p[6] = 0;
    p[8] = 0;
    r = func_001AF990(p, id, pos, col, alpha, sx, sy, f);
    func_00105A20(p, k);
    return r;
}

//@ func_001B0250 0x1b0250
void func_001B0250(int a, int b, int x, int y, int z, int k, int col, int alpha, f32 sx, f32 sy) {
    CpVU v = D_00363610;
    f32 r;
    v.q.x = x;
    v.q.y = y;
    v.q.z = z;
    r = func_001B0150(b, &v, k, col, alpha, 1, sx, sy);
    v.q.x += r + (int)(8.0f * sx / 20.0f);
    if (a != b) {
        func_001B0150(func_0019CDF0(a), &v, k, col, alpha, 1, sx, sy);
    }
}

//@ func_001B03C0 0x1b03c0
void func_001B03C0(int a, int b, int x, int y, int z, int k, int col, int ocol, int alpha, f32 sx,
                   f32 sy) {
    int i;
    CpOfs *t;
    for (i = 0, t = D_00363620; i < 8; i++, t++) {
        func_001B0250(a, b, x + t->x, y + t->y, z, k, ocol, alpha / 2, sx, sy);
    }
    func_001B0250(a, b, x, y, z, k + 1, col, alpha, sx, sy);
}

/* p[3] texture, p[4] RGBAQ, p[5] / p[7] ST, p[6] / p[8] XYZ2; v = top left, col = index into
   D_00376C80; e != 0: integer XYZ with the 640/480 * 448/512 y scale, else cp_xyz. The advance
   sx * width / 20 is only set for a < 0x30. */
//@ func_001B04F0 0x1b04f0
int func_001B04F0(u64 *p, int a, QVec *v, int col, int alpha, f32 sx, f32 sy, int e, u32 *out) {
    f32 s, t, w;
    u32 c;
    QVec va, vb;
    int tu, tv;
    int id = a + 0x297;
    CpFont *fn = &D_00361E70;

    if (a < 0x30) {
        w = sx * fn->width[id] / 20.0f;
    }
    vu0CopyVector(&va, v);
    vu0CopyVector(&vb, v);
    if (e != 0) {
        vb.x += w;
        vb.y += sy;
    } else {
        vb.x += 0.8f * w;
        vb.y += 0.5f * sy;
    }
    c = id | 0x80000000;
    p[3] = cp_font_tex(c);
    p[4] = SCE_GS_SET_RGBAQ(D_00376C80[col][0], D_00376C80[col][1], D_00376C80[col][2], alpha,
                            0x3F800000);
    c = id | 0x80000000; /* set again: the second web gives the original's registers */
    if (c & 0x80000000) {
        u16 *g = (u16 *)((u8 *)fn->cell + (c & 0x7FFFFFFF) * 4);
        tu = g[0];
        tv = g[1];
    } else if (fn->tex2 == -1) {
        tu = fn->cw * (c % fn->cols);
        tv = fn->ch * (c / fn->cols);
    } else {
        u32 r = c % (fn->cols * fn->rows);
        tu = fn->cw * (r % fn->cols);
        tv = fn->ch * (r / fn->cols);
    }
    s = (f32)tu / (int)fn->tw + 0.001f;
    t = (f32)(tv + 1) / (int)fn->th;
    p[5] = CP_ST(s, t);
    s = (f32)(tu + fn->width[id]) / (int)fn->tw;
    t = (f32)(tv + fn->ch) / (int)fn->th - 0.001f;
    p[7] = CP_ST(s, t);
    if (e != 0) {
        p[6] = SCE_GS_SET_XYZ(((int)va.x << 4) + 0x7000,
                              CP_YD((int)va.y * 640 / 480 * 448 / 512),
                              (int)(65534.0f - va.z));
        p[8] = SCE_GS_SET_XYZ(((int)vb.x << 4) + 0x7000,
                              CP_YD((int)vb.y * 640 / 480 * 448 / 512),
                              (int)(65534.0f - vb.z));
    } else {
        p[6] = cp_xyz(&va);
        p[8] = cp_xyz(&vb);
    }
    if (out != 0) {
        *out = w;
    }
    return 1;
}

//@ func_001B0B10 0x1b0b10
void func_001B0B10(int a, int x, int y, int z, int k, int col, int alpha, f32 sx, f32 sy) {
    CpVU v = D_00363660;
    u64 *p;
    int n = D_00361E98[0] * D_00361E9A[0];
    u64 t = D_00361E78[0];
    v.q.x = x;
    v.q.y = y;
    v.q.z = z;
    if (t == -1) {
        t = D_00361E70.tex;
    } else if (n != 0) {
        t = D_00361E70.tex;
    }
    p = func_00105980(t, 1);
    p[6] = 0;
    p[8] = 0;
    func_001B04F0(p, a, &v.q, col, alpha, sx, sy, 1, 0);
    func_00105A20(p, k);
}

//@ func_001B0C70 0x1b0c70
void func_001B0C70(int a, int x, int y, int z, int k, int col, int ocol, int alpha, f32 sx, f32 sy) {
    int i;
    CpOfs *t;
    for (i = 0, t = D_00363670; i < 8; i++, t++) {
        func_001B0B10(a, x + t->x, y + t->y, z, k, ocol, alpha / 2, sx, sy);
    }
    func_001B0B10(a, x, y, z, k + 1, col, alpha, sx, sy);
}

//@ func_001B0D90 0x1b0d90
void func_001B0D90(int a, int x, int y, int z, int k, int col, int ocol, int alpha, f32 sx, f32 sy) {
    int v;
    if (a + 0x297 >= 0x2C8) {
        v = 0;
    } else {
        v = sx * D_00361E88[0][a + 0x297] / 20.0f;
    }
    func_001B0C70(a, x - v, y, z, k, col, ocol, alpha, sx, sy);
}

/* the sprite primitive: texture upload, then an RGBAQ / UV / XYZ2 sprite packet; texel rectangle
   (u, v)-(u + uw, v + vh) (-1 = the image size - 1), size w x h (-1 = the image size), y scaled
   640/480 * 448/512 and divided by the SPR 0x154 word (as SceneChapterTitle.c 0x355230);
   c != 0: (x, y) is the centre */
//@ func_001B0E20 0x1b0e20
void func_001B0E20(void *tim, void *clut, int x, int y, int z, int w, int h, int u, int v,
                   int uw, int vh, u8 *col, int b, int c) {
    TexInfo *t = func_001072C0(tim);
    u64 a;
    u64 k;
    u64 *p;

    if (D_0039C3C8 == 1) {
        a = func_00104B00(tim, 0x1320, b);
    } else {
        a = func_00104B00(tim, 0x1D00, b);
    }
    k = func_00104E20(clut, 0x3FFC, b);
    p = func_00105980(func_00107000(a, k), 0);
    p[4] = SCE_GS_SET_RGBAQ(col[0], col[1], col[2], col[3], 0x3F800000);
    if (uw == -1) {
        uw = t->w - 1;
    }
    if (vh == -1) {
        vh = t->h - 1;
    }
    p[5] = SCE_GS_SET_UV((u << 4) | 8, (v << 4) | 8);
    p[7] = SCE_GS_SET_UV(((uw + u) << 4) | 8, ((vh + v) << 4) | 8);
    if (w == -1) {
        w = t->w;
    }
    if (h == -1) {
        h = t->h;
    }
    if (c != 0) {
        int y0 = y - h / 2;
        int x0 = x - w / 2;
        p[6] = SCE_GS_SET_XYZ((x0 << 4) + 0x7000,
                              ((y0 * 640 / 480 * 448 / 512) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000,
                              0xFFFE - z);
        p[8] = SCE_GS_SET_XYZ(((w + x0) << 4) + 0x7000,
                              (((h + y0) * 640 / 480 * 448 / 512) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000,
                              0xFFFE - z);
    } else {
        p[6] = SCE_GS_SET_XYZ((x << 4) + 0x7000,
                              ((y * 640 / 480 * 448 / 512) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000,
                              0xFFFE - z);
        p[8] = SCE_GS_SET_XYZ(((w + x) << 4) + 0x7000,
                              (((h + y) * 640 / 480 * 448 / 512) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000,
                              0xFFFE - z);
    }
    func_00105A20(p, b);
}

//@ func_001B1300 0x1b1300
static void func_001B1300(void *tim, void *clut, int x, int y, int z, int w, int h, int u, int v,
                   int uw, int vh, int a, int b, int c) {
    u8 col[4];
    col[0] = 0x80;
    col[1] = 0x80;
    col[2] = 0x80;
    col[3] = a;
    func_001B0E20(tim, clut, x, y, z, w, h, u, v, uw, vh, col, b, c);
}

//@ func_001B1360 0x1b1360
static void func_001B1360(void *img, int x, int y, int z, int w, int h, int u, int v, int uw, int vh,
                   int a, int b, int c) {
    func_001B1300(img, img, x, y, z, w, h, u, v, uw, vh, a, b, c);
}

//@ func_001B13D0 0x1b13d0
void func_001B13D0(void *img, int x, int y, int z, int w, int h, int a, int b, int c) {
    func_001B1360(img, x, y, z, w, h, 0, 0, -1, -1, a, b, c);
}

//@ func_001B1410 0x1b1410
static void func_001B1410(void *img, int *w, int *h) {
    TexInfo *t = func_001072C0(img);
    if (w != NULL) {
        *w = t->w;
    }
    if (h != NULL) {
        *h = t->h;
    }
}

//@ func_001B1460 0x1b1460
void func_001B1460(CpBuf *p, int i, f32 *pos, int a, int b, int c, f32 sx, f32 sy) {
    void *img = CP_IMG(p, i);
    TexInfo *t = func_001072C0(img);
    func_001B1360(img, (int)pos[0], (int)pos[1], (int)pos[2], (int)((u32)t->w * sx),
                  (int)((u32)t->h * sy), 0, 0, -1, -1, a, b, c);
}

//@ func_001B15B0 0x1b15b0
void func_001B15B0(CpBuf *p, int i, f32 *pos, u8 *col, int b, int c, f32 sx, f32 sy) {
    void *img = CP_IMG(p, i);
    TexInfo *t = func_001072C0(img);
    func_001B0E20(img, img, (int)pos[0], (int)pos[1], (int)pos[2], (int)((u32)t->w * sx),
                  (int)((u32)t->h * sy), 0, 0, -1, -1, col, b, c);
}

//@ func_001B1710 0x1b1710
void func_001B1710(CpBuf *p, int i, int j, f32 *pos, u8 *col, int b, int c, f32 sx, f32 sy) {
    CpEnt *e = p->e;
    void *tim = (u8 *)p + p->size * e[i].idx;
    void *clut = (u8 *)p + p->size * e[j].idx;
    TexInfo *t = func_001072C0(tim);
    func_001B0E20(tim, clut, (int)pos[0], (int)pos[1], (int)pos[2], (int)((u32)t->w * sx),
                  (int)((u32)t->h * sy), 0, 0, -1, -1, col, b, c);
}

//@ func_001B1890 0x1b1890
void func_001B1890(CpBuf *p, int i, int x, int y, int z, int w, int h, int a, int b, int c) {
    func_001B13D0(CP_IMG(p, i), x, y, z, w, h, a, b, c);
}

//@ func_001B18F0 0x1b18f0
void func_001B18F0(CpBuf *p, int i, int x, int y, int z, int w, int h, int u, int v, int uw,
                   int vh, int a, int b, int c) {
    func_001B1360(CP_IMG(p, i), x, y, z, w, h, u, v, uw, vh, a, b, c);
}

//@ func_001B1970 0x1b1970
void func_001B1970(CpBuf *p, int i, int j, f32 *pos, int a, int b, int c, f32 sx, f32 sy) {
    CpEnt *e = p->e;
    void *tim = (u8 *)p + p->size * e[i].idx;
    void *clut = (u8 *)p + p->size * e[j].idx;
    TexInfo *t = func_001072C0(tim);
    func_001B1300(tim, clut, (int)pos[0], (int)pos[1], (int)pos[2], (int)((u32)t->w * sx),
                  (int)((u32)t->h * sy), 0, 0, -1, -1, a, b, c);
}

//@ func_001B1AF0 0x1b1af0
void func_001B1AF0(CpBuf *p, int i, int *w, int *h) {
    func_001B1410(CP_IMG(p, i), w, h);
}

/* EE min.s / max.s through one-instruction inline asm (as fx_min / fx_max in effect.c) */
static inline f32 cp_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 cp_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
#define CP_UV(t) (((t) << 4) | 8)
#define CP_X(v) (((v) << 4) + 0x7000)

/* the flash of SceneTitle.c's logo (batch 287: MATCH in 8 runs): texture tex, texel rect uv
   (u, v, w, h) drawn at the screen rect r (x, y, w, h), depth z, layer b, between two ALPHA
   packets, as two quads split at w = uv[2] * clamp(t), t = (k % n) / (n / 3) - 1: black
   (c0) on the outer edges, grey a (c1) at the split, a = 255 for 0 <= t <= 1 and falling off
   on both sides. Matching forms: p[4] = c0 before c1 is computed and `w = fw` after p[7]
   (anything else schedules the colour block differently and puts z in s7); the last UV word
   written with the v term first (SCE_GS_SET_UV gives the other `or` operand order there) */
//@ func_001B1B30 0x1b1b30
void func_001B1B30(s16 *r, s16 *uv, int z, int b, u64 tex, int k, int n) {
    u64 *p;
    f32 t;
    f32 fw;
    int a;
    u64 c0;
    u64 c1;
    int w;
    int zz;

    p = func_001051D0();
    p[2] = 0x48;
    p[3] = 0x43;
    func_00105310(p, b);
    t = (f32)(k % n) / (f32)(n / 3) - 1.0f;
    fw = uv[2] * cp_max(0.0f, cp_min(1.0f, t));
    if (0.0f > t) {
        a = cp_max(0.0f, cp_min(255.0f, 255.0f + 2.0f * (255.0f * t)));
    } else if (1.0f < t) {
        a = cp_max(0.0f, cp_min(255.0f, 255.0f - 2.0f * (255.0f * (t - 1.0f))));
    } else {
        a = 0xFF;
    }
    p = func_00105C70(tex, 0);
    c0 = SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
    p[4] = c0;
    c1 = SCE_GS_SET_RGBAQ(a, a, a, a, 0x3F800000);
    p[7] = c1;
    w = fw;
    p[10] = c0;
    p[13] = c1;
    zz = 0xFFFE - z;
    p[5] = SCE_GS_SET_UV(CP_UV(uv[0]), CP_UV(uv[1]));
    p[8] = SCE_GS_SET_UV(CP_UV(w + uv[0]), CP_UV(uv[1]));
    p[11] = SCE_GS_SET_UV(CP_UV(uv[0]), CP_UV(uv[3] + uv[1]));
    p[14] = SCE_GS_SET_UV(CP_UV(w + uv[0]), CP_UV(uv[3] + uv[1]));
    p[6] = SCE_GS_SET_XYZ(CP_X(r[0]), CP_YD(CP_YS(r[1])), zz);
    p[9] = SCE_GS_SET_XYZ(CP_X(w + r[0]), CP_YD(CP_YS(r[1])), zz);
    p[12] = SCE_GS_SET_XYZ(CP_X(r[0]), CP_YD(CP_YS(r[3]) + CP_YS(r[1])), zz);
    p[15] = SCE_GS_SET_XYZ(CP_X(w + r[0]), CP_YD(CP_YS(r[3]) + CP_YS(r[1])), zz);
    func_00105D10(p, b);
    p = func_00105C70(tex, 0);
    p[4] = c1;
    p[7] = c0;
    p[10] = c1;
    p[13] = c0;
    p[5] = SCE_GS_SET_UV(CP_UV(uv[0] + w), CP_UV(uv[1]));
    p[8] = SCE_GS_SET_UV(CP_UV(uv[2] + uv[0]), CP_UV(uv[1]));
    p[11] = SCE_GS_SET_UV(CP_UV(uv[0] + w), CP_UV(uv[3] + uv[1]));
    p[14] = ((u64)CP_UV(uv[3] + uv[1]) << 16) | (u64)CP_UV(uv[2] + uv[0]);
    p[6] = SCE_GS_SET_XYZ(CP_X(r[0] + w), CP_YD(CP_YS(r[1])), zz);
    p[9] = SCE_GS_SET_XYZ(CP_X(r[2] + r[0]), CP_YD(CP_YS(r[1])), zz);
    p[12] = SCE_GS_SET_XYZ(CP_X(r[0] + w), CP_YD(CP_YS(r[3]) + CP_YS(r[1])), zz);
    p[15] = SCE_GS_SET_XYZ(CP_X(r[2] + r[0]), CP_YD(CP_YS(r[3]) + CP_YS(r[1])), zz);
    func_00105D10(p, b);
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, b);
}

//@ func_001B2600 0x1b2600
static void func_001B2600(CpBuf *p, int i, int *w, int *h) {
    TexInfo *t = func_001072C0(CP_IMG(p, i));
    *w = t->w - 1;
    *h = t->h - 1;
}

/* the four window parts slide in: from 0x10 / 0x28 above (or 0x10 / 0x28 below) in 15 frames */
//@ func_001B2660 0x1b2660
void func_001B2660(void) {
    CP_LERP_FROM(D_004E2FE0.lerp[0], 0, -0x10, 0x168, 0x28, 0x80);
    CP_LERP_FROM(D_004E2FE0.lerp[2], 0, -0x28, 0x130, 0x38, 0x80);
    CP_LERP_FROM(D_004E2FE0.lerp[1], 0x98, 0x168, 0x168, 0x28, 0x80);
    CP_LERP_FROM(D_004E2FE0.lerp[3], 0xD0, 0x170, 0x130, 0x38, 0x80);
    CP_LERP_TO(D_004E2FE0.lerp[0], 0, 0, 0x168, 0x28, 0x80, 0xF);
    CP_LERP_TO(D_004E2FE0.lerp[2], 0, 0, 0x130, 0x38, 0x80, 0xF);
    CP_LERP_TO(D_004E2FE0.lerp[1], 0x98, 0x158, 0x168, 0x28, 0x80, 0xF);
    CP_LERP_TO(D_004E2FE0.lerp[3], 0xD0, 0x148, 0x130, 0x38, 0x80, 0xF);
}

//@ func_001B2820 0x1b2820
void func_001B2820(void) {
    D_004E2FE0.f8C = 0;
    D_004E2FE0.f8D = 0xF;
}

//@ func_001B2840 0x1b2840
void func_001B2840(CpBuf *p, int i) {
    CpWork *w = &D_004E2FE0;
    int ww;
    int hh;
    if (p != NULL) {
        func_001B2820();
        func_001B2600(p, i, &ww, &hh);
        CP_LERP_FROM(w->lerp[0], 0, -0x10, 0x168, 0x28, 0x80);
        CP_LERP_FROM(w->lerp[2], 0, -0x28, 0x130, 0x38, 0x80);
        CP_LERP_FROM(w->lerp[1], 0x98, 0x168, 0x168, 0x28, 0x80);
        CP_LERP_FROM(w->lerp[3], 0xD0, 0x170, 0x130, 0x38, 0x80);
        /* the image: not moving yet (func_001B29D0 sets its target), h written before w */
        w->lerp[4].cur[0] = 0xC;
        w->lerp[4].tgt[0] = 0xC;
        w->lerp[4].cur[1] = -0x28;
        w->lerp[4].tgt[1] = -0x28;
        w->lerp[4].cur[3] = hh;
        w->lerp[4].tgt[3] = hh;
        w->lerp[4].cur[2] = ww;
        w->lerp[4].tgt[2] = ww;
        w->lerp[4].len = 0;
        w->lerp[4].time = 0;
        w->lerp[4].a0 = 0;
        w->lerp[4].a1 = 0;
        CP_LERP_TO(w->lerp[0], 0, 0, 0x168, 0x28, 0x80, 0xF);
        CP_LERP_TO(w->lerp[2], 0, 0, 0x130, 0x38, 0x80, 0xF);
        CP_LERP_TO(w->lerp[1], 0x98, 0x158, 0x168, 0x28, 0x80, 0xF);
        CP_LERP_TO(w->lerp[3], 0xD0, 0x148, 0x130, 0x38, 0x80, 0xF);
    }
}

//@ func_001B29D0 0x1b29d0
static void func_001B29D0(CpWork *w, CpBuf *p, int i) {
    int ww;
    int hh;
    if ((int)w->f8D < 0) {
        return;
    }
    w->f8D--;
    if (w->f8D != 0) {
        return;
    }
    if (w->f8C == 0) {
        int a;
        int b;
        w->f8C = 1;
        w->f8D = 0xF;
        func_001B2600(p, i, &ww, &hh);
        b = hh; /* read before the stores (stores through w would order the loads after them) */
        a = ww;
        w->lerp[4].tgt[0] = 0xC;
        w->lerp[4].tgt[1] = 0xC;
        w->lerp[4].tgt[2] = a;
        w->lerp[4].tgt[3] = b;
        w->lerp[4].a1 = 0x80;
        w->lerp[4].len = 0xF;
    } else if (w->f8C == 1) {
        w->f8C = 4;
    } else if (w->f8C == 2) {
        w->f8C = 3;
    }
}

/* draws the four window parts (images i0..i3 of p) and, if img, image i4 through the
   interpolators, then steps the image's state (func_001B29D0) */
//@ func_001B2AA0 0x1b2aa0
int func_001B2AA0(CpBuf *p, int i0, int i1, int i2, int i3, int i4, int c, int img) {
    CpWork *w = &D_004E2FE0;
    s16 r[4];
    u8 a;
    if (p == NULL) {
        return 0;
    }
    a = 0x80;
    func_001B4EF0(&w->lerp[2], r, &a, 0, 1.0f);
    func_001B1890(p, i0, r[0], r[1], 0, r[2], r[3], a, c, 0);
    func_001B4EF0(&w->lerp[3], r, &a, 0, 1.0f);
    func_001B1890(p, i1, r[0], r[1], 0, r[2], r[3], a, c, 0);
    func_001B4EF0(&w->lerp[0], r, &a, 0, 1.0f);
    func_001B1890(p, i2, r[0], r[1], 0, r[2], r[3], a, c, 0);
    func_001B4EF0(&w->lerp[1], r, &a, 0, 1.0f);
    func_001B1890(p, i3, r[0], r[1], 0, r[2], r[3], a, c, 0);
    if (img != 0) {
        func_001B4EF0(&w->lerp[4], r, &a, 0, 1.0f);
        func_001B1890(p, i4, r[0], r[1], 0, r[2], r[3], a, c, 0);
    }
    func_001B29D0(w, p, i4);
    return 1;
}

//@ func_001B2CC0 0x1b2cc0
int func_001B2CC0(CpBuf *a, int b, int c, int d, int e, int f, int g) {
    return func_001B2AA0(a, b, c, d, e, f, g, 1);
}

//@ func_001B2CE0 0x1b2ce0
void func_001B2CE0(int k) {
    void *r = func_001026A0(1, k + 0xB, NULL, 1, 0, 0, D_00377D30, 0xAA8);
    func_001077F0(r, 0x3860, 0x3F93);
    func_00102E90(r);
}

//@ func_001B2D40 0x1b2d40
void func_001B2D40(void) {
    CpBuf *p = func_001026A0(1, 9, NULL, 1, 0, 0, D_00377D30, 0xABB);
    CpEnt *e = p->e;
    D_004E2FE0.tex.h[0] = func_001077F0((u8 *)p + p->size * e[0].idx, 0x3560, 0x3EE3);
    D_004E2FE0.tex.h[1] = func_001077F0((u8 *)p + p->size * e[1].idx, 0x3660, 0x3F53);
    D_004E2FE0.tex.h[2] = func_001077D0((u8 *)p + p->size * e[2].idx, 0, 0x4C, 0x80, 0x80, 0x3860, 0x3F97);
    D_004E2FE0.tex.h[2] = func_001077D0((u8 *)p + p->size * e[3].idx, 0, 0x4C, 0x80, 0x80, 0x3860, 0x3F9B);
    func_00102E90(p);
    D_004E2FE0.tex.f18 = 0;
    func_001AE940();
}

//@ func_001B2E60 0x1b2e60
void func_001B2E60(void) {
    func_001AEA20();
}
