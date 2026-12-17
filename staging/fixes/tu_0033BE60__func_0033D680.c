/* Fix file, batch 232 (harness only; study: the first definitions and loop forms over the
   register-only parked functions). func_0033D680 (0x33D680, 0x3C0, tu_0033BE60) -- MATCH
   (was parked at 98.7%, batches 180 / 181 / 224).
   The board AI's choice of a square: the best route score of the squares sq[] (func_00289F90),
   else a square of the player's own three, else the nearest one to an unused own square or
   to home.
   What closed it (docs/notes/batch232.md): the own-square test of the second part with
   sq[i] in a local defined first and the f11[k] byte read through a volatile pointer as the
   compare's other operand - `if (!t33_used(j, k)) { int v = sq[i]; if (v == *(volatile u8
   *)&SG_GAME->pl[j].f11[k]) ...`: the original issues the f11 address first but keeps it in
   the LOWER register (a0) and sq[i] in a1 (the brief's section 5 pin: the value the
   original keeps higher defined first, the other chain pinned). Plain operand orders,
   nested ifs, the loop inits (for-init or statement, both loops) and a `v - f11` form stay
   at 98.7% / 97.5%; the volatile form matched with every loop-init form (4 of 4).
   Checked (batch 232) against a scratch copy of src/tu_0033BE60.c and include/ (as on
   2026-12-17), and again against the live src/ and include/:
     tools/dk.sh python3 tools/mwcc_try.py src/tu_0033BE60.c --variants staging/fixes/tu_0033BE60__func_0033D680.c
     -> fix  MATCH  0 bad  comp 239  100.0%
   Apply: `tools/apply_variant.py src/tu_0033BE60.c staging/fixes/tu_0033BE60__func_0033D680.c
   fix`, delete nonmatching/tu_0033BE60/func_0033D680.c and this file, update the unit's
   "Parked:" comment, `mwcc_try.py --data`, ninja. */
//@ func_0033D680 0x33D680
//== fix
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
            if (!t33_used(j, k)) {
                int v = sq[i];
                if (v == *(volatile u8 *)&SG_GAME->pl[j].f11[k]) {
                    return sq[i];
                }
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
