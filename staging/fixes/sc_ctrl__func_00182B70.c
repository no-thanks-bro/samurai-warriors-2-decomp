/* func_00182B70 - fix for the real unit src/sc_ctrl.c (alignment follow-up, docs/notes/align_followup.md).
 * Re-run (harness only):
 *   tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c --variants staging/fixes/sc_ctrl__func_00182B70.c --short
 * Score: MATCH, 0 bad, orig 27 / comp 27, 100.0% (never attempted before). Whole-unit check on a
 * copy of src/sc_ctrl.c with the function applied: `--data -q` 98/98 match, exit 0.
 *
 * What to change in src/sc_ctrl.c:
 *   1. Above the function (file scope): the extern and the view typedef below. The two arrays are
 *      words / bytes of the game-state block D_004DEAB0 past the end of `GameState`
 *      (include/types.h stops at pl[2], 0x43D0); if you prefer, add `int f44D8[3];` at 0x44D8 and
 *      `u8 f4508[3];` at 0x4508 to GameState instead (padding in between) and write
 *      `D_004DEAB0.f4508[i]` / `D_004DEAB0.f44D8[i]` - not compiled that way here.
 *      D_004E2F84 (.bss, lui-addressed, also read by asm in tu_001BF8E0 / tu_001F2180 /
 *      ScenePreBattle) has no declaration yet; only this C file uses it, so a local extern.
 *   2. Replace `INCLUDE_ASM("asm/nonmatchings/sc_ctrl", func_00182B70);` by the `//@` line and the
 *      function.
 * Why: the select in the loop must have its constant arm first (`i >= n ? 0 : w[i]`, or the
 * if/else `if (i >= n) v = 0; else v = w[i];` - both MATCH); `i < n ? w[i] : 0` gives `sltu at;
 * beqz` with the load arm first (6 bad). The three padding nops are the default 8-alignment of
 * labels after in-loop code - nothing special is needed for them (no pragma, no enum). */
extern int D_004E2F84[];
typedef struct { u8 pad0[0x44D8]; int f44D8[3]; u8 pad44E4[0x4508 - 0x44E4]; u8 f4508[3]; } GsX;
//@ func_00182B70 0x182b70
//== tern_const_first
int func_00182B70(void) {
    int s = 0;
    u32 i;
    for (i = 0; i < 3; i++) {
        if (!((GsX *)&D_004DEAB0)->f4508[i]) {
            s += i >= D_004E2F84[0] ? 0 : ((GsX *)&D_004DEAB0)->f44D8[i];
        }
    }
    return s;
}
