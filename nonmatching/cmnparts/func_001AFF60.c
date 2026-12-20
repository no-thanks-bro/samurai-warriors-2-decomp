/* 2026-11-30 batch 79: best 97.5% (version "floatmid"). Batch 73's float-position rule - with the floats between col and alpha,
   `f32 func_001AF990(u64 *p, int id, QVec *pos, int col, f32 sx, f32 sy, int alpha, int f)`, the
   second call's delay slot is the original's: 95.1% -> 97.5% (5 bad; version "floatmid", through
   a local alias prototype func_001AF990_q - same EABI registers, so the real fix is the prototype
   in cmnparts.c, NOT applied: func_001AF990 is asm and the rule says change it only when callee
   and all callers match). Left: the first call's `mov.s f21, f13` in its delay slot (ours: the
   `daddu a3, s2`); all 28 float positions and two-definition sx / sy copies tried (4 runs).
   no declaration-order sweep (regwhatif: graph differs, batch 292) - a fixed register: ours f13 at
   +0x6c where the original has f12 (version floatmid). */
/* func_001AFF60 (0x1AFF60, 0x1F0, FPU) -- batch 52 draft, 95.1% (10 bad, orig 122 / comp 122), 2 runs.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/cmnparts.c --variants nonmatching/cmnparts/func_001AFF60.c --short
   Residual: delay-slot choice at both calls of func_001AF990 only (orig: mov.s f21, f13 / daddu a2, s3 in
   the delay slot; ours: before the jal). Suspected cause: func_001AF990 is a static C function
   in the original (see func_001B0150) - retry once it is. Blocked by func_001AF990 (parked
   batch 52, 67.6%: register colouring). */
//@ func_001AFF60 0x1aff60
f32 func_001AF990_q(u64 *p, int id, QVec *pos, int col, f32 sx, f32 sy, int alpha, int f);
//== draft
int func_001AFF60(u64 *p, int a, int b, f32 *pos, int col, int alpha, f32 sx, f32 sy, int f,
                  u32 *out) {
    f32 x0 = pos[0];
    f32 r = func_001AF990(p, b, (QVec *)pos, col, alpha, f, sx, sy);
    if (f != 0) {
        pos[0] += r + (int)(8.0f * sx / 20.0f);
    } else {
        pos[0] += (int)(8.0f * sx / 20.0f) + 0.8f * r;
    }
    if (a != b) {
        pos[0] += func_001AF990(p + 10, func_0019CDF0(a), (QVec *)pos, col, alpha, f, sx, sy);
    }
    if (out != NULL) {
        *out = pos[0] - x0;
    }
    return a != b ? 2 : 1;
}
//== floatmid
int func_001AFF60(u64 *p, int a, int b, f32 *pos, int col, int alpha, f32 sx, f32 sy, int f,
                  u32 *out) {
    f32 x0 = pos[0];
    f32 r = func_001AF990_q(p, b, (QVec *)pos, col, sx, sy, alpha, f);
    if (f != 0) {
        pos[0] += r + (int)(8.0f * sx / 20.0f);
    } else {
        pos[0] += (int)(8.0f * sx / 20.0f) + 0.8f * r;
    }
    if (a != b) {
        pos[0] += func_001AF990_q(p + 10, func_0019CDF0(a), (QVec *)pos, col, sx, sy, alpha, f);
    }
    if (out != NULL) {
        *out = pos[0] - x0;
    }
    return a != b ? 2 : 1;
}
