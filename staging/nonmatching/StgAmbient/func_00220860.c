/* func_00220860 (0x220860, 0x240) -- PARKED, batch 88: best 97.9% (3 bad, 142 = 142 insns).
   Selects parameter set k of the ambience file (D_0039C668 = k, its mode to D_004E2FB4 /
   D_0039C66C, the sky switch func_00346AE0) and starts slots 0..4 moving towards the set's six
   vectors in 90 steps (D_0058FA70[n][i] = (set.v[n] - D_0058EF30[n][i]) / 90).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/StgAmbient.c --variants staging/nonmatching/StgAmbient/func_00220860.c --short
   Exact: everything but the address of the set. Needs `opt_strength_reduction off` +
   `opt_propagation off` (the loop keeps its constant-init guard and recomputes i*4 / i*16; with
   opt_loop_invariants off too it is 30%), the slot stores in the order E2E0, E260, 0630, the mode
   tested through the local m.
   Left: `addu a0, v1(k*0x70), a1(file)` - the original adds index + file into a0 after loading
   the file pointer BEFORE the `sw k, D_0039C668`; ours either loads first and adds file + index
   into v1 (a local / volatile read of D_0039C640: this version), or adds index + file into a0
   but stores D_0039C668 first and puts k*0x70 into a0 (`&D_0039C640->set[k]` direct, 95.8%).
   Tried (9 runs): store / set order, `o->set + k`, `&k[o->set]`, byte-offset casts, a volatile
   read of D_0039C640, the set computed before the store, mode read direct / through s. */
//@ func_00220860 0x220860
//== o_o_021
#pragma push
#pragma opt_strength_reduction off
#pragma opt_propagation off
void func_00220860(int k) {
    AmbFile *o = D_0039C640;
    AmbSet *s;
    int i;
    int m;
    QVec t;
    D_0039C668 = k;
    s = &o->set[k];
    m = s->mode;
    D_0039C66C = D_004E2FB4[0] = m;
    if (m == 2 || m == 3) {
        func_00346AE0(1);
        func_00347440();
    } else if (func_00346AD0()) {
        func_00346AE0(0);
    }
    for (i = 0; i < 5; i++) {
        D_0058E2E0[i] = 0.0f;
        D_0058E260[i] = 1.0f / 90.0f;
        D_00590630[i] = 1;
        vu0SubVector(&t, &s->v[0], &D_0058EF30[0][i]);
        vu0ScaleVector(&D_0058FA70[0][i], &t, D_0058E260[i]);
        vu0SubVector(&t, &s->v[1], &D_0058EF30[1][i]);
        vu0ScaleVector(&D_0058FA70[1][i], &t, D_0058E260[i]);
        vu0SubVector(&t, &s->v[2], &D_0058EF30[2][i]);
        vu0ScaleVector(&D_0058FA70[2][i], &t, D_0058E260[i]);
        vu0SubVector(&t, &s->v[3], &D_0058EF30[3][i]);
        vu0ScaleVector(&D_0058FA70[3][i], &t, D_0058E260[i]);
        vu0SubVector(&t, &s->v[4], &D_0058EF30[4][i]);
        vu0ScaleVector(&D_0058FA70[4][i], &t, D_0058E260[i]);
        vu0SubVector(&t, &s->v[5], &D_0058EF30[5][i]);
        vu0ScaleVector(&D_0058FA70[5][i], &t, D_0058E260[i]);
    }
}
#pragma pop
