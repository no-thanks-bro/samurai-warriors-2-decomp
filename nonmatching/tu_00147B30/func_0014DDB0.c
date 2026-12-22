/* func_0014DDB0 (0x14DDB0, 0x5E0, tu_00147B30) - PARKED, batch 177: 78.3% (88 bad, 374 of 374 insns).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00147B30.c --variants nonmatching/tu_00147B30/func_0014DDB0.c
 * Bone group k's key streams at time t (caller func_0014DD70 region, flag 0: u 1.0, t1 = t2, w1 = w2).
 * flag != 0: one evaluation at t, bones lo..hi only (the twin func_0014DBB0's loop); flag 0:
 * three evaluations (t, t1, t2), blended v*(1-w1)+v1*w1, v*(1-w2)+v2*w2, then by u; for the
 * rotation channels (type < 3) each step is wrapped into -PI..PI (ModelManager's wrap_pi).
 * The bones are &p->f1F0[47] (0x1490 = 47 * 0x70) or NULL. Jump tables: the flag-0 loop's
 * jtbl_00376DB0 comes first, the flag loop's jtbl_00376DD0 second; they follow the unit's range
 * (0x376D50-0x376DB0 since batch 305, which put in the twin func_0014DBB0): widen it to 0x376DF0.
 * Lead (study 318 Part C, not tried here): what matched the twin - a second name of an enum type
 * for the switch value (`u32 type; T147Ty ty;`), the upper bound as `!(hi < idx)`, the key order
 * idx, n, cnt, q - in both loops.
 * What helped (70.9% -> 78.3%, 6 runs, 50 forms): the blend products written second-first
 * (`v * (1.0f - w1) + v1 * w1` gives the original's `mula v1, w1` first); r2 its own local in
 * the non-wrap arm; the wrap as a ternary `PI < a ? a - 2PI : (a <= -PI ? 2PI + a : a)`.
 * Residual: (1) the wrap's lower test: the original `c.lt.s -PI, a; bc1t`, ours `c.le.s a, -PI;
 * bc1f` (same layout; `!(-PI < a) ?` / `(-PI < a) == 0 ?` / `!(a > -PI) ?` / an if-return and an
 * int flag swap the arms instead, 73-75%); (2) the twin's residuals: the upper bound `sltu t7,
 * hi, idx` (ours `sltu at`) and w / cnt / type registers; (3) the flag-0 loop keeps the key
 * pointer and q in one register (t2, `addiu t2, t2, 4`), ours in two (kp++ / (f32 *)kp forms:
 * 77.3%). */
//@ func_0014DDB0 0x14DDB0
//== best
static inline f32 t147_wrap(f32 a) {
    return 3.1415927f < a ? a - 6.2831855f : (a <= -3.1415927f ? 6.2831855f + a : a);
}
static inline f32 t147_key(f32 *q, u32 n, f32 t) {
    f32 v;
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
    return v;
}
static inline T147Bone *t147_bn(T147Inst2 *p) {
    T147Bone *b;
    if (p->f1F0 != NULL) {
        b = &p->f1F0[47];
    } else {
        b = NULL;
    }
    return b;
}

void func_0014DDB0(T147Inst2 *p, T147Anm *a, int k, int flag, f32 t, f32 u, f32 t1, f32 t2,
                   f32 w1, f32 w2) {
    T147KeyHdr *h;
    u32 *kp;
    u32 i;
    T147Bone *b;
    u32 w;
    f32 *q;
    u32 idx;
    u32 n;
    u32 cnt;
    u32 lo;
    u32 hi;
    if (a == NULL) {
        return;
    }
    switch (k) {
    case 0:
        lo = 0;
        hi = 7;
        break;
    case 1:
        lo = 8;
        hi = 13;
        break;
    case 2:
        lo = 14;
        hi = 15;
        break;
    default:
        lo = 0;
        hi = 0;
        break;
    }
    if (flag) {
        b = t147_bn(p);
        h = a->f0;
        kp = h->keys;
        for (i = 0; i < h->f4; i++) {
            w = *kp;
            idx = w & 0xFF;
            n = (w >> 13) & 7;
            q = (f32 *)(kp + 1);
            cnt = (w >> 18) & 0x3FFF;
            if (lo <= idx && idx <= hi) {
                u32 type = (w >> 8) & 0x1F;
                f32 v = t147_key(q, n, t);
                T147Bone *e = &b[idx];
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
            kp = (u32 *)q + n * cnt;
        }
    } else {
        b = t147_bn(p);
        h = a->f0;
        kp = h->keys;
        for (i = 0; i < h->f4; i++) {
            u32 type;
            f32 v, v1, v2, r1, r2, r;
            w = *kp;
            idx = w & 0xFF;
            type = (w >> 8) & 0x1F;
            q = (f32 *)(kp + 1);
            n = (w >> 13) & 7;
            cnt = (w >> 18) & 0x3FFF;
            v = t147_key(q, n, t);
            v1 = t147_key(q, n, t1);
            v2 = t147_key(q, n, t2);
            if (type < 3) {
                r1 = t147_wrap(v * (1.0f - w1) + v1 * w1);
                r = t147_wrap(v * (1.0f - w2) + v2 * w2);
                r = t147_wrap(r1 * (1.0f - u) + r * u);
            } else {
                r1 = v * (1.0f - w1) + v1 * w1;
                r2 = v * (1.0f - w2) + v2 * w2;
                r = r1 * (1.0f - u) + r2 * u;
            }
            if (lo <= idx && idx <= hi) {
                T147Bone *e = &b[idx];
                e->f68 = 1;
                switch (type) {
                case 0: e->v10.x = r; break;
                case 1: e->v10.y = r; break;
                case 2: e->v10.z = r; break;
                case 3: e->v00.x = r; break;
                case 4: e->v00.y = r; break;
                case 5: e->v00.z = r; break;
                }
            }
            kp = (u32 *)q + n * cnt;
        }
    }
}
