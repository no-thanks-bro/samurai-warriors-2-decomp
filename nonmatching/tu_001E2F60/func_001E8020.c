/* func_001E8020 (0x1E8020, 0x270) -- PARKED, batch 133: best 99.4% (1 bad, comp 156 vs orig 156).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants nonmatching/tu_001E2F60/func_001E8020.c --short
   For every part i of model k's current table that is set and has bit 1 of fF, and whose
   entry is a ModelInst2 (fC), calls func_001E4920(part, NULL, a).
   Decided (6 runs): the body's tests as macros over the side record (E2_VALID / E2_TBL) so the
   record address, n and f1C of the loop test are reused in the body (the original's a2 / v1 /
   a1); the "has bit 1" test as `has(k, i) ? p[i].fF & 2 : 0` with the `&&` shape inside; the
   fC test as e2_hase(k, i, e) ? e->fC : 0.
   Residual (one operand order): the loop test's two copies. The original's guard before the
   loop has `f1C[k] * 4 + record` (`addu v1, v1, a2`) and its copy at the loop end has
   `k * 8 + table` (`addu v1, s1, v1`). With the macro E2_TBL(k)->n the end copy is right and
   the guard has `record + f1C[k] * 4`; with an inline whose record is a pointer local
   (e2_tblr below, the best) the guard is right and the end copy has `table + k * 8`.
   `k + r->f28[...]`, `&t[k]` with a table local, the reversed subscript, `+ 0` and the inline
   for the entry pointer did not give both. Not tried: the full-r form of func_001E44D0's
   e2_ent2 (`k + r->f28[r->f1C[k]]`) in the loop test. The same guard / end pair is in
   func_001E73A0, func_001E7D00 and func_001E8290: one answer fixes all four. */
//@ func_001E8020 0x1E8020
static inline E2Tbl *e2_tblr(u16 k) {
    E2Set *r = E2_SET;
    return &r->f28[E2_SET->f1C[k]][k];
}
static inline int e2_hasm(u16 k, u16 j) {
    if (E2_VALID(k) && j < E2_TBL(k)->n) {
        return E2_TBL(k)->p[j].f0 != NULL;
    }
    return 0;
}
static inline int e2_f2b(u16 k, u16 j) {
    return e2_hasm(k, j) ? E2_TBL(k)->p[j].fF & 2 : 0;
}
//== best
void func_001E8020(u16 k, int a) {
    u16 i;
    for (i = 0; i < e2_tblr(k)->n; i++) {
        if (e2_f2b(k, i)) {
            E2TEnt *e = &E2_TBL(k)->p[i];
            if (e2_hase(k, i, e) ? e->fC : 0) {
                func_001E4920(e->f0, NULL, a);
            }
        }
    }
}
