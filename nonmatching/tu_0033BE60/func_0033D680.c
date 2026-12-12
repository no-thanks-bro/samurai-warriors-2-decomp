/* func_0033D680 (0x33D680, 0x3C0, tu_0033BE60) - PARKED, batch 180; batch 181 98.7% (3 bad, 239 / 239).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_0033BE60.c --variants nonmatching/tu_0033BE60/func_0033D680.c
 * Diff class: one register pair in the "own a square of the three" loop - the original has
 * the address of SG_GAME->pl[j].f11[k] in a0 and the load of sq[i] in a1, here the other way
 * round (3 lines). Tried: both operand orders, a nested if, (int) casts on either side,
 * *(sq + i), f11[(u32)k], (&SG_GAME->pl[j])->f11[k], sq[(u32)i] (80%).
 * Batch 181 (74.5% -> 98.7%): the route loop indexes T33_GAME->f30EA[(u32)k] (with the int
 * counter k: the original indexes afresh, no pointer IV - batch 180's miss), the declaration
 * order bi, best, k, s, bj, and the third / fourth parts keep their best distance in their
 * own local bd declared last (the original numbers it after the hoisted f24 pointer).
 * Batch 180 tried: the route test in the loop condition, while / do-while forms, a u8
 * local, a dead `if (0)`, D_005BE140[0x30EA + k], declaration orders; the pragma sweep
 * (57 settings). Parts 3 / 4 follow func_0033E150 (matched). */
//@ func_0033D680 0x33D680
//== best
int func_0033D680(int j) {
    int sq[0x50];
    int bi;
    int best;
    int k;
    int s;
    int bj;
    int c;
    int i;
    int n;
    int bd;

    n = func_00289F90(sq);
    best = 0;
    for (i = 0; i < n; i++) {
        func_00288B80();
        c = func_00288B30(j, sq[i]);
        if (c != 0) {
            s = 0;
            for (k = 0; k < c; k++) {
                if (T33_GAME->f30EA[(u32)k] == 0x50) {
                    break;
                }
                s += func_00288C90(T33_GAME->f30EA[(u32)k]);
            }
            if (best < s) {
                best = s;
                bi = i;
            }
        }
    }
    if (best > 0) {
        return sq[bi];
    }
    for (i = 0; i < n; i++) {
        for (k = 0; k < 3; k++) {
            if (!t33_used(j, k) && sq[i] == SG_GAME->pl[j].f11[k]) {
                return sq[i];
            }
        }
    }
    func_0033BFB0();
    bd = 0x50;
    for (k = 0; k < 3; k++) {
        if (!t33_used(j, k)) {
            func_0033C1F0(SG_GAME->pl[j].f11[k]);
            for (i = 0; i < n; i++) {
                if (D_005F2B30.n[sq[i]].dist < bd) {
                    bd = D_005F2B30.n[sq[i]].dist;
                    bj = i;
                }
            }
        }
    }
    if (bd < 0x50) {
        return sq[bj];
    }
    func_0033C1F0(t33_home(j));
    bd = 0x50;
    for (i = 0; i < n; i++) {
        if (D_005F2B30.n[sq[i]].dist < bd) {
            bd = D_005F2B30.n[sq[i]].dist;
            bj = i;
        }
    }
    return sq[bj];
}
