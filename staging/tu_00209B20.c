/* tu_00209B20: written from scratch in staging (batch 236). The file map's row
   0x209B20-0x20A1F0 (5 functions); boundary: docs/notes/batch236.md, "Unit boundary".

   The GS register packets of the stage's draw passes (packets at SPR 0x158, the same
   shapes as tu_00204B00.c's func_00206AA0 / func_00206C70): func_00209B20 (the sky pass:
   fog colour of ambience slot 7, z buffer), func_00209C60 (the far pass: texture of the
   stage's texture table entry 0 as well), func_00209DE0 (the stage's background picture
   uploaded to VRAM 0x1320 and set as the texture), func_0020A010 (the end: PRMODECONT),
   func_0020A0A0 (a full-screen sprite). Their callers are Stage.c's func_00196040 /
   6080 / 6100, next to tu_00208EC0's VU1 passes.

   No data of its own. */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* TexInfo, func_001072C0, func_00107830 */
#include "StgAmbient.h"     /* func_002211D0 */

/* ---- other units' functions ---- */

int func_00194660(void);            /* Stage.c: the stage's background picture (TIM2) */
u32 func_00100FB0(void);            /* z buffer base pointer (tu_00204B00.c) */

/* ---- helpers (tu_00204B00.c's packet macros) ---- */

#define T209B_SP SPR(u32 *, 0x158)
#define T209B_W(v) (*T209B_SP++ = (v))
#define T209B_DMA(w0, w1) do { u32 *_p = T209B_SP; _p[0] = (w0); _p[1] = (w1); T209B_SP = _p + 2; } while (0)
#define T209B_W64(a, b) do { u64 *_q = SPR(u64 *, 0x158); _q[0] = (a); _q[1] = (b); SPR(u64 *, 0x158) = _q + 2; } while (0)
#define T209B_ZBUF(zbp, psm, zmsk) ((u64)(zbp) | ((u64)(psm) << 24) | ((u64)(zmsk) << 32))
#define T209B_FOGCOL(r, g, b) ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16))

/* the sky pass's GS registers */
//@ func_00209B20 0x209b20
void func_00209B20(void)
{
    u8 *c = func_002211D0(7, 0);
    u64 z;
    T209B_DMA(0x10000006, 0);
    T209B_W(0x11000000);
    T209B_W(0x50000006);
    T209B_W64(0x1000000000008005ULL, 0xE);
    T209B_W64(0, 0x08);
    T209B_W64(0x44, 0x42);
    T209B_W64(0x5000D, 0x47);
    T209B_W64(T209B_FOGCOL(c[0], c[1], c[2]), 0x3D);
    z = T209B_ZBUF(func_00100FB0(), 0x3A, 0);
    T209B_W64(z, 0x4E);
}

/* the far pass's GS registers */
//@ func_00209C60 0x209c60
void func_00209C60(void)
{
    u64 t = SPR(u64 *, 0x760)[0];
    u8 *c = func_002211D0(7, 0);
    u64 z;
    T209B_DMA(0x10000008, 0);
    T209B_W(0x11000000);
    T209B_W(0x50000008);
    T209B_W64(0x1000000000008007ULL, 0xE);
    T209B_W64(0x60, 0x14);
    T209B_W64(t, 0x06);
    T209B_W64(0, 0x08);
    T209B_W64(0x44, 0x42);
    T209B_W64(0x5000D, 0x47);
    T209B_W64(T209B_FOGCOL(c[0], c[1], c[2]), 0x3D);
    z = T209B_ZBUF(func_00100FB0(), 0x3A, 0);
    T209B_W64(z, 0x4E);
}

/* the background picture: uploaded to VRAM 0x1320 (256 x 256, PSMT8) and set as texture */
//@ func_00209DE0 0x209de0
void func_00209DE0(void)
{
    TexInfo *ti = func_001072C0((void *)func_00194660());
    u8 *img = (u8 *)ti + *(u16 *)((u8 *)ti + 0xC);
    u64 t = func_00107830((void *)func_00194660(), 0x1320, 0x3ED8);
    u64 z;
    T209B_DMA(0x1000000D, 0);
    T209B_W(0);
    T209B_W(0x5100000D);
    T209B_W64(0x100000000000000BULL, 0xE);
    T209B_W64(0x60, 0x14);
    T209B_W64(t, 0x06);
    T209B_W64(0, 0x08);
    T209B_W64(0x44, 0x42);
    T209B_W64(0x5000D, 0x47);
    T209B_W64(0x808080, 0x3D);
    z = T209B_ZBUF(func_00100FB0(), 0x3A, 0);
    T209B_W64(z, 0x4E);
    T209B_W64(0x13041320ULL << 32, 0x50);
    T209B_W64(0, 0x51);
    T209B_W64(0x100 | (0x100ULL << 32), 0x52);
    T209B_W64(0, 0x53);
    T209B_W64(0x0800000000009000ULL, 0);
    T209B_DMA(0x30001000, (u32)img);
    T209B_W(0);
    T209B_W(0x51001000);
}

/* the end of the stage passes */
//@ func_0020A010 0x20a010
void func_0020A010(void)
{
    T209B_DMA(0x10000002, 0);
    T209B_W(0x11000000);
    T209B_W(0x50000002);
    T209B_W64(0x1000000000008001ULL, 0xE);
    T209B_W64(0x60, 0x14);
}

/* a full-screen sprite (the screen height at SPR 0x154 scales y) */
//@ func_0020A0A0 0x20a0a0
void func_0020A0A0(void)
{
    T209B_DMA(0x10000006, 0);
    T209B_W(0x11000000);
    T209B_W(0x50000006);
    T209B_W64(0x1000000000008005ULL, 0xE);
    T209B_W64(0x32001, 0x47);
    T209B_W64(0x46, 0x00);
    T209B_W64(0x3F800000ULL << 32, 0x01);
    T209B_W64((u64)(-0xE00 / SPR(int, 0x154) + 0x8000) << 16 | 0x7000, 0x05);
    T209B_W64((u64)(0xE00 / SPR(int, 0x154) + 0x8000) << 16 | 0x9000, 0x05);
}
