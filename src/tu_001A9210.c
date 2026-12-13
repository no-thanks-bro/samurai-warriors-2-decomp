/* tu_001A9210 (0x1A9210-0x1AABA0, 6 functions): written from scratch in batch 192 (staging,
   harness only; not in the build).

   The window frames of the message / menu windows (tu_001B5390) and the save screen: each
   fills GS packets of the common texture pack D_004E3070 (cmnparts.c CpTex.h[0]) - a frame of
   nine sprites (func_001A9210, texture 0x3EF4), a three-strip shaded body (func_001A9A20,
   colour table D_00377D10) and bar pieces (func_001A9DE0; func_001AA340 two sprites,
   func_001AA7E0 three sprites of pack D_004E3080).
   y is in 640 x 480 screen units, converted to 640 x 448 as tu_001AABA0.c's T1AA_Y.

   Callers: func_001A9210 by func_001A9920 and tu_001B5390 func_001B8CB0; func_001A9920 by
   saveload.c func_003205E0; func_001A9A20 by tu_001B5390 func_001BABD0; func_001A9DE0 by
   func_001BE520; func_001AA340 by func_001BE520 and tu_00268030 func_00268A00;
   func_001AA7E0 by func_001BAF20.

   Batch 199 matched func_001A9210 (PartsSugo6.c's PS_FRAME as T1A9_SPR) and func_001A9DE0: the
   unit is complete.

   Data: .rodata 0x377D10-0x377D30 (D_00377D10, four colours of 8 bytes: r, g, b, alpha, then
   4 more bytes; extern here). No .bss of its own. */

#include "common.h"
#include "types.h"          /* func_00105980, func_00105A20, func_00107040 */
#include "macros.h"         /* SCE_GS_SET_RGBAQ / XYZ */

extern u64 D_004E3070[];            /* .bss texture pack handle (cmnparts.c CpTex.h[0]) */
extern u64 D_004E3080[];            /* .bss texture pack handle (cmnparts.c CpTex.h[2]) */
extern const u8 D_00377D10[][8];    /* .rodata the body colours (r, g, b, a) */

/* y in 640 x 480 screen units -> 640 x 448 (tu_001AABA0.c T1AA_Y) */
#define T1A9_Y(y) ((y) * 640 / 480 * 448 / 512)

/* one sprite of the packet at p[k + 3 .. k + 8] (texture t, colour 0x80 with alpha a, UVs, the
   two corners; y in 640 x 448 units, divided by the SPR 0x154 word) - PartsSugo6.c's PF_SPRITE
   without the packet calls */
#define T1A9_PX(v) (((v) << 4) + 0x7000)
#define T1A9_PY(v) (((v) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000)
#define T1A9_SPR(k, u0, v0, u1, v1, xa, ya, xb, yb)                              \
    p[k + 3] = t;                                                                 \
    p[k + 4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);                 \
    p[k + 5] = SCE_GS_SET_UV(u0, v0);                                             \
    p[k + 7] = SCE_GS_SET_UV(u1, v1);                                             \
    p[k + 6] = SCE_GS_SET_XYZ(T1A9_PX(xa), T1A9_PY(ya), 0xFFFE - z);              \
    p[k + 8] = SCE_GS_SET_XYZ(T1A9_PX(xb), T1A9_PY(yb), 0xFFFE - z);

/* the nine-sprite frame of texture 0x3EF4 (batch 199): corners 0x10 x 8, the edges stretched by
   w - 0x20 / h - 0x10 (w at least 0x20, the converted h at least 0x10); PartsSugo6.c's PS_FRAME
   layout and expressions, except the bottom row (y0 + h - 8 .. y0 + h) */
//@ func_001A9210 0x1a9210
void func_001A9210(u64 *p, int x, int y, int z, int w, int h, int a)
{
    u64 t = func_00107040(D_004E3070[0], 0x3EF4);
    int y0 = T1A9_Y(y);
    int m;

    h = T1A9_Y(h);
    if (w < 0x20) {
        w = 0x20;
    }
    if (h < 0x10) {
        h = 0x10;
    }
    m = w - 0x20;

    T1A9_SPR(0, 0x588, 0x748, 0x688, 0x7C8, x, y0, x + 0x10, y0 + 8)
    T1A9_SPR(10, 0x688, 0x748, 0x708, 0x7C8, x + 0x10, y0, m + (x + 0x10), y0 + 8)
    T1A9_SPR(20, 0x708, 0x748, 0x808, 0x7C8, m + (x + 0x10), y0, x + 0x20 + m, y0 + 8)
    T1A9_SPR(30, 0x588, 0x7C8, 0x688, 0x848, x, y0 + 8, x + 0x10, h - 0x10 + (y0 + 8))
    T1A9_SPR(40, 0x688, 0x7C8, 0x708, 0x848, x + 0x10, y0 + 8, m + (x + 0x10), h - 0x10 + (y0 + 8))
    T1A9_SPR(50, 0x708, 0x7C8, 0x808, 0x848, m + (x + 0x10), y0 + 8, x + 0x20 + m, h - 0x10 + (y0 + 8))
    T1A9_SPR(60, 0x588, 0x848, 0x688, 0x8C8, x, y0 + h - 8, x + 0x10, y0 + h)
    T1A9_SPR(70, 0x688, 0x848, 0x708, 0x8C8, x + 0x10, y0 + h - 8, m + (x + 0x10), y0 + h)
    T1A9_SPR(80, 0x708, 0x848, 0x808, 0x8C8, m + (x + 0x10), y0 + h - 8, x + 0x20 + m, y0 + h)
}

