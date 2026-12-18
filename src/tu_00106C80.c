/* tu_00106C80: written from scratch as a staging file (batch 252). The file map's rows
   tu_00106C10_gs (from its third function: 0x106C80-0x106E30), tu_00106E30 (0x106E30-0x107830)
   and tu_00107830 (0x107830-0x107928): 0x106C80-0x107928, 19 functions, the last MWCC code
   before the GCC library island at 0x107928. Boundary: docs/notes/batch252.md, "Unit
   boundary: tu_00106C80".

   The TIM2 textures (a variant of Sony's tim2.c sample): the image upload (func_00106C80:
   sceGsSetDefLoadImage / sceGsExecLoadImage), log2 and buffer width of a size
   (func_00106D10 / func_00106D50), the size rounded to the GS block / page
   (func_00106E30), the TEX0 words (func_00107000 / func_00107040 / func_00107080), the
   TIM2 header checks (func_001071B0 .. func_001072F0), the CLUT and image upload of one
   picture (func_00107310 / func_001074F0) and the entry points (func_00107650 and its three
   wrappers, func_00107830 for a picture already in VRAM).

   Data: none (D_0039C3AC is tu_00100DE0's .sbss word, extern). */

#include "common.h"

/* ---- types ---- */

/* TIM2_PICTUREHEADER (Sony's tim2.h; the picture header at file + 0x10) */
typedef struct {
    u32 TotalSize;          /* 0x00 */
    u32 ClutSize;           /* 0x04 */
    u32 ImageSize;          /* 0x08 */
    u16 HeaderSize;         /* 0x0C */
    u16 ClutColors;         /* 0x0E */
    u8 PictFormat;          /* 0x10 */
    u8 MipMapTextures;      /* 0x11 */
    u8 ClutType;            /* 0x12 */
    u8 ImageType;           /* 0x13 */
    u16 ImageWidth;         /* 0x14 */
    u16 ImageHeight;        /* 0x16 */
    u64 GsTex0;             /* 0x18 */
    u64 GsTex1;             /* 0x20 */
    u32 GsRegs;             /* 0x28 */
    u32 GsTexClut;          /* 0x2C */
} T106Pic; /* 0x30 */

/* libgraph's sceGsTex0 (u64 bitfields) */
typedef struct {
    u64 TBP0 : 14;
    u64 TBW : 6;
    u64 PSM : 6;
    u64 TW : 4;
    u64 TH : 4;
    u64 TCC : 1;
    u64 TFX : 2;
    u64 CBP : 14;
    u64 CPSM : 4;
    u64 CSM : 1;
    u64 CSA : 5;
    u64 CLD : 3;
} T106Tex0;

/* libgraph's sceGsLoadImage (six qwords) */
typedef struct {
    u64 d[12];
} T106Li;

/* ---- data (extern) ---- */

extern volatile int D_0039C3AC;         /* .sbss tu_00100DE0: the packet buffers are set */

/* ---- prototypes ---- */

/* libgraph / libkernl (Sony SDK, GCC islands) */
int func_00126BB0(T106Li *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h); /* sceGsSetDefLoadImage */
int func_00126D98(T106Li *lp, void *src);                   /* sceGsExecLoadImage */
int sceGsSyncPath(int mode, u16 timeout);
void FlushCache(int op);

void func_00106C80(void *src, int dbp, int dbw, int dpsm, int x, int y, int w, int h);
int func_00106D10(int n);
int func_00106D50(int psm, int w);
static int func_00106E30(int psm, int *w, int *h);
u64 func_00107000(u64 tex, u64 clut);
u64 func_00107040(u64 tex, int cbp);
u64 func_00107080(int tbp, int psm, int cbp, int cpsm, int w, int h);
int func_001071B0(u8 *tim);
int func_00107240(T106Pic *ph);
T106Pic *func_001072C0(u8 *tim);
int func_001072D0(u8 *tim);
int func_001072F0(u8 *tim);
static u64 func_00107310(u8 *src, T106Pic *ph, int cbp, int *pnext);
static u64 func_001074F0(u8 *src, T106Pic *ph, int x, int y, int w, int h, int tbp, int *pnext);
static u64 func_00107650(u8 *tim, int x, int y, int w, int h, int tbp, int cbp, int *ptbp, int *pcbp);
void func_00107790(u8 *tim, int tbp, int cbp, int *ptbp, int *pcbp);
u64 func_001077D0(u8 *tim, int x, int y, int w, int h, int tbp, int cbp);
u64 func_001077F0(u8 *tim, int tbp, int cbp);
u64 func_00107830(u8 *tim, int tbp, int cbp);

