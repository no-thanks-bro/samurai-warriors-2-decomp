/* 2026-11-28 batch 42 (reread study R2): the D_004E2F70 reload is solved - the flag word is read as a MEMBER of the GameState block (D_004DEAB0 + 0x44C0); the store d->f1704[i] = k through a pointer kills that load each pass (it never kills an incomplete array `extern u32 D_004E2F70[];`, hence our hoist + unswitch). Also `u32 n = e->m; if (n == 0) return;` (double beqz t0) and the k / j / m / q declaration order. 36.2% -> 61.2% (37 bad, 80/80). Left: t-register colouring of the two searches and the prologue (e->m in a3 instead of t0; map bases a3 / a2 / t5 = D_0058DD00 as a separate label; next idea: walk map 0 from its own label `ScMapEnt *q = (ScMapEnt *)&D_0058DD00`, keep D_0058DBA0 for the store). */
/* 2026-11-28 batch 39: pragma recipe (opt_loop_invariants off, with opt_propagation / opt_strength_reduction off; 1 run) - all worse (68-84 bad vs 59): the original keeps its other invariants hoisted, so the D_004E2F70 reload is an aliasing re-read (as in func_0018AAF0), not a pragma effect. */
/* func_0018AC90 - NON-MATCHING (batch 37). Leaf, called by the parked asm 0x18ADD0.
 * Best: 37 bad of 80 (61.2%, batch 42). Original shape: reloads D_004E2F70 at the top of every
 * outer iteration, keeps &D_0058DE30, &D_0058DBA0, &D_0058DD00 (= map 0 .ent), 8 and 1 in
 * a3 / a2 / t5 / v1 / t6 and walks d->f1704[i] by incrementing a0; e->m is tested twice before
 * the loop (beqz t0 twice).
 * Note (reg_study): it never writes v0, so once in C it should be `static` and defined above
 * 0x18ADD0 (0x18B130 needs 0x18ADD0 / 0x18AAF0 / 0x18AC90 as static C).
 * Uses the types / prototypes of src/sc_ctrl.c: paste it over the INCLUDE_ASM line and run
 * tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c -f func_0018AC90 --short
 * The GsX44C0 / D_004DEAB0x stand-in below is for harness runs only (the harness derives the
 * symbol address from the original's %hi/%lo). For the real build, extend GameState in
 * include/types.h after `GsPlayer pl[2];` (0x4340..0x43D0) with
 *     u8 pad43D0[0x44C0 - 0x43D0];  u32 f44C0;   (0x44C0 flag word = D_004E2F70)
 * (layout-neutral; nothing uses sizeof(GameState)) and write the test as D_004DEAB0.f44C0 & 2.
 * Not usable: a cast view ((T *)&D_004DEAB0)->fl (address hoisted into a register, 51.2%);
 * re-declaring `extern u32 D_004E2F70[1];` (the first, incomplete declaration wins).
 */
typedef struct { u8 pad[0x44C0]; u32 fl; } GsX44C0;
extern GsX44C0 D_004DEAB0x;     /* harness stand-in for the GameState member f44C0 */
//@ func_0018AC90 0x18ac90
void func_0018AC90(ScEnts *d, ScEnt *e) {
    u32 i;
    u32 n = e->m;
    ScMap *const m1 = &D_0058DE30;
    if (n == 0) return;
    for (i = 0; i < n; i++) {
        int k;
        int j;
        int m;
        ScMapEnt *q;
        q = m1->ent;
        m = 0;
        if (!(D_004DEAB0x.fl & 2)) {
            k = 8;
        } else {
            k = 8;
            for (j = 0; j < 8; j++, q++) {
                int v = q->f0;
                if (v == 0) { k = j; break; }
                if (m < v) { m = v; k = j; }
            }
            m1->ent[k].f0 = 1;
        }
        d->f1704[i] = k;
        q = SC_MAP0->ent;
        m = 0;
        k = 8;
        for (j = 0; j < 8; j++, q++) {
            int v = q->f0;
            if (v == 0) { k = j; break; }
            if (m < v) { m = v; k = j; }
        }
        SC_MAP0->ent[k].f0 = 1;
        d->f1704[i] = k;
    }
}
