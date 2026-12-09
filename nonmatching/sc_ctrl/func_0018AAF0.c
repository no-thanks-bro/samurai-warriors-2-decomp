/* Score (batch 165, tools/check_parked.sh): best 8.2% today as a fragment against src/sc_ctrl.c (the 14% below was a pragma form). */
/* 2026-11-28 batch 39: pragma recipe (opt_loop_invariants / opt_unroll_loops / opt_propagation off, one variants run with sc_mc1 / sc_map_clr, plain and volatile flag) - no fit: 84-142 insns, best 14% (unroll off + volatile, 121 insns). The re-read of D_004E2F70 is a plain aliasing re-read after the sd stores through m->buf[b] (not a pragma effect); this needs the structural work the note below describes. */
/* func_0018AAF0 - NON-MATCHING (batch 33): about 8% (compiled 159 vs 102 insns), structure.
 * The original: one rolled 8-iteration loop over d->f1704[j] (a0 itself is the IV), the test
 * materialised as not / sltu / beqz (~k != 0), D_004E2F70 re-read every iteration (in the
 * beqz delay slot k is re-read too), per map: ent[k] 7 words (the two -1.0f stored with
 * sw a1 = int bits for map 0 but swc1 f0 for map 1), then for buf[0] / buf[1]: base +
 * k*0xF0 + 0x9EE0 and + 0x9EF0 as two registers, sd zero at 0 / 0x50 / 0xA0 of each.
 * Ours: the flag load is hoisted and the loop unswitched (plain global), or with a volatile
 * read the large offsets are split as base + 0x10000 with negative sd offsets, 6 bases.
 * Tried (3 runs): record pointer + rolled buffer loop (86 insns), direct p->r[k].s[s]
 * indexing with a buffer local, helpers per buffer, ~k / != -1 / int flag tests, pointer IV,
 * volatile flag read. Needed first: the exact shape of the 0x9EE0 record access.
 * func_0018ADD0 (keeps t5 / t6 across the call) waits for this one as static C.
 * Uses the types of src/sc_ctrl.c (ScMap, ScEnts.f1704); paste over the INCLUDE_ASM line.
 */
static inline void sc_map_clr(ScMap *m, u32 k) {
    ScMapEnt *e = &m->ent[k];
    u32 b;
    u32 s;
    e->f0 = 0;
    e->f4 = 0;
    e->f8 = 0;
    e->fC = 0;
    e->f10 = -1.0f;
    e->f14 = -1.0f;
    e->f18 = 0;
    for (b = 0; b < 2; b++) {
        ScMapRec *r = &m->buf[b]->r[k];
        for (s = 0; s < 3; s++) {
            r->s[s].a = 0;
            r->s[s].b = 0;
        }
    }
}

static inline void sc_mc1(ScMap *m, u32 k) {
    ScMapBuf *p;
    u32 s;
    m->ent[k].f0 = 0;
    m->ent[k].f4 = 0;
    m->ent[k].f8 = 0;
    m->ent[k].fC = 0;
    m->ent[k].f10 = -1.0f;
    m->ent[k].f14 = -1.0f;
    m->ent[k].f18 = 0;
    p = m->buf[0];
    for (s = 0; s < 3; s++) {
        p->r[k].s[s].a = 0;
        p->r[k].s[s].b = 0;
    }
    p = m->buf[1];
    for (s = 0; s < 3; s++) {
        p->r[k].s[s].a = 0;
        p->r[k].s[s].b = 0;
    }
}

#define F70V (*(volatile u32 *)D_004E2F70)
/* static: func_0018ADD0 keeps t5 / t6 live across the call */
//@ func_0018AAF0 0x18aaf0
static void func_0018AAF0(ScEnts *d) {
    u32 j;
    for (j = 0; j < 8; j++) {
        if (~d->f1704[j]) {
            sc_mc1(SC_MAP0, d->f1704[j]);
            if (F70V & 2) {
                sc_mc1(&D_0058DE30, d->f1704[j]);
            }
            d->f1704[j] = -1;
        }
    }
}

