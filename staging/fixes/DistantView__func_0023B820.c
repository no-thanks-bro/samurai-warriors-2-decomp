/* What it does: writes the DMA packet that draws plain strip i of the distant view: the register
   packet, the frame and test registers, the stage's colour and the strip itself.
   MATCH (batch 332; was 52.8%). Every step of the packet is an inline that takes the pointer and
   returns it moved on, on one u32 pointer: four words (dv_w4), two words (dv_w2; the first two
   VIF code groups are two of them each, the last one is a dv_w4) and a GS register pair (dv_ad,
   with *q++). Outside the function: the include, types, externs and inlines below. */
#define DV_SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))
typedef struct { u32 rgba[4]; int xyz[4]; } DvVtx2;                 /* 0x20 */
typedef struct { u64 h[2]; DvVtx2 v[18]; } DvPkt2;                  /* 0x250 */
extern u64 D_00599380[2];
extern DvPkt2 D_005993B0[2][2];
#include "tu_00100DE0.h"
/* packet steps: each returns the pointer behind what it wrote */
static inline u32 *dv_w4(u32 *p, u32 a, u32 b, u32 c, u32 d) { p[0] = a; p[1] = b; p[2] = c; p[3] = d; return p + 4; }
static inline u32 *dv_w2(u32 *p, u32 a, u32 b) { p[0] = a; p[1] = b; return p + 2; }
static inline u32 *dv_ad(u32 *p, u64 a, u64 b) { u64 *q = (u64 *)p; *q++ = a; *q++ = b; return (u32 *)q; }
//@ func_0023B820 0x23B820
//== fix
void func_0023B820(int i) {
    u32 *p = DV_SPR(u32 *, 0x158);
    DvPkt2 *pk = &D_005993B0[i][DV_SPR(int, 0x150)];
    u8 *rgb;

    if (D_004E2F70[0] & 0x100000) {
        D_0039C650 = 2;
    } else {
        D_0039C650 = i;
    }
    p = dv_w4(p, 0x30000003, (u32)D_00599380, 0x13000000, 0x51000003);
    p = dv_w2(p, 0x10000002, 0);
    p = dv_w2(p, 0x11000000, 0x50000002);
    p = dv_ad(p, ((u64)0x10000000 << 32) | 0x8001, 0xE);
    p = dv_ad(p, (u64)func_00100FB0() | 0x3A000000 | ((u64)1 << 32), 0x4E);
    rgb = func_002211D0(7, 0);
    p = dv_w2(p, 0x10000002, 0);
    p = dv_w2(p, 0x11000000, 0x50000002);
    p = dv_ad(p, ((u64)0x10000000 << 32) | 0x8001, 0xE);
    p = dv_ad(p, (u64)rgb[0] | ((u64)rgb[1] << 8) | ((u64)rgb[2] << 16), 0x3D);
    p = dv_w4(p, 0x30000025, (u32)pk, 0x13000000, 0x51000025);
    p = dv_w4(p, 0x10000002, 0, 0x11000000, 0x50000002);
    p = dv_ad(p, ((u64)0x10000000 << 32) | 0x8001, 0xE);
    p = dv_ad(p, (u64)func_00100FB0() | 0x3A000000, 0x4E);
    DV_SPR(u32 *, 0x158) = p;
}
