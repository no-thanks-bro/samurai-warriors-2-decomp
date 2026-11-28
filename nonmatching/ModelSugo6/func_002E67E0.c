/* func_002E67E0 - BLOCKED (batch 46, 1 run). A --variants file for the real unit:
 *   tools/dk.sh python3 tools/mwcc_try.py src/ModelSugo6.c --variants nonmatching/ModelSugo6/func_002E67E0.c --short
 * Score (batch 46): draft 26 bad, orig 108 / comp 110, 77.3% - every difference is p kept in s0
 * (frame 0x20) instead of a1, because both callees are still clobbering (extern / asm) calls.
 * Residual (linkage): the original keeps its argument p in a1 across `jal func_002E6540` and
 * `jal func_002E6690` (no s-register, 0x10 frame), so both callees must be static C functions
 * defined above it. func_002E6540 is C and has no other caller (it can become static);
 * func_002E6690 is asm, blocked by the parked func_002E64B0 (which it in turn needs as a
 * static C function). Order to unblock: 0x2E64B0 -> 0x2E6690 -> this one.
 * The body is three times "snap the angle, then wrap it" (wrap_h of vu0.h is exactly the
 * original's compare / branch order). */
f32 func_002E6690(f32 a);
//@ func_002E67E0 0x2E67E0
//== draft
void func_002E67E0(SgObjA *p) {
    if (!func_002E6540(p->f1C0.x, &p->f190.x)) {
        p->f190.x = func_002E6690(p->f1C0.x);
    }
    p->f190.x = wrap_h(p->f190.x);
    if (!func_002E6540(p->f1C0.y, &p->f190.y)) {
        p->f190.y = func_002E6690(p->f1C0.y);
    }
    p->f190.y = wrap_h(p->f190.y);
    if (!func_002E6540(p->f1C0.z, &p->f190.z)) {
        p->f190.z = func_002E6690(p->f1C0.z);
    }
    p->f190.z = wrap_h(p->f190.z);
}
