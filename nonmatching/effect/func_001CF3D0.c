/* func_001CF3D0 - NON-MATCHING (moved out of staging/effect.c in batch 35).
 * Score: 86.8% (9 bad, orig 66 / comp 68), re-scored batch 35 and batch 40 (second parameter
 * now `Vec *x`: func_001CD8E0 takes a `Vec *` since batch 38; same score).
 * Residual: empty default-return block (`b +1; nop`) vs v0/v1 colouring of the compare constants.
 * Uses the types / prototypes / inlines of src/effect.c: paste the function over its
 * INCLUDE_ASM line there, or run
 *   tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants scratch_x/v.c
 * with this file's text after a `//== try` line. */
/* parked (batch 32, 7 runs), 86.8% (9 bad): with the final `return 1` every register is right
 * (v0 for the slti and the 5 / 1 constants: MWCC reuses the `li v0, 1` of the k == 1 test as
 * the return value) but the empty default-return block leaves `b +1; nop` after the k == 3
 * arm; without it (falling off the end, or `goto` to the first return) the layout is exact
 * (66 insns, 90.9%) but the three compare constants go to v1. Tried: switch (jump chain),
 * else / plain-if / r-local / if (k < 6) / goto forms (14 variants). */
//@ func_001CF3D0 0x1cf3d0
int func_001CF3D0(int k, Vec *x) {
    if (k >= 6) {
        return 1;
    }
    if (k == 0) {
        return func_001CD8E0(x, D_0039C080, D_0039C084, D_0039C088);
    } else if (k == 5) {
        return func_001CD8E0(x, D_0039C0BC, D_0039C0C0, D_0039C0C4);
    } else if (k == 1) {
        return func_001CD8E0(x, D_0039C08C, D_0039C090, D_0039C094);
    } else if (k == 4) {
        return func_001CD8E0(x, D_0039C0B0, D_0039C0B4, D_0039C0B8);
    } else if (k == 2) {
        return func_001CD8E0(x, D_0039C098, D_0039C09C, D_0039C0A0);
    } else if (k == 3) {
        return func_001CD8E0(x, D_0039C0A4, D_0039C0A8, D_0039C0AC);
    }
    return 1;
}
