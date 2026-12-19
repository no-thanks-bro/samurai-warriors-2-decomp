/* tu_001A7EA0: written from scratch as a staging file (batch 268). The file map's row
   tu_001A7EA0 (0x1A7EA0-0x1A8A00, 2 functions), after the row tu_001A7B50. Boundary:
   docs/notes/batch268.md, "Unit boundary: tu_001A7EA0".

   The scroll bar (types.h: func_001A8860): eight sprite packets from the common parts
   textures 0x3F25 (one), 0x3F26 (one) and 0x3F27 (six; the 0x3F28 handle is fetched and not
   used), filled by func_001A7EA0 (given the first packet; it writes the eight 0x50-byte
   packets in a row) and sent (func_00105A20). No data. */

#include "common.h"
#include "types.h"          /* D_004E3070, func_00107040, func_00105980 / 0x105A20, func_001A8860 */

/* ---- this unit ---- */

void func_001A7EA0(u64 *p, int x, int y, int z, int w, int h, int alpha, int n, int vis, int pos);

INCLUDE_ASM("asm/nonmatchings/tu_001A7EA0", func_001A7EA0);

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
