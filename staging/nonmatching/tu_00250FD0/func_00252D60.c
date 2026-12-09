/* func_00252D60 (0x252D60, 0x260, tu_00250FD0) - PARKED, batch 166. 88.0% (20 bad, 150 / 150).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00250FD0.c --variants staging/nonmatching/tu_00250FD0/func_00252D60.c
 * Everything but the first XYZ word: the original loads the FTOI4 result y, z, x (here z,
 * y, x), has &w in t1 and the alpha in t2 (here t0 / t1) and materialises 24.0f after the
 * store. Tried: `p.z >>= 4` inside the macro call (82.7%), an inline t250_xyz(&p) (same),
 * other declaration orders of w / p0 / p1 (78.7%), al / q declared apart (same), the
 * x += 38.4f moved before the store (same). What it took: `f32 h = 100.0f` at the top (the
 * original loads 100.0f before the t == 1 test) and the alpha before the quad pointer.
 * The pragma sweep (tools/pragma_variants.py): see docs/notes/batch166.md. */
//@ func_00252D60 0x252D60
//== best
void func_00252D60(int i, u8 ch, u8 t) {
    T250Hud *const hud = &D_00583100;
    T250Buf *b = D_005833E0[SPR(int, 0x150)];
    f32 h = 100.0f;
    QVec w;
    T250IVec p0;
    T250IVec p1;
    if (t == 1) {
        T250_HIDE(i, 2)
        return;
    }
    if (!func_00250FD0(i, &w, &D_00484350[ch], h)) {
        T250_HIDE(i, 2)
        return;
    }
    {
        int al = t * 128 / 12;
        T250Quad *q = &b->side[i].q[2];
        w.x -= 19.2f;
        w.y -= 12.0f;
        vu0FTOI4Vector(&p0, &w);
        p0.z >>= 4;
        q->xyz0 = SCE_GS_SET_XYZ(p0.x, p0.y, p0.z);
        w.x += 38.4f;
        w.y += 24.0f;
        vu0FTOI4Vector(&p1, &w);
        p1.z >>= 4;
        q->xyz1 = SCE_GS_SET_XYZ(p1.x, p1.y, p1.z);
        q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, al, 0x3F800000);
    }
}
