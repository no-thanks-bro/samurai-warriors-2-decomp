/* cmnparts.c -- 0x1AE940-0x1B2E80 (40 functions, 0x4540 bytes): the common UI-parts drawing API
   (sprites of pack images, glyphs with outlines, texture handles). Batch 50: 26 of 40 in C.
   Functions tagged "//@ name 0xADDR" for tools/mwcc_try.py; docs/notes/batch50.md.

   Data of this unit (all still owned by the asm side / splat):
     .bss    0x4E2FE0-0x4E3090  the work block D_004E2FE0 (CpWork below)
     .rodata 0x377D30           "cmnparts.c" (D_00377D30; also used by asm functions -> extern)
     .data   0x363610-0x3636B0  tables of the asm functions 0x1B0250 / 0x1B0B10 */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "cmnparts.h"

/* the unit's .bss work block, 0x4E2FE0-0x4E3090 */
typedef struct {
    u64 h[3];       /* 0x90 D_004E3070 / 0x98 D_004E3078 / 0xA0 D_004E3080: texture handles */
    int f18;        /* 0xA8 D_004E3088 */
    u8 *buf;        /* 0xAC D_004E308C: 0x87 images of 0x1600 bytes (func_001AE940) */
} CpTex;
typedef struct {
    u8 f00[0x28];   /* 0x00 D_004E2FE0 (func_001B2840 / func_001B2AA0) */
    u8 f28[0x50];   /* 0x28-0x77 D_004E3008..D_004E3057 (func_001B2660) */
    u8 pad78[8];
    s16 f80;        /* 0x80-0x8A: set by func_001B29D0 */
    s16 f82;
    s16 f84;
    s16 f86;
    u8 f88;
    u8 f89;
    u8 f8A;
    u8 f8B;
    u8 f8C;         /* 0x8C D_004E306C */
    u8 f8D;         /* 0x8D D_004E306D */
    u8 pad8E[2];
    CpTex tex;      /* 0x90 D_004E3070 */
} CpWork;
extern CpWork D_004E2FE0;

extern char D_00377D30[]; /* "cmnparts.c" */

void *func_00104290(u32 size);
void func_00104720(void *p, int a);
u64 func_001077D0(void *tim, int a, int b, int c, int d, int vram, int cbp); /* tu_00106E30 (also ModelManager.c, local) */
void func_001B04F0(u64 *p, int a, QVec *v, int col, int alpha, int e, int f, f32 sx, f32 sy);
f32 func_001AF990(u64 *p, int id, QVec *pos, int col, int alpha, int f, f32 sx, f32 sy);
int func_0019CDF0(int a);

/* .data of the asm side (0x361E70.., the font state; 0x363610-0x3636B0 this unit) */
extern u64 D_00361E70[];
extern u64 D_00361E78[];
extern u8 *D_00361E88[];
extern u16 D_00361E98[];
extern u16 D_00361E9A[];
extern QVec D_00363610; /* template vector (func_001B0250) */
typedef struct {
    int x;
    int y;
} CpOfs;
extern CpOfs D_00363620[8]; /* outline offsets (func_001B03C0) */
extern QVec D_00363660; /* template vector (func_001B0B10) */
extern CpOfs D_00363670[8]; /* outline offsets (func_001B0C70) */

/* Copies the 0x87 images of pack 1/8 (0x1600 bytes each, after a 0x40-byte header) into one
   buffer. The original recomputes i * 0x1600 and &e[i] in every iteration: only
   opt_strength_reduction off gives that; the first store is written to the global directly
   (through w it uses the base register), the loop reads w->buf. */
//@ func_001AE940 0x1ae940
#pragma push
#pragma opt_strength_reduction off
void func_001AE940(void) {
    CpTex *w = &D_004E2FE0.tex;
    CpBuf *p;
    int i;
    CpEnt *e;

    D_004E2FE0.tex.buf = func_00102D80(0x10, 0xBBBC0);
    p = func_001026A0(1, 8, NULL, 1, 0, 0, D_00377D30, 0x4A1);
    e = p->e;
    for (i = 0; i < 0x87; i++) {
        func_00118E30(w->buf + i * 0x1600, (u8 *)p + p->size * e[i].idx + 0x40, 0x1600);
    }
    func_00102E90(p);
}
#pragma pop

