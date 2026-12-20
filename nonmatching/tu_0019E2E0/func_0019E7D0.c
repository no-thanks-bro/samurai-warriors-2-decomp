/* func_0019E7D0 - NON-MATCHING (batch 280): best 95.7% (23 bad, orig 507 / compiled 499 insns)
 * against src/tu_0019E2E0.c (a --variants file: the version below replaces the function's
 * placeholder there). The officer's twin of tu_0019D020.c's func_0019DA50: the officer's
 * sc_ubase record 0x1A4 + i copied to the player's slot 0x250 + p, its eight stats (the
 * officer stat functions of tu_001A1EB0 plus the character's item-kind-8 bonuses b1 / b2)
 * clamped into it while bit 31 of f28 is set, and with b into the battle entry's stats.
 * Exact: the frame, every call, the clamps, the divisions, the float stats; the declaration
 * order (s, b1, b2, r, i: i in s2, b2 in s3 as the original).
 * What is not: the original re-reads the item byte inside the branch with the whole address
 * recomputed (lui / addiu of D_004DEAB0 and chara * 0xEC again, `lbu 0xCD`); ours keeps the
 * byte of the test (94.5%) or, through the pointer below, reloads it from the test's address
 * (95.7%); the base register a0 / a1 and the `lui 0x8000` of `f28 |= 0x80000000` follow
 * from it. Tried: the GameState / GameChara cast views for the test or the value, the
 * index re-read with no local c, an inline reading the byte, the raw byte address, a
 * volatile read; the full pragma sweep (none better).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0019E2E0.c --variants nonmatching/tu_0019E2E0/func_0019E7D0.c --short
 * no declaration-order sweep (regwhatif: graph differs, batch 292) - split web: r105 one value in
 * ours, a0 / a1 in the original.
 */
//@ func_0019E7D0 0x19E7D0
//== best
void func_0019E7D0(int p, int b)
{
    T19ESt *s;
    T19ERec *r;
    s16 b1;
    s16 b2;
    int i;
    s16 v;
    {
        T19ESide k;
        if (p == 0) {
            k = T19E_P2;
        } else {
            k = T19E_P3;
        }
        s = T19E_ST(k);
    }
    i = T19E_GS->mine[p].f0;
    r = T19E_REC(p + 0x250);
    func_00118E30(r, T19E_REC(i + 0x1A4), 0x2C);
    r->f28 |= 0x80000000;
    b2 = 0;
    b1 = 0;
    {
        int c = T19E_GS->pl[p].chara;
        if (t19e_on(T19E_GS->chr[c].bon[8])) {
            u8 *q = &T19E_GS->chr[c].bon[8];
            b1 = (u8)(*q & ~0x80) * T19E_TBL->kind[8][7];
            b2 = (u8)(*q & ~0x80) * 5;
        }
    }
    v = func_001A5D60(i) + b1;
    if (r->f28 & 0x80000000) {
        r->st[0] = T19E_CLAMP(v, 0x1AE);
    }
    if (b) {
        s->hp = v;
    }
    v = func_001A5DD0(i) + b1;
    if (r->f28 & 0x80000000) {
        r->st[1] = T19E_CLAMP(v, 0x1AE);
    }
    if (b) {
        s->f06 = v;
    }
    v = func_001A5E40(i) + b2;
    v = v - (0x15E - v) / 8;
    if (r->f28 & 0x80000000) {
        r->st[2] = T19E_CLAMP(v, 0x15E);
    }
    if (b) {
        s->f0A = T19E_CLAMP(v, 1000);
    }
    v = func_001A5EB0(i) + b2;
    v = v - (300 - v) / 7;
    if (r->f28 & 0x80000000) {
        r->st[3] = T19E_CLAMP(v, 300);
    }
    if (b) {
        s->f0C = T19E_CLAMP(v, 1000);
    }
    v = func_001A5F20(i) + b2;
    v = v - (300 - v) / 7;
    if (r->f28 & 0x80000000) {
        r->st[4] = T19E_CLAMP(v, 300);
    }
    if (b) {
        s->f0E = T19E_CLAMP(v, 300);
    }
    v = func_001A5F90(i) + b2;
    v = v / 3 + 80;
    if (r->f28 & 0x80000000) {
        r->st[5] = T19E_CLAMP(v, 300);
    }
    if (b) {
        s->f10 = t19e_fmax(t19e_fmin(0.1f * v, 24.0f), 1.0f);
    }
    v = func_001A6000(i) + b2;
    v = v / 3 + 80;
    if (r->f28 & 0x80000000) {
        r->st[6] = T19E_CLAMP(v, 300);
    }
    if (b) {
        s->f14 = t19e_fmax(t19e_fmin(0.1f * v, 24.0f), 1.0f);
    }
    v = func_001A6070(i) + b2;
    v = v - (300 - v) / 7;
    if (r->f28 & 0x80000000) {
        r->st[7] = T19E_CLAMP(v, 300);
    }
    r->f28 &= ~0x80000000;
}
