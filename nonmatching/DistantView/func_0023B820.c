/* func_0023B820 (0x23B820, 0x230, DistantView) - PARKED, batch 10 (not VU0), 2 runs only.
 * best 52.8% (83 bad) since batch 139: batch 138's pragma sweep - `#pragma opt_movepostops off` around the
 * function (staging/fixes/DistantView__func_0023B820.c, applied here); without the two pragma lines it is the
 * older score below. If it matches one day, keep a comment saying the pragma matched it.
 * Harness: diff 147 bad, orig 140 / comp 126, 17.1%
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/DistantView/func_0023B820.c --diff)
 * DMA packet for distant-view packet i (D_005993B0[i][SPR 0x150]): DMA/VIF tags, a GIF A+D
 * tag, the colour from func_002211D0(7, 0), and two func_00100FB0 tags. Content decoded
 * (below); the open part is the source form of the packet pointer: the original advances
 * its copy of SPR 0x158 by +0x10, +8, +8 for "4 words, 4 words, 2 dwords" (the second 4 words
 * do not advance it; the next write is at s1 + 0x10), while func_0023B120 advances the same
 * 8 words + 2 dwords by +4 x8, +8, +8. Same macro family as func_0023B120 / func_0023ADC0;
 * crack one and the others follow. Not a VU0 problem. */
#include "common.h"
#include "linkdata.h"
#include "types.h"

#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
typedef struct { u32 rgba[4]; int xyz[4]; } DvVtx2;                /* 0x20 */
typedef struct { u64 h[2]; DvVtx2 v[18]; } DvPkt2;                 /* 0x250 */
extern DvPkt2 D_005993B0[2][2];
extern u64 D_00599380[2];
extern u32 func_00100FB0(void);
extern u8 *func_002211D0(int, int);
extern int D_0039C650;
#define W4(a, b, c, d) (((u32 *)q)[0] = (a), ((u32 *)q)[1] = (b), ((u32 *)q)[2] = (c), ((u32 *)q)[3] = (d), q += 2)
#define D1(a) (*q++ = (a))
#pragma push
#pragma opt_movepostops off
//@ func_0023B820 0x23B820
void func_0023B820(int i) {
    u64 *q = SPR(u64 *, 0x158);
    DvPkt2 *pk = &D_005993B0[i][SPR(int, 0x150)];
    u32 r;
    u8 *rgb;

    if (D_004E2F70[0] & 0x100000) {
        D_0039C650 = 2;
    } else {
        D_0039C650 = i;
    }
    W4(0x30000003, (u32)D_00599380, 0x13000000, 0x51000003);
    W4(0x10000002, 0, 0x11000000, 0x50000002);
    D1(((u64)0x10000000 << 32) | 0x8001);
    D1(0xE);
    r = func_00100FB0();
    D1((u64)r | 0x3A000000 | ((u64)1 << 32));
    D1(0x4E);
    rgb = func_002211D0(7, 0);
    W4(0x10000002, 0, 0x11000000, 0x50000002);
    D1(((u64)0x10000000 << 32) | 0x8001);
    D1(0xE);
    D1((u64)rgb[0] | ((u64)rgb[1] << 8) | ((u64)rgb[2] << 16));
    D1(0x3D);
    W4(0x30000025, (u32)pk, 0x13000000, 0x51000025);
    W4(0x10000002, 0, 0x11000000, 0x50000002);
    D1(((u64)0x10000000 << 32) | 0x8001);
    D1(0xE);
    r = func_00100FB0();
    D1((u64)r | 0x3A000000);
    D1(0x4E);
    SPR(u64 *, 0x158) = q;
}
#pragma pop
