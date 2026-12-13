/* func_0032B210 (0x32B210, 0x440, FPU) -- PARKED, batch 191: best 97.0% (8 bad, 270 insns vs 271).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00329680.c --variants nonmatching/tu_00329680/func_0032B210.c --short
   Event 8 of the dispatcher (message 47): the first of the square's three next squares
   (T329Cell.link[0..2], 0xFF = none) whose kind is < 3 and whose flag T329Sq.f4.b0 is not set
   yet gets the flag, the camera target D_005C1570 / D_005C1550 moves there, its price goes up
   by 20% (`(u32)(1.2f * (u32)price)`), model 0xAA and sound 6, then 60 frames; with none left
   step 2 ends the event (func_00288B80). func_0032ED80 (event 20) is the twin: message 60,
   0.8f, model 0xB9, sound 0x231 (one macro when they match).
   Diff class: the order of two loads (registers right). After the loop the original loads
   k = D_005C1570[0] (lw a0) and then the board size (lbu a1) and keeps a nop in the size
   test's `bne` slot; here the size is loaded first and k goes into the delay slot.
   What made the rest exact (12 runs): the two cell selections of k as two inlines with an
   `int` (x) and a `u32` (z) index (one inline type: MWCC shares the address, 81-89%); the price
   read through `sq[(u32)D_005C1570[0]]` and stored through `sq[D_005C1570[0]]` (the original
   computes the address twice); `kind < 3U` (sltiu); `int i; int n;`; the size as a block local
   defined before k (`int s = size; int k = D_005C1570[0];`: registers right, loads in the
   wrong order). Defining k first (any spelling: block locals in either declaration order,
   reusing n / i / sq, a volatile read of k or of the size, the size through the label
   D_005C127F, the size as a local inside the cell inline, a function-level size local also
   used by the loop) gives the original's load order with a0 / a1 swapped (95.6%): MWCC gives
   the higher register to the value defined first and schedules it first here. The pragma
   sweep (57 settings, on both forms) moves nothing.
   Next: the same shape is the open question of the parked event 24-26 functions
   (0x32FC60 ...); a study of "value defined first but loaded second". */
//@ func_0032B210 0x32b210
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
//== best
int func_0032B210(int sq) {
    char buf[0x100];
    QVec v;
    int i;
    int n;
    switch (D_005BE131[0]) {
    case 0:
        func_00120C98(buf, D_00396420[47]);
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
                                            int s = D_005C127A.size;
                                            int k = D_005C1570[0];
                                            v.x = 330.0f * t329_cells(s, k)->x;
                                            v.y = 0.0f;
                                            v.z = 330.0f * t329_cellsu(s, k)->z;
                                        }
                    v.w = 1.0f;
                    vu0CopyVector(&D_005C1550, &v);
                    T329_GAME->sq[D_005C1570[0]].price = (u32)(1.2f * (u32)T329_GAME->sq[(u32)D_005C1570[0]].price);
                    func_002E7B50(D_005C1570[0], 0xAA, NULL);
                    func_00244890(6, 0, 0x2CDC, 0x2CDC, 0x1000);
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