/* libgraph's SCE_GS_SET_TEX0 */
#define T106_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u64)(tbp) | ((u64)(tbw) << 14) | ((u64)(psm) << 20) | ((u64)(tw) << 26) | \
     ((u64)(th) << 30) | ((u64)(tcc) << 34) | ((u64)(tfx) << 35) | ((u64)(cbp) << 37) | \
     ((u64)(cpsm) << 51) | ((u64)(csm) << 55) | ((u64)(csa) << 56) | ((u64)(cld) << 61))

//@ func_00106C80 0x106C80
void func_00106C80(void *src, int dbp, int dbw, int dpsm, int x, int y, int w, int h) {
    T106Li li;
    func_00126BB0(&li, dbp, dbw, dpsm, x, y, w, h);
    FlushCache(0);
    D_0039C3AC = 0;
    func_00126D98(&li, src);
    sceGsSyncPath(0, 0);
    D_0039C3AC = 1;
}

//@ func_00106D10 0x106D10
int func_00106D10(int n) {
    int v = 1;
    int i;
    for (i = 0; i < 10; i++) {
        if (v >= n) {
            break;
        }
        v <<= 1;
    }
    return i;
}

//@ func_00106D50 0x106D50
int func_00106D50(int psm, int w) {
    int r;
    switch (psm) {
    case 0:
        r = (w + 63) / 64 * 64;
        break;
    case 1:
        r = (w + 63) / 64 * 64;
        break;
    case 2:
        r = (w + 63) / 64 * 64;
        break;
    case 0x13:
        r = (w + 127) / 128 * 128;
        break;
    case 0x14:
        r = (w + 127) / 128 * 128;
        break;
    default:
        r = 0;
        break;
    }
    return r / 64;
}

//@ func_00106E30 0x106E30
static int func_00106E30(int psm, int *w, int *h) {
    int k = 0;
    int bw, bh, pw, ph;
    int cw, ch, rw, rh;
    switch (psm) {
    case 0:
    case 1:
        k = 0;
        break;
    case 2:
        k = 1;
        break;
    case 0x13:
        k = 2;
        break;
    case 0x14:
        k = 3;
        break;
    }
    bw = 8 << ((k + 1) / 2);
    bh = 8 << (k / 2);
    pw = 32 << ((k + 2) / 2);
    ph = 32 << ((k + 1) / 2);
    rh = 0;
    rw = 0;
    ch = 0;
    cw = 0;
    while (cw <= pw && ch <= ph) {
        cw = 8 << ((k + 1) / 2);
        ch = 8 << (k / 2);
        if (*w <= cw && *h <= ch) {
            rw = cw;
            rh = ch;
            break;
        }
        k++;
    }
    if (cw > pw || ch > ph) {
        rw = pw * ((*w + pw - 1) / pw);
        rh = ph * ((*h + ph - 1) / ph);
    }
    *w = rw;
    *h = rh;
    return rw / bw * (rh / bh);
}

//@ func_00107000 0x107000
u64 func_00107000(u64 tex, u64 clut) {
    return (tex & 0x1FFFFFFFFF) | (clut & 0xFFFFFFE000000000);
}

//@ func_00107040 0x107040
u64 func_00107040(u64 tex, int cbp) {
    ((T106Tex0 *)&tex)->CBP = cbp;
    return tex;
}

//@ func_00107080 0x107080
u64 func_00107080(int tbp, int psm, int cbp, int cpsm, int w, int h) {
    int tw = func_00106D10(w);
    int th = func_00106D10(h);
    int tbw;
    u64 tex, clut;
    func_00106E30(psm, &w, &h);
    tbw = func_00106D50(psm, w);
    tex = T106_TEX0(tbp, tbw, psm, tw, th, 1, 0, 0, 0, 0, 0, 0);
    if (cbp < 0) {
        clut = 0;
    } else {
        clut = T106_TEX0(0, 0, psm, 0, 0, 0, 0, cbp, cpsm, 0, 0, 1);
    }
    return func_00107000(tex, clut);
}

//@ func_001071B0 0x1071B0
int func_001071B0(u8 *tim) {
    if (tim[0] != 'T' || tim[1] != 'I' || tim[2] != 'M' || tim[3] != '2') {
        return 0;
    }
    if (tim[4] != 4) {
        return 0;
    }
    if (tim[5] != 0) {
        return 0;
    }
    return *(u16 *)(tim + 6) == 1;
}

//@ func_00107240 0x107240
int func_00107240(T106Pic *ph) {
    switch (ph->ImageType) {
    case 3:
        return 0;
    case 2:
        return 1;
    case 1:
        return 2;
    case 5:
        return 0x13;
    case 4:
        return 0x14;
    }
    return 0;
}

//@ func_001072C0 0x1072C0
T106Pic *func_001072C0(u8 *tim) {
    return (T106Pic *)(tim + 0x10);
}

