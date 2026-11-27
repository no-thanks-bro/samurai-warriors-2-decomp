/* func_001C9D30 - NON-MATCHING (moved out of staging/effect.c in batch 35).
 * Score: 35.9% (26 bad, orig 33 / comp 39) in src/effect.c (re-scored batch 40, unchanged); MATCH (batch 30) once func_001C7E30 is static C before it.
 * Residual: blocked by func_001C7E30 (t7-t9 live across the three static callees).
 * Uses the types / prototypes / inlines of src/effect.c: paste the function over its
 * INCLUDE_ASM line there, or run
 *   tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants scratch_x/v.c
 * with this file's text after a `//== try` line. */
/* PARKED: MATCH (verified, batch 30) while func_001C7B10 / 1C7D40 / 1C7E30 are static C before
 * it (t7-t9 live across the three calls); blocked only by the parked func_001C7E30 */
//@ func_001C9D30 0x1c9d30
void func_001C9D30(FxNodeA *n, FxDef *d) {
    FxSub *s = &n->sub;
    FxAnim *a = &d->anim;
    func_001C7B10(s, a, n->sub.f270);
    func_001C7D40(s, a);
    func_001C7E30(s, a, NULL, 0, s->f278, 0);
    n->f0 = 0.0f;
    n->f8 = 0.0f;
    n->f4 = a->f14;
    if (n->f4 < 1.0f) {
        s->v2F0.w = 0.0f;
    }
    s->f2A0 = 1.0f;
}
