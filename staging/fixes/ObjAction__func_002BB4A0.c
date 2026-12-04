/* Fix file, batch 90 (study: loops MWCC does not reduce or fold the usual way).
   func_002BB4A0 (0x2BB4A0, 0x170) -- MATCH without its pragmas (opt_propagation off +
   opt_strength_reduction off; batch 85 applied batch 84's colour fix under them).
   What replaces them: the second loop's counter is its own enum-typed local k (OaIdx): the
   loop keeps its constant-init-style guard and D_0039C71C[k] is recomputed from k (no strength
   reduction). The first loop keeps its u32 i and the hand-written if + do-while with the byte
   offset (a plain `for` there gives 97.8%). Guide §6 rule of batch 90; docs/notes/batch90.md.
   The oa_flipe inline and the `ActEnt *e` local of batch 84 stay as they are in the unit.
   OaIdx is shared with ObjAction__func_002BA400.c and ObjAction__func_002BA650.c: the unit
   needs the typedef once.
   Checked against: a scratch copy of src/ObjAction.c with the pragma lines of 0x2BA400,
   0x2BA650 and 0x2BB4A0 removed:
     tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_ObjAction.c --variants staging/fixes/ObjAction__func_002BB4A0.c --short
     -> fix  MATCH
   Apply: first delete the three pragma lines above the `//@` tag and the `#pragma pop` below
   the function, then
     tools/dk.sh python3 tools/apply_variant.py src/ObjAction.c staging/fixes/ObjAction__func_002BB4A0.c fix
   and check with mwcc_try.py src/ObjAction.c. */
//@ func_002BB4A0 0x2bb4a0
typedef enum { OA_E0 } OaIdx;
//== fix
void func_002BB4A0(void)
{
    u32 i;
    u32 n;
    u32 off;
    OaIdx k;

    if (D_004E2F7C[0] == 1) {
        func_002BB8D0();
    } else {
        i = 0;
        n = func_00196F70();
        if (n != 0) {
            off = 0;
            do {
                func_002BA9E0((Obj70 *)((u8 *)OBJ_ARRAY + off), 0);
                i++;
                off += 0x70;
            } while (i < n);
        }
    }
    for (k = 1; k < D_0039C740; k++) {
        ActEnt *e = &D_0039C71C[k];
        if (oa_flipe(e)) {
            func_002BAFE0(k, 2);
        } else if (D_0038DDC0[D_0039C71C[k].type].f10 & 0x20) {
            func_002BAFE0(k, 3);
        }
    }
    if (D_004E2F7C[0] == 1) {
        func_002BBB60();
    }
    func_001FD2A0();
}
