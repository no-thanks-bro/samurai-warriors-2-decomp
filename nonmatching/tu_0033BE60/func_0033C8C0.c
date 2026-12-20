/* func_0033C8C0 (0x33C8C0, 0x320, tu_0033BE60) - PARKED, batch 180. 98.5% (5 bad, 198 / 198).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_0033BE60.c --variants nonmatching/tu_0033BE60/func_0033C8C0.c
 * Diff class: the same owner-byte address scheduling as func_0033C5A0 (v * 3 into v1 and
 * the lui after it in the original). See func_0033C5A0.c for what was tried; the pragma
 * sweep (57 settings) changed nothing here either.
 * no declaration-order sweep (regwhatif: graph differs, batch 292) - two need one colour (as its
 * sibling func_0033C5A0). */
/* the inline the version needs (not in the unit while both users are parked) */
/* The last test of func_0033C5A0 / func_0033C8C0: keep v unless the cost x is below diff
 * (an inline: the result goes through v1 and a `bnez; nop; b` pair). */
static inline int t33_pick(int x, int diff, int v, int t) {
    if (x >= diff) {
        return v;
    }
    return t;
}

//@ func_0033C8C0 0x33C8C0
//== best
int func_0033C8C0(int j, int from, int sq, int d) {
    int t = D_005F2B30.pl[j].sq;
    int u = D_005F2B30.pl[j].f3;
    int dist = D_005F2B30.pl[j].dist;
    int price = D_005F2B30.pl[j].price;
    int v;
    int diff;
    int o;
    int ok;

    D_005F2B30.pen[1].a = u;
    D_005F2B30.pen[1].b = D_005F2B30.n[u].prev;
    D_005F2B30.pen[1].c = D_005F2B30.n[D_005F2B30.n[u].prev].prev;
    D_005F2B30.pen[1].d = 0x50;
    func_0033C1F0(from);
    v = func_0033C2D0(sq, d);
    if (t == v || u == v) {
        return t;
    }
    diff = D_005F2B30.n[sq].dist - dist;
    if (diff >= 0x19) {
        return t;
    }
    o = T33_GAME->sq[v].owner;
    ok = 0;
    if (j == o) {
        ok = 1;
    } else {
        switch (t33_cell(v)->kind) {
        case 1:
        case 2:
            if (o == 4) {
                ok = 1;
            }
            break;
        case 3:
        case 4:
            ok = 1;
            break;
        }
    }
    if (ok) {
        return t33_pick((int)(10.0f * ((f32)price / (f32)T33_GAME->pl[j].money)) + 4, diff, v, t);
    }
    return t33_pick((int)(20.0f * (1.0f - (f32)(u32)T33_GAME->sq[v].price / (f32)price)), diff, v, t);
}
