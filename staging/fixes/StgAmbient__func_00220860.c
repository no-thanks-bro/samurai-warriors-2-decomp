/* Fix file, batch 90 (study: loops MWCC does not reduce or fold the usual way).
   func_00220860 (0x220860, 0x240) -- MATCH, no pragma. Replaces the parked attempt
   nonmatching/StgAmbient/func_00220860.c (batch 88: 97.9% with opt_strength_reduction +
   opt_propagation off; left: the `addu a0, index, file` of the set address).
   What made it match: the slot counter as an enum (AmbSlot) instead of the two pragmas - the
   loop keeps its constant-init guard and recomputes i*4 / i*16 (no strength reduction) as the
   pragmas did, while the rest of the function is compiled with propagation on, which gives the
   set address in the original's order: m read first through o->set[k], then s = &o->set[k]
   (guide §6 rule of batch 90; docs/notes/batch90.md).
   AmbSlot is shared with StgAmbient__func_0021E350.c: the unit needs the typedef once.
   Checked against: a scratch copy of src/StgAmbient.c (batch 89's version, 0x220860 as its
   INCLUDE_ASM line; the pragma lines of 0x21E350 / 0x221860 removed, which does not touch this
   function):
     tools/dk.sh python3 tools/mwcc_try.py scratch_loop/amb_src.c --variants staging/fixes/StgAmbient__func_00220860.c --short
     -> fix  MATCH
   Apply: tools/dk.sh python3 tools/apply_variant.py src/StgAmbient.c staging/fixes/StgAmbient__func_00220860.c fix
   (drop the typedef from the shared text if the unit already has AmbSlot), then delete
   nonmatching/StgAmbient/func_00220860.c and the NON-MATCHING comment above the INCLUDE_ASM. */
//@ func_00220860 0x220860
typedef enum { AMB_SLOT0, AMB_SLOTS = 30 } AmbSlot;
//== fix
void func_00220860(int k) {
    AmbFile *o = D_0039C640;
    AmbSet *s;
    AmbSlot i;
    int m;
    QVec t;
    D_0039C668 = k;
    m = o->set[k].mode;
    s = &o->set[k];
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
