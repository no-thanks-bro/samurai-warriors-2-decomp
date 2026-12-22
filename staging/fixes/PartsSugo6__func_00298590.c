/* What it is: one player's panel: a 0x50-wide sprite of image 0xAA with an alpha strip on each side, then
 * three numbers (the player's int at 0x2E48 + 0x30 k, func_00289630(k), SgPl.fE), each with a func_0028CDE0 bar.
 * func_00298590 (PartsSugo6, 0x690): MATCH (batch 330 Part C; was 96.6%).
 * The font words are colour 6 (1 when the first number is <= 0) and 5 again at the end; the font bit b1 is set
 * and put back. What made it match: the unit's `PsWork *w` for the pack, `b1 ? 1 : 0` both when the bit is saved
 * and when it is restored (tu_0030B0B0's form).
 * No edit outside the function needed. */
//@ func_00298590 0x298590
//== fix
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
} PsFontB;
extern PsFontB D_0047C0CF[];
int func_00289630(int j);
#define PS_CA SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000)
#define PS_PLI(k) (((int *)&SG_GAME->pl[k])[-2])

#define PS_PANEL_RQ(ry, qv) \
    q[0] = 0;           \
    q[1] = (qv);        \
    q[2] = 0x38;        \
    q[3] = 0x14;        \
    r[0] = x + 0x1E;    \
    r[1] = y + (ry);    \
    r[2] = 0x38;        \
    r[3] = 0x14;

void func_00298590(int k, int x, int y, int alpha, int a) {
    PsWork *w = &D_005C1290;
    int save = D_0047C0CF[0].b1 ? 1 : 0;
    u64 tex;
    u64 *p;
    int tw;
    int th;
    s16 r[4];
    s16 q[4];
    u8 buf[0x18];
    int sy;
    int v;

    func_001B1AF0(w->pack, 0xAA, &tw, &th);
    tex = func_0028D1C0(0xAA, a);
    p = func_00105980(tex, 0);
    p[4] = PS_CA;
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[7] = SCE_GS_SET_UV(PS_UV(tw), PS_UV(th));
    sy = PS_SY(y);
    p[6] = SCE_GS_SET_XYZ((x + 0x10) * 16 + 0x7000, sy * 8 + 0x7900, 0xFFFE);
    p[8] = SCE_GS_SET_XYZ((x + 0x60) * 16 + 0x7000, (sy + PS_SY(0x88)) * 8 + 0x7900, 0xFFFE);
    func_00105A20(p, a);
    p = func_00105C70(tex, 0);
    p[4] = PS_C0;
    p[7] = PS_CA;
    p[10] = PS_C0;
    p[13] = PS_CA;
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[8] = SCE_GS_SET_UV(PS_UV(tw), PS_UV(0));
    p[11] = SCE_GS_SET_UV(PS_UV(0), PS_UV(th));
    p[14] = SCE_GS_SET_UV(PS_UV(tw), PS_UV(th));
    p[6] = SCE_GS_SET_XYZ(x * 16 + 0x7000, sy * 8 + 0x7900, 0xFFFE);
    p[9] = SCE_GS_SET_XYZ((x + 0x10) * 16 + 0x7000, sy * 8 + 0x7900, 0xFFFE);
    p[12] = SCE_GS_SET_XYZ(x * 16 + 0x7000, (sy + PS_SY(0x88)) * 8 + 0x7900, 0xFFFE);
    p[15] = SCE_GS_SET_XYZ((x + 0x10) * 16 + 0x7000, (sy + PS_SY(0x88)) * 8 + 0x7900, 0xFFFE);
    func_00105D10(p, a);
    p = func_00105C70(tex, 0);
    p[4] = PS_CA;
    p[7] = PS_C0;
    p[10] = PS_CA;
    p[13] = PS_C0;
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[8] = SCE_GS_SET_UV(PS_UV(tw), PS_UV(0));
    p[11] = SCE_GS_SET_UV(PS_UV(0), PS_UV(th));
    p[14] = SCE_GS_SET_UV(PS_UV(tw), PS_UV(th));
    p[6] = SCE_GS_SET_XYZ((x + 0x60) * 16 + 0x7000, sy * 8 + 0x7900, 0xFFFE);
    p[9] = SCE_GS_SET_XYZ((x + 0x70) * 16 + 0x7000, sy * 8 + 0x7900, 0xFFFE);
    p[12] = SCE_GS_SET_XYZ((x + 0x60) * 16 + 0x7000, (sy + PS_SY(0x88)) * 8 + 0x7900, 0xFFFE);
    p[15] = SCE_GS_SET_XYZ((x + 0x70) * 16 + 0x7000, (sy + PS_SY(0x88)) * 8 + 0x7900, 0xFFFE);
    func_00105D10(p, a);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0CF[0].b1 = 1;
    PS_PANEL_RQ(8, 0)
    func_0028CDE0(0xA9, r, q, alpha, 0, a);
    v = PS_PLI(k);
    if (v <= 0) {
        D_0047C0A4[0] = 1;
        D_0047C0A8[0] = 1;
        D_0047C0AC[0] = 1;
        D_0047C0B0[0] = 1;
    }
    func_00120820(buf, (char *)D_0038D2D0, v);
    func_001471D0(buf, &tw, &th);
    func_0030B2C0(buf, x + ((0x70 - tw) >> 1), y + 0x1C, a, 0);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    PS_PANEL_RQ(0x30, 0x14)
    func_0028CDE0(0xA9, r, q, alpha, 0, a);
    func_00120820(buf, (char *)D_0038D2D0, func_00289630(k));
    func_001471D0(buf, &tw, &th);
    func_0030B2C0(buf, x + ((0x70 - tw) >> 1), y + 0x44, a, 0);
    PS_PANEL_RQ(0x58, 0x28)
    func_0028CDE0(0xA9, r, q, alpha, 0, a);
    func_00120820(buf, (char *)D_0038D2D0, SG_GAME->pl[k].fE);
    func_001471D0(buf, &tw, &th);
    func_0030B2C0(buf, x + ((0x70 - tw) >> 1), y + 0x6C, a, 0);
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    D_0047C0CF[0].b1 = save ? 1 : 0;
}
