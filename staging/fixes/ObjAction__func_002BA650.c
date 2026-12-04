/* Fix file, batch 90 (study: loops MWCC does not reduce or fold the usual way).
   func_002BA650 (0x2BA650, 0x180) -- MATCH without its three pragmas (opt_propagation /
   opt_strength_reduction / opt_loop_invariants off), and with both loops as plain `for` loops
   (no hand-written do-while, no `n` / `tbl` locals).
   What replaces them: the unlink counter j has an enum type (OaIdx): the loop keeps its
   constant-init guard and recomputes j*4 (no strength reduction). The 0x100000 mask is an enum
   local too: MWCC never constant-propagates an enum local, so the mask stays in a register and
   its lui comes first, as in the original (with `u32 m` and propagation on it is folded into
   the and). Guide §6 rule of batch 90; docs/notes/batch90.md.
   OaIdx is shared with ObjAction__func_002BA400.c and ObjAction__func_002BB4A0.c: the unit
   needs the typedef once.
   Checked against: a scratch copy of src/ObjAction.c with the pragma lines of 0x2BA400,
   0x2BA650 and 0x2BB4A0 removed:
     tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_ObjAction.c --variants staging/fixes/ObjAction__func_002BA650.c --short
     -> fix  MATCH
   Apply: first delete the four pragma lines between the `//@` tag and the function, the
   `#pragma pop` below it and the batch 39 comment above, then
     tools/dk.sh python3 tools/apply_variant.py src/ObjAction.c staging/fixes/ObjAction__func_002BA650.c fix
   and check with mwcc_try.py src/ObjAction.c. */
//@ func_002BA650 0x2BA650
typedef enum { OA_E0 } OaIdx;
//== fix
void func_002BA650(void)
{
    OaIdx m = 0x100000;   /* an enum local is not constant-propagated: the mask stays a value */
    u32 fl = D_004E2F70[0] & m;
    ActSlot *s;
    int i;
    OaIdx j;
    const ActType *t;

    for (s = D_005C4820, i = 0; i < ACT_NUM_SLOTS; i++, s++) {
        if (s->f8 == ACT_SLOT_FREE) {
            continue;
        }
        t = &D_0038DDC0[s->f8];
        if (fl && (t->f10 & 8)) {
            if (t->f2C) {
                ((ActFn)t->f2C)(s);
            }
            continue;
        }
        if (!(t->f10 & 0x10)) {
            D_0039C730 = *(float *)0x70000878;
            D_0039C72C = *(float *)0x70000874;
        } else {
            D_0039C730 = 1.0f / 60.0f;
            D_0039C72C = 60.0f;
        }
        s->f4 += D_0039C730;
        if (((ActFn)t->f18)(s)) {
            if (s->obj == NULL) {
                for (j = 0; j < D_0039C740; j++) {
                    if (s == D_0039C73C[j]) {
                        D_0039C73C[j] = NULL;
                        break;
                    }
                }
            } else {
                s->obj->f6A = 0xFF;
            }
            s->f8 = ACT_SLOT_FREE;
        }
    }
}
