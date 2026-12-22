/* func_0029A6F0 (PartsSugo6, 0x140, 78 instructions): MATCH (study 322 Part I; parked at 39.7% before).
 * What it is: Writes the pad set-up work copy back into player j's record: the two flags and the eight buttons.
 *   tools/dk.sh python3 tools/check_fixes.py staging/fixes/PartsSugo6__func_0029A6F0.c
 * The flags in the form of the twin func_001EA8C0 (StateConfig): enum locals, `? 1 : 0` through the record each
 * time. Each button's value and offset go through two locals set again for every button: MWCC then keeps the
 * order value, offset, address (as one expression, or in locals of their own, it computes the record's key
 * address before the first offset: 51.3%). No pragma. */
//@ func_0029A6F0 0x29A6F0
//== fix
void func_0029A6F0(int j) {
    PsPadW *w = &D_005C1290.s.padw;
    PsBool a = w->f20 == 0;
    PsBool b = w->f21 == 0;
    u8 *k;
    int v;
    int o;

    SG_GAME->pl[j].f24.b2 = a ? 1 : 0;
    SG_GAME->pl[j].f24.b3 = b ? 1 : 0;
    k = (u8 *)&SG_KEY(j);
    v = w->key[0];
    o = D_003690F0[0] + 5;
    *(u8 *)(o + (u32)k) = v;
    v = w->key[1];
    o = D_003690F0[1] + 5;
    *(u8 *)(o + (u32)k) = v;
    v = w->key[2];
    o = D_003690F0[2] + 5;
    *(u8 *)(o + (u32)k) = v;
    v = w->key[3];
    o = D_003690F0[3] + 5;
    *(u8 *)(o + (u32)k) = v;
    v = w->key[4];
    o = D_003690F0[4] + 5;
    *(u8 *)(o + (u32)k) = v;
    v = w->key[5];
    o = D_003690F0[5] + 5;
    *(u8 *)(o + (u32)k) = v;
    v = w->key[6];
    o = D_003690F0[6] + 5;
    *(u8 *)(o + (u32)k) = v;
    v = w->key[7];
    o = D_003690F0[7] + 5;
    *(u8 *)(o + (u32)k) = v;
}
