/* 2026-11-28 batch 39: pragma sweep on top of opt_propagation off (opt_strength_reduction / opt_loop_invariants / both / opt_lifetimes off; 1 run) - no gain (37 bad unchanged; loop invariants off 102 bad). */
/* func_0018E410 (0x18E410, 0x1B0, Field) - PARKED, batch 26.
 * Harness: 37 bad, orig 106 / comp 105, 73.6%
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/Field/func_0018E410.c --diff)
 * Route-table relaxation through node c for both FLD_TBL tables (Floyd-Warshall step):
 * row_i[m].d = row_c[m].d + row_i[b].d + w if shorter, with first step k (v on row b).
 * Residual (register colouring): the code shape matches (opt_propagation off gives the unfolded
 * j-loop guard, if + do-while the folded blez guards of the u8 loops, the byte-offset u32 index
 * the per-iteration `sll; addu h, j*4; lw 8`, the ternary k keeps v unmasked in an s-register);
 * the original assigns i s0, v s1, j s2, row t8, m t9 and s3-s5 to the inner temps (frame 0x60),
 * ours other s / t registers (frame 0x50). Tried (8 runs): FLD_TBL(h, j) (strength-reduced j*4
 * IV), (u32)j, an inline with a u32 index, byte-pointer forms, if/else vs ternary k, d / k order,
 * x + d + w spellings, a u16 cur local (needed: without it the compare loses its andi 0xFFFF),
 * declaration orders of j / i / row. */
#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "Field.h"

/* an entry of the FLD_TBL u16 tables: route length (0xFFF = none) and first step */
typedef struct {
    u16 d : 12;
    u16 k : 4;
} FldDist;
extern u16 D_003775D0[];            /* .rodata */
extern int D_0037C440[];            /* .rodata */


#pragma push
#pragma opt_propagation off
//@ func_0018E410 0x18e410
void func_0018E410(StageHdr *h, u8 b, u8 c, int t)
{
    int j;
    u16 w = D_003775D0[t];
    int v = D_0037C440[t];
    for (j = 0; j < 2; j++) {
        u8 i = 0;
        u16 *row = *(u16 **)((u8 *)h + 8 + (u32)j * 4);
        u16 *rc = row + c * h->f54;
        if (h->f54 > 0) {
            do {
                FldDist *e = (FldDist *)&row[b];
                u16 d = e->d;
                u16 k = (b == i) ? v : e->k;
                if (d != 0xFFF) {
                    u8 m = 0;
                    if (h->f54 > 0) {
                        do {
                            FldDist *q = (FldDist *)&row[m];
                            u16 x = ((FldDist *)&rc[m])->d;
                            u16 cur = q->d;
                            if (x != 0xFFF) {
                                u16 s = x + (d + w);
                                if (s < cur) {
                                    q->d = s;
                                    q->k = k;
                                }
                            }
                            m++;
                        } while (m < h->f54);
                    }
                }
                i++;
                row += h->f54;
            } while (i < h->f54);
        }
    }
}
#pragma pop
