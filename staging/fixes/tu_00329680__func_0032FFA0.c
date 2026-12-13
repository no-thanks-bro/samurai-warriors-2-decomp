/* Fix file, batch 200 (study: the order of two loads after a loop / a load kept after a store).
   func_0032FFA0 (0x32FFA0, 0x340, VU0) -- MATCH. Replaces the parked attempt
   nonmatching/tu_00329680/func_0032FFA0.c (batch 190: 96.7%, 7 bad: pl[j].sq read again for the second
   cell; with the int / u32 cell pair and `int s = size; int k = pl[j].sq;`, batch 200's run 1:
   94.7%, k in the size test's delay slot).
   The change: the square read once into a block local `int k = T329_GAME->pl[j].sq;`, the two
   cells through the int / u32 pair t329_cells / t329_cellsu with the size as their argument
   expression (D_005C127A.size).
   The rule (docs/notes/batch200.md, "Rule 1"): the original loads the square k first (a0) and
   the board size second (a1), with a nop in the size test's delay slot. MWCC gives that only
   when k is a NAMED local (a fresh block local or a reused variable) and the size is passed
   DIRECTLY as the cell inline's argument (`t329_cells(D_005C127A.size, k)`). With the size in
   a named local, read inside the inline, or passed through an outer inline's parameter, the
   two either swap registers (k first) or the size is loaded first and k sinks into the slot.
   Checked (batch 200), the unit and include/ as on 2026-12-13 (the function still its
   INCLUDE_ASM line in the unit):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_00329680.c --variants staging/fixes/tu_00329680__func_0032FFA0.c
     -> fix  MATCH  0 bad  comp 208  100.0%
   All six batch 200 fix files applied together to a scratch copy of the unit (one copy of the
   shared helpers), `mwcc_try.py <copy> --data`: 23/23 functions MATCH, data OK.
   Apply: tools/dk.sh python3 tools/apply_variant.py src/tu_00329680.c staging/fixes/tu_00329680__func_0032FFA0.c fix
   (the helpers t329_cells / t329_cellsu are in every fix file of the unit: keep one copy, above
   the first function that uses them), delete this file and nonmatching/tu_00329680/func_0032FFA0.c,
   check with --data. */
//@ func_0032FFA0 0x32ffa0
/* the board table's square sq, the board size passed in by the caller (an int and a u32 square
   number: with two int ones MWCC shares the address; tu_0033BE60.c's t33_cellb / t33_cellbu) */
static inline T329Cell *t329_cells(int s, int sq) {
    if (s == 1) {
        return (T329Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T329Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
static inline T329Cell *t329_cellsu(int s, u32 sq) {
    if (s == 1) {
        return (T329Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T329Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
//== fix
int func_0032FFA0(int j) {
    char buf[0x100];
    QVec v;
    QVec d;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 66);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                T329_GAME->pl[j].last = 0x50;
                T329_GAME->pl[j].sq = 0x42;
                D_005C1570[0] = 0x42;
                {
                    int k = T329_GAME->pl[j].sq;
                    v.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                    v.y = 0.0f;
                    v.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                }
                v.w = 1.0f;
                vu0CopyVector(&D_005C1550, &v);
                func_002890D0(0x42, j, 1);
                func_002E8010(j, 0x47, 0);
                func_00244890(0x239, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE131[0]++;
            }
        }
        break;
    case 2:
        {
            QVec *pb = &D_005C14E0;
            QVec *pa = &D_005C1550;
            QVec *pd = &d;
            vu0SubVector(pd, pa, pb);
        }
        if (!(3600.0f < vu0Distance2(&d, (void *)0x700000C0))) {
            D_005BE131[0]++;
        }
        break;
    }
    if (D_005BE131[0] >= 3) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}
