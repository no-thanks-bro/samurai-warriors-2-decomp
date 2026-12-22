/* func_001D34B0 (tu_001D34B0, 0x238): the damage of attacker p's hit (or nobody's) on o, and the
   gauge a kind-4 attacker drains from o.
   The damage comes from func_0020E140; the motion's flag 0x20000000 is copied to the entry's
   0x80000; in a cut-scene state only the effect 5 starts. A kind-4 attacker takes twice its level
   off the gauge (to 1 at least).

   MATCH (batch 310, 142 / 142; parked at 95.1% since batch 264). What decided it: the clamp is an
   inline with two s16 parameters around a MIN inline with int parameters and an s16 result, used
   twice. func_001D37B0's t1d3_life (the item's lead) gives 85.4% here.
   Edits outside the function: none (three new inlines above it; no data range, linkage, prototype
   or #include change). Drop the unit's NON-MATCHING marker and nonmatching/tu_001D34B0/. */

//@ func_001D34B0 0x1d34b0
/* the lower of a and b */
static inline s16 t1d3_lower(int a, int b) { return a < b ? a : b; }
/* n clamped to 0 .. max */
static inline s16 t1d3_clamp(s16 n, s16 max) {
    return t1d3_lower(max, n) > 0 ? t1d3_lower(max, n) : 0;
}
/* set the gauge to n, clamped, and raise the high mark */
static inline void t1d3_gauge(T1D3Life *l, s16 n) {
    l->f2 = t1d3_clamp(n, l->f0);
    if (l->f4 < l->f2) {
        l->f4 = l->f2;
    }
}
//== fix
int func_001D34B0(Chara *o, Chara *p, T1D3Mot *m, QVec *pos) {
    int tmp = 0;
    T1D3E *t;
    T1D3E *e = T1D3_E(o->f178);
    T1D3Life *l = &e->f80;
    int h;
    s16 v;
    if (p) {
        t = T1D3_E(p->f178);
    } else {
        t = NULL;
    }
    h = (s16)func_0020E140(t, e, m, t == NULL ? 5 : 0, 0, 0, 0, &tmp);
    if (m->f2C & 0x20000000) {
        e->fBC |= 0x80000;
    } else {
        e->fBC &= ~0x80000;
    }
    if (D_004E2F70[0] & 0x14280000) {
        SPR(int, 0xD60) = 1;
        func_001CE920(5, &o->f90, NULL, 8, o->f14E);
        return h;
    }
    if (p && p->f17E == 4 && !(t->fB8 & 2)) {
        v = l->f2;
        v -= (s16)(p->f17F * 2);
        if (v <= 0) {
            v = 1;
        }
        t1d3_gauge(l, v);
    }
    return h;
}
