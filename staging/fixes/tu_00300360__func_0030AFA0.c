/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_0030AFA0 (0x30afa0, tu_00300360) -- MATCH. Parked attempt: nonmatching/tu_00300360/func_0030AFA0.c (variants form, best `best`), plain 97.0% (3 bad).
   Each of the three pragmas keeps the `beqz s0` (r != NULL) test after the cell's if / else, where plain C moves it above (the parked residual). `fix` is opt_rebuildconditionals off, the pragma the build already uses 16 times (the r select `(r->d01 == f05) ? r : NULL` keeps its branch); opt_dead_assignments off (as tu_002BBF00 0x2BD0F0, batch 131) matches too.
   Versions: `fix` = #pragma opt_rebuildconditionals off; `dead` = #pragma opt_dead_assignments off; `propagation` = #pragma opt_propagation off; `plain` = the parked best unchanged.
   Each pragma version is the function between `#pragma push` / `#pragma <name> <value>` /
   `#pragma pop` (the setting only for this function).
   Check (against the unit, in place of its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_00300360.c --variants staging/fixes/tu_00300360__func_0030AFA0.c
     -> fix         MATCH    0 bad  comp  66  100.0%
     -> dead        MATCH    0 bad  comp  66  100.0%
     -> propagation MATCH    0 bad  comp  66  100.0%
     -> plain       diff     3 bad  comp  65   97.0%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/tu_00300360.c staging/fixes/tu_00300360__func_0030AFA0.c fix
   (keep a comment line above it saying the pragma is what matched it), delete this file and
   the parked file, check with --data. */
//@ func_0030AFA0 0x30AFA0
//== fix
#pragma push
#pragma opt_rebuildconditionals off
int func_0030AFA0(Obj70 *o, int st)
{
    T302Rec *r = &D_0036DEB0.rec[D_0036DEB0.f05];
    int c;

    r = (r->d01 == D_0036DEB0.f05) ? r : NULL;
    c = t309_cell(o);
    if (r != NULL && c == r->d04) {
        if (act_on(st)) {
            D_0039C780 = o;
        } else {
            D_0039C780 = NULL;
        }
        return 1;
    }
    return 0;
}
#pragma pop

//== dead
#pragma push
#pragma opt_dead_assignments off
int func_0030AFA0(Obj70 *o, int st)
{
    T302Rec *r = &D_0036DEB0.rec[D_0036DEB0.f05];
    int c;

    r = (r->d01 == D_0036DEB0.f05) ? r : NULL;
    c = t309_cell(o);
    if (r != NULL && c == r->d04) {
        if (act_on(st)) {
            D_0039C780 = o;
        } else {
            D_0039C780 = NULL;
        }
        return 1;
    }
    return 0;
}
#pragma pop

//== propagation
#pragma push
#pragma opt_propagation off
int func_0030AFA0(Obj70 *o, int st)
{
    T302Rec *r = &D_0036DEB0.rec[D_0036DEB0.f05];
    int c;

    r = (r->d01 == D_0036DEB0.f05) ? r : NULL;
    c = t309_cell(o);
    if (r != NULL && c == r->d04) {
        if (act_on(st)) {
            D_0039C780 = o;
        } else {
            D_0039C780 = NULL;
        }
        return 1;
    }
    return 0;
}
#pragma pop

//== plain
int func_0030AFA0(Obj70 *o, int st)
{
    T302Rec *r = &D_0036DEB0.rec[D_0036DEB0.f05];
    int c;

    r = (r->d01 == D_0036DEB0.f05) ? r : NULL;
    c = t309_cell(o);
    if (r != NULL && c == r->d04) {
        if (act_on(st)) {
            D_0039C780 = o;
        } else {
            D_0039C780 = NULL;
        }
        return 1;
    }
    return 0;
}
