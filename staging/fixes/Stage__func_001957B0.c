/* What it is: marks the grid cells of the camera's rectangle that are near or inside its view (camera mode 1).
 *
 * func_001957B0 (0x1957B0, 0x310, Stage) - MATCH (195/195), study 330 Part H. Was 87.3%.
 *  - the parked body with its `abs.s` through a `__volatile__` asm inline: the abs stays before the division of the other side of
 *    the compare, and with that the long-lived floats get the original's registers.
 * Beware: the volatile inline changes the function even when it is only defined and not called (guide idioms, "changed the
 * colouring of the unit's non-volatile fabsf_ee"), so the call is not what the score shows; the helper is called here on purpose.
 * No edit outside the function (its inline goes in with it), no data range, stays global (its only caller is func_00195D40).
 * Tidier, checked in a copy (70/70, data OK): no new inline, the unit's own fabsf_ee made `__volatile__` and called here.
 */
static inline f32 fabsf_v(f32 x) {
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
//@ func_001957B0 0x1957b0
//== fix
void func_001957B0(Cam *c, u8 *r, u32 *bits, f32 y, f32 ymax) {
    Vec q;
    Vec p;
    Cell *cp;
    f32 lim;
    int x, z;
    f32 d;
    lim = 0.5f * c->f1F8;
    ymax *= 1.10249984f;
    p.z = 500.0f * (z = r[1]);
    p.w = 1.0f;
    for (; z < r[3] - 1; z++) {
        x = r[0];
        p.x = 500.0f * x;
        p.z += 500.0f;
        for (; x < r[2] - 1; x++, cp++) {
            p.x += 500.0f;
            d = vu0Distance2XZ(&p, &c->v1C0);
            if (!(4000000.0f <= d)) {
                mark2(bits, x - r[0], z - r[1]);
            } else if (!(ymax <= d)) {
                if (y != 0.0f) {
                    p.y = y + 1000.0f;
                } else {
                    cp = func_00194800(x + 1, z + 1);
                    p.y = cp->f04;
                }
                vu0ApplyMatrix(&q, &c->m100, &p);
                if (fabsf_v(c->f200 - q.x / q.w) < lim * (2.0f - d / ymax)) {
                    mark2(bits, x - r[0], z - r[1]);
                }
            }
        }
    }
}
