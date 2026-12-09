/* func_002526C0 (0x2526C0, 0x280, tu_00250FD0) - PARKED, batch 166. 88.7% (20 bad, 159 / 159).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00250FD0.c --variants staging/nonmatching/tu_00250FD0/func_002526C0.c
 * Everything but the first XYZ word: the original loads the FTOI4 result y, z, x (here z,
 * y, x) and has &w in t1 and the alpha in t2 (here t0 / t1). The second XYZ word matches.
 * Common to func_00252AB0 / func_00252D60 (the same body): see func_00252D60.c.
 * The pragma sweep (tools/pragma_variants.py): see docs/notes/batch166.md. */
//@ func_002526C0 0x2526C0
//== best
void func_002526C0(int i, u8 ch, u8 t) {
    T250Hud *const hud = &D_00583100;
    T250Buf *b = D_005833E0[SPR(int, 0x150)];
    f32 h = 100.0f;
    QVec w;
    QVec v;
    T250IVec p0;
    T250IVec p1;
    if (t == 1) {
        T250_HIDE(i, 0)
        return;
    }
    vu0CopyVector(&v, &D_00484350[ch].f90);
    v.y -= h;
    if (!func_00251250(&w, &v)) {
        T250_HIDE(i, 0)
        return;
    }
    {
        int al = t * 128 / 12;
        T250Quad *q = &b->side[i].q[0];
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
