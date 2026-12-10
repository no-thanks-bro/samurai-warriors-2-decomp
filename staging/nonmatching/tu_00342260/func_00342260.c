/* func_00342260 (0x342260, 0x170, tu_00342260) - PARKED, batch 174. 91.2% (9 bad, 91 / 91).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00342260.c --variants staging/nonmatching/tu_00342260/func_00342260.c
 * Diff class: register allocation of one address. The eye vector (camera side + 0x1C0) is
 * copied with vu0CopyVector (the original's `lq a2, 0(v0); sq a2, 0(a0)` pair, the
 * address formed with `addiu v0, 0x1C0`), and the original forms &e once in $a0 for both
 * the copy and the func_001FA700 call; here &e goes to $a1 and is moved to $a0 (and the
 * side * 0x240 product starts in $v0, not $v1). Everything after the call is exact: the
 * mode through D_004DEAB0.f4310 (DistantView.c's GS_MODE: a second symbol reloads the
 * word after stg_cur, as the original), the Info64 pointer local (keeps `lhu 0x2`).
 * Tried: a plain struct copy (95.6% by score but folds 0x1C0 into the lq and drops the
 * lq / sq pair: 89 insns), a QVec *d = &e local, a struct view of the camera with the eye
 * at 0x1C0, a copy inline taking the side, a pointer local p for the copy and the call.
 * The pragma sweep changed nothing. */
//@ func_00342260 0x342260
//== best
void func_00342260(int side, QVec *out) {
    QVec e;
    QVec s;
    QVec n;
    int st;
    vu0CopyVector(&e, (u8 *)&D_004C4130[side] + 0x1C0);
    e.y = func_001FA700(&e);
    st = stg_cur();
    if (D_004DEAB0.f4310 == 2) {
        st = 0x54;
    } else if (D_004DEAB0.f4310 == 3) {
        st = 0x55;
    }
    {
        Info64 *r = &D_004C7844[0][st];
        vu0Normalize(&n, &D_0036E8C0[r->f2]);
    }
    vu0ScaleVector(&s, &n, 30000.0f);
    vu0AddVector(out, &e, &s);
}
