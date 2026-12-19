/* func_00351000 (tu_0034D1E0, 0xC30) - MATCH, batch 288 (study): the parked file's best version with loop 2's cursor-arm texture call result named (`u64 g;` declared after ti; `g = func_00104B00(img, 0x1D00, 1); tex = func_00107000(g, func_00104E20(img, 0x3FFC, 1));`): the named local passed straight to a call is numbered among the declared locals after ti (tools/regwhatif.py: number r199 after r49 and before r84; declared after ti, p or k all match, before ti does not; g inside the call's argument list does not). Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_0034D1E0.c --variants staging/fixes/tu_0034D1E0__func_00351000.c */
/* func_00351000 (0x351000, 0xC30) -- PARKED, batch 233: best 97.0% (23 bad, comp 779 vs orig 779).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0034D1E0.c --variants nonmatching/tu_0034D1E0/func_00351000.c --short
   The treasure grid of the collection page (0x36 cells, 8 per row, 0x1E x 0x24 apart): the cell
   frames (image 0x36; the cursor cell larger, its texture state 1), the empty cells (image 0x34,
   func_00313740) for the treasures not owned (bits T34D_GS->own = D_004E189E), a dark untextured
   quad (func_00105730 / func_001056F0 / func_001057D0) under the owned ones, their pictures from
   W.tex[i] (func_00350C10, u / v from the cell number), then the cursor frame (image 0x1A) drawn
   twice, plain and with the blink alpha under additive blending (as func_00351E80).
   Decided in 12 runs (76.6% -> 97.0%): **a no-op `(s32)i` in the positions after the bit test**
   (MWCC no longer reuses the test's `i % 8` / `i >> 3`; the original recomputes them: 90.1%, 779
   instructions; plain, `n = i` copies, inline helpers, `continue` / else forms did not stop the
   reuse), loop 4's positions and u / v as locals (97.0%).
   Residual (23 bad, all register numbers in loop 2): the original has the image in s1 and the
   texture in s3, the cursor cell's x / y in s7 / fp and the state-1 texture's first half in s6;
   ours s3 / s1, s6 / s7, fp. Not moved by: a second image variable, three declaration orders,
   px / py or block-local x / y in the cursor arm, the texture call as an argument, the 57 pragmas. */
