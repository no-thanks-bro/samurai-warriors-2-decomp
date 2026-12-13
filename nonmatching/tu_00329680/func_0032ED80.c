/* func_0032ED80 (0x32ED80, 0x440, FPU) -- PARKED, batch 191: best 97.0% (8 bad, 270 vs 271), the twin of
   func_0032B210 (event 20: message 60, price * 0.8f, model 0xB9, sound 0x231), the same
   source with these four constants - same score and the same diff class (the order of the
   k / size loads after the loop); read nonmatching/tu_00329680/func_0032B210.c.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00329680.c --variants nonmatching/tu_00329680/func_0032ED80.c --short */
//@ func_0032ED80 0x32ed80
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
                                            int s = D_005C127A.size;
                                            int k = D_005C1570[0];
                                            v.x = 330.0f * t329_cells(s, k)->x;
                                            v.y = 0.0f;
                                            v.z = 330.0f * t329_cellsu(s, k)->z;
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
