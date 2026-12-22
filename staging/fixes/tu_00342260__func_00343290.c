/* Draws one textured rectangle (x0, y0)-(x1, y1) as eight vertical sprite strips, straight into the packet at SPR 0x158.
 * func_00343290 - MATCH (batch 334 Part M, study; was 65.1%). Replaces nonmatching/tu_00342260/func_00343290.c.
 * No edit outside the function but the inline below. Stays global (tu_00346AD0 calls it).
 * What made it match: the steps already shifted by 4 as locals of their own (du16, dx16), the right edge's X in two
 * steps (`xb = x0 + dx;` ... `xb <<= 4;`) and the counter's start before the shifts, not in the for. */
static inline u32 *t342_w4(u32 *p, u32 a, u32 b, u32 c, u32 d) {
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    return p + 4;
}

//@ func_00343290 0x343290
//== fix
void func_00343290(u64 prim, u8 a, u32 x0, int y0, u32 x1, int y1, u32 u0, int v0, u32 u1,
                   int v1) {
    u32 dx;
    u32 du;
    u32 *p;
    int i;
    u32 ua;                     /* the strip's left and right edge, 12.4 fixed point */
    u32 xa;
    u32 xb;
    u32 ub;
    u32 du16;
    u32 dx16;

    /* the order of these statements sets the registers */
    p = SPR(u32 *, 0x158);
    dx = (x1 - x0) / 8;
    du = (u1 - u0) / 8;
    xb = x0 + dx;
    i = 0;
    ua = u0 << 4;
    xa = x0 << 4;
    du16 = du << 4;
    dx16 = dx << 4;
    ub = (u0 + du) << 4;
    xb <<= 4;
    for (; i < 8; i++) {
        p = t342_w4(p, 0x10000006, 0, 0, 0x50000006);
        /* GIF tag: nloop 1, eop, PRIM, 5 registers: RGBAQ, UV, XYZ2, UV, XYZ2 */
        p = (u32 *)t342_ad((u64 *)p, (prim << 47) | 0x5000400000008001, 0x43431);
        p[0] = 0x80;
        p[1] = 0x80;
        p[2] = 0x80;
        p[3] = a;
        p[4] = ua;
        p[5] = v0 << 4;
        p[6] = 0;
        p[7] = 0;
        ua += du16;
        p[8] = xa;
        p[9] = y0 << 4;
        p[10] = 0;
        p[11] = 0;
        xa += dx16;
        p[12] = ub;
        p[13] = v1 << 4;
        p[14] = 0;
        p[15] = 0;
        ub += du16;
        p[16] = xb;
        p[17] = y1 << 4;
        p[18] = 0;
        p[19] = 0;
        xb += dx16;
        p += 20;
    }
    SPR(u32 *, 0x158) = p;
}
