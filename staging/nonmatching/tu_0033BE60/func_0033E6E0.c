/* func_0033E6E0 (0x33E6E0, 0x420, tu_0033BE60) - PARKED, batch 180. 98.1% (5 bad, 263 / 260).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_0033BE60.c --variants staging/nonmatching/tu_0033BE60/func_0033E6E0.c
 * Diff class: the k >= 4 branch. The original keeps `sltu at; beqz` to the function's
 * shared `return 0` and `b; li 1`; MWCC here if-converts `if (rand < p) return 1; return 0;`
 * to `sltu v0` (3 insns fewer). Tried: `>= p) return 0`, a result variable, gotos to shared
 * tails (97.7%), #pragma opt_rebuildconditionals off (98.1%, no change). What made it
 * 98.1%: the threshold in p before the rand (else MWCC loads the seed first), the chara
 * level through ((GameChara *)&D_004DEAB0)[kind] (a direct member folds 0x28 into %lo),
 * kind read before the table, `f32 x;` before `f32 d;`, and the clamp as a ternary. */
//@ func_0033E6E0 0x33E6E0
//== best
int func_0033E6E0(int j, int k) {
    int kind = T33_GAME->pl[j].kind;
    f32 tbl[5] = {6.0f, 5.5f, 5.0f, 4.5f, 4.0f};
    int a;
    int b;
    int kk;
    f32 x;
    f32 d;
    f32 y;
    f32 r;
    u32 p;

    if (k >= 4) {
        p = ((GameChara *)&D_004DEAB0)[kind].f28 + (5 - T33_HT->h[kind].lv) * 10;
        if (t33_rand() % 100 < p) {
            return 1;
        }
        return 0;
    }
    func_00288B80();
    a = func_00288B30(j, T33_GAME->pl[j].sq);
    func_00288B80();
    b = func_00288B30(k, T33_GAME->pl[j].sq);
    if (a <= 0) {
        a = 1;
    }
    if (b <= 0) {
        b = 1;
    }
    d = (f32)((b - 1) * 4) - (f32)((a - 1) * 4);
    kk = T33_GAME->pl[k].kind;
    x = (f32)(u32)((GameChara *)&D_004DEAB0)[kind].f28 * tbl[T33_HT->h[kind].lv];
    y = (f32)(u32)((GameChara *)&D_004DEAB0)[kk].f28 * tbl[T33_HT->h[kk].lv];
    if ((u32)T33_GAME->sq[T33_GAME->pl[j].sq].price < 400) {
        r = 8.0f * y / x;
    } else if ((u32)T33_GAME->sq[T33_GAME->pl[j].sq].price < 800) {
        r = 10.0f * y / x;
    } else if ((u32)T33_GAME->sq[T33_GAME->pl[j].sq].price < 1200) {
        r = 12.0f * y / x;
    } else {
        r = 14.0f * y / x;
    }
    p = 50.0f + d + r;
    p = (p < 90) ? p : 90;
    if (t33_rand() % 100 >= p) {
        return 1;
    }
    return 0;
}
