/* DistantView.c -- 0x23AA00-0x23BAE0 (8 functions, 0x10E0 bytes).
   Batch 7 decomp, written in the real build; functions tagged "//@ name 0xADDR" for
   tools/mwcc_try.py. 2 of 8 functions use VU0 (func_0023ABD0, func_0023B120), written with
   include/vu0.h (batch 10).
   Status: 4/8 MATCH (--data clean); parked in nonmatching/DistantView/: func_0023AC90 (91.9%),
   func_0023ADC0 (69.5%, GS packet tables), func_0023B120 (42.6%, VU0 parts recognised),
   func_0023B820 (17.1%, DMA packet; pointer-increment form unknown).
   Distant view (stage background): two LINKDATA images (D_0039C698[2]) uploaded with
   func_001077F0, handles in D_0059A410[2].

   Data of this unit:
     .rodata 0x37C518 "DistantView.c" (func_0023AA00; units.csv range 0x37C518-0x37C528)
     .sdata  0x39C110 int[2] vram, 0x39C118 int[2] cbp, 0x39C120 int[2] BNS base
     .sbss   0x39C698 void *[2] images
     .bss    0x599380.., 0x59A410 u64[2] texture handles */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "vu0.h"

extern void *D_0039C698[2];
extern int D_0039C110[2];
extern int D_0039C118[2];
extern int D_0039C120[2];
extern int D_0039C644;          /* stage variant (tu_00217F50, StgAmbient.c) */
extern u64 D_0059A410[];

void func_0023AA00(int i, int a1);

/* loads image i (1: stage variant 5/6 only, else BNS 0x43B in mode 3 or a1 + D_0039C120[i]);
   the variant is read before the i test (lw in the bne delay slot) */
//@ func_0023AA00 0x23AA00
void func_0023AA00(int i, int a1)
{
    int v = D_0039C644;

    if (i == 1) {
        if (v == 5) {
            D_0039C698[i] = func_001026A0(1, 0x43C, NULL, 0, 0, 0, "DistantView.c", 299);
        } else if (v == 6) {
            D_0039C698[i] = func_001026A0(1, 0x43C, NULL, 0, 0, 0, "DistantView.c", 303);
        } else {
            D_0039C698[i] = NULL;
        }
    } else if (D_004E2DC0[0] == 3) {
        D_0039C698[i] = func_001026A0(1, 0x43B, NULL, 0, 0, 0, "DistantView.c", 317);
    } else {
        D_0039C698[i] = func_001026A0(1, a1 + D_0039C120[i], NULL, 0, 0, 0, "DistantView.c", 323);
    }
}

//@ func_0023AB60 0x23AB60
void func_0023AB60(int i)
{
    D_0059A410[i] = func_001077F0(D_0039C698[i], D_0039C110[i], D_0039C118[i] * 4 + 0x3CE0);
}

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) DvVec;
extern f32 func_00137080(f32, f32);

/* camera direction angles; mula.s takes the RIGHT product of x*x + z*z */
//@ func_0023ABD0 0x23ABD0
void func_0023ABD0(f32 *yaw, f32 *pitch) {
    DvVec d;
    f32 f;
    vu0SubVector(&d, (u8 *)D_0039C4C0 + 0x1D0, (u8 *)D_0039C4C0 + 0x1C0);
    f = vu0Sqrt(d.x * d.x + d.z * d.z);
    *pitch = -1.0f * func_00137080(d.y, f);
    *yaw = vu0Micro30(d.x, d.z);
}

/* PARKED: nonmatching/DistantView/func_0023AC90.c (91.9%, D_004E2DC0 re-read after stg_cur()) */
INCLUDE_ASM("asm/nonmatchings/DistantView", func_0023AC90);

/* PARKED: nonmatching/DistantView/func_0023ADC0.c (69.5%, header store scheduling) */
INCLUDE_ASM("asm/nonmatchings/DistantView", func_0023ADC0);

/* PARKED: nonmatching/DistantView/func_0023B120.c (42.6%, one more s-register: packet pointer split) */
INCLUDE_ASM("asm/nonmatchings/DistantView", func_0023B120);

/* PARKED: nonmatching/DistantView/func_0023B820.c (17.1%, packet pointer increments) */
INCLUDE_ASM("asm/nonmatchings/DistantView", func_0023B820);

//@ func_0023BA50 0x23BA50
void func_0023BA50(void)
{
    u32 i;

    if (D_004E2DC0[0] == 3) {
        func_00102FD0(1);
    } else {
        func_00102FD0(0);
    }
    for (i = 0; i < 2; i++) {
        if (D_0039C698[i]) {
            func_00102E90(D_0039C698[i]);
            D_0039C698[i] = NULL;
        }
    }
    func_00102FD0(1);
}
