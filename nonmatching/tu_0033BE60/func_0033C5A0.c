/* func_0033C5A0 (0x33C5A0, 0x320, tu_0033BE60) - PARKED, batch 180. 98.5% (5 bad, 197 / 197).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_0033BE60.c --variants nonmatching/tu_0033BE60/func_0033C5A0.c
 * Diff class: scheduling of the owner-byte address T33_GAME->sq[v].owner (v * 6). The
 * original computes v * 3 into v1 and loads %hi(D_005BE140) after it; here the sll goes
 * to a0 and the lui / addiu come first. Everything else is exact. What made it 98.5%: the
 * loads t, dist, price in this order (t / price / dist gives 91.9%), and the last test as
 * the inline t33_pick (the original takes the result through v1 with `bnez; nop; b`;
 * written in place MWCC gives `slt at; beqz` - 91.9%). Tried for the owner load (in the
 * twin func_0033C8C0): D_005BE140[0x2F0A + v * 6], a u8 * row pointer, a T33Sq * pointer
 * (also for the price), a cast of D_005BE140 + 0x2F08, o as u8, o / ok declared elsewhere
 * (94.0% - 98.5%). The pragma sweep (57 settings) changed nothing.
 * no declaration-order sweep (regwhatif: graph differs, batch 292) - two need one colour: r90 and
 * r93 both need v1, live together in ours. */
/* the inline the version needs (not in the unit while both users are parked) */
/* The last test of func_0033C5A0 / func_0033C8C0: keep v unless the cost x is below diff
 * (an inline: the result goes through v1 and a `bnez; nop; b` pair). */
static inline int t33_pick(int x, int diff, int v, int t) {
    if (x >= diff) {
        return v;
    }
    return t;
}

//@ func_0033C5A0 0x33C5A0
//== best
int func_0033C5A0(int j, int from, int sq, int d, int far) {
    int t;
    int price;
    int dist;
    int v;
    int diff;
    int o;
    int ok;

    t = D_005F2B30.pl[j].sq;
    dist = D_005F2B30.pl[j].dist;
    price = D_005F2B30.pl[j].price;
    D_005F2B30.pen[0].a = t;
    D_005F2B30.pen[0].b = D_005F2B30.n[t].prev;
    D_005F2B30.pen[0].c = D_005F2B30.n[D_005F2B30.n[t].prev].prev;
    D_005F2B30.pen[0].d = 0x50;
    func_0033C1F0(from);
    v = func_0033C2D0(sq, d);
    D_005F2B30.pl[j].f3 = v;
    if (far) {
        t = 0x50;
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
