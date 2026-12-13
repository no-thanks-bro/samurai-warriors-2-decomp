/* func_0032FFA0 (0x32FFA0, 0x340, VU0) -- PARKED, batch 190: best 96.7% (7 bad, 210 insns vs 208).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00329680.c --variants nonmatching/tu_00329680/func_0032FFA0.c --short
   Diff class: one extra load (the second read of pl[j].sq is done again, through an
   `addiu a2, a1, 0x2E5F` kept from the first) - everything else in place, the branch
   offsets move by the two instructions.
   Event 25 of the dispatcher: message 66, the player goes to square 0x42
   (pl[j].last = 0x50, D_005C1570[0] = 0x42), the camera target D_005C1550 is set to the
   square's position (330 * cell x / z, the board table chosen by D_005C127A.size), then
   step 2 waits until the camera (D_005C14E0) is within 60 units (squared 3600). The three
   siblings 0x32FC60 / 0x32FFA0 / 0x3302E0 differ only in the message and the square
   (one macro in the unit, T329_WARP, while they were C).
   What decided the shape: the two cell reads as separate calls of t329_cell with
   `T329_GAME->pl[j].sq` as argument (a local sq lets MWCC share the cell address between
   the two calls: 76.9%); the vu0SubVector operands through pointer locals declared pb, pa,
   pd (guide: registers of vu0 inline operands); `!(3600.0f < dist)` for `c.lt.s; bc1t`.
   Residual: the original reads pl[j].sq once (a0) and still computes the cell address twice;
   ours reloads it after the v.x / v.y stores.
   Tried (6 runs + the pragma sweep on 0x32FC60): a local sq (int / u8, in a block), four
   spellings of the cell helper (pointer index, `+ 80` cells, a byte pointer, a u8
   parameter), the coordinate read through D_005C1570[0] or a T329Pl pointer, float
   temporaries (all reads before the stores: the address is shared again), v.y set first;
   the 57 settings of tools/pragma_variants.py (none better; propagation 94.2%).
   Next: the cell read as one inline that returns both coordinates through pointers, or v
   filled through a pointer local.
   Batch 191 (1 run on the sibling func_0032FC60, the lead of func_0032B210): the two cell reads as an `int` inline (x) and
   a `u32` inline (z) of one index read once (`int s = D_005C127A.size; int k = pl[j].sq;`
   then t329_cells(s, k) / t329_cellsu(s, k)) compute the address twice as the original does
   and give the right registers (94.7%: the residual is only the k load, which goes into the
   size test's delay slot instead of before the size load - the open class of
   nonmatching/tu_00329680/func_0032B210.c, "value defined first but loaded second"). With k
   defined first the two registers swap (91.3%). The best version below is unchanged. */
//@ func_0032FFA0 0x32ffa0
//== best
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
                v.x = 330.0f * t329_cell(T329_GAME->pl[j].sq)->x;
                v.y = 0.0f;
                v.z = 330.0f * t329_cell(T329_GAME->pl[j].sq)->z;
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
