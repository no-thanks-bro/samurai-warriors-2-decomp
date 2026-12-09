/* func_00206E40 (0x206E40, 0x2A0, tu_00204B00) - PARKED, batch 168. 94.0% (10 bad, 166 / 164).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00204B00.c --variants staging/nonmatching/tu_00204B00/func_00206E40.c
 * Same code but for two nops at the label in front of `div.s` (the fade 4 * (1 - d / lim))
 * and the div's destination (f1 there, f2 here); the branch offsets differ only by them.
 * Registers: one `int k` for the id and the distance class (it is s0 there). Tried: ternary
 * forms of the fade (worse), inline fade helpers, an empty asm before the division; the
 * pragma sweep changed nothing. func_002070E0 has the same two nops; func_00205150's
 * `nop; nop; div.s` follow inline asm blocks. */
//@ func_00206E40 0x206e40
//== best
void func_00206E40(int i, int b)
{
    Obj70 *o = T204_OBJ(i);
    int r = func_00206D50(o);
    int k;
    f32 lim;
    f32 d;
    f32 a;
    if (!r) {
        return;
    }
    k = o->f54;
    if (func_002081B0(k, 2) == 3) {
        o->f69 &= ~0x20;
        func_00204F90(o, 1.0f);
        return;
    }
    k = func_002081B0(k, 3);
    if (k == 0) {
        lim = func_001972A0(0);
        d = vu0Distance2XZ(T204_POS(o), T204_EYE);
        a = 1.0f;
    } else {
        if (k == 0xFF) {
            if (!(T204_B98 & 0x40)) {
                return;
            }
            lim = func_001972A0(2);
        } else {
            lim = func_001972A0(1);
            lim = lim * (f32)(k * k);
        }
        d = vu0Distance2XZ(T204_POS(o), T204_EYE);
        if (!(d < lim)) {
            return;
        }
        if (k >= 10 && !b) {
            a = 1.0f;
        } else {
            a = t204_fmin(1.0f, 4.0f * (1.0f - d / lim));
        }
    }
    if (r == 2) {
        o->f69 |= 0x20;
    } else if (!(4.0f * d <= lim)) {
        o->f69 |= 0x20;
    } else {
        o->f69 &= ~0x20;
    }
    D_0036DFA0[o->f68](o, a);
}
