/* func_00238780 (tu_00236970, 0x2D0) - PARKED, batch 103: 67 bad, orig 177 / comp 177, 70.1%
 * (8 runs, ~50 versions). A --variants file for the real unit:
 *   tools/dk.sh python3 tools/mwcc_try.py src/tu_00236970.c --variants nonmatching/tu_00236970/func_00238780.c --short
 * What it is: for the stage cell r = h->f50[idx] (Field.h FldCell), func_00238A50 fills one
 * 0x80-byte block per 16-byte entry; then per neighbour k (the 11 tests of D_0037C460, also
 * used by Field 0x18DE30 / 0x18F590) the neighbour cell c's per-entry minimum goes into
 * r->f20[k][] and every block of h->fF4 gets (value - minimum) & 0xF in its high nibble.
 * Exact: the k loop's constant-init guard (enum counter TuK), the 16-byte division, the
 * fld_cell inline of Field.h (byte tests, `p == NULL` on a stack address), the frame (0x480,
 * s0-s5: &r->f4 in its own s-register), `u8 pos[4]` at
 * 0x47C, the table pointer `TuFn *t` (fn loaded after arg).
 * Runs 7-8 (after func_00236B30 matched): TU_ENTS(r) (the cell's entry pointer read as word 1
 * of the cell, which keeps &r->f4 in a register as the original does) 65.5 -> 67.2%; the SET
 * loop's m bound read as `((FldInfo **)r)[0]->f1D` gives the original's length (177: the inner
 * guard reloads c->f0->f1D per m again) -> 70.1%. Every other count read through the array
 * view, or only the SET inner bound: no gain.
 * Left: (1) the SET loop strength-reduces &buf[m] with k*8 added per m, ours &buf[m][k*8]. `s = buf[m]; s[k*8 + j]` / 3-D buffer /
 * `d[k*8 + j]` forms / while-form / separate loop variables / no mn local: no gain.
 * (2) the first loop: solved by TU_ENTS (the unit's macro since batch 103).
 * (3) colouring in the MIN loop (c->f0->f1D in a0 / a3).
 * Needs in the unit above it: #include "types.h" / "Field.h" (FldCell f20, FldInfo f1D since
 * batch 103), the enum TuK, the table type TuFn + extern D_0037C460[11], and
 * void func_00238A50(StageHdr *, u8 *, u8 *, u8 *) - they are in the head below. */
#include "types.h"
#include "Field.h"
typedef enum { TU_K0 } TuK;
typedef struct {
    int (*fn)(StageHdr *h, u8 *a, u8 *b, int arg);
    int arg;
} TuFn;
extern TuFn D_0037C460[11];
void func_00238A50(StageHdr *h, u8 *e, u8 *blk, u8 *out);
//@ func_00238780 0x238780
//== best
void func_00238780(StageHdr *h, int idx) {
    FldCell *r = &((FldCell *)h->f50)[idx];
    u8 buf[8][0x80];
    u8 pos[4];
    u32 i;
    TuK k;
    for (i = 0; i < r->f0->f1D; i++) {
        u8 *e = TU_ENTS(r) + i * 16;
        func_00238A50(h, e, (u8 *)h->fF4 + (e - h->f5C) / 16 * 0x80, buf[i]);
    }
    for (k = 0; k < 11; k++) {
        FldCell *c;
        TuFn *t = &D_0037C460[k];
        *(u16 *)pos = r->f0->f4;
        if (t->fn(h, pos, pos, t->arg) == 0) {
            c = NULL;
        } else {
            c = fld_cell(h, pos);
        }
        if (c != NULL) {
                        u8 *mn = r->f20[k];
                        u32 j;
                        u32 m;
                        for (j = 0; j < c->f0->f1D; j++) {
                            u8 v = 0xFF;
                            for (m = 0; m < r->f0->f1D; m++) {
                                if (buf[m][k * 8 + j] < v) {
                                    v = buf[m][k * 8 + j];
                                }
                            }
                            mn[j] = v;
                        }
                        for (m = 0; m < ((FldInfo **)r)[0]->f1D; m++) {
                            u8 *d = (u8 *)h->fF4 + (r->f0->f1E + m) * 0x80 + k * 8;
                            for (j = 0; j < c->f0->f1D; j++) {
                                d[j] = (d[j] & ~0xF0) | (((buf[m][k * 8 + j] - mn[j]) & 0xF) << 4);
                            }
                        }
        }
    }
}
