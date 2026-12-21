/* func_001ADFD0 (tu_001AD1A0, 0x760, FPU): PARKED by batch 214 after 6 runs (+ one
   pragma_variants run, core set: nothing). A --variants file against staging/tu_001AD1A0.c
   (later src/tu_001AD1A0.c); its sibling func_001AD7E0 matched with the same body shape
   (docs/notes/batch214.md).

   Best: "best" (= S2) 90.4%, frame 0xF0 and every spill slot right. What is wrong:
   - bar A's length (int)((f32)w * va) is computed by the original BEFORE the p[33] call and
     kept in s7, then `addu s7, s7, s4` (= l + x) after p[36]; ours sinks it after the call
     (l folded into its use, also when l has a second definition for bar C);
   - so the float parameters colour differently (original va f23 .. s f20; ours s f23);
   - the original recomputes GX(l + x) for p[46] (sll s7 twice) where ours CSEs it.
   "s1" (`l = (f32)w * va;` before the call, `l += x;`) has the length before the call and the
   float colours right (82.2%), but MWCC then keeps GX(x) in s7 and spills l, l + x and GX(l)
   (frame 0x110). Leads: a form that keeps the length before the call without the GX(l) CSE;
   the original's packet 4 (m + l, `addu v1, v1, s7`) and packet 5 (n + x, `addu a0, a0, s4`)
   both want the length as a variable first (as func_001AD7E0's `l + x`). Not a lead: s1 with
   `l = (f32)w * va; l += x;` and bar C as `l = (f32)w * vc;` used as GX(l) - WITHOUT + x, wrong
   code - scores 93.4%, so bar C's add is where the colours turn. Make it static
   again when it matches (its only caller func_001AE730 matches with either linkage).
   Batch 291 Part B (1 run): `1.1666666f * (f32)fh` / `1.1666666f * (f32)fb` in the six Y corners
   (the func_0018B1B0 / func_00181470 cast form) - 90.4%, no change (same bad count). */
