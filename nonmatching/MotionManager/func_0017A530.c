/* func_0017A530 (0x17A530, 0x2C0, MotionManager) - PARKED, batch 13. VU0 (Normalize).
 * Harness: diff 3 bad, orig 176 / comp 176, 98.3%
 *   (tools/dk.sh python3 tools/mwcc_try.py nonmatching/MotionManager/func_0017A530.c --diff)
 * Random unit direction: three LCG angles wrapped into -pi..pi, w = 0, normalised.
 * Residual: the original keeps a "b join" (branch to the next instruction, add.s in its delay
 * slot) after the last arm of each of the three angle wraps; ours has nop + add.s. Everything
 * else (LCG, u32->float, Normalize block) is exact. Tried (7 runs): the guide's wrap_pi with
 * returns (= this file), if/else-if with a local, a ternary chain, an "r = a" copy, a local
 * a = wrap_pi(a) like ModelManager 0x1C4330, a rand+wrap inline, a 3-iteration loop (not
 * unrolled), pragmas opt_rebuildconditionals / opt_dead_code off. Callers: func_0017A890 calls
 * it without an argument (K&R definition kept for that). */
#include "common.h"
#include "types.h"
#include "vu0.h"

typedef QVec Vec;
#define SPR(T, ofs) (*(T *)(0x70000000 + (ofs)))

/* LCG on the scratchpad word 0x7000015C (as tu_00151020.c rand_sp) */
inline u32 rand_sp(void) {
    SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 12345;
    return (SPR(u32, 0x15C) >> 16) & 0xFFFF;
}

/* angle wrap into -pi..pi (as ModelManager.c wrap_pi) */
static inline f32 wrap_pi(f32 a) {
    if (3.1415927f < a) {
        return a - 6.2831855f;
    }
    if (!(-3.1415927f < a)) {
        return 6.2831855f + a;
    }
    return a;
}

/* random direction: K&R definition, func_0017A890 calls it without an argument */
//@ func_0017A530 0x17a530
void func_0017A530(v) Vec *v; {
    v->x = wrap_pi(9.5875264e-05f * (f32)(rand_sp() % 0xFFFF));
    v->y = wrap_pi(9.5875264e-05f * (f32)(rand_sp() % 0xFFFF));
    v->z = wrap_pi(9.5875264e-05f * (f32)(rand_sp() % 0xFFFF));
    v->w = 0.0f;
    vu0Normalize(v, v);
}
