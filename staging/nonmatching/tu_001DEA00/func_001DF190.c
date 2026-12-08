/* func_001DF190 (0x1DF190, 0x160, tu_001DEA00) - PARKED, batch 144. 88.6% (10 bad, 88 / 88).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001DEA00.c --variants staging/nonmatching/tu_001DEA00/func_001DF190.c
 * The script's event camera: s->f44 += dt; while key time f44 is inside the key list of
 * s->f1C + 4, func_00147D80 fills key k (eye, at, fov, roll) into the side's camera (fov
 * scaled by 224 / 160 unless flag 4), then func_001DEA00 turns and moves it; unless flag 0x20
 * the eye goes to the side's QVec (func_001DF460).
 * Exact: everything but one register. Left: the block after the func_00147D80 call (the 1.0f
 * of eye.w / at.w, the flag 4 test, the 224 / 160 constants) uses v0 here and v1 in the
 * original; v0 stays unused there in the original. Matched on the way: the event record as
 * a 0x20 struct (T147Anm of tu_00147B30: frame 0x70), e declared before k (k at sp+0x30,
 * e at sp+0x50), `c = TDE_CAM` before `s->f44 += dt`, the fov constant 224.0f, the last copy as
 * vu0CopyVector with c recomputed into s0 before the call. Tried without a change (8 runs):
 * c declared with its initialiser, f44 as `s->f44 = s->f44 + dt`, e / k at function scope, the
 * key copy as an inline (TdeKey *), the flag as a u32 local, a TdeKey pointer local (83.0%),
 * the branches swapped (80.7%); the pragma sweep (58 forms) moved nothing. */
//@ func_001DF190 0x1DF190
//== best
void func_001DF190(TdeScr *s, f32 dt) {
    TdeCam *c;
    c = TDE_CAM;
    s->f44 += dt;
    if (s->f1C != NULL) {
        TdeEvCam e;
        TdeKey k;
        e.keys = (TdeKeys *)(s->f1C + 4);
        if (s->f44 < (f32)(e.keys->n - 1)) {
            func_00147D80(&e, &k, s->f44);
            c->eye.x = k.eye[0];
            c->eye.y = k.eye[1];
            c->eye.z = k.eye[2];
            c->eye.w = 1.0f;
            c->at.x = k.at[0];
            c->at.y = k.at[1];
            c->at.z = k.at[2];
            c->at.w = 1.0f;
            if (!(s->f00 & 4)) {
                c->f224 = 224.0f * k.fov / 160.0f;
            } else {
                c->f224 = k.fov;
            }
            c->f220 = k.roll;
            func_001DEA00(s);
        }
    }
    if (!(s->f00 & 0x20)) {
        c = TDE_CAM;
        vu0CopyVector(func_001DF460(D_0039C5C0), &c->eye);
    }
}
