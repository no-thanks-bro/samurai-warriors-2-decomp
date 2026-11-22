/* func_00182380 - NON-MATCHING (batch 33).
 * 2 bad of 96 (97.9%), register only: andi v0, a0, 2 / beqz v0 for q->f0 & 2 where the
 * original has v1 (the c[0] & 2 test above uses v0 in both).
 * Fixed on the way: (f & 0x8000000) != 0 for the loop's first exit test (plain if-return
 * materialises sltu/xori/beqz), u8 *const c kept in s1.
 * Tried (8 runs): u8 local for q->f0, q-first loop init, plain c, nested if / ternary arms,
 * swapped arms, bitfield view of f0, global re-read instead of the f local.
 * Uses the types / prototypes of src/sc_ctrl.c: paste it over the INCLUDE_ASM line there
 * and run tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c -f func_00182380 --short
 */
//@ func_00182380 0x182380
void func_00182380(void) {
    u32 i;
    u8 *const c = D_004C9528;
    ScReq *q;
    for (;;) {
        u32 f = D_004E2F70[0];
        if ((f & 0x8000000) != 0) {
            return;
        }
        if (c[0] & 0x38) {
            return;
        }
        if (c[0] & 1) {
            if (c[0] & 2) {
                if (!func_00182040(c)) {
                    return;
                }
            } else {
                func_00182090(c);
            }
            continue;
        }
        if (c[0] & 0x40) {
            if (!(f & 8)) {
                func_0031E100();
            }
            return;
        }
        for (i = 0, q = D_004C9428; i < 0x40; i++, q++) {
            if (q->f3 != 1) {
                break;
            }
        }
        if (i >= 0x40) {
            return;
        }
        if (!(q->f0 & 1)) {
            return;
        }
        if (q->f0 & 2) {
            func_00182150((u8 *)q, 0);
        } else {
            func_00182190((u8 *)q);
        }
        for (; i < 0x3F; i++, q++) {
            func_00118E30(q, q + 1, 4);
        }
        q->f0 = 0;
        q->f3 = 0;
    }
}
