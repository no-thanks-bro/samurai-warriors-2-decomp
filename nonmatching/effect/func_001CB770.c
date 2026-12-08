/* func_001CB770 - NON-MATCHING (moved out of staging/effect.c's `#if 0` block in batch 40).
 * best 61.8% (56 bad) since batch 139: batch 138's pragma sweep - `#pragma opt_lifetimes off` around the
 * function (staging/fixes/effect__func_001CB770.c, applied here); without the two pragma lines it is the
 * older score below. If it matches one day, keep a comment saying the pragma matched it.
 * Score: 58.2% (67 bad, orig 110 / comp 110), re-scored batch 40 in src/effect.c.
 * Residual: register colouring after the loop forms (the original strength-reduces both
 * vu0CopyVector copy loops, one IV per address) and the prologue schedule.
 * Uses the types / prototypes / inlines of src/effect.c (FxSub, FxView, FxVtx; the three
 * static callees are defined after it there, hence the forward declarations): run
 *   tools/dk.sh python3 tools/mwcc_try.py src/effect.c -f func_001CB770 --variants scratch_x/v.c
 * with this file's text after a `//== try` line. */
/* PARKED (batch 38, 7 runs): best 58.2% (67 bad, 110 / 110 insns), this explicit-IV form.
 * Residual: register colouring (v / w in t1 / t0 instead of t0 / a3, c / o2 in s0 / s1, the
 * loop-4 IVs) and the prologue schedule. Learned: the original strength-reduces both copy
 * loops (one IV per address, offset 0) although they use the vu0CopyVector asm (a2); with the
 * helper and indexed C MWCC does no loop optimisation at all here (index recomputed per
 * iteration, as in 1CC370), plain struct copies are fully unrolled (rolled with
 * opt_unroll_loops off, but offsets folded and v1 as the copy register: 50.9%). */
static void func_001CB930(FxSub *s, FxVtx *o, u32 f);
static void func_001CC1C0(FxVtx *o, FxSub *s, int f, f32 k);
static void func_001CC290(FxVtx *o, int f, f32 k);
#define FXV_W(v, o) (*(int *)((v)->b + (o)))  /* flag words at FxView + 0x50..0x5C */
#define CB770_TAIL \
    { \
        f32 x = s->f290 / 2.0f; \
        h = s->f294 / 2.0f; \
        o[1].v.x = x; \
        o[1].v.y = h; \
        o[1].v.z = 0.0f; \
    } \
    for (i = 1, sv = &o[1].v, dv = &o[2].v; i < 4; i++, dv += 3) { \
        vu0CopyVector(dv, sv); \
    } \
    func_001CB930(s, o, f); \
    func_001CC1C0(o, s, c | 0x10A, s->f2A0); \
    func_001CC290(o, f | 2, h); \
    sc = o->c; \
    dc = o2->c; \
    sv = &o[1].v; \
    ss = (Vec *)&o[0].s; \
    dv = &o2[1].v; \
    ds = (Vec *)&o2[0].s; \
    for (i = 0; i < 4; i++, sv += 3, dv += 3, ss += 3, ds += 3, sc++, dc++) { \
        vu0CopyVector(dv, sv); \
        vu0CopyVector(ds, ss); \
        *dc = *sc; \
    }
#define CB770_FLAGS \
    FXV_W(v, 0x50) = FXV_W(w, 0x50) = (f & 4) != 0; \
    FXV_W(v, 0x54) = FXV_W(w, 0x54) = (f & 8) != 0; \
    FXV_W(v, 0x58) = FXV_W(w, 0x58) = (g & 0x400000) != 0; \
    FXV_W(v, 0x5C) = FXV_W(w, 0x5C) = (f & 0x80000000) != 0;
#pragma push
#pragma opt_lifetimes off
//@ func_001CB770 0x1cb770
void func_001CB770(FxSub *s) {
    u32 f = s->f270;
    int g = s->f274;
    int c = s->f278;
    FxView *v = &s->view[SPR(int, 0x150)];
    FxView *w = &s->view[SPR(int, 0x150) ^ 1];
    FxVtx *o = (FxVtx *)(v->b + 0x60);
    FxVtx *o2 = (FxVtx *)(w->b + 0x60);
    u32 i;
    f32 h;
    Vec *sv, *dv, *ss, *ds;
    int *sc, *dc;
    CB770_FLAGS
    CB770_TAIL
}
#pragma pop
