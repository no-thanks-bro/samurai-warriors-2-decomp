/* func_0023AC90 - NON-MATCHING (DistantView.c, batch 7).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/DistantView/func_0023AC90.c --diff
 * Score: 6 bad, orig 74 / comp 72, 91.9% (5 harness runs, 12 variants).
 * Residual (open pattern, also ObjAction func_002BA400 residual 3): after the inline stg_cur()
 * the original re-reads D_004E2DC0 with a fresh lui for the 0x54/0x55 override (and keeps that
 * value for the later "== 3" test); MWCC here CSEs the first load (one register for all).
 * StgTexture func_001FC840 has the same source shape and CSEs in the original too.
 * Tried: stg_cur as ternary / result variable / written out; opt_common_subs, opt_propagation,
 * opt_repositioncode, opt_arithtransformation off; the mode through D_004DEAB0 + 0x4310.
 * Found: the record pointer `Info64 *r = &D_004C7844[0][k]; id = r->f2;` and `int id`
 * (13 -> 6 bad). */

/* DistantView.c -- 0x23AA00-0x23BAE0 (8 functions, 0x10E0 bytes).
   Batch 7 decomp, written in the real build; functions tagged "//@ name 0xADDR" for
   tools/mwcc_try.py. 2 of 8 functions use VU0 (func_0023ABD0, func_0023B120: 0x7C0 of
   0x10E0 bytes = 46%): INCLUDE_ASM, not attempted (guide section 7).
   Distant view (stage background): two LINKDATA images (D_0039C698[2]) uploaded with
   func_001077F0, handles in D_0059A410[2].

   Data of this unit (all extern):
     .rodata 0x37C518 "DistantView.c"
     .sdata  0x39C110 int[2] vram, 0x39C118 int[2] cbp, 0x39C120 int[2] BNS base
     .sbss   0x39C698 void *[2] images
     .bss    0x599380.., 0x59A410 u64[2] texture handles */

#include "common.h"
#include "linkdata.h"
#include "types.h"

extern void *D_0039C698[2];
extern int D_0039C110[2];
extern int D_0039C118[2];
extern int D_0039C120[2];
extern int D_0039C644;          /* stage variant (tu_00217F50, StgAmbient.c) */
extern u64 D_0059A410[];

void func_0023AA00(int i, int a1);

/* loads image i (1: stage variant 5/6 only, else BNS 0x43B in mode 3 or a1 + D_0039C120[i]);
   the variant is read before the i test (lw in the bne delay slot) */
//@ func_0023AC90 0x23AC90
void func_0023AC90(void)
{
    int k;
    int id;
    u32 i;

    k = stg_cur();
    if (D_004E2DC0[0] == 2) {
        k = 0x54;
    } else if (D_004E2DC0[0] == 3) {
        k = 0x55;
    }
    {
        Info64 *r = &D_004C7844[0][k];
        id = r->f2;
    }
    if (D_004E2DC0[0] == 3) {
        func_00102FD0(1);
    } else {
        func_00102FD0(0);
    }
    if (D_004E2DC0[0] != 2) {
        for (i = 0; i < 2; i++) {
            D_0039C698[i] = NULL;
            func_0023AA00(i, id);
        }
    }
    func_00102FD0(1);
}
