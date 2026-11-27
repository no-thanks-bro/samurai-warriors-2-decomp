/* func_001CCD70 - NON-MATCHING (moved out of staging/effect.c in batch 35).
 * Score: 83.6% (12 bad, orig 73 / comp 73) for the plain form below, re-scored batch 35; the batch-32 best (87.7%, old flags passed as a 2nd argument) no longer compiles since func_001CC4A0 is prototyped C (batch 34); through a function-pointer cast it is 81.0%.
 * Residual: register colouring of one temp (mask in v0, original v1); lead not tried: func_001CC4A0 is now C - make it static (callers: only this one) and re-run.
 * Uses the types / prototypes / inlines of src/effect.c: paste the function over its
 * INCLUDE_ASM line there, or run
 *   tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants scratch_x/v.c
 * with this file's text after a `//== try` line. */
/* batch 32 best (87.7%), with `void func_001CC4A0();` unprototyped:
(* parked (batch 32, 5 runs), 87.7% (9 bad): register colouring - the original loads the old
 * f38 into a1 (= this form: old flags passed as a 2nd argument that func_001CC4A0 never
 * reads; needs `void func_001CC4A0();` unprototyped) and computes the masked value in v1;
 * every form here puts the mask/result in v0 (also an inline returning the old flags, a
 * shared `u32 fl`, `int` return without a return statement). The plain `f38 &= ~0x11;
 * func_001CC4A0(a);` gives v1 load / v0 mask (12 bad). *)
void func_001CCD70(void) {
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    FxN1 *a;
    FxN2 *b;
    FxLists *c;
    for (a = g->h1; a != NULL; a = a->next) {
        u32 fl = a->f38;
        a->f38 = fl & ~0x11;
        func_001CC4A0(a, fl);
    }
    for (b = g->h2; b != NULL; b = b->next) {
        u32 fl = b->f38;
        b->f38 = fl & ~0x11;
        func_001CC4A0(b, fl);
        if (!(b->f38 & 0xC) && !(b->f34 & 0x20000000)) {
            func_001CC550(b);
        }
    }
    for (c = g->h3; c != NULL; c = c->next) {
        u32 fl = c->f38;
        c->f38 = fl & ~0x11;
        func_001CC4A0(c, fl);
        if (!(c->f38 & 0xC)) {
            func_001CCC00(c);
        }
    }
}
*/
//@ func_001CCD70 0x1ccd70
void func_001CCD70(void) {
    FxGrp *g = &D_0057EA50[SPR(int, 0xD60)];
    FxN1 *a;
    FxN2 *b;
    FxLists *c;
    for (a = g->h1; a != NULL; a = a->next) {
        a->f38 &= ~0x11;
        func_001CC4A0((FxHdr *)a);
    }
    for (b = g->h2; b != NULL; b = b->next) {
        b->f38 &= ~0x11;
        func_001CC4A0((FxHdr *)b);
        if (!(b->f38 & 0xC) && !(b->f34 & 0x20000000)) {
            func_001CC550(b);
        }
    }
    for (c = g->h3; c != NULL; c = c->next) {
        c->f38 &= ~0x11;
        func_001CC4A0((FxHdr *)c);
        if (!(c->f38 & 0xC)) {
            func_001CCC00(c);
        }
    }
}