//@ func_001ADFD0 0x1adfd0
//== best
void func_001ADFD0(u64 *p, int x, int y, int z, u8 *ca, u8 *cb, u8 *cc, int w, int pri, u8 ab,
                   u8 ac, f32 va, f32 vb, f32 vc, f32 s)
{
    int l;
    int m;
    int ty = T1AD_Y(y);
    f32 fh;
    f32 fb;

    p[3] = func_00107040(D_004E3070[0], 0x3F23);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, ca[3], 0x3F800000);
    p[5] = T1AD_UV(168, 176);
    p[7] = T1AD_UV(176, 192);
    p[6] = SCE_GS_SET_XYZ(T1AD_GX(x - 7), T1AD_GY(ty), 0xFFFE - z);
    fh = 16.0f * s;
    p[8] = SCE_GS_SET_XYZ(T1AD_GX(x + 1), T1AD_GY((int)(1.1666666f * fh) + ty), 0xFFFE - z);

    p[13] = func_00107040(D_004E3070[0], 0x3F23);
    p[14] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, ca[3], 0x3F800000);
    p[15] = T1AD_UV(176, 176);
    p[17] = T1AD_UV(183, 192);
    p[16] = SCE_GS_SET_XYZ(T1AD_GX(x + 1), T1AD_GY(ty), 0xFFFE - z);
    p[18] = SCE_GS_SET_XYZ(T1AD_GX(w + (x + 1)), T1AD_GY((int)(1.1666666f * fh) + ty), 0xFFFE - z);

    p[23] = func_00107040(D_004E3070[0], 0x3F23);
    p[24] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, ca[3], 0x3F800000);
    p[25] = T1AD_UV(184, 176);
    p[27] = T1AD_UV(192, 192);
    p[26] = SCE_GS_SET_XYZ(T1AD_GX(w + (x + 1)), T1AD_GY(ty), 0xFFFE - z);
    fh = 16.0f * s;
    p[28] = SCE_GS_SET_XYZ(T1AD_GX(x + 9 + w), T1AD_GY((int)(1.1666666f * fh) + ty), 0xFFFE - z);

    l = (f32)w * va;
    p[33] = func_00107040(D_004E3070[0], 0x3EF7);
    p[34] = SCE_GS_SET_RGBAQ(ca[0], ca[1], ca[2], ca[3], 0x3F800000);
    p[35] = T1AD_UV(120, 148);
    p[37] = T1AD_UV(127, 156);
    p[36] = SCE_GS_SET_XYZ(T1AD_GX(x), T1AD_GY(ty), 0xFFFE - z);
    fb = 8.0f * s;

    p[38] = SCE_GS_SET_XYZ(T1AD_GX(l + x), T1AD_GY((int)(1.1666666f * fb) + ty), 0xFFFE - z);

    p[43] = func_00107040(D_004E3070[0], 0x3EF7);
    p[44] = SCE_GS_SET_RGBAQ(cb[0], cb[1], cb[2], ab, 0x3F800000);
    p[45] = T1AD_UV(120, 148);
    p[47] = T1AD_UV(127, 156);
    p[46] = SCE_GS_SET_XYZ(T1AD_GX(l + x), T1AD_GY(ty), 0xFFFE - z);
    fb = 8.0f * s;
    m = (f32)w * vb;
    p[48] = SCE_GS_SET_XYZ(T1AD_GX(m + (l + x)), T1AD_GY((int)(1.1666666f * fb) + ty), 0xFFFE - z);

    p[53] = func_00107040(D_004E3070[0], 0x3EF7);
    p[54] = SCE_GS_SET_RGBAQ(cc[0], cc[1], cc[2], ac, 0x3F800000);
    p[55] = T1AD_UV(120, 148);
    p[57] = T1AD_UV(127, 156);
    p[56] = SCE_GS_SET_XYZ(T1AD_GX(x), T1AD_GY(ty), 0xFFFE - z);

    l = (f32)w * vc;
    p[58] = SCE_GS_SET_XYZ(T1AD_GX(l + x), T1AD_GY((int)(1.1666666f * fb) + ty), 0xFFFE - z);
}
//== s1
void func_001ADFD0(u64 *p, int x, int y, int z, u8 *ca, u8 *cb, u8 *cc, int w, int pri, u8 ab,
                   u8 ac, f32 va, f32 vb, f32 vc, f32 s)
{
    int ty = T1AD_Y(y);
    f32 fh;
    f32 fb;
    int l;
    int m;

    p[3] = func_00107040(D_004E3070[0], 0x3F23);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, ca[3], 0x3F800000);
    p[5] = T1AD_UV(168, 176);
    p[7] = T1AD_UV(176, 192);
    p[6] = SCE_GS_SET_XYZ(T1AD_GX(x - 7), T1AD_GY(ty), 0xFFFE - z);
    fh = 16.0f * s;
    p[8] = SCE_GS_SET_XYZ(T1AD_GX(x + 1), T1AD_GY((int)(1.1666666f * fh) + ty), 0xFFFE - z);

    p[13] = func_00107040(D_004E3070[0], 0x3F23);
    p[14] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, ca[3], 0x3F800000);
    p[15] = T1AD_UV(176, 176);
    p[17] = T1AD_UV(183, 192);
    p[16] = SCE_GS_SET_XYZ(T1AD_GX(x + 1), T1AD_GY(ty), 0xFFFE - z);
    p[18] = SCE_GS_SET_XYZ(T1AD_GX(w + (x + 1)), T1AD_GY((int)(1.1666666f * fh) + ty), 0xFFFE - z);

    p[23] = func_00107040(D_004E3070[0], 0x3F23);
    p[24] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, ca[3], 0x3F800000);
    p[25] = T1AD_UV(184, 176);
    p[27] = T1AD_UV(192, 192);
    p[26] = SCE_GS_SET_XYZ(T1AD_GX(w + (x + 1)), T1AD_GY(ty), 0xFFFE - z);
    fh = 16.0f * s;
    p[28] = SCE_GS_SET_XYZ(T1AD_GX(x + 9 + w), T1AD_GY((int)(1.1666666f * fh) + ty), 0xFFFE - z);

    l = (f32)w * va;
    p[33] = func_00107040(D_004E3070[0], 0x3EF7);
    p[34] = SCE_GS_SET_RGBAQ(ca[0], ca[1], ca[2], ca[3], 0x3F800000);
    p[35] = T1AD_UV(120, 148);
    p[37] = T1AD_UV(127, 156);
    p[36] = SCE_GS_SET_XYZ(T1AD_GX(x), T1AD_GY(ty), 0xFFFE - z);
    fb = 8.0f * s;
    l += x;
    p[38] = SCE_GS_SET_XYZ(T1AD_GX(l), T1AD_GY((int)(1.1666666f * fb) + ty), 0xFFFE - z);

    p[43] = func_00107040(D_004E3070[0], 0x3EF7);
    p[44] = SCE_GS_SET_RGBAQ(cb[0], cb[1], cb[2], ab, 0x3F800000);
    p[45] = T1AD_UV(120, 148);
    p[47] = T1AD_UV(127, 156);
    p[46] = SCE_GS_SET_XYZ(T1AD_GX(l), T1AD_GY(ty), 0xFFFE - z);
    fb = 8.0f * s;
    m = (f32)w * vb;
    p[48] = SCE_GS_SET_XYZ(T1AD_GX(m + l), T1AD_GY((int)(1.1666666f * fb) + ty), 0xFFFE - z);

    p[53] = func_00107040(D_004E3070[0], 0x3EF7);
    p[54] = SCE_GS_SET_RGBAQ(cc[0], cc[1], cc[2], ac, 0x3F800000);
    p[55] = T1AD_UV(120, 148);
    p[57] = T1AD_UV(127, 156);
    p[56] = SCE_GS_SET_XYZ(T1AD_GX(x), T1AD_GY(ty), 0xFFFE - z);

    m = (f32)w * vc;
    p[58] = SCE_GS_SET_XYZ(T1AD_GX(m + x), T1AD_GY((int)(1.1666666f * fb) + ty), 0xFFFE - z);
}
