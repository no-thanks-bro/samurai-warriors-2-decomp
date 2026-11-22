/* func_0018C9A0 (0x18C9A0, 0x1A0, Field) - PARKED, batch 26.
 * Harness: 16 bad, orig 103 / comp 101, 85.4%
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/Field/func_0018C9A0.c --diff)
 * Loads the 5 Field objects (mode 2: one per D_004DEAB0.f432C id) or the current one.
 * Residual (sign-extending copy): the mode-2 loop and everything up to the else branch match;
 * in the else branch the original copies the object pointer s1 into s0 with
 * `dsll32 s0, s1, 0; dsra32 s0, s0, 0` (a 64-bit -> pointer conversion) and passes s0 to both
 * calls, which also moves k from v1 to a0 in ours. Tried (5 runs): D_0039C4E8 instead of h in
 * the else branch (reloads it: "inconsistent"), &D_004CA8D0[i] in the loop, (StageHdr *)(s32)h
 * (no code), (StageHdr *)(long)h (zero-extends first), (long)(int)h, an s64 local. Found on the
 * way: `h++, i++` (not `i++, h++`) gives the original increment order, `u32 i;` declared before
 * `StageHdr *h = D_004CA8D0;` the s1 / s2 colouring. */
#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "Field.h"

extern StageHdr D_004CA8D0[5];      /* .bss */
void func_0018C930(void *a, int idx);
void func_0018E5C0(StageHdr *h, int id);
void func_0018EC20(void);

/* like stg_cur() (types.h) but on the D_004E2DDC words, and the != 2 arm first (src/Field.c) */
static inline int stg_dd(void)
{
    if (D_004E2DC0[0] != 2) {
        return D_004E2DDC[0];
    }
    return D_004E2DDC[D_004E2FA8[0] % 5];
}

extern int D_00377320[];            /* .rodata file index per stage texture set (Info64.f2) */
extern int D_00377390[];            /* .rodata file index per f432C id, read as [id - 0x20] */

//@ func_0018C9A0 0x18c9a0
void func_0018C9A0(void)
{
    u32 i;
    StageHdr *h = D_004CA8D0;
    D_0039C4E8 = h;
    if (D_004E2DC0[0] == 2) {
        for (i = 0; i < 5; h++, i++) {
            func_0018C930(h, D_00377390[D_004DEAB0.f432C[i] - 0x20]);
            func_0018E5C0(h, D_004DEAB0.f432C[i]);
        }
    } else {
        int k = stg_cur();
        if (D_004E2DC0[0] == 2) {
            k = 0x54;
        } else if (D_004E2DC0[0] == 3) {
            k = 0x55;
        }
        func_0018C930(h, D_00377320[D_004C7844[0][k].f2]);
        func_0018E5C0(h, stg_dd());
    }
    func_0018EC20();
}
