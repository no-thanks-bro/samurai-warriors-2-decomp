/* What it does: draws the caption of the current map entry (D_004C7970.f1724 < 16): its text
   right-aligned at x 0x1F0 (font size 14, colour words 6), then the two caption sprites of the
   frame's buffer left of it (y 0xB8 with two players, else 0x12C); func_00202090 clears the
   sprites when there is none or, with two players, while one of the bytes D_004E5973 /
   D_004E5A9B / D_004E5BC3 is set.
   MATCH (batch 332; was 89.4%). Needs func_00202090 static (its fix file, same commit: it never
   writes v0, so v0 stays live through this void function and every temp avoids it). The buffer
   local initialised first, then the entry block as a `const` pointer (keeps its address in a
   register), then k; msg read before the two font size stores; the last colour words stored in
   address order. No other edit outside the function. */
//@ func_00202100 0x202100
//== fix
void func_00202100(void) {
    T1FEBuf *b = D_005833E0[SPR(int, 0x150)];
    T1FEEnts *const d = &D_004C7970;
    u32 k = d->f1724;
    u8 *msg;
    int w;
    int x;
    int y;
    T1FEQuad *q;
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
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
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
