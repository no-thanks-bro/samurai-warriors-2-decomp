/* func_001C0380 (0x1C0380, 0x4F4) -- PARKED, batch 198: best 93.1% (23 bad of 317, comp 315),
   6 runs (a gen_variants template; the chosen parts are written out below) + the pragma sweep
   (57 settings, nothing better).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001BF8E0.c --variants staging/nonmatching/tu_001BF8E0/func_001C0380.c --short
   Sets an entry's life block f80 for unit u from record r: max life a (f0), current life b
   clamped into 1..a (f2), f4 raised to f2 then set to MIN(f0, f2) clamped >= 0, f6 / f8 from
   r->f0E, attack / defence (fA / fC: u->f54 / f56 with entry flag 0x8000, else r->f10 / f12 times
   the scale func_001F45D0(u, 2) (1.0 with flags 0x6C) times func_001F9230(u->f7E) (1.0 without
   flag 0x80)) clamped 1..1000, fE = r->f14 clamped 1..300, f10 / f14 = 0.1 * r->f16 / f18
   clamped 1..24 (min.s / max.s). Called only by func_001C0930 (asm).
   What made it rise: r->f14 / f16 / f18 read into locals before `l->f0 = a` (the original loads
   them there; 88.7 -> 90.9%); attack / defence as int locals with `(s16)` at the clamp (the
   original truncates without extending; 90.9 -> 93.1%); the f2 clamp's operands as l->f0
   (forwarded from the store), not the parameter a.
   Left (two places, all registers / one load order): (1) the f2 clamp: the original selects the
   raw parameter register s1 in the inner MIN (compare on the extended copy a1) and compares
   `(s16)a1` (t1) in the outer one; ours uses a1 for both; the parameter a in the inner MIN gives
   that pattern but renumbers every s-register (l from s3 to s0, 72.9%); an s16 min inline
   (sc_ctrl.c's sc_lt16 form) rebuilt the whole block (47%); int parameters, MIN((s16)a, (s16)b)
   and e->f80 without l did not help. (2) `l->f4 = MAX(MIN(f0, f2), 0)`: the original loads f2
   before f0 (t0 / a1); MIN(l->f0, l->f2) and T1BF_MIN(l->f2, l->f0) both load f0 first.
   Next idea: the life block written through an inline taking (T1BFLife *, s16 max, s16 cur), or
   a block-local s16 copy of a for the inner MIN.
*/
//@ func_001C0380 0x1C0380
//== int_int_t_tf_tf
void func_001C0380(T1BFE *e, T1BFU *u, T1BFRec *r, s16 a, s16 b) {
    T1BFLife *l = &e->f80;
    f32 sc;
    f32 m;
    int atk;
    int def;
    s16 hp;
    f32 x;
    f32 y;
    s16 v;
    if (e->fB8 & 0x6C) {
        sc = 1.0f;
    } else {
        sc = func_001F45D0(u, 2);
    }
    if (e->fB8 & 0x80) {
        func_001F9230(u->f7E, &m);
    } else {
        m = 1.0f;
    }
    if (e->fB8 & 0x8000) {
        atk = u->f54;
        def = u->f56;
    } else {
        atk = m * (sc * r->f10);
        def = m * (sc * r->f12);
    }
    hp = r->f14;
    x = 0.1f * r->f16;
    y = 0.1f * r->f18;
    l->f0 = a;
    l->f2 = T1BF_MAX((s16)T1BF_MIN((s16)T1BF_MAX((s16)T1BF_MIN(b, l->f0), 1), l->f0), 0);
    if (l->f4 < l->f2) {
        l->f4 = l->f2;
    }
    l->f4 = T1BF_MAX((s16)T1BF_MIN(l->f2, l->f0), 0);
    v = r->f0E;
    l->f6 = v;
    l->f8 = T1BF_MAX((s16)MIN(v, 0), 0);
    l->fA = T1BF_MAX(T1BF_MIN((s16)atk, 1000), 1);
    l->fC = T1BF_MAX(T1BF_MIN((s16)def, 1000), 1);
    l->fE = T1BF_MAX(T1BF_MIN(hp, 300), 1);
    l->f10 = t1bf_fmax(t1bf_fmin(x, 24.0f), 1.0f);
    l->f14 = t1bf_fmax(t1bf_fmin(y, 24.0f), 1.0f);
}