//@ func_001AEA20 0x1aea20
void func_001AEA20(void) {
    func_00102E90(D_004E2FE0.tex.buf);
}

//@ func_001AEA40 0x1aea40
CpObj *func_001AEA40(int a, int b, int c, int d, int e, int f, int g, int h) {
    CpObj *o = func_00104290(0x170);
    func_001AEAF0(o, a, b, c, d, e, f, g, h);
    return o;
}

INCLUDE_ASM("asm/nonmatchings/cmnparts", func_001AEAF0);

INCLUDE_ASM("asm/nonmatchings/cmnparts", func_001AF1F0);

INCLUDE_ASM("asm/nonmatchings/cmnparts", func_001AF330);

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

INCLUDE_ASM("asm/nonmatchings/cmnparts", func_001AF990);

INCLUDE_ASM("asm/nonmatchings/cmnparts", func_001AFF60);

INCLUDE_ASM("asm/nonmatchings/cmnparts", func_001B0150);

INCLUDE_ASM("asm/nonmatchings/cmnparts", func_001B0250);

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

INCLUDE_ASM("asm/nonmatchings/cmnparts", func_001B04F0);

INCLUDE_ASM("asm/nonmatchings/cmnparts", func_001B0B10);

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

INCLUDE_ASM("asm/nonmatchings/cmnparts", func_001B0E20);

//@ func_001B1300 0x1b1300
void func_001B1300(void *tim, void *clut, int x, int y, int z, int w, int h, int u, int v,
                   int uw, int vh, int a, int b, int c) {
    u8 col[4];
    col[0] = 0x80;
    col[1] = 0x80;
    col[2] = 0x80;
    col[3] = a;
    func_001B0E20(tim, clut, x, y, z, w, h, u, v, uw, vh, col, b, c);
}

//@ func_001B1360 0x1b1360
void func_001B1360(void *img, int x, int y, int z, int w, int h, int u, int v, int uw, int vh,
                   int a, int b, int c) {
    func_001B1300(img, img, x, y, z, w, h, u, v, uw, vh, a, b, c);
}

//@ func_001B13D0 0x1b13d0
void func_001B13D0(void *img, int x, int y, int z, int w, int h, int a, int b, int c) {
    func_001B1360(img, x, y, z, w, h, 0, 0, -1, -1, a, b, c);
}

//@ func_001B1410 0x1b1410
void func_001B1410(void *img, int *w, int *h) {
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

INCLUDE_ASM("asm/nonmatchings/cmnparts", func_001B1B30);

//@ func_001B2600 0x1b2600
void func_001B2600(CpBuf *p, int i, int *w, int *h) {
    TexInfo *t = func_001072C0(CP_IMG(p, i));
    *w = t->w - 1;
    *h = t->h - 1;
}

INCLUDE_ASM("asm/nonmatchings/cmnparts", func_001B2660);

//@ func_001B2820 0x1b2820
void func_001B2820(void) {
    D_004E2FE0.f8C = 0;
    D_004E2FE0.f8D = 0xF;
}

INCLUDE_ASM("asm/nonmatchings/cmnparts", func_001B2840);

//@ func_001B29D0 0x1b29d0
void func_001B29D0(CpWork *w, CpBuf *p, int i) {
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
        w->f80 = 0xC;
        w->f82 = 0xC;
        w->f84 = a;
        w->f86 = b;
        w->f89 = 0x80;
        w->f8A = 0xF;
    } else if (w->f8C == 1) {
        w->f8C = 4;
    } else if (w->f8C == 2) {
        w->f8C = 3;
    }
}

INCLUDE_ASM("asm/nonmatchings/cmnparts", func_001B2AA0);

//@ func_001B2CC0 0x1b2cc0
int func_001B2CC0(int a, int b, int c, int d, int e, int f, int g) {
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
