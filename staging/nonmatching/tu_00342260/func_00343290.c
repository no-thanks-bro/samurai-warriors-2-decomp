/* func_00343290 (0x343290, 0x160, tu_00342260) - PARKED, batch 174. 65.1% (50 bad, 86 / 86).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00342260.c --variants staging/nonmatching/tu_00342260/func_00343290.c
 * Diff class: prologue scheduling. The loop body is exact here (eight sprites of 0x70
 * bytes: DMA tag, GIF tag PRIM | PRE | NREG 5 with REGS RGBAQ UV XYZ2 UV XYZ2, then the five
 * qwords; the stores through the advancing-pointer inlines as tu_00234E40.c, `prim` a u64
 * parameter (dsll32 15 with no sign extension), the coordinates as running values already
 * shifted by 4, each stepped right after its store). The original computes the setup in
 * the order dx, x0 + dx, x0 << 4, u1 - u0, (x0 + dx) << 4, dx << 4, du, u0 << 4, ... with
 * v0 << 4 / y0 << 4 / y1 << 4 first; here the same values come in another order with other
 * registers. Tried: products of i (mult, 18%), plain running x0 / u0 (sll in the loop, 14%),
 * five declaration / statement orders of the setup (25-64%). The pragma sweep changed
 * nothing. */
//@ func_00343290 0x343290
static inline u32 *t342_w4(u32 *p, u32 a, u32 b, u32 c, u32 d) {
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    return p + 4;
}
//== best
void func_00343290(u64 prim, u8 a, u32 x0, int y0, u32 x1, int y1, u32 u0, int v0, u32 u1,
                   int v1) {
    u32 dx = (x1 - x0) / 8;
    u32 du = (u1 - u0) / 8;
    u32 *p = SPR(u32 *, 0x158);
    int i;
        u32 ua = u0 << 4;
        u32 ub = (u0 + du) << 4;
        u32 xa = x0 << 4;
        u32 xb = (x0 + dx) << 4;
        du <<= 4;
        dx <<= 4;
    for (i = 0; i < 8; i++) {
        p = t342_w4(p, 0x10000006, 0, 0, 0x50000006);
        p = (u32 *)t342_ad((u64 *)p, (prim << 47) | 0x5000400000008001, 0x43431);
        p[0] = 0x80;
        p[1] = 0x80;
        p[2] = 0x80;
        p[3] = a;
                p[4] = ua;
                p[5] = v0 << 4;
                p[6] = 0;
                p[7] = 0;
                ua += du;
                p[8] = xa;
                p[9] = y0 << 4;
                p[10] = 0;
                p[11] = 0;
                xa += dx;
                p[12] = ub;
                p[13] = v1 << 4;
                p[14] = 0;
                p[15] = 0;
                ub += du;
                p[16] = xb;
                p[17] = y1 << 4;
                p[18] = 0;
                p[19] = 0;
                xb += dx;
        p += 20;
    }
    SPR(u32 *, 0x158) = p;
}
