/* Fix file, batch 200 (study: the order of two loads after a loop / a load kept after a store).
   func_0032ED80 (0x32ED80, 0x440) -- MATCH. Replaces the parked attempt nonmatching/tu_00329680/func_0032ED80.c
   (batch 191: 97.0%, 8 bad, the board size loaded before the square k = D_005C1570[0], k in the
   size test's delay slot).
   The one change: `int k = D_005C1570[0];` stays a block local, the size is no longer a local
   `s` but the argument expression of both cell inlines: t329_cells(D_005C127A.size, k) /
   t329_cellsu(D_005C127A.size, k).
   The rule (docs/notes/batch200.md, "Rule 1"): the original loads the square k first (a0) and
   the board size second (a1), with a nop in the size test's delay slot. MWCC gives that only
   when k is a NAMED local (a fresh block local or a reused variable) and the size is passed
   DIRECTLY as the cell inline's argument (`t329_cells(D_005C127A.size, k)`). With the size in
   a named local, read inside the inline, or passed through an outer inline's parameter, the
   two either swap registers (k first) or the size is loaded first and k sinks into the slot.
   Checked (batch 200), the unit and include/ as on 2026-12-13 (the function still its
   INCLUDE_ASM line in the unit):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_00329680.c --variants staging/fixes/tu_00329680__func_0032ED80.c
     -> fix  MATCH  0 bad  comp 271  100.0%
   All six batch 200 fix files applied together to a scratch copy of the unit (one copy of the
   shared helpers), `mwcc_try.py <copy> --data`: 23/23 functions MATCH, data OK.
   Apply: tools/dk.sh python3 tools/apply_variant.py src/tu_00329680.c staging/fixes/tu_00329680__func_0032ED80.c fix
   (the helpers t329_cells / t329_cellsu are in every fix file of the unit: keep one copy, above
   the first function that uses them), delete this file and nonmatching/tu_00329680/func_0032ED80.c,
   check with --data. */
//@ func_0032ED80 0x32ed80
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
int func_0032ED80(int sq) {
    char buf[0x100];
    QVec v;
    int i;
    int n;
    switch (D_005BE131[0]) {
    case 0:
        func_00120C98(buf, D_00396420[60]);
        func_00120C98(D_005C1610, buf);
        D_005C1815[0].b5 = 1;
        func_00288B80();
        D_005BE128[0] = 0xB4;
        func_00244890(8, 0, 0x2CDC, 0x2CDC, 0x1000);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                
                for (i = 0; i < 3; i++) {
                    n = t329_cell(sq)->link[i];
                    if (n != 0xFF && t329_cell(n)->kind < 3U && !T329_GAME->sq[n].f4.b0) {
                        T329_GAME->sq[n].f4.b0 = 1;
                        break;
                    }
                }
                if (i < 3) {
                    if (n < 0x50) {
                        D_005C1570[0] = n;
                    }
                    {
                        int k = D_005C1570[0];
                        v.x = 330.0f * t329_cells(D_005C127A.size, k)->x;
                        v.y = 0.0f;
                        v.z = 330.0f * t329_cellsu(D_005C127A.size, k)->z;
                    }
                    v.w = 1.0f;
                    vu0CopyVector(&D_005C1550, &v);
                    T329_GAME->sq[D_005C1570[0]].price = (u32)(0.8f * (u32)T329_GAME->sq[(u32)D_005C1570[0]].price);
                    func_002E7B50(D_005C1570[0], 0xB9, NULL);
                    func_00244890(0x231, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_005BE128[0] = 0x3C;
                } else {
                    D_005BE131[0]++;
                }
            }
        }
        break;
    }
    if (D_005BE131[0] >= 2) {
        func_00288B80();
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}
