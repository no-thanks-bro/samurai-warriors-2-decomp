/* The computer player's choice of the square to buy, or the nearest one when none qualifies.
 * func_0033DA40 (0x33DA40, 0x710, tu_0033BE60) - MATCH (batch 314 Part C; parked at 88.5% by batch 181).
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0033BE60__func_0033DA40.c
 * In order: 1 the affordable square (price / 3 <= 30% of its money) whose route (func_00288B30)
 * scores most (func_00288C90); 2 over the k (0..2) with !t33_used(j, k), the cheapest square, if it
 * costs <= 60% of the money; 3 per such k: within 7 steps of SG_GAME->pl[j].f11[k] and affordable,
 * the cheapest; 4 within 7 steps of its home, the cheapest; 5 sort by price, then the nearest.
 * What made it match: the sort's swap reads sq[i] through a volatile pointer (the original loads it
 * again after the inner loop), and the sort's inner counter is a local of its own, r. */
int func_0028A060(int j, int *sq);
int func_00288C90(int sq);
static inline u32 t33_p3i(int x) {
    return (u32)x / 3;
}
#define T33_PR(k) (T33_GAME->sq[k].price)
#define T33_PC(k) t33_p3i(T33_PR(k))
#define T33_PA(k) ((u32)T33_PR(k) / 3)
//@ func_0033DA40 0x33DA40
//== fix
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
    int r;

    n = func_0028A060(j, sq);
    best = 0;
    for (i = 0; i < n; i++) {
        if (T33_PC(sq[i]) <= T33_GAME->pl[j].money * 30 / 100) {
            func_00288B80();
            k = func_00288B30(j, sq[i]);
            if (k != 0) {
                sum = 0;
                {
                    u32 s;
                    for (s = 0; (int)s < k; s++) {
                        if (T33_GAME->f30EA[(int)s] == 0x50) {
                            break;
                        }
                        sum += func_00288C90(T33_GAME->f30EA[(int)s]);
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
        for (r = i; r < n; r++) {
            if (T33_PC(sq[r]) < best) {
                bi = r;
                best = T33_PA(sq[r]);
            }
        }
        t = *(volatile int *)&sq[i];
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

