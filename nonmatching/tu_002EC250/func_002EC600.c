/* func_002EC600 (0x2EC600, 0x3A0, tu_002EC250) - PARKED, batch 159. Best 88.8% since batch 165 (27 bad, 232 / 230; 83.2% in batch 159);
 * the pragma sweep changes nothing (every setting 83.2%).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_002EC250.c --variants nonmatching/tu_002EC250/func_002EC600.c
 * Poses the figure: matrix = rotation / position (vu0Micro50) times scale; copies it to the
 * model; when the model has more than 0x1A bones of group 0, sets bones 0x1A..0x2E from the
 * motion keys of MotionManager.c's D_004C45B0 at frame 0 (a copy of tu_00147B30's
 * func_00147D80 decoder with a bone filter and a 6-way switch: v10.x/y/z, v00.x/y/z;
 * jtbl_0038F4F0); then the motion f8C at f88, and the same for every big weapon.
 * Exact: all but the key loop's temporaries. Everything outside the loop, the integer
 * registers h v0 / bones v1 / counter a0 / jtbl a2 / p a3 / constant 1 t0 and the order of the
 * loop are right. Left: the original extracts the type `(w >> 8) & 0x1F` inside the bone
 * block (srl after the 0x2F test, into t5) and keeps w in t4 (q t1, cnt t2, j t4, FPRs
 * prev f2 / u2 f3 / s[1..3] f1 f4 f5); here the type is extracted at the top (two more
 * instructions) and w is t1. Moving the type into the block (as a statement, an expression of
 * the switch, or an inline taking it) flips the whole colouring back (o s0, h a1, constant 1
 * v0: 54%), so it is a colouring-order effect, not a spelling of the type line.
 * What it took: `> 0x1A` (slti at; `>= 0x1B` gives slti v0), the decoder as an inline with
 * t as a parameter (0.0f - prev as a sub.s, not a neg.s), `T2ecAnm *const a` block-local
 * for D_004C45B0 (the lui/addiu/lw 0 of the original; a plain cast folds into lw %lo), the
 * func_00147D80 style (all locals declared at the top of the inline, u32 counter; that moved
 * the colouring from 54% to 83%), `extern u8 D_004C45B0[]` as in MotionManager.c.
 * Tried without a change: every order of the five per-key declarations (120), enum / int /
 * u32 counters, the bone-count test inside the inline, parameter orders, the weapon loop
 * inline or direct, the store switch as an inline (loses the jump table: 220).
 * Batch 165 (2 runs, 20 versions): the type at the top / at the bone block's start / before the
 * store / as the switch expression / as a block-local `u32 type = ...` in the bone block: every
 * form other than "at the top" gives the 54% colouring (there o takes s0 and the weapon counter
 * s1 - the whole function's numbering shifts, not only the key loop). The FPR side differs in
 * both colourings the same way (original: prev f2, s[0] - prev f1, t - prev f0, u2 f3, s[1] f4,
 * s[3] f5; ours prev f1, f0 / f1 swapped, u2 f5, s[1] f3, s[3] f4) - in the original the divisor
 * and s[1] / s[3] are numbered after u2, so the polynomial was probably written in another form
 * than func_00147D80's (untried: u2 as a CSE of `u * u`, the divisor first in its own statement).
 * Batch 165 run 3 (27 versions on the polynomial): `d = s[0] - prev; u = (t - prev) / d;` and
 * the powers as `u * (u * u)` / `u * u` (no u2 local) give the original's FPRs exactly: 88.8%
 * (version best; the old form is version b159). Left: only the type extraction. At the top it
 * is computed first (srl 8 into t4; one nop more in each branch delay); in the bone block (as
 * a statement before `if (n == 0)` or before the store, 16 versions of run 4 with the k / n /
 * q / cnt orders) it gives 230 instructions but the 58% colouring: o in s0, the constant 1 in v0,
 * the jump table in t1 - the whole function's numbering moves, as if w's longer life gave the
 * key loop's webs other numbers. Lead: the block-form with o / the constant 1 numbered as in
 * the original (a later web for o? the jump table hoist), not the key loop itself. */
