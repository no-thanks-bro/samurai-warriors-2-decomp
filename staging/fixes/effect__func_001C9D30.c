/* func_001C9D30 - fix for the real unit src/effect.c (alignment follow-up, docs/notes/align_followup.md).
 * Needs func_001C7E30 applied first (staging/fixes/effect__func_001C7E30.c): it must be static C
 * before this function, like func_001C7B10 / func_001C7D40 already are (t7-t9 stay live across
 * the three calls).
 * Score with func_001C7E30 applied (copy of src/effect.c, `--variants` of this file): MATCH, 0 bad,
 * orig 33 / comp 33, 100.0% (was 35.9% with func_001C7E30 still asm). Whole-unit `--data -q` on
 * that copy: 149/149 match, exit 0.
 *
 * What to change in src/effect.c (after the func_001C7E30 fix):
 *   1. Replace `INCLUDE_ASM("asm/nonmatchings/effect", func_001C9D30);` by the `//@` line and the
 *      function below (the body is unchanged from nonmatching/effect/func_001C9D30.c).
 *   2. Delete nonmatching/effect/func_001C9D30.c. */
//@ func_001C9D30 0x1c9d30
//== as_parked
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
