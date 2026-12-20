/* func_0018AAF0 (sc_ctrl, 0x1A0) - MATCH, batch 294 Part D (study). The first of four fix files
 * for src/sc_ctrl.c, applied in address order: func_0018AAF0, func_0018AC90, func_0018ADD0,
 * func_0018B130 (each later one matches only with the earlier ones in place).
 * Linkage: static (callers func_0018ADD0 and the asm func_0018B1B0, both sc_ctrl); defined in place
 * of its INCLUDE_ASM line, the inline sc_map_clr above its //@ tag. No prototype is needed (it is
 * defined above its only C caller); if one is written it must be `static`.
 * Needs one header line: include/types.h GameState gets `u32 f44C0;` right after `GsGet
 * f4480[8];` (0x44C0 = D_004E2F70; layout-neutral, nothing uses sizeof(GameState)). The flag is
 * read as the member D_004DEAB0.f44C0: the u64 stores through the map buffers kill that load, so
 * it is re-read every pass as in the original (the incomplete array D_004E2F70[] is never killed:
 * hoisted, the loop unswitched - batch 42's finding for func_0018AC90).
 * What made it match (8 runs): (1) map 0 / map 1 as pointer locals assigned inside the if, m0
 * before the first clear and m1 after it (inline parameters fold to three %lo addresses per map;
 * locals set at the top give map 1 the register of the -1.0f bits); (2) the -1 test as a stored
 * u8 compare `u8 ok = ~k != 0; if (ok)` (not; sltu; beqz - `if (~k)` drops the sltu, `!= -1`,
 * `~k > 0`, an int inline become `beq k, -1`); (3) k re-read into a local BEFORE the flag test, so
 * the lw fills the test's delay slot; (4) the xyz0 / xyz1 words (MiniMap.c MnQuad 0x30 / 0x40) of
 * the three quads cleared through two u64 pointers stepped by 10: two strength-reduced bases
 * (`ori at, 0x9EE0` / `0x9EF0`, offsets 0 / 0x50 / 0xA0) - `r->s[s].a / .b` gives one base,
 * `p->r[k].s[s].a` six bases split as 0x10000 + a negative offset.
 * Check (after the header line and with the fix applied - or against a copy of the unit):
 *   tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c --variants staging/fixes/sc_ctrl__func_0018AAF0.c -f func_0018AAF0
 * then delete nonmatching/sc_ctrl/func_0018AAF0.c */
static inline void sc_map_clr(ScMap *m, u32 k) {
    int s;
    u64 *pa;
    u64 *pb;
    m->ent[k].f0 = 0;
    m->ent[k].f4 = 0;
    m->ent[k].f8 = 0;
    m->ent[k].fC = 0;
    m->ent[k].f10 = -1.0f;
    m->ent[k].f14 = -1.0f;
    m->ent[k].f18 = 0;
    pa = &m->buf[0]->r[k].s[0].a;
    pb = &m->buf[0]->r[k].s[0].b;
    for (s = 0; s < 3; s++) {
        *pa = 0;
        *pb = 0;
        pa += 10;
        pb += 10;
    }
    pa = &m->buf[1]->r[k].s[0].a;
    pb = &m->buf[1]->r[k].s[0].b;
    for (s = 0; s < 3; s++) {
        *pa = 0;
        *pb = 0;
        pa += 10;
        pb += 10;
    }
}

//@ func_0018AAF0 0x18aaf0
//== fix
static void func_0018AAF0(ScEnts *d) {
    u32 j;
    ScMap *m0;
    ScMap *m1;
    u32 k;
    for (j = 0; j < 8; j++) {
        u8 ok = ~d->f1704[j] != 0;
        if (ok) {
            m0 = SC_MAP0;
            sc_map_clr(m0, d->f1704[j]);
            m1 = &D_0058DE30;
            k = d->f1704[j];
            if (D_004DEAB0.f44C0 & 2) {
                sc_map_clr(m1, k);
            }
            d->f1704[j] = -1;
        }
    }
}
