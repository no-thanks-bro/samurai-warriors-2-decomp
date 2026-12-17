/* Fix file, batch 232 (harness only; study: the first definitions and the loop counter
   against a compiler IV). func_001E44D0 (0x1E44D0, 0x260, tu_001E2F60) -- MATCH (was parked
   at 88.0%, batches 133 / 223).
   Builds part table t of model k: func_001E4370, then for every entry with a model id an
   instance of D_00515060[fE] (a ModelInst2 or a ModelInst from the event / normal pools) and
   bit 1 of fF.
   What closed it (docs/notes/batch232.md): the two arms' instance pointers are declared at
   the FUNCTION head, BEFORE the counter, and the model pointer after it: `E2Mi *mi;
   ModelInst *mi1; u32 i; ... Model *md;`. As block-locals of the two arms (the parked
   form) they put the counter below the compiler's IV (i s1 / offset s3); declared before
   the counter, i takes s3 and the IV s1 as in the original, and e / md / mi fall into s0 /
   s2 / s4. One 480-version run (the five declarations as a perm part x e assigned or
   body-local x one or two instance variables): 20 of 20 MATCH are the orders with both
   instance pointers before i and md after i, with TWO typed variables (one shared `E2Mi *`
   variable for both arms: no match); where e is declared does not matter. A batch 232
   miniature (scratch m2 / m3) showed the same: the two-arm body with block-local instance
   pointers turns the counter / IV order round.
   Checked (batch 232) against a scratch copy of src/tu_001E2F60.c and include/ (as on
   2026-12-17), and again against the live src/ and include/:
     tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants staging/fixes/tu_001E2F60__func_001E44D0.c
     -> fix  MATCH  0 bad  comp 150  100.0%
   Apply: `tools/apply_variant.py src/tu_001E2F60.c staging/fixes/tu_001E2F60__func_001E44D0.c
   fix` (the two inlines go above the function; they are the parked file's), delete
   nonmatching/tu_001E2F60/func_001E44D0.c and this file, update the unit's "Parked:"
   comment, `mwcc_try.py --data`, ninja. */
//@ func_001E44D0 0x1E44D0
static inline u8 e2_mdl_ok(Model *m) {
    return m->f8 != 0;
}
static inline E2TEnt *e2_ent2(u16 k, u16 j) {
    E2Set *r = E2_SET;
    return &(k + r->f28[r->f1C[k]])->p[j];
}
//== fix
void func_001E44D0(u16 k, E2Tbl *t, u16 id, E2Mi *m, u8 j) {
    E2Mi *mi;           /* the ModelInst2 arm */
    ModelInst *mi1;     /* the ModelInst arm */
    u32 i;
    E2TEnt *e;
    Model *md;
    if (id == 0x252) {
        return;
    }
    func_001E4370(t, id, j);
    for (i = 0; i < t->n; i++) {
        e = &t->p[i];
        if (e->fE == 0xFF) {
            continue;
        }
        md = &D_00515060[e->fE];
        if (!e2_mdl_ok(md)) {
            return;
        }
        if (e->fC) {
            if (func_00216A80() || func_00216AB0()) {
                mi = (E2Mi *)func_001C5B20();
            } else {
                mi = (E2Mi *)func_001C5A80();
            }
            if (mi == NULL) {
                return;
            }
            func_001499F0((ModelInst2 *)mi, md, 0);
            e->f0 = mi;
            mi->used = 1;
            mi->f1FC = m;
            mi->f201 = e->fD;
        } else {
            if (func_00216A80() || func_00216AB0()) {
                mi1 = func_001C5AD0();
            } else {
                mi1 = func_001C5A30();
            }
            if (mi1 == NULL) {
                return;
            }
            func_00150070(mi1, md);
            e->f0 = (E2Mi *)mi1;
            mi1->used = 1;
            mi1->f165 = e->fD;
        }
        e2_ent2(k, i)->fF |= 2;
    }
}
