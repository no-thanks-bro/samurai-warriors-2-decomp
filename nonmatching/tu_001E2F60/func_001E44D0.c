/* func_001E44D0 (0x1E44D0, 0x260) -- PARKED, batch 133: best 88.0% (23 bad, comp 150 vs orig 150).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants nonmatching/tu_001E2F60/func_001E44D0.c --short
   Builds part table t of model k (selector j = E2_SET->f1C[k], the 5th argument in t0 that
   func_001E4730 leaves from its table address): func_001E4370, then for every entry with a
   model id (fE != 0xFF) an instance of D_00515060[fE] - a ModelInst2 (fC set; parent m in
   f1FC, fD in f201) or a ModelInst (fD in f165) from the event / normal pools - and bit 1 of fF.
   Decided (6 runs): the 5-parameter prototype (k, t, id, parent, j); the "model set up" test as
   a u8 inline (`return m->f8 != 0;` gives the original's materialised sltu; int / plain
   tests fold it); the fF store through an inline `&(k + r->f28[r->f1C[k]])->p[j]` (k * 8 + the
   table pointer: `addu v1, fp, v1`).
   Residual (register colouring only, 23 bad): the original keeps i in s3 and the strength-
   reduced offset i * 0x10 in s1, the entry pointer e in s0 (k's old register) and the model
   pointer in s2; ours i in s1 / offset in s3 and e in s2 / model in s0. Declaration order and
   scope of i / e / md, int / u32 i and `t->p + i` did not move them - the loop counter against
   a compiler-made IV (the brief's open case). Batch 223 (1 run): study 224's idiom 2 (a later
   web of the counter) points the other way here - the original has i ABOVE the IV; i given an
   earlier web (`i = j;` before func_001E4370: 81.6%), the double guard (85.5%), i block-local
   (88.0%) - nothing above 88.0%. */
//@ func_001E44D0 0x1E44D0
static inline u8 e2_mdl_ok(Model *m) {
    return m->f8 != 0;
}
static inline E2TEnt *e2_ent2(u16 k, u16 j) {
    E2Set *r = E2_SET;
    return &(k + r->f28[r->f1C[k]])->p[j];
}
//== best
void func_001E44D0(u16 k, E2Tbl *t, u16 id, E2Mi *m, u8 j) {
    u32 i;
    if (id == 0x252) {
        return;
    }
    func_001E4370(t, id, j);
    for (i = 0; i < t->n; i++) {
        E2TEnt *e = &t->p[i];
        Model *md;
        if (e->fE == 0xFF) {
            continue;
        }
        {
        md = &D_00515060[e->fE];
        if (!e2_mdl_ok(md)) {
            return;
        }
        if (e->fC) {
            E2Mi *mi;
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
            ModelInst *mi;
            if (func_00216A80() || func_00216AB0()) {
                mi = func_001C5AD0();
            } else {
                mi = func_001C5A30();
            }
            if (mi == NULL) {
                return;
            }
            func_00150070(mi, md);
            e->f0 = (E2Mi *)mi;
            mi->used = 1;
            mi->f165 = e->fD;
        }
        e2_ent2(k, i)->fF |= 2;
        }
    }
}
