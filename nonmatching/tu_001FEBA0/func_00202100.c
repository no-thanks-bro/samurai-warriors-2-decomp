/* func_00202100 (0x202100, 0x340) -- PARKED, batch 204: best 89.4% (31 bad of 208, comp 208;
   version dp_10) / 88.9% (30 bad, comp 207; version dc_skb), 10 runs (gen_variants templates:
   the load order of the head, the font-size stores against the text address, the buffer
   expression, declaration order) + the pragma sweep (57 settings, nothing better).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001FEBA0.c --variants nonmatching/tu_001FEBA0/func_00202100.c --short
   The caption of the current map entry (sc_ctrl.c's D_004C7970.f1724 < 16): its text
   D_004C7970.e[k].f70 is laid out with func_001471D0 and drawn right-aligned at x 0x1F0 by
   func_00146630 (font size 14, colour words 6), then the two caption sprites of the frame's
   buffer (f9C50[0..1]) are placed left of it (y 0xB8 / 0x12C, two-player / one-player).
   Not shown (func_00202090 clears the sprites) when k >= 16 or, in two-player mode, while one
   of the bytes D_004E5973 / D_004E5A9B / D_004E5BC3 is set.
   Exact: everything from the second test on (the sprite words, both func_00146630 calls,
   the font words) apart from register names in the text address block.
   Left (registers of the head): the original keeps &D_004C7970 in a2 as a real base (`lw a1,
   0x1724(a2)` and later `addu v0, a2, k*0x170`), the scratchpad index in a0 and k in a1, and
   forms &D_005833E0 only after the k load (so the `lw s1` cannot fill the bnez delay slot);
   ours: a const pointer local gives the base register but in v0 (numbered last), a plain
   pointer local is propagated into `%lo(D_004C7970 + 0x1724)`; the declaration order and
   the buffer expression (D_005833E0[s], D_00583100.buf[s], h->buf[s]) change nothing.
   Next idea: d as a value MWCC cannot propagate (a two-definition local, or the block passed
   in from an inline taking `T1FEEnts *`), so that it is numbered first.
   Batch 294 Part C (the index-first `addu` form, 1 run of 15): no gain - msg as
   `(u8 *)(off + (s32)d) + 0x70` (s32 off), `((T1FEEnt *)(off + (s32)d))->f70`,
   `(s32)d + k * 0x170 + 0x70`, `k * 0x170 + (s32)d + 0x70`, crossed with b as
   `*(T1FEBuf **)((s32)D_005833E0 + SPR * 4)` / index-first: all the same code (89.4%). The
   swapped sums follow from d being propagated into `%lo(D_004C7970 + ..)` (the lead above
   stands).
*/
//@ func_00202100 0x202100
//== best
void func_00202100(void) {
    T1FEEnts *d = &D_004C7970;
    u32 k;
    T1FEBuf *b;
    u8 *msg;
    int w;
    int x;
    int y;
    T1FEQuad *q;
    b = D_005833E0[SPR(int, 0x150)];
    k = d->f1724;
    if (k >= 16) {
        func_00202090();
        return;
    }
    if (D_004E2F70[0] & 2) {
        if (D_004E5973[0] || D_004E5A9B[0] || D_004E5BC3[0]) {
            func_00202090();
            return;
        }
    }
    D_0047C0C0[0] = 14.0f;
    D_0047C0C4[0] = 14.0f;
    msg = d->e[k].f70;
    w = func_001471D0(msg, NULL, NULL);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    if (D_004E2F70[0] & 2) {
        x = 0x1F0 - w;
        func_00146630(msg, x, 0xB8, 1, NULL);
        y = 0xD2;
    } else {
        x = 0x1F0 - w;
        func_00146630(msg, x, 0x12C, 1, NULL);
        y = 0x158;
    }
    D_0047C0A4[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0B0[0] = 5;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    q = &b->f9C50[0];
    q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(x), T1FE_Y(y), 0xFFFE);
    q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(0x200), T1FE_Y(y + 0x20), 0xFFFE);
    q->uv0 = SCE_GS_SET_UV(0x488, 0x4C8);
    q->uv1 = SCE_GS_SET_UV(0x4F8, 0x688);
    q = &b->f9C50[1];
    q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(0x1A8 - w), T1FE_Y(y), 0xFFFE);
    q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(x), T1FE_Y(y + 0x20), 0xFFFE);
    q->uv0 = SCE_GS_SET_UV(0x8, 0x4C8);
    q->uv1 = SCE_GS_SET_UV(0x488, 0x688);
}
//== dc_skb
void func_00202100(void) {
    T1FEEnts *const d = &D_004C7970;
    int s;
    u32 k;
    T1FEBuf *b;
    u8 *msg;
    int w;
    int x;
    int y;
    T1FEQuad *q;
    s = SPR(int, 0x150);
    k = d->f1724;
    b = D_005833E0[s];
    if (k >= 16) {
        func_00202090();
        return;
    }
    if (D_004E2F70[0] & 2) {
        if (D_004E5973[0] || D_004E5A9B[0] || D_004E5BC3[0]) {
            func_00202090();
            return;
        }
    }
    msg = d->e[k].f70;
    D_0047C0C0[0] = 14.0f;
    D_0047C0C4[0] = 14.0f;
    w = func_001471D0(msg, NULL, NULL);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    if (D_004E2F70[0] & 2) {
        x = 0x1F0 - w;
        func_00146630(msg, x, 0xB8, 1, NULL);
        y = 0xD2;
    } else {
        x = 0x1F0 - w;
        func_00146630(msg, x, 0x12C, 1, NULL);
        y = 0x158;
    }
    D_0047C0A4[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0B0[0] = 5;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    q = &b->f9C50[0];
    q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(x), T1FE_Y(y), 0xFFFE);
    q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(0x200), T1FE_Y(y + 0x20), 0xFFFE);
    q->uv0 = SCE_GS_SET_UV(0x488, 0x4C8);
    q->uv1 = SCE_GS_SET_UV(0x4F8, 0x688);
    q = &b->f9C50[1];
    q->xyz0 = SCE_GS_SET_XYZ(T1FE_X(0x1A8 - w), T1FE_Y(y), 0xFFFE);
    q->xyz1 = SCE_GS_SET_XYZ(T1FE_X(x), T1FE_Y(y + 0x20), 0xFFFE);
    q->uv0 = SCE_GS_SET_UV(0x8, 0x4C8);
    q->uv1 = SCE_GS_SET_UV(0x488, 0x688);
}
