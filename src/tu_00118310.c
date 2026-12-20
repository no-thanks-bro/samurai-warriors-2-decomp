/* tu_00118310: written from scratch as a staging file (batch 274). The file map's row
   tu_00118310_dma_gs (0x118310-0x118670, 2 functions), between tu_001181C0 and tu_00118670.
   Boundary: docs/notes/batch274.md, "Unit boundary: tu_00118310".

   The VU0 set-up at start-up (tu_00106300's func_00106300 calls func_00118550): it sends the
   VIF1 start packet D_00370100, waits for the GS, loads the VU0 constant registers vf21..vf31
   (the sine / cosine and arctangent polynomial coefficients, -1, pi / 4 and the 2pi / pi / -pi /
   pi/2 vectors) and writes the unit and rotation matrices to the scratchpad.

   Data of this unit:
     .data 0x35E050-0x35E0F0  the eight local arrays' templates (MWCC emits them from the
                              initialisers below; the original's are 16-aligned too)
     0x35E0F0-0x35E100 is zero padding; 0x35E100 is libcdvd's version string (the next row) */

#include "common.h"
#include "macros.h"

typedef struct { int pad[0x10]; } T118DmaChan;

/* libdma / libgraph (asm) */
T118DmaChan *func_0011B3C0(int id);                       /* sceDmaGetChan */
void func_0011B6F0(T118DmaChan *d, void *tag);           /* sceDmaSend */
int sceGsSyncPath(int mode, u16 timeout);
/* libvu0 (asm) */
void func_00143128(void *m);                              /* sceVu0UnitMatrix */
void func_00143270(void *d, void *s, f32 r);              /* sceVu0RotMatrixX-like: d = s rotated by r */
void func_00143318(void *d, void *s, f32 r);              /* the same about another axis */

/* .data: the VIF1 packet (tu_00106300's) */
extern u8 D_00370100[];

static void func_00118310(void);

//@ func_00118310 0x118310
static void func_00118310(void)
{
    f32 sn[4] = { 1.0f, -0.16666667f, 0.008333334f, -0.0001984127f };
    f32 cs[4] = { -0.5f, 0.041666668f, -0.0013888889f, 2.4801588e-05f };
    f32 m1[4] = { -1.0f, -1.0f, -1.0f, -1.0f };
    f32 at[12] = { 0.99999934f, -0.33329856f, 0.19946536f, -0.13908534f,
                   0.09642004f, -0.055909887f, 0.02186123f, -0.004054058f,
                   0.7853982f, 0.0f, 0.0f, 0.0f };
    f32 pi2[4] = { 6.2831855f, 6.2831855f, 6.2831855f, 6.2831855f };
    f32 pi[4] = { 3.1415927f, 3.1415927f, 3.1415927f, 3.1415927f };
    f32 npi[4] = { -3.1415927f, -3.1415927f, -3.1415927f, -3.1415927f };
    f32 hpi[4] = { 1.5707964f, 1.5707964f, 1.5707964f, 1.5707964f };

    __asm__ __volatile__(".set noreorder\n"
        "vsub.xyzw $vf31, $vf0, $vf0\n"
        "lqc2 $vf28, 0x0(%0)\n"
        "lqc2 $vf29, 0x0(%1)\n"
        "lqc2 $vf30, 0x0(%2)\n"
        "lqc2 $vf25, 0x0(%3)\n"
        "lqc2 $vf26, 0x10(%3)\n"
        "lqc2 $vf27, 0x20(%3)\n"
        "lqc2 $vf21, 0x0(%4)\n"
        "lqc2 $vf22, 0x0(%5)\n"
        "lqc2 $vf23, 0x0(%6)\n"
        "lqc2 $vf24, 0x0(%7)\n"
        "vaddw.xyzw $vf31, $vf31, $vf0w\n"
        ".set reorder\n"
        : : "r"(sn), "r"(cs), "r"(m1), "r"(at), "r"(pi2), "r"(pi), "r"(npi), "r"(hpi) : "memory");
}

//@ func_00118550 0x118550
void func_00118550(void)
{
    func_0011B6F0(func_0011B3C0(0), D_00370100);
    sceGsSyncPath(0, 0);
    func_00118310();
    func_00143128((void *)0x70000000);
    func_00143270((void *)0x70000040, (void *)0x70000000, 3.1415927f);
    func_00143318((void *)0x70000080, (void *)0x70000000, 3.1415927f);
    SPR(f32, 0xC0) = 0.0f;
    SPR(f32, 0xC4) = 0.0f;
    SPR(f32, 0xC8) = 0.0f;
    SPR(f32, 0xCC) = 0.0f;
    SPR(f32, 0xD0) = 1.0f;
    SPR(f32, 0xD4) = 0.0f;
    SPR(f32, 0xD8) = 0.0f;
    SPR(f32, 0xDC) = 1.0f;
    SPR(f32, 0xE0) = 0.0f;
    SPR(f32, 0xE4) = 1.0f;
    SPR(f32, 0xE8) = 0.0f;
    SPR(f32, 0xEC) = 1.0f;
    SPR(f32, 0xF0) = 0.0f;
    SPR(f32, 0xF4) = 0.0f;
    SPR(f32, 0xF8) = 1.0f;
    SPR(f32, 0xFC) = 1.0f;
    SPR(f32, 0x100) = -1.0f;
    SPR(f32, 0x104) = 0.0f;
    SPR(f32, 0x108) = 0.0f;
    SPR(f32, 0x10C) = 1.0f;
    SPR(f32, 0x110) = 0.0f;
    SPR(f32, 0x114) = -1.0f;
    SPR(f32, 0x118) = 0.0f;
    SPR(f32, 0x11C) = 1.0f;
    SPR(f32, 0x120) = 0.0f;
    SPR(f32, 0x124) = 0.0f;
    SPR(f32, 0x128) = -1.0f;
    SPR(f32, 0x12C) = 1.0f;
    SPR(f32, 0x130) = 0.0f;
    SPR(f32, 0x134) = -1.0f;
    SPR(f32, 0x138) = 0.0f;
    SPR(f32, 0x13C) = 0.0f;
    SPR(f32, 0x140) = 1.0f;
    SPR(f32, 0x144) = 1.0f;
    SPR(f32, 0x148) = 1.0f;
    SPR(f32, 0x14C) = 1.0f;
}
