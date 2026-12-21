/* func_00298590 - a --variants file for the real unit:
 *   tools/dk.sh python3 tools/mwcc_try.py src/PartsSugo6.c --variants nonmatching/PartsSugo6/func_00298590.c --short
 * PARKED (batch 235, 10 runs): best 96.6% (417 / 416 insns, 20 bad). One player's panel: a
 * 0x50-wide sprite of image 0xAA with an alpha strip on each side, then three numbers (the
 * player's int at 0x2E48 + 0x30 k, func_00289630(k), SgPl.fE) each with a func_0028CDE0 bar,
 * font word 6 (1 when the first number is <= 0), font bit D_0047C0CF.b1 set and restored.
 * Certain: the whole GS part (both strips, the CSE'd XYZ words), q[] written before r[] in each
 * bar (r first: 86.6%), D_0047C0CF an incomplete array (gp-relative otherwise), the saved bit
 * `!= 0`. Residual: (1) the prologue - the original materialises &D_005C1290 (lui / addiu,
 * then lw 0(v1)) and orders its lui before D_0047C0CF's; ours folds %lo into the lw (a pointer
 * local, a cast view, `*(CpBuf **)&` and `(&D)->pack` all fold); (2) the end - the original
 * converts the saved bit into a0 (sltu a0) and stores the four 5s from a2 with two lui
 * registers; ours sltu in place. The restore before the 5s: 95.9%.
 * no declaration-order sweep (regwhatif: graph differs, batch 292) - a lower colour free: r338
 * needs a0, v1 comes first in ours.
 * study 302 Part D: `#pragma opt_serializeassignments on` around the function - no change (same
 * bad count). */
//@ func_00298590 0x298590
//== best
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
} PsFontB;
extern PsFontB D_0047C0CF[];
/* D_0038D2D0 "%d": defined in src/PartsSugo6.c (const char [8], batch 257) */
int func_00289630(int j);
#define PS_CA SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 0x3F800000)
#define PS_PLI(k) (((int *)&SG_GAME->pl[k])[-2])

#undef PS_RQ
#define PS_RQ(ry, qv) q[0] = 0; q[1] = (qv); q[2] = 0x38; q[3] = 0x14; r[0] = x + 0x1E; r[1] = y + (ry); r[2] = 0x38; r[3] = 0x14;
void func_00298590(int k, int x, int y, int alpha, int a) {
    
        int save = D_0047C0CF[0].b1 != 0;
    u64 tex;
    u64 *p;
    int w;
    int h;
    s16 r[4];
    s16 q[4];
    u8 buf[0x18];
    int sy;
        int v;
    
    func_001B1AF0(D_005C1290.pack, 0xAA, &w, &h);
    tex = func_0028D1C0(0xAA, a);
    p = func_00105980(tex, 0);
    p[4] = PS_CA;
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[7] = SCE_GS_SET_UV(PS_UV(w), PS_UV(h));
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
    p[8] = SCE_GS_SET_UV(PS_UV(w), PS_UV(0));
    p[11] = SCE_GS_SET_UV(PS_UV(0), PS_UV(h));
    p[14] = SCE_GS_SET_UV(PS_UV(w), PS_UV(h));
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
    p[8] = SCE_GS_SET_UV(PS_UV(w), PS_UV(0));
    p[11] = SCE_GS_SET_UV(PS_UV(0), PS_UV(h));
    p[14] = SCE_GS_SET_UV(PS_UV(w), PS_UV(h));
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
    PS_RQ(8, 0)
    func_0028CDE0(0xA9, r, q, alpha, 0, a);
        v = PS_PLI(k);
        if (v <= 0) {
            D_0047C0A4[0] = 1;
            D_0047C0A8[0] = 1;
            D_0047C0AC[0] = 1;
            D_0047C0B0[0] = 1;
        }
        func_00120820(buf, (char *)D_0038D2D0, v);
    func_001471D0(buf, &w, &h);
    func_0030B2C0(buf, x + ((0x70 - w) >> 1), y + 0x1C, a, 0);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    PS_RQ(0x30, 0x14)
    func_0028CDE0(0xA9, r, q, alpha, 0, a);
    func_00120820(buf, (char *)D_0038D2D0, func_00289630(k));
    func_001471D0(buf, &w, &h);
    func_0030B2C0(buf, x + ((0x70 - w) >> 1), y + 0x44, a, 0);
    PS_RQ(0x58, 0x28)
    func_0028CDE0(0xA9, r, q, alpha, 0, a);
    func_00120820(buf, (char *)D_0038D2D0, SG_GAME->pl[k].fE);
    func_001471D0(buf, &w, &h);
    func_0030B2C0(buf, x + ((0x70 - w) >> 1), y + 0x6C, a, 0);
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
        D_0047C0CF[0].b1 = save;
}
