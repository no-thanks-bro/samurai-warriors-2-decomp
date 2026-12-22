/* The three-part bar's six packets: the frame as func_001AD7E0's (alpha ca[3]), then the bars of va, vb and vc.
   func_001ADFD0 (tu_001AD1A0, 0x760): MATCH, study 328 Part G (was 90.4%). What did it: bar A's length is set before the
   texture call and x added to it in place later (`l += x;`), and bar B's left corner word comes from an inline with a
   `const` x: the same x word written plainly a second time is kept in a register over the call (frame 0x110), the original
   computes it again. No edit outside the function but the inline below. Its only caller is func_001AE730: a static
   candidate (the prototype above it goes then). */
/* the XYZ word of the point (x, y), y in GS lines; the const x keeps the word from being shared with an equal one */
static inline u64 t1ad_xyz(const int x, int y, int z) {
    return SCE_GS_SET_XYZ(T1AD_GX(x), T1AD_GY(y), 0xFFFE - z);
}
//@ func_001ADFD0 0x1adfd0
//== fix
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
    p[46] = t1ad_xyz(l, ty, z);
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
