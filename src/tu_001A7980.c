/* tu_001A7980: written from scratch as a staging file (batch 268). The file map's row
   tu_001A7980 (0x1A7980-0x1A7B50, 3 functions), right after src/tu_001A1EB0.c. Boundary:
   docs/notes/batch268.md, "Unit boundary: tu_001A7980".

   The digit helpers of the number drawing: func_001A7980 is the number of decimal digits of v
   (1..11), func_001A79D0 / func_001A7AA0 write the texel corners (GS UV words, 12.4 fixed
   point plus a half texel) of digit n % 10 into a sprite packet: the large digits are a 5 x 2
   grid of 40 x 48 texels from (200, 0), the small ones of 16 x 16 from (360, 192). No data. */

#include "common.h"
#include "macros.h"         /* SCE_GS_SET_UV */

/* ---- this unit ---- */

/* the number of decimal digits of v */
//@ func_001A7980 0x1A7980
int func_001A7980(int v)
{
    int n = 1;
    int i;

    for (i = 0; i < 10; i++) {
        v /= 10;
        if (v == 0) {
            break;
        }
        n++;
    }
    return n;
}

/* the four texel corners of the large digit n % 10 (UV words p[5], p[7], p[9], p[11]) */
//@ func_001A79D0 0x1A79D0
void func_001A79D0(int n, u64 *p)
{
    int d = n % 10;
    int x = (d % 5) * 40 + 200;
    int y = (d / 5) * 48;

    p[5] = SCE_GS_SET_UV((x << 4) | 8, (y << 4) | 8);
    p[7] = SCE_GS_SET_UV(((x + 40) << 4) | 8, (y << 4) | 8);
    p[9] = SCE_GS_SET_UV((x << 4) | 8, ((y + 48) << 4) | 8);
    p[11] = SCE_GS_SET_UV(((x + 40) << 4) | 8, ((y + 48) << 4) | 8);
}

/* the two texel corners of the small digit n % 10 (UV words p[5], p[7]) */
//@ func_001A7AA0 0x1A7AA0
void func_001A7AA0(int n, u64 *p)
{
    int d = n % 10;
    int x = (d % 5) * 16 + 360;
    int y = (d / 5) * 16 + 192;

    p[5] = SCE_GS_SET_UV((x << 4) | 8, (y << 4) | 8);
    p[7] = SCE_GS_SET_UV(((x + 16) << 4) | 8, ((y + 16) << 4) | 8);
}
