/* Fix file, batch 90 (study: loops MWCC does not reduce or fold the usual way).
   func_0021E350 (0x21E350, 0xC0) -- MATCH without its pragmas (the ObjAction trio
   opt_strength_reduction / opt_loop_invariants / opt_propagation off).
   What replaces them: the loop counter has an enum type (AmbSlot). MWCC keeps the constant-init
   guard of a loop whose counter is an enum, does not strength-reduce any access indexed by it
   (&D_005905B0[i] and its lui are recomputed every iteration) and never unrolls it - exactly
   the pragma's loop (guide §6 rule of batch 90; docs/notes/batch90.md).
   AmbSlot is shared with StgAmbient__func_00220860.c: the unit needs the typedef once (put it
   with the unit's types).
   Checked against: a scratch copy of src/StgAmbient.c (batch 89's version, INCLUDE_ASM of
   0x220860) with the `#pragma push` / `opt_* off` / `#pragma pop` lines of 0x21E350 and
   0x221860 removed:
     tools/dk.sh python3 tools/mwcc_try.py scratch_loop/amb_src.c --variants staging/fixes/StgAmbient__func_0021E350.c --short
     -> fix  MATCH
   Apply: first delete the four pragma lines above the function and the `#pragma pop` below it
   (and the comment's pragma remark), then
     tools/dk.sh python3 tools/apply_variant.py src/StgAmbient.c staging/fixes/StgAmbient__func_0021E350.c fix
   and check with mwcc_try.py src/StgAmbient.c. */
//@ func_0021E350 0x21E350
typedef enum { AMB_SLOT0, AMB_SLOTS = 30 } AmbSlot;
//== fix
void func_0021E350(void) {
    AmbFile *o = D_0039C640;
    AmbSlot i;
    if (D_0039C66C == o->set[0].mode) {
        D_0039C668 = 0;
    } else {
        D_0039C668 = 1;
    }
    {
        AmbSet *s = &o->set[D_0039C668];   /* block-local: s gets the lower s-register */
        for (i = 0; i < 30; i++) {
            if (D_005905B0[i]) {
                func_0021E410(i, s, 0, 0);
            }
        }
    }
}