//@ func_002EC600 0x2ec600
//== best
static inline void t2ec_keys(T2ecBone *bones, T2ecAnm *a, f32 t) {
    T2ecKeys *h = a->f0;
    u32 *p = h->keys;
    u32 i;
    u32 w;
    f32 *q;
    u32 n;
    u32 type;
    u32 cnt;
    f32 v;
    u32 k;
    for (i = 0; i < h->f4; i++) {
        w = *p;
        k = w & 0xFF;
        type = (w >> 8) & 0x1F;
        n = (w >> 13) & 7;
        q = (f32 *)(p + 1);
        cnt = (w >> 18) & 0x3FFF;
        if (k >= 0x1A && k < 0x2F) {
            T2ecBone *b;
            if (n == 0) {
                v = 0.0f;
            } else if (n == 1) {
                v = q[0];
            } else {
                int j;
                f32 prev = 0.0f;
                f32 *s;
                f32 u, d;
                for (j = 0; q[j] <= t; j += n) {
                    prev = q[j];
                }
                s = &q[j];
                d = s[0] - prev;
                u = (t - prev) / d;
                v = s[4] + (s[1] * (u * (u * u)) + s[2] * (u * u) + u * s[3]);
            }
            b = &bones[k];
            b->f68 = 1;
            switch (type) {
            case 0: b->v10.x = v; break;
            case 1: b->v10.y = v; break;
            case 2: b->v10.z = v; break;
            case 3: b->v00.x = v; break;
            case 4: b->v00.y = v; break;
            case 5: b->v00.z = v; break;
            }
        }
        p = (u32 *)q + n * cnt;
    }
}
static inline void t2ec_wps(T2ecObj *o) {
    T2ecIdx i;
    T2ecWp *w;
    T2ecMi *mi;
    for (i = 0; i < 4; i++) {
        w = &o->w[i];
        if (w->b0 && w->big && (mi = w->mdl) != NULL) {
            func_0014DD70(mi, w->f60, w->f64);
            func_0014DA90(mi);
            func_0014D760(mi, 3);
        }
    }
}
void func_002EC600(T2ecObj *o) {
    QVec m[4];
    vu0UnitMatrix(m);
    m[0].x = o->f40.x;
    m[1].y = o->f40.y;
    m[2].z = o->f40.z;
    vu0Micro50(o->m, &o->f50, &o->f60);
    vu0MulMatrix(o->m, o->m, m);
    o->f80->b2 = 0;
    vu0CopyMatrix(o->f80->m1A0, o->m);
    if (o->f80->f1E8->f29 > 0x1A) {
        T2ecAnm *const a = (T2ecAnm *)D_004C45B0;
        t2ec_keys(o->f80->f1F0, a, 0.0f);
    }
    func_0014DD70(o->f80, o->f8C, o->f88);
    func_0014DA90(o->f80);
    if (o->f70 == 0x3C) {
        func_0014D760(o->f80, 1);
    } else {
        func_0014D760(o->f80, 0);
    }
    if (o->f74 < 0x85) {
        t2ec_wps(o);
    }
}
//== b159
static inline void t2ec_keys(T2ecBone *bones, T2ecAnm *a, f32 t) {
    T2ecKeys *h = a->f0;
    u32 *p = h->keys;
    u32 i;
    u32 w;
    f32 *q;
    u32 n;
    u32 type;
    u32 cnt;
    f32 v;
    u32 k;
    for (i = 0; i < h->f4; i++) {
        w = *p;
        k = w & 0xFF;
        type = (w >> 8) & 0x1F;
        n = (w >> 13) & 7;
        q = (f32 *)(p + 1);
        cnt = (w >> 18) & 0x3FFF;
        if (k >= 0x1A && k < 0x2F) {
            T2ecBone *b;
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
            b = &bones[k];
            b->f68 = 1;
            switch (type) {
            case 0: b->v10.x = v; break;
            case 1: b->v10.y = v; break;
            case 2: b->v10.z = v; break;
            case 3: b->v00.x = v; break;
            case 4: b->v00.y = v; break;
            case 5: b->v00.z = v; break;
            }
        }
        p = (u32 *)q + n * cnt;
    }
}
static inline void t2ec_wps(T2ecObj *o) {
    T2ecIdx i;
    T2ecWp *w;
    T2ecMi *mi;
    for (i = 0; i < 4; i++) {
        w = &o->w[i];
        if (w->b0 && w->big && (mi = w->mdl) != NULL) {
            func_0014DD70(mi, w->f60, w->f64);
            func_0014DA90(mi);
            func_0014D760(mi, 3);
        }
    }
}
void func_002EC600(T2ecObj *o) {
    QVec m[4];
    vu0UnitMatrix(m);
    m[0].x = o->f40.x;
    m[1].y = o->f40.y;
    m[2].z = o->f40.z;
    vu0Micro50(o->m, &o->f50, &o->f60);
    vu0MulMatrix(o->m, o->m, m);
    o->f80->b2 = 0;
    vu0CopyMatrix(o->f80->m1A0, o->m);
    if (o->f80->f1E8->f29 > 0x1A) {
        T2ecAnm *const a = (T2ecAnm *)D_004C45B0;
        t2ec_keys(o->f80->f1F0, a, 0.0f);
    }
    func_0014DD70(o->f80, o->f8C, o->f88);
    func_0014DA90(o->f80);
    if (o->f70 == 0x3C) {
        func_0014D760(o->f80, 1);
    } else {
        func_0014D760(o->f80, 0);
    }
    if (o->f74 < 0x85) {
        t2ec_wps(o);
    }
}
