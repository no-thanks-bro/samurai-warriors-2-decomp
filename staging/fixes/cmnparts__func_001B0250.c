/* FIX (batch 68 study, docs/notes/batch68.md): func_001B0250 (0x1B0250, 0x170, FPU) MATCHES.
   Replaces the parked nonmatching/cmnparts/func_001B0250.c (73.0%).

   NEEDS ONE DECLARATION CHANGE IN src/cmnparts.c FIRST (shared with the func_001B0B10 fix;
   D_00363610 / D_00363660 have no other declaration and one user each). Replace
       extern QVec D_00363610; /- template vector (func_001B0250) -/
   by
       typedef struct { f32 x, y, z, w; } CpV4u;
       typedef union { f32 a[4]; QVec q; CpV4u s; } __attribute__((aligned(16))) CpVU;
       extern CpVU D_00363610; /- template vector (func_001B0250) -/
   and `extern QVec D_00363660;` by `extern CpVU D_00363660;`. (A cast,
   `*(CpVU *)&D_00363610`, does NOT work: the copy through a pointer is the lq/sq only.)

   Checked (batch 68) against src/cmnparts.c with exactly that change made (a scratch copy;
   nothing else differs):
     tools/dk.sh python3 tools/mwcc_try.py src/cmnparts.c --variants staging/fixes/cmnparts__func_001B0250.c
       ->  extern_tmpl  MATCH    0 bad  comp 89  100.0%
   What made it match: copying the 3-member union gives the original's lq/sq of the template
   plus two lwc1/swc1 copies of every word, then the x / y / z stores (guide section 6
   "template double copy"). The rest is the batch-50 draft unchanged. An initialiser
   `CpVU v = {{0.0f, 0.0f, 0.0f, 1.0f}};` also matches but puts the template into the C
   object's .data, which this mixed unit cannot take - use the extern. */
//@ func_001B0250 0x1b0250
//== extern_tmpl
void func_001B0250(int a, int b, int x, int y, int z, int k, int col, int alpha, f32 sx, f32 sy) {
    CpVU v = D_00363610;
    f32 r;
    v.q.x = x;
    v.q.y = y;
    v.q.z = z;
    r = func_001B0150(b, &v, k, col, alpha, 1, sx, sy);
    v.q.x += r + (int)(8.0f * sx / 20.0f);
    if (a != b) {
        func_001B0150(func_0019CDF0(a), &v, k, col, alpha, 1, sx, sy);
    }
}
