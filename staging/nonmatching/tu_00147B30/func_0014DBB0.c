/* func_0014DBB0 (0x14DBB0) -- PARKED, batch 136: best 78.6% (30 bad, 110 of 112 insns).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00147B30.c --variants staging/nonmatching/tu_00147B30/func_0014DBB0.c --short
   Diff class: one missing sign extension + registers.
   Applies the key frames of a->f0 at time t to the bones of p (p->f1F4 when b1 is set and it is
   not NULL, else p->f1F0), only for bone indices lo..hi; marks each touched bone (f68 = 1).
   Caller: func_0014DD70 (lo = 0, hi = the model's f24).
   What helped (42% -> 78.6%): the func_00147D80 loop form (w = *k; q = (f32 *)(k + 1); ...;
   k = (u32 *)q + n * cnt) instead of `*q++`; function-scope declarations; extraction order
   idx, n, q, cnt; the term order of the cubic as in func_00147D80; `lo <= idx` (not
   `idx >= lo`) for `sltu at, idx, lo`.
   Residual: (1) the original sign-extends b1 a second time (`dsll32 24; dsra32 24` after the
   1-bit extract): not given by `(s8)p->b1`, a plain `p->b1`, an s8 local, an inline returning
   s8 or an inline with an s8 parameter. (2) w t7 / cnt t6 / type t9 / j t8 in the original,
   ours w t6 / cnt t7 / type t6 / j t9. (3) The upper bound test: `sltu t3, hi, idx` in the
   original, ours `sltu at` - no spelling changed it (`idx <= hi`, `hi >= idx`, `!(idx > hi)`,
   `!(hi < idx)`, nested ifs, `continue` with the step in the for-increment, `goto`).
   Tried (8 runs, ~6500 variants): the above, all 120 orders of the five outer declarations,
   type extracted before the range test (moves it out of the block: wrong), the loop as an
   inline shared with func_00147B90 (72.3%). */
//@ func_0014DBB0 0x14dbb0
//== best
void func_0014DBB0(T147Inst2 *p, T147Anm *a, u32 lo, u32 hi, f32 t) {
    T147KeyHdr *h;
    u32 *k;
    u32 i;
    T147Bone *b;
    u32 w;
    f32 *q;
    u32 idx;
    u32 n;
    u32 cnt;
    if (a == NULL) {
        return;
    }
    if ((s8)p->b1 && p->f1F4 != NULL) {
        b = p->f1F4;
    } else {
        b = p->f1F0;
    }
    h = a->f0;
    k = h->keys;
    for (i = 0; i < h->f4; i++) {
        w = *k;
        idx = w & 0xFF;
        n = (w >> 13) & 7;
        q = (f32 *)(k + 1);
        cnt = (w >> 18) & 0x3FFF;
        if (lo <= idx && idx <= hi) {
            u32 type = (w >> 8) & 0x1F;
            f32 v;
            T147Bone *e;
            if (n == 0) {
                v = 0.0f;
            } else if (n == 1) {
                v = q[0];
            } else {
                int j;
                f32 prev = 0.0f;
                f32 *s;
                f32 u, u2;
                for (j = 0; q[j] <= t; j += n) {
                    prev = q[j];
                }
                s = &q[j];
                u = (t - prev) / (s[0] - prev);
                u2 = u * u;
                v = s[4] + (s[1] * (u * u2) + s[2] * u2 + u * s[3]);
            }
            e = &b[idx];
            e->f68 = 1;
            switch (type) {
            case 0: e->v10.x = v; break;
            case 1: e->v10.y = v; break;
            case 2: e->v10.z = v; break;
            case 3: e->v00.x = v; break;
            case 4: e->v00.y = v; break;
            case 5: e->v00.z = v; break;
            }
        }
        k = (u32 *)q + n * cnt;
    }
}