//@ func_001A9920 0x1a9920
void func_001A9920(int a, int b, int c, int d, int e, int f, int pri)
{
    u64 *p[9];
    u64 t = func_00107040(D_004E3070[0], 0x3EF4);
    int i;

    for (i = 0; i < 9; i++) {
        p[i] = func_00105980(t, 0);
    }
    func_001A9210(p[0], a, b, c, d, e, f);
    for (i = 0; i < 9; i++) {
        func_00105A20(p[i], pri);
    }
}

/* the shaded body: three Gouraud strips of four vertices (p[3..10], p[15..22], p[27..34]):
   alpha 0 -> 0x40 over the top fifth, 0x40 -> the colour's alpha down to the bottom, then a
   one-line dark edge */
//@ func_001A9A20 0x1a9a20
void func_001A9A20(u64 *p, int x, int y, int z, int w, int h, int col)
{
    const u8 *c;
    int h5;

    p[4] = SCE_GS_SET_XYZ((x << 4) + 0x7000, (T1A9_Y(y) << 3) + 0x7900, 0xFFFE - z);
    p[6] = SCE_GS_SET_XYZ(((w + x) << 4) + 0x7000, (T1A9_Y(y) << 3) + 0x7900, 0xFFFE - z);
    h5 = h / 5;
    
    p[8] = SCE_GS_SET_XYZ((x << 4) + 0x7000, ((T1A9_Y(h5 + 1) + T1A9_Y(y)) << 3) + 0x7900, 0xFFFE - z);
    p[10] = SCE_GS_SET_XYZ(((w + x) << 4) + 0x7000, ((T1A9_Y(h5 + 1) + T1A9_Y(y)) << 3) + 0x7900, 0xFFFE - z);
    c = D_00377D10[col];
    p[3] = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], 0, 0x3F800000);
    p[5] = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], 0, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], 0x40, 0x3F800000);
    p[9] = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], 0x40, 0x3F800000);

    p[16] = SCE_GS_SET_XYZ((x << 4) + 0x7000, (T1A9_Y(y + h5) << 3) + 0x7900, 0xFFFE - z);
    p[18] = SCE_GS_SET_XYZ(((w + x) << 4) + 0x7000, (T1A9_Y(y + h5) << 3) + 0x7900, 0xFFFE - z);
    p[20] = SCE_GS_SET_XYZ((x << 4) + 0x7000, ((T1A9_Y(h - h5 + 2) + T1A9_Y(y + h5)) << 3) + 0x7900, 0xFFFE - z);
    p[22] = SCE_GS_SET_XYZ(((w + x) << 4) + 0x7000, ((T1A9_Y(h - h5 + 2) + T1A9_Y(y + h5)) << 3) + 0x7900, 0xFFFE - z);
    p[15] = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], 0x40, 0x3F800000);
    p[17] = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], 0x40, 0x3F800000);
    p[19] = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], c[3], 0x3F800000);
    p[21] = SCE_GS_SET_RGBAQ(c[0], c[1], c[2], c[3], 0x3F800000);

    p[28] = SCE_GS_SET_XYZ((x << 4) + 0x7000, (T1A9_Y(y + h) << 3) + 0x7900, 0xFFFE - z);
    p[30] = SCE_GS_SET_XYZ(((w + x) << 4) + 0x7000, (T1A9_Y(y + h) << 3) + 0x7900, 0xFFFE - z);
    p[32] = SCE_GS_SET_XYZ((x << 4) + 0x7000, ((T1A9_Y(y + h) + 1) << 3) + 0x7900, 0xFFFE - z);
    p[34] = SCE_GS_SET_XYZ(((w + x) << 4) + 0x7000, ((T1A9_Y(y + h) + 1) << 3) + 0x7900, 0xFFFE - z);
    p[27] = SCE_GS_SET_RGBAQ(0x1A, 0x1A, 0x28, 0x40, 0x3F800000);
    p[29] = SCE_GS_SET_RGBAQ(0x1A, 0x1A, 0x28, 0x40, 0x3F800000);
    p[31] = SCE_GS_SET_RGBAQ(0x1A, 0x1A, 0x28, 0x40, 0x3F800000);
    p[33] = SCE_GS_SET_RGBAQ(0x1A, 0x1A, 0x28, 0x40, 0x3F800000);
}

