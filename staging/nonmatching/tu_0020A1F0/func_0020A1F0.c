/* func_0020A1F0 (tu_0020A1F0, 0x1E0): PARKED by batch 236 - best 93.2% (register only: the
   life block pointer and the clamped quarter swap a0 / a1). A --variants file against
   staging/tu_0020A1F0.c (later the unit's C file):
   tools/dk.sh python3 tools/mwcc_try.py staging/tu_0020A1F0.c --variants staging/nonmatching/tu_0020A1F0/func_0020A1F0.c

   Best: "best" 93.2% (8 bad of 118, same length) - the original keeps l = &t->f80 in a1 (the
   register of the dead player index) and MIN(l->f0 / 4, 50) in a0 (then the item kind k,
   also a0); ours gives l a0 and the quarter a1. Everything else is exact.
   What made it (81.4% -> 93.2%): the player index with branches (`if (fB8 & 0x20) k = 0;
   else k = 1;` is turned into sltu / xori unless opt_rebuildconditionals is off, any form:
   if / else, ?:, an inline's return); the life test as tu_0020ABD0.c's materialised boolean
   (T20ABool cast: slt v1; beqz v1) with MIN as a ?: (the lh in both delay slots); the switch
   on rand16() & 3 (no 0xFFFF mask) with default: return.
   Tried (8 runs + one pragma_variants run, --set core: nothing above 93.2%): l as a local or
   an inline argument or inside an inline on t, q into k, `MIN(..) > l->f2`, declaration
   orders, the test in an int / enum-returning inline. Not tried: the seed as one expression
   (T20A1_RAND16, which fixed func_0020A5E0's registers). */
//@ func_0020A1F0 0x20a1f0
static inline T20A1Bool t20a1_lowe(T20A1E *t) {
    T20A1Life *l = &t->f80;
    return l->f2 < MIN(l->f0 / 4, 50);
}
//== best
#pragma push
#pragma opt_rebuildconditionals off
void func_0020A1F0(T20A1E *e)
{
    T20A1E *t;
    T20A1Life *l;
    int k;
    if (e->f78 > 0) {
        return;
    }
    t = T20A1_E((e->fB8 & 0x20) ? 0 : 1);
    if (t->fB8 & 2) {
        e->fBC &= ~0x40000;
        t20a1_stop(e->f14);
        t20a1_state(e, 0);
        return;
    }
    if (t20a1_lowe(t)) {
        k = 0;
    } else {
        switch (t20a1_rand16() & 3) {
        case 0:
            k = 8;
            break;
        case 1:
            k = 9;
            break;
        case 2:
            k = 10;
            break;
        case 3:
            k = 12;
            break;
        default:
            return;
        }
    }
    func_002561A0(k, t->f14);
    e->fBC &= ~0x40000;
    t20a1_stop(e->f14);
    t20a1_state(e, 0);
}

#pragma pop
