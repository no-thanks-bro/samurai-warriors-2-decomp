/* sc_ctrl func_00182090 - MATCH (reg_study, docs/notes/reg_study.md).
 * Cause of the old residual (p[1] read through a0, original through the s0 copy): the
 * callee's second parameter is u8, not int. With an int parameter MWCC loads p[1] early
 * (still through a0); with a u8 parameter it loads it after the first argument is built,
 * when a0 is already overwritten, so through s0 ("callee parameter widths set argument
 * load order", guide section 6).
 * Change in src/sc_ctrl.c:
 *   1. prototype `void func_0018A5A0(u16 *p, int a1, int a2);`
 *            ->  `void func_0018A5A0(u16 *p, u8 a1, int a2);`
 *   2. in func_00185EE0 (the other caller): `u32 a = p[1];` -> `u8 a = p[1];`
 *      (with the u8 prototype the u32 local adds an andi 0xFF and swaps s3/s4; the u8 local
 *      matches again)
 *   3. paste the body below (unchanged from nonmatching/sc_ctrl/func_00182090.c) over
 *      INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182090);
 * Unit check (harness): src/sc_ctrl.c with 1+2 stays 82/82; the 60-function snapshot with
 * 1-3 plus the func_00182380 fix gave 62/62 (--data clean).
 * Re-run (harness only, on a copy with changes 1 and 2):
 *   sed -e 's/^void func_0018A5A0(u16 \*p, int a1, int a2);/void func_0018A5A0(u16 *p, u8 a1, int a2);/' -e 's/^        u32 a = p\[1\];/        u8 a = p[1];/' src/sc_ctrl.c > scratch_regstudy/sc_ctrl_u8.c
 *   tools/dk.sh python3 tools/mwcc_try.py scratch_regstudy/sc_ctrl_u8.c --variants staging/fixes/sc_ctrl__func_00182090.c --short --data
 *   ->  fix  MATCH  0 bad  comp  38  100.0%
 */
//@ func_00182090 0x182090
//== fix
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
