/* The nine slices of the message box's frame (func_002EEA30), one packet of 10 words each.
 * func_002EE2A0 (0x2EE2A0, 0x790, tu_002ED2E0) - MATCH (batch 314 Part D; parked at 91.7% by batch 173).
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_002ED2E0__func_002EE2A0.c
 * Columns x / x + 0x10 / x + 0x10 + w / x + 0x18 + w, rows y / y + 8 / y + 8 + h / y + 0x10 + h.
 * The middle row's left slice starts at y - 4 + h, its other two at y + 8: the original's own
 * difference, kept.
 * What made it match: that start (p[46], p[56]); the parked version had y - 4 + h in all three. */
//@ func_002EE2A0 0x2EE2A0
//== fix
void func_002EE2A0(void *img, u64 *p, int x, int y, int z, int w, int h, int alpha) {
    func_001072C0(img);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[7] = SCE_GS_SET_UV(0x108, 0x88);
    p[6] = SCE_GS_SET_XYZ(T2ED_PX(x), T2ED_PY(T2ED_SY(y)), 0xFFFE - z);
    p[8] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10), T2ED_PY(T2ED_SY(y + 8)), 0xFFFE - z);
    p[14] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[15] = SCE_GS_SET_UV(0x108, 8);
    p[17] = SCE_GS_SET_UV(0x188, 0x88);
    p[16] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10), T2ED_PY(T2ED_SY(y)), 0xFFFE - z);
    p[18] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10 + w), T2ED_PY(T2ED_SY(y + 8)), 0xFFFE - z);
    p[24] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[25] = SCE_GS_SET_UV(0x188, 8);
    p[27] = SCE_GS_SET_UV(0x208, 0x88);
    p[26] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10 + w), T2ED_PY(T2ED_SY(y)), 0xFFFE - z);
    p[28] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x18 + w), T2ED_PY(T2ED_SY(y + 8)), 0xFFFE - z);
    p[34] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[35] = SCE_GS_SET_UV(8, 0x88);
    p[37] = SCE_GS_SET_UV(0x108, 0x148);
    p[36] = SCE_GS_SET_XYZ(T2ED_PX(x), T2ED_PY(T2ED_SY(y - 4 + h)), 0xFFFE - z);
    p[38] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10), T2ED_PY(T2ED_SY(y + 8 + h)), 0xFFFE - z);
    p[44] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[45] = SCE_GS_SET_UV(0x108, 0x88);
    p[47] = SCE_GS_SET_UV(0x188, 0x148);
    p[46] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10), T2ED_PY(T2ED_SY(y + 8)), 0xFFFE - z);
    p[48] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10 + w), T2ED_PY(T2ED_SY(y + 8 + h)), 0xFFFE - z);
    p[54] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[55] = SCE_GS_SET_UV(0x188, 0x88);
    p[57] = SCE_GS_SET_UV(0x208, 0x148);
    p[56] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10 + w), T2ED_PY(T2ED_SY(y + 8)), 0xFFFE - z);
    p[58] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x18 + w), T2ED_PY(T2ED_SY(y + 8 + h)), 0xFFFE - z);
    p[64] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[65] = SCE_GS_SET_UV(8, 0x148);
    p[67] = SCE_GS_SET_UV(0x108, 0x1C8);
    p[66] = SCE_GS_SET_XYZ(T2ED_PX(x), T2ED_PY(T2ED_SY(y + 8 + h)), 0xFFFE - z);
    p[68] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10), T2ED_PY(T2ED_SY(y + 0x10 + h)), 0xFFFE - z);
    p[74] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[75] = SCE_GS_SET_UV(0x108, 0x148);
    p[77] = SCE_GS_SET_UV(0x188, 0x1C8);
    p[76] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10), T2ED_PY(T2ED_SY(y + 8 + h)), 0xFFFE - z);
    p[78] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10 + w), T2ED_PY(T2ED_SY(y + 0x10 + h)), 0xFFFE - z);
    p[84] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000);
    p[85] = SCE_GS_SET_UV(0x188, 0x148);
    p[87] = SCE_GS_SET_UV(0x208, 0x1C8);
    p[86] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x10 + w), T2ED_PY(T2ED_SY(y + 8 + h)), 0xFFFE - z);
    p[88] = SCE_GS_SET_XYZ(T2ED_PX(x + 0x18 + w), T2ED_PY(T2ED_SY(y + 0x10 + h)), 0xFFFE - z);
}
