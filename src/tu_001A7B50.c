/* tu_001A7B50: written from scratch as a staging file (batch 268). The file map's row
   tu_001A7B50 (0x1A7B50-0x1A7EA0, 2 functions), after the row tu_001A7980. Boundary:
   docs/notes/batch268.md, "Unit boundary: tu_001A7B50" (probably one source file with
   tu_001A7980: it calls both of that row's digit helpers' kind).

   The number drawing: func_001A7D60 draws the number n right-aligned in k digits (k = -1: as
   many as n has), one textured sprite per digit from the common parts texture 0x3F42
   (func_001A7B50 fills the sprite packet: colour, the digit's texels func_001A7AA0, the two
   corners in screen pixels, y / h scaled 640/480 * 448/512 and divided by the SPR 0x154 word
   as PartsSugo6.c's frames). No data. */

#include "common.h"
#include "types.h"          /* D_004E3070, func_00107040, func_00105980 / 0x105A20 */
#include "macros.h"         /* SPR, SCE_GS_SET_RGBAQ / XYZ */

/* ---- other units ---- */

int func_001A7980(int v);                   /* tu_001A7980: number of digits */
void func_001A7AA0(int n, u64 *p);          /* tu_001A7980: the small digit's texels */

/* ---- this unit ---- */

/* screen coordinates as PartsSugo6.c's PF_X / PF_Y / PS_SY */
#define T1A7_X(v) ((v) * 16 + 0x7000)
#define T1A7_Y(v) (((v) * 16 - 0xE00) / SPR(int, 0x154) + 0x8000)
#define T1A7_SY(y) ((y) * 640 / 480 * 448 / 512)

/* the sprite of digit d at (x, y), size w x h, depth z */
//@ func_001A7B50 0x1A7B50
static void func_001A7B50(u64 *p, int d, int x, int y, int z, int w, int h, int alpha)
{
    int sy;

    p[3] = func_00107040(D_004E3070[0], 0x3F42);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    func_001A7AA0(d, p);
    p[6] = SCE_GS_SET_XYZ(T1A7_X(x), T1A7_Y(T1A7_SY(y)), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(T1A7_X(w + x), T1A7_Y(T1A7_SY(h) + T1A7_SY(y)), 0xFFFE - z);
}

/* the number n in k digits (-1: its own count), the last digit's sprite at x + (k - 1) * w */
//@ func_001A7D60 0x1A7D60
void func_001A7D60(int n, int k, int x, int y, int z, int w, int h, int alpha, int a)
{
    int nd;
    u64 *p;
    int i;
    int px;

    nd = func_001A7980(n);
    if (k == -1) {
        k = nd;
    }
    px = x + (k - 1) * w;
    for (i = 0; i < k; i++) {
        if (n <= 0) {
            break;
        }
        p = func_00105980(func_00107040(D_004E3070[0], 0x3F42), 0);
        func_001A7B50(p, n % 10, px, y, z, w, h, alpha);
        func_00105A20(p, a);
        px -= w;
        n /= 10;
    }
}
