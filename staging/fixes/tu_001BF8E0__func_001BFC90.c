/* func_001BFC90 (tu_001BF8E0, 0x3C4) - MATCH, batch 288 (study): the parked file's version g with the declarations of pos and g swapped (`u32 f; u32 g; int k; QVec *pos;`): tools/regwhatif.py said swap r37 (pos) / r39 (g), both multi-definition locals that keep declaration order; g's later version (after batch 198's 720-order sweep, which had no g) was never put before pos. Orders 0321 / 3021 / 3201 / 3210 of (f, pos, k, g) match. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001BF8E0.c --variants staging/fixes/tu_001BF8E0__func_001BFC90.c */
/* func_001BFC90 (0x1BFC90, 0x3C4) -- PARKED, batch 198: best 95.4% (11 bad, version g).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001BF8E0.c --variants nonmatching/tu_001BF8E0/func_001BFC90.c --short
   (the types T1BFU / T1BFE / T1BFRec / T1BFLife and the inlines are in src/tu_001BF8E0.c).
   Makes a pool entry (func_001BF920) for unit t: at src's character position (src != NULL) or at
   t's cell centre (func_001914B0 of f30 / f28); refuses when the cell is taken (func_00190910) and
   src carries no 0xC flag; sets the entry's record r = D_004C7850[0] + (k + 0x23C) with k the kind
   byte of src's record / t's f08 record, the life block f80 from r's s16 stats (clamped 1..1000,
   1..300) and the two f32 scales 0.1 * f16 / f18 clamped 1..24; places the character, copies the
   flag 0x800 from src and marks the entry 0x401.
   Exact: everything but three registers. Diff class: register numbering. The original keeps the
   position pointer pos in s5 and the two flag values (src->fB8 & 0xC before the cell test, the
   0x401 | 0x800 after it) both in s0; ours puts pos in s0 and the flags in s1 / s5. pos is numbered
   last whatever its declaration place (720 orders of pos / f / cell / e / k / c tried: all <= 90%,
   pos stays s0), as if it were a later web or an optimiser value; the original numbers it among
   the first real locals. A second variable g for the 0x401 flags (instead of reusing f) took the
   score from 90.0% to 95.4% (k / c then right in s4).
   func_001659B0 takes an int third parameter since batch 197 (include/tu_001652F0.h): the
   call passes k without `andi 0xFF` (the u8 form costs one `andi`); the local renamed
   prototype of batch 198 is gone.
   Tried (8 runs + the pragma sweep, 57 settings, nothing better): declaration orders (120 + 720),
   s16 v local vs direct loads for the f80 block, a chained / local direction store (c->m.f58,
   c->f50.y), statement order inside both branches (pos / f, f / pos), f and g as one or two
   variables, g declared first / last, pos = &xz and f = 0 before the if (with &xz or pos as the
   func_001914B0 argument).
   Next idea: pos as a different kind of value (a QVec * cast of an int address, a block-local in
   each branch with a shared variable after, or the else branch first: `if (src == NULL)`); or f as
   an int / u8 with the 0xC mask.
*/
//@ func_001BFC90 0x1BFC90
//== fix
T1BFE *func_001BFC90(T1BFU *t, T1BFE *src) {
    QVec xz;
    T1BFE *e;
    int cell;
    u32 f;
    u32 g;
    int k;
    QVec *pos;
    T1BFRec *r;
    T1BFLife *l;
    Chara *c;
    s16 v;
    f32 d;
    if (src != NULL) {
        pos = &src->f14->f40;
        f = src->fB8 & 0xC;
    } else {
        func_001914B0(&xz, (t->flags & 0x20000) ? &t->f30 : &t->f28);
        pos = &xz;
        f = 0;
    }
    cell = func_00190910(pos, 8);
    if (cell && !f) {
        return NULL;
    }
    e = func_001BF920();
    if (e == NULL) {
        return NULL;
    }
    e->fBC = 0;
    e->fB8 = 0;
    g = 0x401;
    if (src != NULL) {
        k = src->f68->f08;
    } else if (t->f08 != NULL) {
        k = t->f08->f08;
    } else {
        k = 0;
    }
    r = &((T1BFRec *)D_004C7850[0])[k + 0x23C];
    l = &e->f80;
    e->f68 = r;
    v = r->f0C;
    e->f80.f0 = v;
    e->f80.f4 = v;
    e->f80.f2 = v;
    v = r->f0E;
    e->f80.f6 = v;
    l->f8 = T1BF_MAX((s16)MIN(v, 0), 0);
    l->fA = T1BF_MAX(T1BF_MIN(r->f10, 1000), 1);
    l->fC = T1BF_MAX(T1BF_MIN(r->f12, 1000), 1);
    l->fE = T1BF_MAX(T1BF_MIN(r->f14, 300), 1);
    l->f10 = t1bf_fmax(t1bf_fmin(0.1f * r->f16, 24.0f), 1.0f);
    l->f14 = t1bf_fmax(t1bf_fmin(0.1f * r->f18, 24.0f), 1.0f);
    func_001C0880(e);
    e->fBC &= 0xFFF8003F;
    e->f7D = 0;
    c = e->f14;
    func_001659B0(c, t->f79, k);
    d = t->f20;
    c->m.f58 = d;
    c->m.b9C_0 = 0;
    c->f50.y = d;
    func_001659F0(c, pos);
    func_0020FB30(e, pos);
    e->f30 = e->f18;
    if (src != NULL) {
        if (src->fB8 & 0x800) {
            g |= 0x800;
        }
        e->fB8 |= g;
        if (!cell) {
            func_0016AF70(src->f14, c, 1);
        }
    } else {
        if (e->f08 != NULL) {
            e->fBC &= ~2;
        }
        e->f08 = NULL;
        e->fB8 |= 0x401;
    }
    return e;
}
