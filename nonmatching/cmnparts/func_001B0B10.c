/* func_001B0B10 (0x1B0B10, 0x160, FPU) -- parked on sight, batch 50: 45 bad, 59.3% (orig 86 / comp 77), 1 run.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/cmnparts.c --variants nonmatching/cmnparts/func_001B0B10.c --short
   Residual (pattern: local vector copied twice from its .data template, guide section 7 "Unsolved"):
   the original copies D_00363660 into the stack vector with lq/sq AND stores each template word
   twice with lwc1/swc1 before the converted x / y / z; ours copies once per word. The rest of the
   function (u64 -1 compare with pcpyld, packet set-up, calls) is the same shape as func_001B0150. */
//@ func_001B0B10 0x1b0b10
//== draft
void func_001B0B10(int a, int x, int y, int z, int k, int col, int alpha, f32 sx, f32 sy) {
    QVec v = D_00363660;
    u64 *p;
    u64 t;
    v.x = x;
    v.y = y;
    v.z = z;
    t = D_00361E78[0];
    if (t == -1 || D_00361E98[0] * D_00361E9A[0] != 0) {
        t = D_00361E70[0];
    }
    p = func_00105980(t, 1);
    p[6] = 0;
    p[8] = 0;
    func_001B04F0(p, a, &v, col, alpha, 1, 0, sx, sy);
    func_00105A20(p, k);
}