//@ func_001072D0 0x1072D0
int func_001072D0(u8 *tim) {
    return func_001072C0(tim)->ImageWidth;
}

//@ func_001072F0 0x1072F0
int func_001072F0(u8 *tim) {
    return func_001072C0(tim)->ImageHeight;
}

//@ func_00107310 0x107310
static u64 func_00107310(u8 *src, T106Pic *ph, int cbp, int *pnext) {
    int psm, step, n, qwc;
    int i;
    int cpsm;
    int w;
    int h;
    int c;
    u8 *p;
    switch (ph->ImageType) {
    case 4:
        psm = 0x14;
        step = 1;
        w = 8;
        h = 2;
        break;
    case 5:
        psm = 0x13;
        w = 16;
        step = 4;
        h = 16;
        break;
    default:
        return 0;
    }
    n = ph->ClutColors / (w * h);
    switch (ph->ClutType & 0x3F) {
    case 1:
        cpsm = 2;
        qwc = w * h / 8;
        break;
    case 3:
        cpsm = 0;
        qwc = w * h / 4;
        break;
    default:
        return 0;
    }
    p = src;
    c = cbp;
    for (i = 0; i < n; i++) {
        func_00106C80(p, c, 1, cpsm, 0, 0, w, h);
        p += qwc * 16;
        c += step;
    }
    if (pnext) {
        *pnext = c;
    }
    return T106_TEX0(0, 0, psm, 0, 0, 0, 0, cbp, cpsm, 0, 0, 1);
}

//@ func_001074F0 0x1074F0
static u64 func_001074F0(u8 *src, T106Pic *ph, int x, int y, int w, int h, int tbp, int *pnext) {
    int tw = func_00106D10(w);
    int th = func_00106D10(h);
    int psm = func_00107240(ph);
    int size = func_00106E30(psm, &w, &h);
    int tbw = func_00106D50(psm, w);
    func_00106C80(src, tbp, tbw, psm, x, y, ph->ImageWidth, ph->ImageHeight);
    if (pnext) {
        *pnext = tbp + size;
    }
    return T106_TEX0(tbp, tbw, psm, tw, th, 1, 0, 0, 0, 0, 0, 0);
}

//@ func_00107650 0x107650
static u64 func_00107650(u8 *tim, int x, int y, int w, int h, int tbp, int cbp, int *ptbp, int *pcbp) {
    T106Pic *ph;
    u64 tex, clut;
    if (!func_001071B0(tim)) {
        return 0;
    }
    ph = (T106Pic *)(tim + 0x10);
    tex = 0;
    if (tbp < 0x4000) {
        u8 *img = (u8 *)ph + ph->HeaderSize;
        if (ph->MipMapTextures == 1) {
            if (w == 0 || h == 0) {
                w = ph->ImageWidth;
                h = ph->ImageHeight;
            }
            tex = func_001074F0(img, ph, x, y, w, h, tbp, ptbp);
        }
    }
    clut = 0;
    if (cbp < 0x4000 && (ph->ClutType & 0x3F)) {
        clut = func_00107310((u8 *)ph + ph->HeaderSize + ph->ImageSize, ph, cbp, pcbp);
    }
    return func_00107000(tex, clut);
}

//@ func_00107790 0x107790
void func_00107790(u8 *tim, int tbp, int cbp, int *ptbp, int *pcbp) {
    func_00107650(tim, 0, 0, 0, 0, tbp, cbp, ptbp, pcbp);
}

//@ func_001077D0 0x1077D0
u64 func_001077D0(u8 *tim, int x, int y, int w, int h, int tbp, int cbp) {
    return func_00107650(tim, x, y, w, h, tbp, cbp, 0, 0);
}

//@ func_001077F0 0x1077F0
u64 func_001077F0(u8 *tim, int tbp, int cbp) {
    return func_00107650(tim, 0, 0, 0, 0, tbp, cbp, 0, 0);
}

//@ func_00107830 0x107830
u64 func_00107830(u8 *tim, int tbp, int cbp) {
    T106Pic *ph;
    int psm, cpsm, ct;
    if (!func_001071B0(tim)) {
        return 0;
    }
    ph = (T106Pic *)(tim + 0x10);
    if (ph->MipMapTextures == 1 && tbp < 0x4000) {
        psm = func_00107240(ph);
        ct = ph->ClutType & 0x3F;
        if (ct && cbp < 0x4000) {
            switch (ct) {
            case 1:
                cpsm = 2;
                break;
            case 3:
                cpsm = 0;
                break;
            default:
                cpsm = -1;
                cbp = cpsm;
                break;
            }
        } else {
            cpsm = -1;
            cbp = cpsm;
        }
        return func_00107080(tbp, psm, cbp, cpsm, ph->ImageWidth, ph->ImageHeight);
    }
    return 0;
}
