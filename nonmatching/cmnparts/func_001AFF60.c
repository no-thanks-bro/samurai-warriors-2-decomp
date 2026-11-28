/* func_001AFF60 (0x1AFF60, 0x1F0, FPU) -- batch 52 draft, 95.1% (10 bad, orig 122 / comp 122), 2 runs.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/cmnparts.c --variants nonmatching/cmnparts/func_001AFF60.c --short
   Residual: delay-slot choice at both calls of func_001AF990 only (orig: mov.s f21, f13 / daddu a2, s3 in
   the delay slot; ours: before the jal). Suspected cause: func_001AF990 is a static C function
   in the original (see func_001B0150) - retry once it is. Blocked by func_001AF990 (parked
   batch 52, 67.6%: register colouring). */
//@ func_001AFF60 0x1aff60
//== draft
int func_001AFF60(u64 *p, int a, int b, f32 *pos, int col, int alpha, int f, u32 *out, f32 sx,
                  f32 sy) {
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