/* a three-piece bar of texture 0x3F3E (batch 199; func_001AA340's twin): f = a 0x10-wide cap on
   the left, the middle stretched to w - 0x18, an 8-wide cap on the right; else the caps
   mirrored (8 left, 0x10 right) */
//@ func_001A9DE0 0x1a9de0
void func_001A9DE0(u64 *p, int x, int y, int z, int w, int h, int a, int f)
{
    u64 t = func_00107040(D_004E3070[0], 0x3F3E);
    int m = w - 0x18;
    int y1;
    int v = y * 640 / 480 * 448;

    /* T1A9_Y(y) with the / 512 spelt out: y gets two definitions and keeps its s-register */
    y = v >> 9;
    if (v < 0) {
        y = (v + 0x1FF) >> 9;
    }
    y1 = T1A9_Y(h);

    p[3] = t;
    if (f) {
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        p[5] = SCE_GS_SET_UV(0x1908, 8);
        p[7] = SCE_GS_SET_UV(0x1A08, 0x1C8);
        p[6] = SCE_GS_SET_XYZ((x << 4) + 0x7000, (y * 16 - 0xE00) / *(int *)0x70000154 + 0x8000, 0xFFFE - z);
        p[8] = SCE_GS_SET_XYZ(((x + 0x10) << 4) + 0x7000, ((y1 + y) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000,
                              0xFFFE - z);
        x += 0x10;
    } else {
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        p[7] = SCE_GS_SET_UV(0x1A88, 0x1C8);
        p[5] = SCE_GS_SET_UV(0x1B08, 8);
        p[6] = SCE_GS_SET_XYZ((x << 4) + 0x7000, (y * 16 - 0xE00) / *(int *)0x70000154 + 0x8000, 0xFFFE - z);
        p[8] = SCE_GS_SET_XYZ(((x + 8) << 4) + 0x7000, ((y1 + y) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000,
                              0xFFFE - z);
        x += 8;
    }
    p[13] = t;
    p[14] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[15] = SCE_GS_SET_UV(0x1A08, 8);
    p[17] = SCE_GS_SET_UV(0x1A88, 0x1C8);
    p[16] = SCE_GS_SET_XYZ((x << 4) + 0x7000, (y * 16 - 0xE00) / *(int *)0x70000154 + 0x8000, 0xFFFE - z);
    p[18] = SCE_GS_SET_XYZ(((m + x) << 4) + 0x7000, ((y1 + y) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000,
                           0xFFFE - z);
    x += m;
    p[23] = t;
    if (f) {
        p[24] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        p[25] = SCE_GS_SET_UV(0x1A88, 8);
        p[27] = SCE_GS_SET_UV(0x1B08, 0x1C8);
        p[26] = SCE_GS_SET_XYZ((x << 4) + 0x7000, (y * 16 - 0xE00) / *(int *)0x70000154 + 0x8000, 0xFFFE - z);
        p[28] = SCE_GS_SET_XYZ(((x + 8) << 4) + 0x7000, ((y1 + y) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000,
                               0xFFFE - z);
    } else {
        p[24] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        p[27] = SCE_GS_SET_UV(0x1908, 0x1C8);
        p[25] = SCE_GS_SET_UV(0x1A08, 8);
        p[26] = SCE_GS_SET_XYZ((x << 4) + 0x7000, (y * 16 - 0xE00) / *(int *)0x70000154 + 0x8000, 0xFFFE - z);
        p[28] = SCE_GS_SET_XYZ(((x + 0x10) << 4) + 0x7000, ((y1 + y) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000,
                               0xFFFE - z);
    }
}

/* a two-piece bar of texture 0x3F3F (g) or 0x3EF3: f = the stretched part (w - 0x18) on the
   left and a 0x18-wide cap on the right, else the cap (mirrored) on the left */
//@ func_001AA340 0x1aa340
void func_001AA340(u64 *p, int x, int y, int z, int w, int h, int a, int f, int g)
{
    int m = w - 0x18;
    int y0 = T1A9_Y(y);
    int y1 = T1A9_Y(h);
    u64 t;

    if (g) {
        t = func_00107040(D_004E3070[0], 0x3F3F);
    } else {
        t = func_00107040(D_004E3070[0], 0x3EF3);
    }
    if (f) {
        p[3] = t;
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        p[5] = SCE_GS_SET_UV(0x388, 0x748);
        p[7] = SCE_GS_SET_UV(0x408, 0x8C8);
        p[6] = SCE_GS_SET_XYZ((x << 4) + 0x7000, (y0 * 16 - 0xE00) / *(int *)0x70000154 + 0x8000, 0xFFFE - z);
        p[8] = SCE_GS_SET_XYZ(((m + x) << 4) + 0x7000, ((y1 + y0) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000,
                              0xFFFE - z);
        x += m;
        p[13] = t;
        p[14] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        p[15] = SCE_GS_SET_UV(0x408, 0x748);
        p[17] = SCE_GS_SET_UV(0x588, 0x8C8);
        p[16] = SCE_GS_SET_XYZ((x << 4) + 0x7000, (y0 * 16 - 0xE00) / *(int *)0x70000154 + 0x8000, 0xFFFE - z);
        p[18] = SCE_GS_SET_XYZ(((x + 0x18) << 4) + 0x7000, ((y1 + y0) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000,
                               0xFFFE - z);
    } else {
        p[3] = t;
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        p[7] = SCE_GS_SET_UV(0x408, 0x8C8);
        p[5] = SCE_GS_SET_UV(0x588, 0x748);
        p[6] = SCE_GS_SET_XYZ((x << 4) + 0x7000, (y0 * 16 - 0xE00) / *(int *)0x70000154 + 0x8000, 0xFFFE - z);
        p[8] = SCE_GS_SET_XYZ(((x + 0x18) << 4) + 0x7000, ((y1 + y0) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000,
                              0xFFFE - z);
        x += 0x18;
        p[13] = t;
        p[14] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
        p[17] = SCE_GS_SET_UV(0x388, 0x8C8);
        p[15] = SCE_GS_SET_UV(0x408, 0x748);
        p[16] = SCE_GS_SET_XYZ((x << 4) + 0x7000, (y0 * 16 - 0xE00) / *(int *)0x70000154 + 0x8000, 0xFFFE - z);
        p[18] = SCE_GS_SET_XYZ(((m + x) << 4) + 0x7000, ((y1 + y0) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000,
                               0xFFFE - z);
    }
}

/* a bar of three sprites of texture 0x3F97 (pack D_004E3080): a 0x90-wide left cap (texels
   0..0x48), the middle stretched to w - 0x120 (w at least 0x120), the right cap mirrored; y / h
   divided by the SPR 0x154 word as tu_001AABA0.c's T1AA_SPRITE */
//@ func_001AA7E0 0x1aa7e0
void func_001AA7E0(u64 *p, int x, int y, int z, int w, int h, int a)
{
    int y0 = T1A9_Y(y);
    int y1 = T1A9_Y(h);
    int m;
    u64 c;

    w = (w > 0x120) ? w : 0x120;
    m = w - 0x120;
    p[3] = func_00107040(D_004E3080[0], 0x3F97);
    c = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[4] = c;
    p[5] = SCE_GS_SET_UV(8, 0x4C8);
    p[7] = SCE_GS_SET_UV(0x488, 0x688);
    p[6] = SCE_GS_SET_XYZ((x << 4) + 0x7000, (y0 * 16 - 0xE00) / *(int *)0x70000154 + 0x8000, 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(((x + 0x90) << 4) + 0x7000, ((y1 + y0) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000,
                          0xFFFE - z);
    x += 0x90;
    p[13] = func_00107040(D_004E3080[0], 0x3F97);
    p[14] = c;
    p[15] = SCE_GS_SET_UV(0x488, 0x4C8);
    p[17] = SCE_GS_SET_UV(0x4F8, 0x688);
    p[16] = SCE_GS_SET_XYZ((x << 4) + 0x7000, (y0 * 16 - 0xE00) / *(int *)0x70000154 + 0x8000, 0xFFFE - z);
    p[18] = SCE_GS_SET_XYZ(((m + x) << 4) + 0x7000, ((y1 + y0) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000,
                           0xFFFE - z);
    x += m;
    p[23] = func_00107040(D_004E3080[0], 0x3F97);
    p[24] = c;
    p[27] = SCE_GS_SET_UV(8, 0x688);
    p[25] = SCE_GS_SET_UV(0x488, 0x4C8);
    p[26] = SCE_GS_SET_XYZ((x << 4) + 0x7000, (y0 * 16 - 0xE00) / *(int *)0x70000154 + 0x8000, 0xFFFE - z);
    p[28] = SCE_GS_SET_XYZ(((x + 0x90) << 4) + 0x7000, ((y1 + y0) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000,
                           0xFFFE - z);
}
