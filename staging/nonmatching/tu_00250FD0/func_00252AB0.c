/* func_00252AB0 (0x252AB0, 0x290, tu_00250FD0) - PARKED, batch 166. 88.9% (20 bad, 162 / 162).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00250FD0.c --variants staging/nonmatching/tu_00250FD0/func_00252AB0.c
 * Everything but the first XYZ word (see func_00252D60.c). What it took: the flag as
 * `f = (u32)ch >= 0x7A && (u32)ch < 0x89;` (sltiu, the constant 1 shared with `t == 1`).
 * The pragma sweep (tools/pragma_variants.py): see docs/notes/batch166.md. */
//@ func_00252AB0 0x252AB0
//== best
void func_00252AB0(int i, u8 ch, u8 t) {
    T250Hud *const hud = &D_00583100;
    T250Buf *b = D_005833E0[SPR(int, 0x150)];
    f32 h = 100.0f;
    int f;
    QVec w;
    T250IVec p0;
    T250IVec p1;
    if (t == 1) {
        T250_HIDE(i, 1)
        return;
    }
    f = (u32)ch >= 0x7A && (u32)ch < 0x89;
    if (f) {
        h = 40.0f;
    }
    if (!func_00250FD0(i, &w, &D_00484350[ch], h)) {
        T250_HIDE(i, 1)
        return;
    }
    {
        int al = t * 128 / 12;
        T250Quad *q = &b->side[i].q[1];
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
