/* func_0031AA60 (0x31AA60, 0x5E0) -- PARKED, batch 197: best 97.6% (11 bad).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00315390.c --variants nonmatching/tu_00315390/func_0031AA60.c --short
   (the unit has the externs D_003986C0 / D_004E3078, the pow stub func_00137068 and the T315_PX /
   PY / SY macros; config/symbol_addrs.txt names MWCC's double helpers litodp / dpdiv / dptoul /
   dptoli since batch 197).
   Draws the number a (clamped to 999) as digit sprites (texture 0x3F78, texel corners
   D_003986C0[digit], 0x16 apart) and a suffix sprite after them, at x + 0x40 - (3 - n) * 0x16.
   The digits come from double arithmetic: (u8)(a / pow(10.0, i - 1)) and a %= (int)pow(...) -
   MWCC calls litodp / pow / dpdiv / dptoul / dptoli exactly as the original.
   Exact: every instruction but register names in the prologue / digit count / RGBAQ set-up.
   Diff class: registers. The original gives the digit count n a2 (ours a1) and the two RGBAQ
   temporaries a2 / a3 (ours a1 / a2) - as if a value numbered after n were living in a1 from
   n = 1 (0x31AAA0) to the RGBAQ word (0x31AB40), but no instruction in that stretch uses a1.
   What fixed the rest: `a = (a < 999) ? a : 999;` (`slti at; beqz at`), `(int)alpha` in RGBAQ
   (the original sign-extends the byte: dsll32 / dsra32 before the << 24), the table read in place
   `D_003986C0[d][0]` (v loaded first comes out by itself), xx = x + 0x40 - (3 - n) * 0x16 as a
   statement after g[7] (CSE'd for g[6] / g[8]). The prototype is `u8 alpha` (the entry `sb t0`;
   SceneMugenSel.c already said so), and func_0031B040 passes its own `u8 a` on unmasked.
   Tried (9 runs): declaration orders (9), n = 1 before / after the clamp, `u8 n = 1` as an
   initializer, the count loop as for / while / for-init / an inline returning n / int n with
   (u8) increments, an `int` copy of x or of alpha at the top, the RGBAQ through an inline with an
   int parameter, `(u32)alpha` (88.8%), clamp as if / MIN / `> 998 ?` (same or worse).
   Next idea: find what owns a1 - a second parameter used in the count part (guide "A local read
   on a path where it is never set lives in a1"), or the count loop in another unit's twin
   (tu_00313FD0 calls pow too, asm).
*/
//@ func_0031AA60 0x31AA60
//== best
void func_0031AA60(int a, int x, int y, int z, u8 alpha, int k)
{
    u8 n;
    int t;
    int i;
    u8 d;
    u64 *g;
    int xx;
    n = 1;
    a = (a < 999) ? a : 999;
    for (t = a / 10; t > 0; t /= 10) {
        n++;
    }
    for (i = n; i > 0; i--) {
        d = a / func_00137068(10.0, i - 1);
        a = a % (int)func_00137068(10.0, i - 1);
        g = func_00105980(func_00107040(D_004E3078[0], 0x3F78), 0);
        g[3] = func_00107040(D_004E3078[0], 0x3F78);
        g[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)alpha, 0x3F800000);
        g[5] = SCE_GS_SET_UV(D_003986C0[d][0] << 4 | 8, D_003986C0[d][1] << 4 | 8);
        g[7] = SCE_GS_SET_UV((D_003986C0[d][0] + 0x17) << 4 | 8, (D_003986C0[d][1] + 0x1F) << 4 | 8);
        g[6] = SCE_GS_SET_XYZ(T315_PX(x + (n - i) * 0x16), T315_PY(T315_SY(y)), 0xFFFE - z);
        g[8] = SCE_GS_SET_XYZ(T315_PX(x + (n - i) * 0x16 + 0x18), T315_PY(T315_SY(y + 0x20)), 0xFFFE - z);
        func_00105A20(g, k);
    }
    g = func_00105980(func_00107040(D_004E3078[0], 0x3F78), 0);
    g[3] = func_00107040(D_004E3078[0], 0x3F78);
    g[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)alpha, 0x3F800000);
    g[5] = SCE_GS_SET_UV(0xC08, 0x16C8);
    g[7] = SCE_GS_SET_UV(0xDF8, 0x18B8);
    xx = x + 0x40 - (3 - n) * 0x16;
    g[6] = SCE_GS_SET_XYZ(T315_PX(xx), T315_PY(T315_SY(y + 7)), 0xFFFE - z);
    g[8] = SCE_GS_SET_XYZ(T315_PX(xx + 0x20), T315_PY(T315_SY(y + 0x27)), 0xFFFE - z);
    func_00105A20(g, k);
}
