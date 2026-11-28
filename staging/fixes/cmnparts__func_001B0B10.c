/* FIX (batch 68 study, docs/notes/batch68.md): func_001B0B10 (0x1B0B10, 0x160, FPU) MATCHES.
   Replaces the parked nonmatching/cmnparts/func_001B0B10.c (59.3%).

   NEEDS THE DECLARATION CHANGE IN src/cmnparts.c described in
   staging/fixes/cmnparts__func_001B0250.c (typedefs CpV4u / CpVU; D_00363610 and
   D_00363660 declared `extern CpVU`).

   Checked (batch 68) against src/cmnparts.c with exactly that change made (a scratch copy;
   nothing else differs):
     tools/dk.sh python3 tools/mwcc_try.py src/cmnparts.c --variants staging/fixes/cmnparts__func_001B0B10.c
       ->  extern_tmpl  MATCH    0 bad  comp 86  100.0%
   What made it match: the 3-member union copy (as func_001B0250), and the texture choice
   in the form of the parked sibling func_001B0150: `int n = D_00361E98[0] * D_00361E9A[0];
   u64 t = D_00361E78[0];` at the top, then `if (t == -1) ... else if (n != 0) ...` (the
   original computes the product before the -1 test; `t == -1 || n != 0` is 4 bad, the
   draft's product inside the condition is not hoisted). The batch-50 draft's
   `D_00361E70[0]` is `D_00361E70.tex` now (CpFont, batch 52). */
//@ func_001B0B10 0x1b0b10
//== extern_tmpl
void func_001B0B10(int a, int x, int y, int z, int k, int col, int alpha, f32 sx, f32 sy) {
    CpVU v = D_00363660;
    u64 *p;
    int n = D_00361E98[0] * D_00361E9A[0];
    u64 t = D_00361E78[0];
    v.q.x = x;
    v.q.y = y;
    v.q.z = z;
    if (t == -1) {
        t = D_00361E70.tex;
    } else if (n != 0) {
        t = D_00361E70.tex;
    }
    p = func_00105980(t, 1);
    p[6] = 0;
    p[8] = 0;
    func_001B04F0(p, a, &v.q, col, alpha, 1, 0, sx, sy);
    func_00105A20(p, k);
}
