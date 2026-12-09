/* func_00254AB0 (0x254AB0, 0x160, tu_00250FD0) - PARKED, batch 166. 69.2% (34 bad, 87 / 91).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00250FD0.c --variants staging/nonmatching/tu_00250FD0/func_00254AB0.c
 * The original reads the loop bound s->cnt[SPR] once before the loop and computes the
 * address of the final `s->cnt[SPR] = s->n` again after it. Written the same way both
 * times (58.4%) MWCC keeps the address in a register across the loop; with SPR(u32, ..)
 * in the final store (this version) the bound is read in every pass. Tried: a local
 * bound (unrolled 8x, 26.4%), while, direct / cast views for the bound or the store.
 * The pragma sweep (tools/pragma_variants.py): see docs/notes/batch166.md. */
//@ func_00254AB0 0x254AB0
//== best
void func_00254AB0(void) {
    T250St *const s = &D_005833E8;
    T250Buf *b = D_005833E0[SPR(int, 0x150)];
    int e0 = D_00484350[0].f178;
    int e1 = D_00484350[1].f178;
    int j;
    D_0039C4C0 = &D_004C4130[0];
    s->n = 0;
    if (D_004E2F70[0] & 2) {
        func_00254A10(0);
        func_00254440(0, e1);
        D_0039C4C0 = &D_004C4130[1];
        func_00254A10(1);
        func_00254440(1, e0);
    } else {
        func_00254A10(2);
    }
    for (j = s->n; j < s->cnt[SPR(int, 0x150)]; j++) {
        b->bar[j].num[0].xyz0 = 0;
        b->bar[j].num[0].xyz1 = 0;
        b->bar[j].num[1].xyz0 = 0;
        b->bar[j].num[1].xyz1 = 0;
        b->bar[j].fill.xyz0 = 0;
        b->bar[j].fill.xyz1 = 0;
        b->bar[j].bar.v[0].xyz = 0;
        b->bar[j].bar.v[1].xyz = 0;
        b->bar[j].bar.v[2].xyz = 0;
        b->bar[j].bar.v[3].xyz = 0;
    }
    s->cnt[SPR(u32, 0x150)] = s->n;
}
