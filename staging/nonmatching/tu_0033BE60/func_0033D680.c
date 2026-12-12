/* func_0033D680 (0x33D680, 0x3C0, tu_0033BE60) - PARKED, batch 180. 74.5% (72 bad, 239 / 239).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_0033BE60.c --variants staging/nonmatching/tu_0033BE60/func_0033D680.c
 * Diff class: the loop over the route T33_GAME->f30EA[k] (filled by func_00288B30). The
 * original indexes D_005BE140 + k afresh each pass (lui / addiu inside the loop); here MWCC
 * strength-reduces it to a pointer in s2, which costs an s-register: j is spilled to the
 * stack (0xAC) where the original spills the first loop's best index instead, and the
 * registers of the first loop shift. opt_strength_reduction off fixes that loop but breaks
 * the sq[i] pointers of the other loops (the original reduces those). Tried: the route test
 * in the loop condition (k < c && ... != 0x50), while / do-while forms, a u8 local, a dead
 * `if (0)`, D_005BE140[0x30EA + k], declaration orders (all 71.0% - 74.5%); the pragma
 * sweep (57 settings) changed nothing. Parts 3 / 4 follow func_0033E150 (matched). */
//@ func_0033D680 0x33D680
//== best
int func_0033D680(int j) {
    int sq[0x50];
    int bj;
    int bi;
    int best;
    int k;
    int s;
    int c;
    int i;
    int n;

    n = func_00289F90(sq);
    best = 0;
    for (i = 0; i < n; i++) {
        func_00288B80();
        c = func_00288B30(j, sq[i]);
        if (c != 0) {
            s = 0;
            for (k = 0; k < c; k++) {
                if (T33_GAME->f30EA[k] == 0x50) {
                    break;
                }
                s += func_00288C90(T33_GAME->f30EA[k]);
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
    best = 0x50;
    for (k = 0; k < 3; k++) {
        if (!t33_used(j, k)) {
            func_0033C1F0(SG_GAME->pl[j].f11[k]);
            for (i = 0; i < n; i++) {
                if (D_005F2B30.n[sq[i]].dist < best) {
                    best = D_005F2B30.n[sq[i]].dist;
                    bj = i;
                }
            }
        }
    }
    if (best < 0x50) {
        return sq[bj];
    }
    func_0033C1F0(t33_home(j));
    best = 0x50;
    for (i = 0; i < n; i++) {
        if (D_005F2B30.n[sq[i]].dist < best) {
            best = D_005F2B30.n[sq[i]].dist;
            bj = i;
        }
    }
    return sq[bj];
}
