/* sc_ctrl func_00182380 - MATCH (reg_study, docs/notes/reg_study.md).
 * Cause of the old residual (andi v0 / beqz v0 for q->f0 & 2, original v1): in a void
 * function MWCC treats v0 as live at the exit, so a temp avoids v0 whenever a path from it
 * reaches the exit without a call that clobbers v0. func_00182150 never writes v0 (v1/a0/a1
 * and the static leaf func_00182130 only); once it is a static function defined earlier,
 * MWCC knows that and v0 stays live across `jal func_00182150` -> the temp goes to v1.
 * Change in src/sc_ctrl.c:
 *   1. `void func_00182150(u8 *c, int sel) {`  ->  `static void func_00182150(u8 *c, int sel) {`
 *      (only sc_ctrl calls it: 0x182270 and this function; src/sc_ctrl.c stays 82/82)
 *   2. paste the body below (unchanged from nonmatching/sc_ctrl/func_00182380.c) over
 *      INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182380);
 * Re-run (harness only, on a copy with change 1):
 *   sed 's/^void func_00182150(u8 \*c, int sel) {/static &/' src/sc_ctrl.c > scratch_regstudy/sc_ctrl_s150.c
 *   tools/dk.sh python3 tools/mwcc_try.py scratch_regstudy/sc_ctrl_s150.c --variants staging/fixes/sc_ctrl__func_00182380.c --short --data
 *   ->  fix  MATCH  0 bad  comp  96  100.0%
 */
//@ func_00182380 0x182380
//== fix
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
