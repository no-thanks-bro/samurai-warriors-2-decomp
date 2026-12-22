/* What it is: builds part table t from weapon model j of record id: one entry per used part, then the flag of the first two entries.
 * func_001E4370 (0x1E4370, 0x160, tu_001E2F60) - MATCH 88/88, batch 324 Part H (was 79.8% with a pragma; none is needed).
 *
 * No edit outside the function.
 * What matched it: the record through a pointer local (as func_001E4310), the parts read as w->e[j][i] in both loops
 * (no entry pointer), the second flag test written like the first, `== 2 || == 3`. */
//@ func_001E4370 0x1E4370
//== fix
void func_001E4370(E2Tbl *t, u16 id, u8 j) {
    UBaseRec *r = &D_004C7850[0][id];
    E2Wp *w = func_0016BFA0(r->f09);
    int i;
    u32 k;
    E2TEnt *p;
    for (i = 3; i >= 0; i--) {
        if (w->e[j][i].id != 0xFF) {
            break;
        }
    }
    if (i < 0) {
        return;
    }
    t->n = i + 1;
    p = (E2TEnt *)func_00217780(t->n << 4);
    func_00118BC0(p, t->n << 4);
    t->p = p;
    func_001E3B90(t);
    for (k = 0; k < t->n; k++) {
        p[k].fE = w->e[j][k].id;
        p[k].fD = w->e[j][k].f1;
    }
    if (w->f15[j] == 1 || w->f15[j] == 3) {
        p[0].fC = 1;
    }
    if (w->f15[j] == 2 || w->f15[j] == 3) {
        p[1].fC = 1;
    }
}
