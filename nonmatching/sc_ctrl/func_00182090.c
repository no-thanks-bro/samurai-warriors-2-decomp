/* func_00182090 - NON-MATCHING (batch 33).
 * 1 bad of 38 (97.4%), register only: the original reads p[1] (the second argument)
 * through the s0 copy of p (lbu a1, 1(s0)); every form here reads it through a0.
 * Tried (6 runs): u32 k index local (fixed t0/t1), u8 local for p[1] before / after the
 * first argument, first argument in a local before / after e, int + pointer order,
 * u16 (*)[8] record view, separate record-pointer local, ScReq * parameter, static.
 * func_0018A5A0 (the callee, 0x550, asm) ignores a1 - maybe a different argument list.
 * Uses the types / prototypes of src/sc_ctrl.c: paste it over the INCLUDE_ASM line there
 * and run tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c -f func_00182090 --short
 */
//@ func_00182090 0x182090
void func_00182090(u8 *p) {
    Sc4C7954 *const s = &D_004C7954;
    u32 k = p[2];
    u8 *e = s->buf + *(u32 *)(s->buf + k * 4 + 0xC);
    func_0018A5A0((u16 *)(s->f14[k] + p[3] * 16), p[1], 0);
    p[3]++;
    if (p[3] >= e[5]) {
        p[0] &= ~1;
    }
}
