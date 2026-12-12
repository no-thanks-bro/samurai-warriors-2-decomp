/* func_0033DA40 (0x33DA40, 0x710, tu_0033BE60) - PARKED, batch 181. 88.5% (58 bad, 449 / 451).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_0033BE60.c --variants nonmatching/tu_0033BE60/func_0033DA40.c
 * What it does: the computer picks the square to buy (caller func_0032D360): 1 the affordable
 * square (price / 3 <= 30% of its money) whose route (func_00288B30) scores most
 * (func_00288C90); 2 over the k (0..2) with !t33_used(j, k), the cheapest square, if it costs
 * <= 60% of the money; 3 per such k: within 7 steps of SG_GAME->pl[j].f11[k] and affordable,
 * the cheapest; 4 within 7 steps of its home, the cheapest; 5 sort by price, then the nearest.
 * Diff class: (a) the selection sort's swap - the original loads sq[i] again after the inner
 * loop (lw t2, 0(a2)); here the load from the loop top is kept, which shifts the sort's
 * registers (n - 1 in a1 for a0, i in a3 for a1) - 2 instructions short; (b) branch offsets
 * that follow from it. Everything else matches.
 * Found: the route loop needs a u32 counter with (int) index (T33_GAME->f30EA[(int)r]: the
 * original indexes afresh, no pointer IV - the miss of the parked func_0033D680); the price
 * division is computed again at each use in the original - two uses take t33_p3i (int param)
 * and the cast form, a third needs (u32)(int)(u32)price; the first loop's best index is its
 * own local (bj, spilled to 0xBC); the limit reuses `best`; the money test is a compare written
 * inside the loop (hoisted, spilled with sq at 0xA0); `best <= money * 60 / 100` (slt at).
 * Tried for (a): swap through an inline with pointer params, through t33_swapi(sq, i, bi),
 * *(sq + i), the loop-top load through sq[bi] or an inline taking the array; the pragmas
 * opt_common_subs off / opt_propagation off (42% - 54%). 12 runs. */
int func_0028A060(int j, int *sq);
int func_00288C90(int sq);
static inline u32 t33_p3i(int x) {
    return (u32)x / 3;
}
#define T33_PR(k) (T33_GAME->sq[k].price)
#define T33_PC(k) t33_p3i(T33_PR(k))
#define T33_PA(k) ((u32)T33_PR(k) / 3)
//@ func_0033DA40 0x33DA40
//== best
int func_0033DA40(int j) {
    int sq[0x50];
    int n;
    int k;
    int bi;
    int i;
    int best;
    int m;
    int sum;
    int t;
    int bj;

    n = func_0028A060(j, sq);
    best = 0;
    for (i = 0; i < n; i++) {
        if (T33_PC(sq[i]) <= T33_GAME->pl[j].money * 30 / 100) {
            func_00288B80();
            k = func_00288B30(j, sq[i]);
            if (k != 0) {
                sum = 0;
                {
                    u32 r;
                    for (r = 0; (int)r < k; r++) {
                        if (T33_GAME->f30EA[(int)r] == 0x50) {
                            break;
                        }
                        sum += func_00288C90(T33_GAME->f30EA[(int)r]);
                    }
                }
                if (best < sum) {
                    best = sum;
                    bj = i;
                }
            }
        }
    }
    if (best > 0) {
        return sq[bj];
    }
    best = 99999;
    for (m = 0; m < 3; m++) {
        if (!t33_used(j, m)) {
            for (i = 0; i < n; i++) {
                if (T33_PC(sq[i]) < best) {
                    bi = i;
                    best = T33_PA(sq[i]);
                }
            }
        }
    }
    if (best < 99999 && best <= T33_GAME->pl[j].money * 60 / 100) {
        return sq[bi];
    }
    func_0033BFB0();
    best = 99999;
    for (k = 0; k < 3; k++) {
        if (!t33_used(j, k)) {
            func_0033C1F0(SG_GAME->pl[j].f11[k]);
            for (i = 0; i < n; i++) {
                if (((T33Ai *)&D_005F2B30)->n[sq[i]].dist < 7) {
                    if (T33_PC(sq[i]) <= T33_GAME->pl[j].money * 30 / 100) {
                        if ((int)((u32)(int)(u32)T33_PR(sq[i]) / 3) < best) {
                            bi = i;
                            best = T33_PA(sq[i]);
                        }
                    }
                }
            }
        }
    }
    if (best < 99999) {
        return sq[bi];
    }
    best = 99999;
    func_0033C1F0(t33_home(j));
    for (i = 0; i < n; i++) {
        if (((T33Ai *)&D_005F2B30)->n[sq[i]].dist < 7) {
            if (T33_PC(sq[i]) < best) {
                bi = i;
                best = T33_PA(sq[i]);
            }
        }
    }
    if (best < 99999) {
        return sq[bi];
    }
    for (i = 0; i < n - 1; i++) {
        bi = i;
        best = T33_PA(sq[i]);
        for (m = i; m < n; m++) {
            if (T33_PC(sq[m]) < best) {
                bi = m;
                best = T33_PA(sq[m]);
            }
        }
        t = sq[i];
        sq[i] = sq[bi];
        sq[bi] = t;
    }
    best = 99999;
    for (i = 0; i < n; i++) {
        k = ((T33Ai *)&D_005F2B30)->n[sq[i]].dist;
        if (k < best) {
            best = k;
            bi = i;
        }
    }
    return sq[bi];
}

