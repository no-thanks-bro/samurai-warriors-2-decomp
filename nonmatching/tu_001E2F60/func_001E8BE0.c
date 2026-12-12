/* func_001E8BE0 (0x1E8BE0, 0x5E0, tu_001E2F60) - PARKED, batch 177. 48.9% (297 bad, 376 / 378);
 * 75.9% since batch 179 made this unit's static callees static in src (check_parked).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants nonmatching/tu_001E2F60/func_001E8BE0.c
 * The event's side-model set-up (caller tu_001DEA00 func_001E1210): when s->f00 & 1, count the
 * linked models (E2_EV->f68 bits below func_001DE9D0(E2_EV->fF0)), give up at three, set
 * E2_SET->n = cnt + 4 * n, func_001E3EE0(); then per model k of the event's fF0 bits: remember
 * the linked ones' four-slot rows (lk[2], cleared with `= {0}`), load id fF4[k] / f134[k]
 * (func_001E42A0 / 4310 / 4150 / 4730, func_001E4C10 recorded them) and the f70[k] file (f6C
 * bits, the tail of func_001E6390); then give each remembered row four free model slots, load
 * the linked models, set D_0039C5C8 and call func_001E8B70.
 * The instruction count is right (376 against 378) and the order of the blocks is the
 * original's; the low score is the diff's alignment after two early differences:
 *  - the original sets n = 0 (s0) in the delay slot of the `= {0}` clear loop, before the flag
 *    test; MWCC sinks `int n = 0` below the test (declaration orders, a separate `n = 0;` after
 *    the test: no change);
 *  - the side index D_0039C5C0 stays in t0 from the first loop's end test through the second
 *    loop (no reload), and the second loop's D_00582670 / D_00582340 bases are hoisted out of
 *    both loops; ours reloads the side at the second loop and keeps the bases inside.
 * Found: func_001E4310 returns u16 (the caller masks its result with 0xFFFF; src changed from
 * u8 in batch 177, the unit still matches); the accessor inlines with u16 parameters change
 * nothing here (the loop counter is a u16 register, re-masked anyway).
 * 3 runs (14 forms). Untried: the second loop as `for (j = 0; j < 2 && lk[j]; j++)`, the side
 * read into a local before the first loop (the original's t0), the first part as `if (s->f00 &
 * 1) { ... }` around everything. */
u16 func_001E4150(u16 id);
void func_001E4730(u16 k, u16 id, int a);
int func_001DE9D0(int n);
static inline u32 e2_bit1(u16 k) {
    return 1 << k;
}
static inline u16 *e2_lkp(u16 k) {
    return E2_SET->f30[k];
}
static inline u16 e2_f4(u16 k) {
    return E2_EV->fF4[k];
}
static inline u16 e2_f134(u16 k) {
    return E2_EV->f134[k];
}
static inline void e2_mdl(u16 k) {
    E2O10 *o = &E2_SET->f08[k];
    func_00147F60(o);
    func_00147F80(E2_EV->f70[k], o);
    E2_SET->f14[k] = 0;
    E2_SET->f24[k] |= 0x20;
}
//@ func_001E8BE0 0x1E8BE0
//== best
void func_001E8BE0(E2Scr *s) {
    int n = 0;
    u16 *lk[2] = {0};
    int cnt;
    u16 k;
    u16 **w;
    u32 bit;
    u16 u;
    u16 v;
    int j;
    int c;
    int i;
    if (!(s->f00 & 1)) {
        return;
    }
    
    cnt = func_001DE9D0(E2_EV->fF0);
    for (k = 0; k < cnt; k++) {
        if (e2_lnk(k)) {
            n++;
        }
    }
    if (n >= 3) {
        return;
    }
    E2_SET->n = cnt + n * 4;
    func_001E3EE0();
    w = lk;
    for (k = 0; k < E2_SET->n; k++) {
        bit = 1 << k;
        if (bit & E2_EV->fF0) {
            if (bit & E2_EV->f68) {
                *w++ = E2_SET->f30[k];
            }
            u = func_001E4310(func_001E42A0(E2_EV->fF4[k]));
            v = func_001E4150(E2_EV->f134[k]);
            func_001E4730(k, u, v);
            if (bit & E2_EV->f6C) {
                E2O10 *o = &E2_SET->f08[k];
                func_00147F60(o);
                func_00147F80(E2_EV->f70[k], o);
                E2_SET->f14[k] = 0;
                E2_SET->f24[k] |= 0x20;
            }
        }
    }
    for (j = 0; j < 2; j++) {
        if (lk[j] == NULL) {
            break;
        }
        c = 0;
        for (k = 0; k < E2_SET->n; k++) {
            u32 m = e2_bit1(k);
            if (!(m & E2_EV->fF0)) {
                lk[j][c] = k;
                c++;
                E2_EV->fF0 |= m;
                if (c >= 4) {
                    break;
                }
            }
        }
    }
    for (k = 0; k < E2_SET->n; k++) {
        if (e2_lnk(k)) {
            u = func_001E4310(func_001E42A0(e2_f4(k)));
            v = func_001E4150(e2_f134(k));
            for (i = 0; i < 4; i++) {
                func_001E4730(E2_SET->f30[k][i], u, v);
            }
        }
    }
    D_0039C5C8[0] = 0x20;
    D_0039C5C8[3] = 0x50;
    D_0039C5C8[1] = 0x20;
    D_0039C5C8[2] = 0x20;
    func_001E8B70();
}
