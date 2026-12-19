/* tu_001A7EA0: written from scratch as a staging file (batch 268). The file map's row
   tu_001A7EA0 (0x1A7EA0-0x1A8A00, 2 functions), after the row tu_001A7B50. Boundary:
   docs/notes/batch268.md, "Unit boundary: tu_001A7EA0".

   The scroll bar (types.h: func_001A8860): eight sprite packets from the common parts
   textures 0x3F25 (one), 0x3F26 (one) and 0x3F27 (six; func_001A8860 fetches the 0x3F28
   handle without using it), filled by func_001A7EA0 (given the first packet; it writes the
   eight 0x50-byte packets in a row, the last three with the 0x3F28 handle) and sent
   (func_00105A20). No data. */

#include "common.h"
#include "types.h"          /* D_004E3070, func_00107040, func_00105980 / 0x105A20, func_001A8860 */
#include "macros.h"         /* SCE_GS_SET_RGBAQ / UV / XYZ */

/* ---- this unit ---- */

/* y in 640 x 480 screen units -> 640 x 448 (tu_001A8A00.c T1A8_Y), applied to each
   coordinate on its own */
#define T1A7_Y(y) ((y) * 640 / 480 * 448 / 512)

/* one sprite of the packet at p[k + 3 .. k + 8] with texture t (tu_001A8A00.c T1A8_SPR) */
#define T1A7_PX(v) (((v) << 4) + 0x7000)
#define T1A7_PY(v) ((T1A7_Y(v) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000)
#define T1A7_SPR(k, t, u0, v0, u1, v1, xa, ya, xb, yb)                           \
    p[k + 3] = t;                                                                 \
    p[k + 4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);                 \
    p[k + 5] = SCE_GS_SET_UV(u0, v0);                                             \
    p[k + 7] = SCE_GS_SET_UV(u1, v1);                                             \
    p[k + 6] = SCE_GS_SET_XYZ(T1A7_PX(xa), T1A7_PY(ya), 0xFFFE - z);              \
    p[k + 8] = SCE_GS_SET_XYZ(T1A7_PX(xb), T1A7_PY(yb), 0xFFFE - z);

/* the scroll bar at x, y (height h; w unused): the up arrow (0x3F25), the down arrow at
   y + h - 0x10 (0x3F26), the track's top cap, body and bottom cap (0x3F27) over the h - 0x24
   lines l between, and the thumb (0x3F28: cap, body, cap) at top = y + 0x10 + l * pos / n,
   l * vis / n lines long. Each y goes through T1A7_Y by itself. Batch 261 (5 runs): sprite 3's
   second y is the named local b set right before its store - a local set earlier is computed
   early, the expression written three times is folded to l + (y + 0x14) in sprite 4 */
//@ func_001A7EA0 0x1a7ea0
static void func_001A7EA0(u64 *p, int x, int y, int z, int w, int h, int a, int n, int vis, int pos)
{
    u64 t0;
    u64 t1;
    u64 t2;
    u64 t3;
    int m;
    int l;
    int len;
    int top;
    int b;

    m = h - 0x20;
    l = m - 4;
    len = l * vis / n;
    top = y + 0x10 + l * pos / n;
    t0 = func_00107040(D_004E3070[0], 0x3F25);
    t1 = func_00107040(D_004E3070[0], 0x3F26);
    t2 = func_00107040(D_004E3070[0], 0x3F27);
    t3 = func_00107040(D_004E3070[0], 0x3F28);

    T1A7_SPR(0, t0, 0x1088, 0xB08, 0x1178, 0xBF8, x, y, x + 0x10, y + 0x10)
    T1A7_SPR(10, t1, 0x1188, 0xB08, 0x1278, 0xBF8, x, y + 0x10 + m, x + 0x10, m + 0x20 + y)
    T1A7_SPR(20, t2, 0x1288, 0xB08, 0x12F8, 0xB18, x + 4, y + 0x10, x + 0xC, y + 0x12)
    p[33] = t2;
    p[34] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[35] = SCE_GS_SET_UV(0x1288, 0xB28);
    p[37] = SCE_GS_SET_UV(0x12F8, 0xB58);
    p[36] = SCE_GS_SET_XYZ(T1A7_PX(x + 4), T1A7_PY(y + 0x12), 0xFFFE - z);
    b = l + (y + 0x12);
    p[38] = SCE_GS_SET_XYZ(T1A7_PX(x + 0xC), T1A7_PY(b), 0xFFFE - z);
    T1A7_SPR(40, t2, 0x1288, 0xB68, 0x12F8, 0xB78, x + 4, b, x + 0xC, b + 2)
    T1A7_SPR(50, t3, 0x1288, 0xB88, 0x12F8, 0xB98, x + 4, top, x + 0xC, top + 2)
    T1A7_SPR(60, t3, 0x1288, 0xBA8, 0x12F8, 0xBD8, x + 4, top + 2, x + 0xC, len + (top + 2))
    T1A7_SPR(70, t3, 0x1288, 0xBE8, 0x12F8, 0xBF8, x + 4, len + (top + 2), x + 0xC, len + 4 + top)
}

//@ func_001A8860 0x1A8860
void func_001A8860(int x, int y, int z, int w, int h, int alpha, int n, int vis, int pos, int a)
{
    u64 *p[8];
    u64 t0;
    u64 t1;
    u64 t2;
    int i;

    t0 = func_00107040(D_004E3070[0], 0x3F25);
    t1 = func_00107040(D_004E3070[0], 0x3F26);
    t2 = func_00107040(D_004E3070[0], 0x3F27);
    func_00107040(D_004E3070[0], 0x3F28);
    p[0] = func_00105980(t0, 0);
    p[1] = func_00105980(t1, 0);
    for (i = 2; i < 5; i++) {
        p[i] = func_00105980(t2, 0);
    }
    for (i = 5; i < 8; i++) {
        p[i] = func_00105980(t2, 0);
    }
    func_001A7EA0(p[0], x, y, z, w, h, alpha, n, vis, pos);
    for (i = 0; i < 8; i++) {
        func_00105A20(p[i], a);
    }
}
