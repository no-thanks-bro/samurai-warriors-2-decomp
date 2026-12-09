/* func_002070E0 (0x2070E0, 0x300, tu_00204B00) - PARKED, batch 168. 95.8% (8 bad, 189 / 187).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00204B00.c --variants staging/nonmatching/tu_00204B00/func_002070E0.c
 * Same code but for two nops at the label in front of `div.s` (bc1t target after
 * `c.lt.s d, lim`); the other misses are the branch offsets they shift. The cell scale is
 * 0x3B03126E = 0.0019999998f (one ulp under 0.002f). Tried: `if (d < lim) {...}` forms
 * (worse), inline fade / draw helpers, an empty asm before the division; the full pragma
 * sweep changed nothing. Same nops in func_00206E40. */
//@ func_002070E0 0x2070e0
//== best
int func_002070E0(int i, int side)
{
    Obj70 *o = T204_OBJ(i);
    int r = func_00206D50(o);
    u16 id;
    u8 k;
    QVec *pos;
    f32 d;
    f32 lim;
    f32 a;
    if (!r) {
        return 1;
    }
    id = o->f54;
    if (func_002081B0(id, 2) == 3) {
        o->f69 &= ~0x20;
        func_00204F90(o, 1.0f);
        return 1;
    }
    k = func_002081B0(id, 3);
    pos = T204_POS(o);
    if (k == 0xFF) {
        if (!(T204_B98 & 0x40)) {
            return 1;
        }
        d = vu0Distance2XZ(pos, T204_EYE);
        lim = func_001972A0(2);
    } else {
        if (!func_001915F0(func_001915C0(side), (int)(0.0019999998f * pos->x), (int)(0.0019999998f * pos->z))) {
            return 0;
        }
        d = vu0Distance2XZ(pos, T204_EYE);
        lim = func_001972A0(1);
        if (k != 10) {
            f32 s = (f32)(19 - k);
            if (d < s * (lim * s)) {
                return 0;
            }
        }
        lim = lim * (f32)(k * k);
    }
    if (!(d < lim)) {
        return 1;
    }
    a = t204_fmin(1.0f, 4.0f * (1.0f - d / lim));
    if (r == 2) {
        o->f69 |= 0x20;
    } else if (!(4.0f * d <= lim)) {
        o->f69 |= 0x20;
    } else {
        o->f69 &= ~0x20;
    }
    D_0036DFA0[o->f68](o, a);
    return 1;
}
