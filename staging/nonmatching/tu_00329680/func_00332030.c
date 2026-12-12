/* func_00332030 (0x332030, 0x2E0) -- PARKED, batch 190: best 95.7% (9 bad, 183 insns vs 184).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00329680.c --variants staging/nonmatching/tu_00329680/func_00332030.c --short
   Diff class: one load less - at the end the original reads D_005BE122 again after the
   two f1D4 stores (for the return value) and keeps the first read in v1; ours reuses the
   first read (in a0).
   The unit's entry (square kind 7 of tu_0027C110.c's func_00285EF0, the only caller):
   step 0 sound 0xB, func_00288060(6, 1), D_005BE122 = 13, both D_005C5C30 objects shown;
   step 1 waits for func_0027CBB0, step 2 throws the two dice and sets the event number
   D_005BE132 = (b - 1) + (a - 1) * 6 (24 / 25 / 26 become 1 / 12 / 13 on the small board,
   D_005C127A.size 0), step 3 runs the dispatcher func_00331D60 until it returns non-zero.
   Returns D_005BE122 when an event set it below 13, else 8 when done, 7 while running.
   What decided the shape: u8 r and the nested ifs (`!= 2` then `!= 5`) put the constants
   in v0 as in the original (int r: 93.5%).
   Tried (5 runs + the pragma sweep): int / u8 r, `&&` / nested ifs / switch / `!(a || b)`,
   r read before the test, D_005BE130 cleared before the read, the two stores as a loop,
   through a pointer local; a volatile read for the return value gives the reload but
   moves it after the D_005BE130 store (98.9%, not kept); the 57 settings of
   tools/pragma_variants.py (none better). Making the unit's callees static changes
   nothing here.
   Next: the event bytes D_005BE120.. as one struct (a store through the f1D4 pointers may
   then be taken to reach it), or the tail as an inline shared with other units. */
//@ func_00332030 0x332030
//== best
int func_00332030(int sq, int j) {
    u8 a;
    u8 b;
    u8 r;
    switch (D_005BE130[0]) {
    case 0:
        func_00244890(0xB, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_00288060(6, 1);
        D_005BE122[0] = 13;
        D_005C5C30.a[0]->f1D4 = 1;
        D_005C5C30.a[1]->f1D4 = 1;
        D_005BE130[0]++;
        break;
    case 1:
        if (func_0027CBB0(sq, !T329_GAME->pl[j].f2C.b1)) {
            D_005BE128[0] = 30;
            D_005BE130[0]++;
        }
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                a = func_002E6F10(1);
                b = func_002E6F10(0);
                D_005BE132[0] = (b - 1) + (a - 1) * 6;
                D_005C5C30.a[0]->f1D4 = 0;
                D_005C5C30.a[1]->f1D4 = 0;
                if (D_005C127A.size == 0) {
                    if (D_005BE132[0] == 0x18) {
                        D_005BE132[0] = 1;
                    } else if (D_005BE132[0] == 0x19) {
                        D_005BE132[0] = 0xC;
                    } else if (D_005BE132[0] == 0x1A) {
                        D_005BE132[0] = 0xD;
                    }
                }
                D_005BE130[0]++;
            }
        }
        break;
    case 3:
        if (func_00331D60(D_005BE132[0], sq, j)) {
            D_005BE130[0] = 10;
        }
        break;
    }
    if (D_005BE122[0] < 13) {
        if (D_005BE122[0] != 2) {
            if (D_005BE122[0] != 5) {
                D_005C5C30.a[0]->f1D4 = 0;
                D_005C5C30.a[1]->f1D4 = 0;
            }
        }
        r = D_005BE122[0];
        D_005BE130[0] = 0;
        D_005BE122[0] = 13;
        return r;
    }
    if (D_005BE130[0] >= 10) {
        D_005C5C30.a[0]->f1D4 = 0;
        D_005C5C30.a[1]->f1D4 = 0;
        D_005BE130[0] = 0;
        return 8;
    }
    return 7;
}
