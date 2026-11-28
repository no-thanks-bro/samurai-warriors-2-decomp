/* func_002E7080 - A --variants file for the real unit:
 *   tools/dk.sh python3 tools/mwcc_try.py src/ModelSugo6.c --variants nonmatching/ModelSugo6/func_002E7080.c --short
 * Score in the real unit (batch 46): best 3 bad, orig 19 / comp 19, 89.5%. Residual: FPU colouring / load order of the two table floats (x f1, z f0).
 * Staging notes (batch 41/43):
   PARKED 89.5% (3 bad, 7 runs): FPU colouring / load order of the
   two table floats. The original loads x first into f1 and z into f0, then stores x, 0, z, 0.
   With the incomplete array the store of x is scheduled above the load of z (x in f0); with
   the sized array both loads come first but z is loaded first (into f1); reversed store
   order (w, z, y, x) gives the original registers. Best form below (sized array). */
extern SgXZ D_0036D7F8[7];
//@ func_002E7080 0x2E7080
//== best
void func_002E7080(int i, int k) {
    SgObjA *p = D_005C5C30.a[i];
    f32 x = D_0036D7F8[k].x;
    f32 z = D_0036D7F8[k].z;
    p->f1C0.x = x;
    p->f1C0.z = z;
    p->f1C0.y = 0.0f;
    p->f1C0.w = 0.0f;
}
