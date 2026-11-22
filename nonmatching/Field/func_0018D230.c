/* func_0018D230 (0x18D230, 0x1C0, Field) - PARKED, batch 29.
 * Harness: 77 bad, orig 111 / comp 111, 36.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/Field/func_0018D230.c --short)
 * Residual (register colouring of an 8x-unrolled loop): the second loop (copy 0x10 bytes from
 * each f50 record + 0x10 to out) and the epilogue match. In the unrolled first loop the original
 * uses n a0, i a2, n-8 v1, the h-based pointer IV a1 and its increment computed early into v0
 * (`addiu v0, a1, 0x20` ... `bnez; daddu a1, v0`); ours n v1, i a1, n-8 v0, p a0 incremented in
 * place at the end. `if (n != 0) for (...)` puts i = 0 after the guard as in the original (the
 * plain for hoists it to the function entry) but duplicates the beqz guard.
 * Sets byte 0x17 of f50 record f10[i][0] to f10[i][1] for the f55 pairs, then copies the 0x10
 * bytes at record + 0x10 of the f54 records to out; returns the end of out. No C callers.
 * Tried (6 runs): int i, u8 n / m, i declared first, while loop, separate j for loop 1 (worse:
 * 91 bad), a block-local index, a FldCell * local, byte-offset store, pointer IVs (`u8 (*e)[4] =
 * h->f10`, `u8 *e = (u8 *)h` with e[0x10] / e[0x11], copy-then-increment), the loop in an inline,
 * if + do-while (not unrolled: 152 bad). */
#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "Field.h"

typedef struct {
    void *f0;           /* 0x00 */
    u8 pad04[0x10 - 0x4];
    u32 f10;            /* 0x10 flags */
    u8 pad14[3];
    u8 f17;             /* 0x17 */
    u8 pad18[0x80 - 0x18];
} FldCell;

//@ func_0018D230 0x18d230
u8 *func_0018D230(u8 *out)
{
    StageHdr *h = D_0039C4E8;
    u32 n = h->f55;
    u32 i;
    u32 m;
    if (n != 0) for (i = 0; i < n; i++) {
        ((FldCell *)h->f50)[h->f10[i][0]].f17 = h->f10[i][1];
    }
    m = h->f54;
    for (i = 0; i < m; i++) {
        func_00118E30(out, &((FldCell *)h->f50)[i].f10, 0x10);
        out += 0x10;
    }
    return out;
}
