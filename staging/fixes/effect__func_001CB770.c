/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_001CB770 (0x1cb770, effect) -- NOT A MATCH. Parked attempt: nonmatching/effect/func_001CB770.c (fragment form, best `fragment`), plain 58.2% (67 bad).
   61.8% (56 bad).
   Versions: `fix` = #pragma opt_lifetimes off; `plain` = the parked best unchanged.
   Each pragma version is the function between `#pragma push` / `#pragma <name> <value>` /
   `#pragma pop` (the setting only for this function).
   Check (against the unit, in place of its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants staging/fixes/effect__func_001CB770.c
     -> fix   diff    56 bad  comp 110   61.8%
     -> plain diff    67 bad  comp 110   58.2%
   Apply (NOT A MATCH): make `fix` the parked file's `//== best` (or the standalone file's
   definition) with its new score, keep the old best as another version; delete this file. */
//@ func_001CB770 0x1cb770
//== fix
#pragma push
#pragma opt_lifetimes off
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

//== plain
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
