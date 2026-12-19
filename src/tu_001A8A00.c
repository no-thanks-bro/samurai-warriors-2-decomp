/* tu_001A8A00: written from scratch as a staging file (batch 268). The file map's row
   tu_001A8A00 (0x1A8A00-0x1A9210, 2 functions), right before src/tu_001A9210.c. Boundary:
   docs/notes/batch268.md, "Unit boundary: tu_001A8A00".

   A window frame of nine sprites (the twin of tu_001A9210.c's func_001A9920 /
   func_001A9210, which is the next row): func_001A9110 takes nine sprite packets of texture
   0x3EF4 (func_00105980, one after the other in the packet buffer), has func_001A8A00 fill
   them (it is given the first one and writes the nine 0x50-byte packets in a row, each with
   the texture 0x3F5D of the pack D_004E3078 - func_001A9210's code with this texture's UVs)
   and sends them (func_00105A20). No data. */

#include "common.h"
#include "types.h"          /* D_004E3070 / 3078, func_00107040, func_00105980 / 0x105A20, func_001A9110 */
#include "macros.h"         /* SCE_GS_SET_RGBAQ / UV / XYZ */

/* ---- this unit ---- */

/* y in 640 x 480 screen units -> 640 x 448 (tu_001A9210.c T1A9_Y) */
#define T1A8_Y(y) ((y) * 640 / 480 * 448 / 512)

/* one sprite of the packet at p[k + 3 .. k + 8] (tu_001A9210.c T1A9_SPR) */
#define T1A8_PX(v) (((v) << 4) + 0x7000)
#define T1A8_PY(v) (((v) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000)
#define T1A8_SPR(k, u0, v0, u1, v1, xa, ya, xb, yb)                              \
    p[k + 3] = t;                                                                 \
    p[k + 4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);                 \
    p[k + 5] = SCE_GS_SET_UV(u0, v0);                                             \
    p[k + 7] = SCE_GS_SET_UV(u1, v1);                                             \
    p[k + 6] = SCE_GS_SET_XYZ(T1A8_PX(xa), T1A8_PY(ya), 0xFFFE - z);              \
    p[k + 8] = SCE_GS_SET_XYZ(T1A8_PX(xb), T1A8_PY(yb), 0xFFFE - z);

/* the nine-sprite frame of texture 0x3F5D of the pack D_004E3078: tu_001A9210.c's
   func_001A9210 (the frame of 0x3EF4) with this texture and its UV rows / columns */
//@ func_001A8A00 0x1A8A00
static void func_001A8A00(u64 *p, int x, int y, int z, int w, int h, int a)
{
    u64 t = func_00107040(D_004E3078[0], 0x3F5D);
    int y0 = T1A8_Y(y);
    int m;

    h = T1A8_Y(h);
    if (w < 0x20) {
        w = 0x20;
    }
    if (h < 0x10) {
        h = 0x10;
    }
    m = w - 0x20;

    T1A8_SPR(0, 0xA88, 0x488, 0xB88, 0x508, x, y0, x + 0x10, y0 + 8)
    T1A8_SPR(10, 0xB88, 0x488, 0xC08, 0x508, x + 0x10, y0, m + (x + 0x10), y0 + 8)
    T1A8_SPR(20, 0xC08, 0x488, 0xD08, 0x508, m + (x + 0x10), y0, x + 0x20 + m, y0 + 8)
    T1A8_SPR(30, 0xA88, 0x508, 0xB88, 0x588, x, y0 + 8, x + 0x10, h - 0x10 + (y0 + 8))
    T1A8_SPR(40, 0xB88, 0x508, 0xC08, 0x588, x + 0x10, y0 + 8, m + (x + 0x10), h - 0x10 + (y0 + 8))
    T1A8_SPR(50, 0xC08, 0x508, 0xD08, 0x588, m + (x + 0x10), y0 + 8, x + 0x20 + m, h - 0x10 + (y0 + 8))
    T1A8_SPR(60, 0xA88, 0x588, 0xB88, 0x608, x, y0 + h - 8, x + 0x10, y0 + h)
    T1A8_SPR(70, 0xB88, 0x588, 0xC08, 0x608, x + 0x10, y0 + h - 8, m + (x + 0x10), y0 + h)
    T1A8_SPR(80, 0xC08, 0x588, 0xD08, 0x608, m + (x + 0x10), y0 + h - 8, x + 0x20 + m, y0 + h)
}

//@ func_001A9110 0x1A9110
void func_001A9110(int x, int y, int z, int w, int h, int alpha, int a)
{
    u64 *p[9];
    u64 tex;
    int i;

    tex = func_00107040(D_004E3070[0], 0x3EF4);
    for (i = 0; i < 9; i++) {
        p[i] = func_00105980(tex, 0);
    }
    func_001A8A00(p[0], x, y, z, w, h, alpha);
    for (i = 0; i < 9; i++) {
        func_00105A20(p[i], a);
    }
}
