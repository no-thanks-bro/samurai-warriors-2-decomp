/* effect func_001CCD70 - MATCH (reg_study, docs/notes/reg_study.md).
 * Cause of the old residual (mask in v0, original v1; old flags in a1): same as sc_ctrl
 * 0x182380 - func_001CC4A0 never writes v0 (nor does its static callee func_001CC370), so as
 * a static function defined earlier it lets v0 (live at the exit of this void function) stay
 * live across `jal func_001CC4A0`. The extra "old flags as a 2nd argument" trick is not
 * needed: the plain `f38 &= ~0x11; func_001CC4A0(x);` form matches.
 * Change in the effect unit (src/effect.c now; also verified on git show dd1cbe6:staging/effect.c):
 *   1. `void func_001CC4A0(FxHdr *h);` (prototype) and `void func_001CC4A0(FxHdr *h) {`
 *      (definition) both get `static` (only effect calls it; unit still 119/119 / 107/107)
 *   2. paste the body below over INCLUDE_ASM("asm/nonmatchings/effect", func_001CCD70);
 * Re-run (harness only, on a copy with change 1):
 *   sed 's/^void func_001CC4A0(FxHdr \*h)/static &/' src/effect.c > scratch_regstudy/effect_cur_s4a0.c
 *   tools/dk.sh python3 tools/mwcc_try.py scratch_regstudy/effect_cur_s4a0.c --variants staging/fixes/effect__func_001CCD70.c --short --data
 *   ->  fix  MATCH  0 bad  comp  73  100.0%
 */
//@ func_001CCD70 0x1ccd70
//== fix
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
