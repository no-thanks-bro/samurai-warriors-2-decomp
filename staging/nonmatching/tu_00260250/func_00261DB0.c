/* func_00261DB0 (0x261DB0, 0x390, VU0 FPU) -- PARKED, batch 206: best 97.8% (5 bad of 225,
   comp 224), 8 runs (the cap) + the pragma sweep twice (57 settings, nothing better).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00260250.c --variants staging/nonmatching/tu_00260250/func_00261DB0.c --short
   Player k's pop-in icon (the part's quad fBD0): when the timer f1A is 0 and the count n
   grew past f19, f19 = n and the timer starts at 180; frames 180..121 shrink it (alpha
   128 * (1 - t), size 16 * (1 + 4t), t = (f1A - 120) / 60), frames 120..0 pulse it by
   vu0Micro00 (sine) of pi * f1A / 120 (alpha min(128, 192 s), size 16 * (1 + s / 2), returns
   1). The square is centred at x + 8 + 14 * (f19 - 1), y + 8 and projected like MiniMap.c's
   mn_xyz (t260_xyz). What made it rise: `n <= r->f19` (the original's `slt at`; `>=` gives
   v1), the timer read into an int local c (a signed cvt.s.w; `(f32)r->f1A` converts as
   unsigned), `m = r->f19 - 1` in a local (94.2 -> 94.7%), and - the lesson of the matched
   sibling func_00262240 - v.x / v.y written before v.z / v.w (94.7 -> 97.8%).
   Left (one class): the 14.0f constant and (f32)m swap FPRs in the x sum (original 14.0f in
   f5, m in f6: `madd.s f4, f5, f6`; ours the other way round), and the original has one more
   `nop` (after the 14.0f mtc1), so the early return's branch is one longer.
   Next idea (not tried in this arrangement): `(f32)(r->f19 - 1)` without the local m, as
   func_00262240's `14.0f * (f32)(n - 1)`; or m declared before c.
*/
//@ func_00261DB0 0x261db0
//== best
int func_00261DB0(T260Part *p, int n, int k, int x, int y) {
    T260Pl *r = &D_00583100.pl[k];
    T260Quad *q;
    int ret = 0;
    int c;
    f32 t;
    f32 a;
    f32 s;
    int m;
    QVec v;
    if (r->f1A == 0) {
        if (n <= r->f19) {
            r->f19 = n;
            return 0;
        }
        r->f19 = n;
        r->f1A = 180;
    }
    c = r->f1A;
    if (c > 120) {
        t = (f32)(c - 120) / 60.0f;
        a = 128.0f * (1.0f - t);
        s = 16.0f * (1.0f + 4.0f * t);
    } else {
        t = vu0Micro00(3.1415927f * ((f32)c / 120.0f));
        a = t260_min(128.0f, 192.0f * t);
        s = 16.0f * (1.0f + 0.5f * t);
        ret = 1;
    }
    q = &p->fBD0;
    

    m = r->f19 - 1;
    v.x = 8.0f + ((f32)x + 14.0f * (f32)m);
    v.y = 8.0f + (f32)y;
    v.z = 1.0f;
    v.w = 0.0f;
    
    v.x = v.x - 0.5f * s;
    v.y = v.y - 0.5f * s;
    q->xyz0 = t260_xyz(&v);
    v.x = v.x + s;
    v.y = v.y + s;
    q->xyz1 = t260_xyz(&v);
    q->rgbaq = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)a, 0x3F800000);
    if (r->f1A > 0) {
        r->f1A--;
    }
    return ret;
}
