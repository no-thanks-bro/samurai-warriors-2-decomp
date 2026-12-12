/* func_00331B60 (0x331B60, 0x200) -- PARKED, batch 190: best 96.8% (6 bad, 125 insns, same count).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00329680.c --variants staging/nonmatching/tu_00329680/func_00331B60.c --short
   Diff class: schedule / registers of one loop step - the original stores `last = 0x50`
   before it loads list[r] (address in v1, 0x50 and the value in v0); ours loads list[r]
   first (address in v0, 0x50 in v1).
   Event 34: every player is moved to a random square of the list func_00289BE0 fills
   (r = n ? rand % n : 0), then func_002890D0(square, k, 1).
   What decided the shape: n an int declared after k (u32 n swaps s1 / s2: 89.6%).
   Tried (8 runs + the pragma sweep): u32 / int n and r in six declaration orders, the
   index form, a T329Pl pointer (per step, before or after r), the stepped game pointer of
   func_00331550, an if / else for r, a pick inline, `int *e = &list[r]`, a volatile read
   of list[r], a while loop, n set in the for header; the 57 settings of
   tools/pragma_variants.py (none better).
   Next: the list as a struct or a u32 array, or the store of 0x50 through a pointer the
   compiler cannot tell apart from the stack array. */
//@ func_00331B60 0x331b60
//== best
int func_00331B60(void) {
    char buf[0x100];
    int list[0x50];
    int k;
    int n;
    u32 r;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 76);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                n = func_00289BE0(list);
                for (k = 0; k < 4; k++) {
                    r = n ? t329_rand() % n : 0;
                    T329_GAME->pl[k].last = 0x50;
                    T329_GAME->pl[k].sq = list[r];
                    func_002890D0(T329_GAME->pl[k].sq, k, 1);
                }
                D_005BE131[0]++;
            }
        }
        break;
    }
    if (D_005BE131[0] >= 2) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}
