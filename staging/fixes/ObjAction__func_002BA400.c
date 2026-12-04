/* Fix file, batch 90 (study: loops MWCC does not reduce or fold the usual way).
   func_002BA400 (0x2BA400, 0x240) -- MATCH without its pragmas (opt_propagation off +
   opt_strength_reduction off).
   What replaces them: both loop counters have an enum type (OaIdx; j was u32, k int). An enum
   counter keeps the loop's constant-init guard and is not strength-reduced, which is all the
   two pragmas did here - guide §6 rule of batch 90; docs/notes/batch90.md. The rest is the body
   as it is in src/ObjAction.c (the D_004DEAB0.f4310 member read still gives the re-load).
   OaIdx is shared with ObjAction__func_002BA650.c and ObjAction__func_002BB4A0.c: the unit
   needs the typedef once (put it with the unit's types).
   Checked against: a scratch copy of src/ObjAction.c with the pragma lines of 0x2BA400,
   0x2BA650 and 0x2BB4A0 removed:
     tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_ObjAction.c --variants staging/fixes/ObjAction__func_002BA400.c --short
     -> fix  MATCH
   Apply: first delete the three pragma lines between the `//@` tag and the function and the
   `#pragma pop` below it (and "under opt_propagation off" in the comment above), then
     tools/dk.sh python3 tools/apply_variant.py src/ObjAction.c staging/fixes/ObjAction__func_002BA400.c fix
   and check with mwcc_try.py src/ObjAction.c. */
//@ func_002BA400 0x2BA400
typedef enum { OA_E0 } OaIdx;
//== fix
void func_002BA400(int a0, int a1)
{
    u8 type;
    const ActType *t;
    OaIdx j;
    int idx;
    int r;
    int sel;
    OaIdx k;

    if (a0 >= 0 && a0 <= 0) {
        D_0039C720[a0] = a1;
    } else if (a0 > 0 && a0 < 2) {
        type = D_0038DDAF[a0];
        t = &D_0038DDC0[type];
        if (t->f28) {
            for (j = 1; j < D_0039C740; j++) {
                ActEnt *e = &D_0039C71C[j];
                if (e->type == type) {
                    t->f28(j, &e->f2, (u8)a1);
                }
            }
        }
    }
    if (a0 == 1) {
        if (a1 < 3) {
            idx = stg_cur();
            if (D_004DEAB0.f4310 == 2) {
                idx = 0x54;
            } else if (D_004DEAB0.f4310 == 3) {
                idx = 0x55;
            }
            {
                u8 *bb = (u8 *)&D_004C7844[0][idx];
                sel = func_00309B10((bb + a1)[8]);
            }
            if (sel) {
                func_002BB340(sel, 2);
            }
        } else {
            sel = 0;
        }
        for (k = 0; k < 48; k++) {
            r = func_00309B10(k);
            if (r && r != sel) {
                func_002BB340(r, 3);
            }
        }
    }
}
