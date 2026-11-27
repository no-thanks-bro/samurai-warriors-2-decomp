/* IMPROVED func_0018AC90 (sc_ctrl.c) - reread study, 2026-11-28 (docs/notes/reread_study.md).
 * Re-run (harness stand-in symbol, unchanged unit and headers):
 *   tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c --variants staging/fixes/sc_ctrl__func_0018AC90.c --short
 * Score: diff 37 bad, 80/80 insns, 61.2% (was 36.2%, 59 bad; src/sc_ctrl.c as of 2026-11-28).
 * The re-read is solved: the original reloads the flag word on every pass because it is a
 * MEMBER of a large struct global (the GameState block, D_004DEAB0 + 0x44C0 = D_004E2F70) and
 * the loop stores through the pointer d (d->f1704[i] = k): a pointer store kills loads of
 * struct-global members (and of scalars / sized arrays), never of an incomplete array
 * `extern u32 D_004E2F70[];` (which is why our flag load was hoisted and the loop unswitched).
 * The lui stays hoisted, the lw moves into the loop (as in the original); no pragma needed.
 * Also from here: `u32 n = e->m; if (n == 0) return;` (the double beqz t0) and the k / j / m / q
 * declaration order below. Left (37 bad): t-register colouring of the searches and the
 * prologue (e->m in a3 instead of t0; map bases a3 / a2 / t5 = D_0058DD00 in the original).
 * Not a usable form: a cast view ((T *)&D_004DEAB0)->fl (the whole address is hoisted into a
 * register, lw 0(reg): 51.2%); `extern u32 D_004E2F70[1];` re-declared in the unit (MWCC keeps
 * the first, incomplete declaration: no change); a 4-byte struct global (gp-relative).
 * TO APPLY for real: in include/types.h extend GameState after `GsPlayer pl[2];` (0x4340..0x43D0)
 * with   u8 pad43D0[0x44C0 - 0x43D0];  u32 f44C0;   (0x44C0 flag word = D_004E2F70)
 * (nothing uses sizeof(GameState)), and write the test as `D_004DEAB0.f44C0 & 2`.
 * 0x18AAF0 needs the same flag form (its reload after the sd stores through m->buf[b] is the
 * same aliasing reload) but is dominated by the 0x9EE0 record structure (8.2% either way).
 */
typedef struct { u8 pad[0x44C0]; u32 fl; } GsX44C0;
extern GsX44C0 D_004DEAB0x;     /* harness stand-in for the GameState member f44C0 */
//@ func_0018AC90 0x18ac90
//== fix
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
