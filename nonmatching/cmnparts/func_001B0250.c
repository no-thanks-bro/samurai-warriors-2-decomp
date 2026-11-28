/* func_001B0250 (0x1B0250, 0x170, FPU) -- parked on sight, batch 50: 31 bad, 73.0% (orig 89 / comp 82), 1 run.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/cmnparts.c --variants nonmatching/cmnparts/func_001B0250.c --short
   Residual (pattern: local vector copied twice from its .data template, guide section 7 "Unsolved"):
   lq/sq of D_00363610 plus every template word stored twice with lwc1/swc1 before x / y / z; ours
   copies each word once (lw/sw for w). Its callee func_001B0150 is parked too (blocked by
   func_001AF990). */
//@ func_001B0250 0x1b0250
//== draft
void func_001B0250(int a, int b, int x, int y, int z, int k, int col, int alpha, f32 sx, f32 sy) {
    QVec v = D_00363610;
    f32 r;
    v.x = x;
    v.y = y;
    v.z = z;
    r = func_001B0150(b, &v, k, col, alpha, 1, sx, sy);
    v.x += r + (int)(8.0f * sx / 20.0f);
    if (a != b) {
        func_001B0150(func_0019CDF0(a), &v, k, col, alpha, 1, sx, sy);
    }
}

