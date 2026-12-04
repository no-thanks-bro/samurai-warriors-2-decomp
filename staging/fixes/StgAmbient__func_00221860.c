/* Fix file, batch 90 (study: loops MWCC does not reduce or fold the usual way).
   func_00221860 (0x221860, 0x240) -- MATCH without its `#pragma opt_strength_reduction off`.
   What replaces it: the one access the pragma kept un-reduced, D_00369930[j] (u32 j), is
   indexed through a signedness conversion, `D_00369930[(int)j]`. MWCC does not
   strength-reduce an access whose index converts between int and u32; the loop itself is
   reduced and folded as usual (the f / w pointers are the source's own) - guide §6 rule of
   batch 90; docs/notes/batch90.md. (Equally a match: `int j`, `j < 10u`, `D_00369930[(u32)j]`.)
   Checked against: a scratch copy of src/StgAmbient.c (batch 89's version) with the pragma
   lines of 0x21E350 and 0x221860 removed:
     tools/dk.sh python3 tools/mwcc_try.py scratch_loop/amb_src.c --variants staging/fixes/StgAmbient__func_00221860.c --short
     -> fix  MATCH
   Apply: first delete `#pragma push` / `#pragma opt_strength_reduction off` above the function
   and the `#pragma pop` below it (and "SR off" in its comment), then
     tools/dk.sh python3 tools/apply_variant.py src/StgAmbient.c staging/fixes/StgAmbient__func_00221860.c fix
   and check with mwcc_try.py src/StgAmbient.c. */
//@ func_00221860 0x221860
//== fix
void func_00221860(int c, int sel) {
    u32 j;
    u32 m;
    int id;
    u32 k;
    QVec *p;
    if (sel) {
        QVec *q = func_001DF460(c);
        p = q;
    } else {
        p = &D_00484350[c].f40;
    }
    vu0CopyVector(&D_0058E240[c], p);
    D_0058E240[c].y = func_001FA700(p);
    if ((u32)D_0039C66C < 2) {
        u32 *f;
        AmbFx **w;
        QVec *pos;
        for (j = 1, f = D_00369964, w = &D_0058E1B0[c].w[1], pos = &D_0058E240[c]; j < 10;
             j++, f++, w++) {
            m = *f;
            if (sel) {
                m &= 0xEFFFFFFF;
            }
            if (c == 1) {
                m |= 0x80;
            } else {
                m |= 0x40;
            }
            id = D_00369930[(int)j];   /* the conversion keeps this access un-reduced */
            if (id != 0x17E && j != 7) {
                if (func_00190910(p, 0x100 << j)) {
                    if (*w) {
                        (*w)->f38 |= 8;
                        *w = NULL;
                    }
                    SPR(int, 0xD60) = 2;
                    if ((*w = (AmbFx *)func_001CEB30(id, pos, 0, m | 0x31)) != NULL) {
                        for (k = 0; k < 2; k++) {
                            (*w)->f40 = 0;
                            func_001CF670(*w);
                        }
                    }
                } else if (*w) {
                    (*w)->f38 |= 8;
                    *w = NULL;
                }
            }
        }
    }
}
