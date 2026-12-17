/* func_00210E40 - NON-MATCHING (batch 248): best 34.7% (125 bad of 147) against
 * staging/tu_00210B60.c with func_00210CD0 static (36.7% with `#pragma
 * opt_rebuildconditionals off`). The staging file keeps func_00210CD0 global while this caller
 * is asm (a static function without a C caller is not emitted); against it as it is the
 * score is 10.2% (the original keeps a0 / a2 across the call: proof the callee is static).
 * The trail set-up (effect.c calls it): clears the six slots, writes the fixed words of
 * their 62 vertices (t = 0 / 1 by the vertex's parity, q = 1, w = 1) and the VIF header of
 * both packet halves, the packet words of .data 0x3691C0.. from 0x368BE8.., zeroes the 143
 * per-character counts (D_00584450[1] = 0xFF unless D_004E2F70 & 2) and fills the four
 * Catmull-Rom weights with func_00210CD0(0.2 * (i + 1)).
 * Diff class: first run only; the vertex loop is the main miss (the original keeps the two
 * halves' bases in t1 = slot + 0x40 / a3 = slot + 0xC00 with one byte offset t2 += 0x30, and
 * the parity value goes through `dsll32 / dsra32`: an s32 view of a 1.0f / 0 word - try a
 * u32 / int field written with `(j & 1) ? 0x3F800000 : 0`); the count clear is unrolled by 8
 * in the original as in ours; D_00584451 is a symbol of its own in the original's reloc.
 * Tried (1 run + the core pragma sweep).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00210B60.c --variants staging/nonmatching/tu_00210B60/func_00210E40.c --short
 */
//@ func_00210E40 0x210e40
//== best
void func_00210E40(void) {
    T211Trail *t;
    u32 i;
    u32 j;
    for (i = 0, t = D_005844E0; i < 6; i++, t++) {
        func_00118BC0(t, sizeof(T211Trail));
        t->f8 = i;
        for (j = 0; j < 62; j++) {
            f32 v = (j & 1) ? 1.0f : 0.0f;
            t->h[0].v[j].t = v;
            t->h[0].v[j].q = 1.0f;
            t->h[0].v[j].padC = 0;
            t->h[0].v[j].w = 1.0f;
            t->h[1].v[j].t = v;
            t->h[1].v[j].q = 1.0f;
            t->h[1].v[j].padC = 0;
            t->h[1].v[j].w = 1.0f;
        }
        t->h[0].vif[0] = 0;
        t->h[0].vif[1] = 0;
        t->h[0].vif[2] = 0x11000000;
        t->h[0].vif[3] = 0x6C00000C;
        t->h[1].vif[0] = 0;
        t->h[1].vif[1] = 0;
        t->h[1].vif[2] = 0x11000000;
        t->h[1].vif[3] = 0x6C00000C;
        t->f1C = 0x8F;
    }
    D_0039C5F4 = 0;
    D_0039C0D8 = 6;
    D_003691C0 = D_00368BE8;
    D_00369200 = D_00368BE8;
    D_00369240 = D_00368BF0;
    D_003692C0 = D_00368BF8;
    D_00369300 = D_00368BF8;
    D_00369280 = D_00368C00;
    D_00369340 = D_00368BF0;
    for (i = 0; i < 143; i++) {
        D_00584450[i] = 0;
    }
    if (!(D_004E2F70[0] & 2)) {
        D_00584450[1] = 0xFF;
    }
    for (i = 0; i < 4; i++) {
        func_00210CD0(&D_00584410[i], 0.2f * (f32)(int)(i + 1));
    }
}
