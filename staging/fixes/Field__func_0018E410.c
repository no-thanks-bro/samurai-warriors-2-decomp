/* NOT A MATCH - improved parked attempt, batch 90 (study: loops MWCC does not reduce or fold
 * the usual way). Do not apply to src: copy this file over nonmatching/Field/func_0018E410.c
 * (it replaces batch 26's attempt, 73.6% with `#pragma opt_propagation off`) and update the
 * PARKED comment above the INCLUDE_ASM line of src/Field.c (95.3%, no pragma).
 * func_0018E410 (0x18E410, 0x1B0, Field) - PARKED, batch 90.
 * Harness: 8 bad, orig 106 / comp 106, 95.3%
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/Field/func_0018E410.c --diff;
 *    checked in batch 90 as tools/dk.sh python3 tools/mwcc_try.py staging/fixes/Field__func_0018E410.c --short)
 * Route-table relaxation through node c for both FLD_TBL tables (Floyd-Warshall step):
 * row_i[m].d = row_c[m].d + row_i[b].d + w if shorter, with first step k (v on row b).
 * Batch 90: no pragma; the j counter is an enum (FldJ), which keeps the j loop's constant-init
 * guard (guide §6 rule of batch 90; docs/notes/batch90.md) and compiles everything else with
 * propagation on - that alone gave the original's frame (0x60) and s0..s5 (73.6% -> 84.0%).
 * Then `row += h->f54;` before `i++;` (85.8%) and m declared in the j loop's body next to i
 * (`u8 m;` there, `m = 0;` at the inner loop) - row t8 / m t9 as in the original (95.3%).
 * Left (prologue scheduling only): the original loads w (`lhu a3, 0(t0)`) before the guard's
 * beqz with `sq s0` in its delay slot and `addu v1` after `daddu s2`; ours puts the lhu in the
 * delay slot and `sq s0` earlier. Tried in batch 90 (5 runs): j declared after w / v (89.6%),
 * w / v declared then assigned (95.3%, same), v assigned before w (91.5%), m at the function's
 * top (81.1%) or before i (83.0%), w / v declarations swapped (82.1%).
 * Batch 26 / 39 (with the pragma): FLD_TBL(h, j), (u32)j, an inline with a u32 index,
 * byte-pointer forms, if/else vs ternary k, d / k order, x + d + w spellings, a u16 cur local
 * (needed: without it the compare loses its andi 0xFFFF), declaration orders of j / i / row;
 * pragma sweeps. */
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
typedef enum { FLD_J0 } FldJ;   /* an enum loop counter: guide §6 rule of batch 90 */

//@ func_0018E410 0x18e410
void func_0018E410(StageHdr *h, u8 b, u8 c, int t)
{
    FldJ j;
    u16 w = D_003775D0[t];
    int v = D_0037C440[t];
    for (j = 0; j < 2; j++) {
        u8 i = 0;
        u8 m;
        u16 *row = *(u16 **)((u8 *)h + 8 + (u32)j * 4);
        u16 *rc = row + c * h->f54;
        if (h->f54 > 0) {
            do {
                FldDist *e = (FldDist *)&row[b];
                u16 d = e->d;
                u16 k = (b == i) ? v : e->k;
                if (d != 0xFFF) {
                    m = 0;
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
                row += h->f54;
                i++;
            } while (i < h->f54);
        }
    }
}
