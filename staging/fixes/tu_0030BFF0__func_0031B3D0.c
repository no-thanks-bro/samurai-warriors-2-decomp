/* The text of a level plate: item kind id's name sprite (72 x 16, texture 0x3F64) at x, y scaled
   by s, then the numeral of its level lv behind it (16 x 14); grey a, alpha b, f = centred.
   func_0031B3D0 (tu_0030BFF0, 0x31B3D0, 0x1DA0, FPU) -- MATCH, batch 320 Part D.
   Edits outside the function: none but the head below (three `extern const` .rodata tables, which
   stay asm data, and two macros). It stays global: func_00315430 (asm) calls it. The unit's
   prototype is right as it is.
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0030BFF0__func_0031B3D0.c */
extern const int D_00398710[][2];   /* .rodata the texel corners (u, v) of the kinds' names; the
                                       kinds from 10 on read it through D_003986C0, the ten
                                       digits in front of it */
extern const int D_00398800[][2];   /* .rodata the texel corners (u, v) of the level numerals */
extern const int D_003988A0[];      /* .rodata the names' widths in texels; const: func_0031B3D0
                                       loads it before the numeral's index only so */

/* a sprite of ww x hh scaled by s at xx, yy, its texels u, v .. + uw, vh; grey a, alpha b */
#define T31B_SPR(p, xx, yy, ww, hh, u, v, uw, vh)                                           \
    p[5] = SCE_GS_SET_UV((u) << 4 | 8, (v) << 4 | 8);                                       \
    p[7] = SCE_GS_SET_UV(((u) + (uw)) << 4 | 8, ((v) + (vh)) << 4 | 8);                     \
    p[6] = SCE_GS_SET_XYZ(T315_PX(xx), T315_PY(T315_SY(yy)), 0xFFFE - z);                   \
    p[8] = SCE_GS_SET_XYZ(T315_PX((int)((ww) * s) + (xx)),                                  \
                          T315_PY(T315_SY((int)((hh) * s) + (yy))), 0xFFFE - z);            \
    p[4] = SCE_GS_SET_RGBAQ((u8)a, (u8)a, (u8)a, (u8)b, 0x3F800000);                        \
    func_00105A20(p, k);

/* the name with its corner at uu, vv, then the level's numeral (texture 0x3F7B at the kind's
   highest level) */
#define T31B_TXT(uu, vv)                                                                    \
    {                                                                                       \
        int off = f ? (int)(s * (0x48 - D_003988A0[id]) / 2.0f) : 0;                        \
        int n;                                                                              \
        int x2;                                                                             \
        p = func_00105980(func_00107040(D_004E3078[0], 0x3F64), 0);                         \
        p[3] = func_00107040(D_004E3078[0], 0x3F64);                                        \
        v = vv;                                                                             \
        u = uu;                                                                             \
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, b & 0xFF, 0x3F800000);                    \
        T31B_SPR(p, x + off, y, 72.0f, 16.0f, u, v, 0x47, 0xF)                              \
        n = lv - 1;                                                                         \
        if ((u8)n >= T315_T1B98->r[id].b[6] - 1) {                                          \
            p = func_00105980(func_00107040(D_004E3078[0], 0x3F7B), 0);                     \
            p[3] = func_00107040(D_004E3078[0], 0x3F7B);                                    \
        } else {                                                                            \
            p = func_00105980(func_00107040(D_004E3078[0], 0x3F64), 0);                     \
            p[3] = func_00107040(D_004E3078[0], 0x3F64);                                    \
        }                                                                                   \
        p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, b & 0xFF, 0x3F800000);                    \
        x2 = x + off + (int)(s * D_003988A0[id]);                                           \
        v = D_00398800[(u8)n][1];                                                           \
        u = D_00398800[(u8)n][0];                                                           \
        T31B_SPR(p, x2, y + 1, 16.0f, 14.0f, u, v, 0xF, 0xF)                                \
    }

//@ func_0031B3D0 0x31B3D0
//== fix
void func_0031B3D0(int x, int y, int z, int a, int b, int k, int id, u8 lv, int f, f32 s)
{
    u64 *p;
    int u;
    int v;
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);
    p[3] = 0x43;
    func_00105310(p, k);
    if (id < 9) {
        T31B_TXT(D_00398710[id][0], D_00398710[id][1])
    } else if (id == 9) {
        T31B_TXT(0x90, 0x10C)
    } else if (id < 0x13) {
        T31B_TXT(D_003986C0[id][0], D_003986C0[id][1])
    } else if (id == 0x13) {
        T31B_TXT(0, 0x11C)
    } else if (id < 0x28) {
        T31B_TXT(D_003986C0[id][0], D_003986C0[id][1])
    }
}
