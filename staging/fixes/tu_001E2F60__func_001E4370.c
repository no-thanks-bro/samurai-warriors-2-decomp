/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_001E4370 (0x1e4370, tu_001E2F60) -- NOT A MATCH. Parked attempt: nonmatching/tu_001E2F60/func_001E4370.c (variants form, best `best`), plain 70.8% (31 bad).
   79.8% (19 bad; opt_addtogetherconstantpartsoftreeexpressions off the same); a second pragma on top changes nothing. The function is a draft (batch 130).
   Versions: `fix` = #pragma opt_treetransformation off; `plain` = the parked best unchanged.
   Each pragma version is the function between `#pragma push` / `#pragma <name> <value>` /
   `#pragma pop` (the setting only for this function).
   Check (against the unit, in place of its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants staging/fixes/tu_001E2F60__func_001E4370.c
     -> fix   diff    19 bad  comp  89   79.8%
     -> plain diff    31 bad  comp  89   70.8%
   Apply (NOT A MATCH): make `fix` the parked file's `//== best` (or the standalone file's
   definition) with its new score, keep the old best as another version; delete this file. */
//@ func_001E4370 0x1E4370
//== fix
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

//== plain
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
