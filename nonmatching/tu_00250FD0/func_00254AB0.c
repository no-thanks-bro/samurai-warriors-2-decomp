/* func_00254AB0 (0x254AB0, 0x160, tu_00250FD0) - PARKED, batch 166 / 167. 97.7% (3 bad, 87 / 87).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00250FD0.c --variants nonmatching/tu_00250FD0/func_00254AB0.c
 * Batch 167: the bound in a local declared at the top (`int n;`, assigned right before the
 * loop: `n = s->cnt[SPR(int, 0x150)]; for (j = s->n; j < n; j++)`) is read once and the
 * loop stays rolled (batch 166's local bound unrolled 8x - it was declared / assigned in
 * another place); the final store `s->cnt[SPR(int, 0x150)] = s->n` then recomputes the
 * address as the original does: 69.2% -> 97.7%. Left: the address of D_005833E0[SPR] lands
 * in v0 (the index's register) here, in v1 (the base's) in the original
 * (`addu v1, v1, v0; lui v0, ..; lw s0, 0(v1)`). Tried: SPR(u32), a pointer expression,
 * the index in a local, D_00583100.buf[] direct / through a `hud` pointer, a two-definition
 * `T250Buf **pb` (93.1%, moves the base to a0). `(u32)j` as the index: 77.0%.
 * Batch 166 (old version below): SPR(u32) in the final store reads the bound in every pass.
 * no declaration-order sweep (regwhatif: graph differs, batch 292) - a lower colour free: r43 needs
 * v1, v0 comes first in ours.
 * Batch 294 Part C (the index-first `addu` form, 1 run of 28): no gain - b's sum as
 * `*(T250Buf **)(off + (s32)D_005833E0)` (s32 / u32 off), base-first `(int)D_005833E0 + SPR * 4`,
 * an accessor inline `&t[j]`: the same code as the plain index (97.7%); b assigned after the e
 * loads / after the D_0039C4C0 store / after `s->n = 0`: 85.1-90.8%. The miss is the schedule:
 * the original issues the D_004E2F70 `lui v0` between the addu and `lw s0`, so the sum lives
 * across it and takes v1. */
//@ func_00254AB0 0x254AB0
//== best
void func_00254AB0(void) {
    T250St *const s = &D_005833E8;
    T250Buf *b = D_005833E0[SPR(int, 0x150)];
    int e0 = D_00484350[0].f178;
    int e1 = D_00484350[1].f178;
    int j;
    int n;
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
    n = s->cnt[SPR(int, 0x150)];
        for (j = s->n; j < n; j++) {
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
    s->cnt[SPR(int, 0x150)] = s->n;
}
//== batch166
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
