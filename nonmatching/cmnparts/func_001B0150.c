/* func_001B0150 (0x1B0150, 0x100, FPU) -- parked, batch 50: 8 bad, 90.8% (orig 63 / comp 65), 2 runs.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/cmnparts.c --variants nonmatching/cmnparts/func_001B0150.c --short
   Residual (pattern: static callee keeps registers / blocked by func_001AF990): the original keeps
   the packet pointer p in a0 across the call of func_001AF990 (no s-register, no a0 set-up before
   func_00105A20) - MWCC knew func_001AF990's register use, i.e. it is a static C function defined
   above. Ours: p in s0. Everything else matches; retry once func_001AF990 (0x5D0, VU0) is static C.
   The u64 compare with -1 gives the original's pcpyld by itself.
   Batch 52: D_00361E70 is now the CpFont struct (D_00361E70.tex); func_001AF990 parked at 67.6%
   (register colouring), so this stays blocked. */
//@ func_001B0150 0x1b0150
//== n_first
f32 func_001B0150(int id, void *pos, int k, int col, int alpha, int f, f32 sx, f32 sy) {
    u64 *p;
    f32 r;
    int n = D_00361E98[0] * D_00361E9A[0];
    u64 t = D_00361E78[0];
    if (t == -1) {
        t = D_00361E70.tex;
    } else if (n != 0) {
        t = D_00361E70.tex;
    }
    p = func_00105980(t, 1);
    p[6] = 0;
    p[8] = 0;
    r = func_001AF990(p, id, pos, col, alpha, f, sx, sy);
    func_00105A20(p, k);
    return r;
}
