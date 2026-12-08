/* func_001E4370 (0x1E4370, 0x160) -- PARKED, batch 130: then 70.8% (31 bad, comp 89 vs orig 88).
   best 79.8% (19 bad) since batch 139: batch 138's pragma sweep - `#pragma opt_treetransformation off` around the
   function (staging/fixes/tu_001E2F60__func_001E4370.c, applied here); the version before it is kept as
   `nopragma`. If it matches one day, keep a comment saying the pragma matched it.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants nonmatching/tu_001E2F60/func_001E4370.c --short
   Builds part table t of weapon model j: counts the used entries of w->e[j] (from the end,
   0xFF = empty), allocates t->n records (func_00217780 + func_00118BC0 clear), func_001E3B90,
   copies id / f1 per entry, then the fC flags from w->f15[j].
   Only drafted (1 run). Residual: the record address (id * 0x2C) is computed before the
   D_004C7850 load in the original (ours loads the table first); the entry pointer: the original
   keeps e + 6 in s2 and reads `lbu 3(a1)` (ours an extra addiu 3 into s3); s2 / s3 swapped
   for p. Leads: `UBaseRec *r = &D_004C7850[0][id];` as in func_001E4310 (that fixed the same
   record-address order there), and the entry loop over a pointer local. */
//@ func_001E4370 0x1E4370
//== best
#pragma push
#pragma opt_treetransformation off
void func_001E4370(E2Tbl *t, u16 id, u8 j) {
    E2Wp *w = func_0016BFA0(D_004C7850[0][id].f09);
    u8 *e = &w->e[j][0].id;
    int i;
    u32 k;
    E2TEnt *p;
    for (i = 3; i >= 0; i--) {
        if (e[i * 2] != 0xFF) {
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
        p[k].fE = e[0];
        p[k].fD = e[1];
        e += 2;
    }
    if (w->f15[j] == 1 || w->f15[j] == 3) {
        p[0].fC = 1;
    }
    if ((u8)(w->f15[j] - 2) < 2) {
        p[1].fC = 1;
    }
}
#pragma pop

//== nopragma
void func_001E4370(E2Tbl *t, u16 id, u8 j) {
    E2Wp *w = func_0016BFA0(D_004C7850[0][id].f09);
    u8 *e = &w->e[j][0].id;
    int i;
    u32 k;
    E2TEnt *p;
    for (i = 3; i >= 0; i--) {
        if (e[i * 2] != 0xFF) {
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
        p[k].fE = e[0];
        p[k].fD = e[1];
        e += 2;
    }
    if (w->f15[j] == 1 || w->f15[j] == 3) {
        p[0].fC = 1;
    }
    if ((u8)(w->f15[j] - 2) < 2) {
        p[1].fC = 1;
    }
}