//@ func_00351000 0x351000
//== fix
void func_00351000(CpBuf *a, CpBuf *c, int x, int y, int z, int f, u8 alpha, u8 cur) {
    void *img;
    void *img2;
    u64 tex;
    int i;
    int px;
    int py;
    int cx;
    int cy;
    int u;
    int v;
    int al;
    TexInfo *ti;
    u64 g;
    u64 *p;
    u8 k;
    img = CP_IMG(a, 0x36);
    func_001072C0(img);
    tex = func_00107000(func_00104B00(img, 0x1D00, 0), func_00104E20(img, 0x3FFC, 0));
    al = alpha;
    for (i = 0; i < 0x36; i++) {
        px = x + i % 8 * 0x1E;
        py = y + i / 8 * 0x24;
        if (i == cur) {
            tex = func_00107000(func_00104B00(img, 0x1D00, 1), func_00104E20(img, 0x3FFC, 1));
            func_0034E670(tex, px - 9, py - 0xA, 0, 0x2E, 0x34, al, 1, 0);
            tex = func_00107000(func_00104B00(img, 0x1D00, 0), func_00104E20(img, 0x3FFC, 0));
        } else {
            func_0034E670(tex, px - 2, py - 2, 0, 0x20, 0x24, al, 0, 0);
        }
    }
    img = CP_IMG(a, 0x34);
    func_001072C0(img);
    tex = func_00107000(func_00104B00(img, 0x1D00, 0), func_00104E20(img, 0x3FFC, 0));
    for (i = 0; i < 0x36; i++) {
        if (!(T34D_GS->own[i >> 3] & (u8)(1 << (i % 8)))) {
            if (i == cur) {
                cx = x + (s32)i % 8 * 0x1E - 7;
                cy = y + (s32)i / 8 * 0x24 - 8;
                ti = func_001072C0(img);
                g = func_00104B00(img, 0x1D00, 1);
                tex = func_00107000(g, func_00104E20(img, 0x3FFC, 1));
                func_00313740(ti, tex, cx - 1, cy - 1, 0, 0x2C, 0x31, 0, 0, 0x1C, 0x20, 0x80, 1, 0, 0);
                tex = func_00107000(func_00104B00(img, 0x1D00, 0), func_00104E20(img, 0x3FFC, 0));
            } else {
                px = x + (s32)i % 8 * 0x1E;
                py = y + (s32)i / 8 * 0x24;
                func_00313740(func_001072C0(img), tex, px, py, 0, 0x1C, 0x21, 0, 0, 0x1C, 0x20, 0x80, 0, 0,
                              0);
            }
        }
    }
    for (i = 0; i < 0x36; i++) {
        if ((T34D_GS->own[i >> 3] & (u8)(1 << (i % 8)))) {
            if (i == cur) {
                cx = x + (s32)i % 8 * 0x1E - 7;
                cy = y + (s32)i / 8 * 0x24 - 8;
                p = func_00105730();
                func_001056F0(p);
                p[4] = SCE_GS_SET_XYZ(T34D_X(cx), T34D_Y(cy), 0xFFFE - z);
                p[6] = SCE_GS_SET_XYZ(T34D_X(cx + 0x2A), T34D_Y(cy), 0xFFFE - z);
                p[8] = SCE_GS_SET_XYZ(T34D_X(cx), T34D_Y(cy + 0x30), 0xFFFE - z);
                p[10] = SCE_GS_SET_XYZ(T34D_X(cx + 0x2A), T34D_Y(cy + 0x30), 0xFFFE - z);
                p[3] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000);
                p[5] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000);
                p[7] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000);
                p[9] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000);
                func_001057D0(p, 1);
            } else {
                px = x + (s32)i % 8 * 0x1E;
                py = y + (s32)i / 8 * 0x24;
                p = func_00105730();
                func_001056F0(p);
                p[4] = SCE_GS_SET_XYZ(T34D_X(px), T34D_Y(py), 0xFFFE - z);
                p[6] = SCE_GS_SET_XYZ(T34D_X(px + 0x1C), T34D_Y(py), 0xFFFE - z);
                p[8] = SCE_GS_SET_XYZ(T34D_X(px), T34D_Y(py + 0x20), 0xFFFE - z);
                p[10] = SCE_GS_SET_XYZ(T34D_X(px + 0x1C), T34D_Y(py + 0x20), 0xFFFE - z);
                p[3] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000);
                p[5] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000);
                p[7] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000);
                p[9] = SCE_GS_SET_RGBAQ(0, 0, 0, 0x40, 0x3F800000);
                func_001057D0(p, 0);
            }
        }
    }
    func_001072C0(CP_IMG(c, 0));
    for (i = 0; i < 0x36; i++) {
        u = i % 16 * 0x40;
        v = i / 16 * 0x48;
        if ((T34D_GS->own[i >> 3] & (u8)(1 << (i % 8)))) {
            if (i == cur) {
                cx = x + (s32)i % 8 * 0x1E - 7;
                cy = y + (s32)i / 8 * 0x24 - 8;
                func_00350C10(W.tex[i], cx, cy, 0, 0x2A, 0x30, u, v, 0x40, 0x46, 0x80, 1, 0);
            } else {
                px = x + (s32)i % 8 * 0x1E;
                py = y + (s32)i / 8 * 0x24;
                func_00350C10(W.tex[i], px, py, 0, 0x1C, 0x20, u, v, 0x40, 0x46, 0x80, 0, 0);
            }
        }
    }
    img = CP_IMG(a, 0x1A);
    func_001072C0(img);
    tex = func_00107000(func_00104B00(img, 0x1D00, 1), func_00104E20(img, 0x3FFC, 1));
    cx = x + cur % 8 * 0x1E - 7;
    cy = y + cur / 8 * 0x24 - 8;
    func_0034E670(tex, cx - 2, cy - 2, 0, 0x2E, 0x34, al, 1, 0);
    k = func_0030C1B0(&W.blink);
    p = func_001051D0();
    p[2] = 0x48;                        /* ALPHA (0, 2, 0, 1): additive */
    p[3] = 0x43;                        /* ALPHA_2 */
    func_00105310(p, 1);
    func_0034E670(tex, cx - 2, cy - 2, 0, 0x2E, 0x34, k, 1, 0);
    p = func_001051D0();
    p[2] = 0x44 | ((u64)0x80 << 32);    /* ALPHA (0, 1, 0, 1, 0x80) */
    p[3] = 0x43;
    func_00105310(p, 1);
}
