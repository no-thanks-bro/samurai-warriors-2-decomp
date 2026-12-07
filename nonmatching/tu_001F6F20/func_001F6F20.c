/* func_001F6F20 - NON-MATCHING (batch 124, harness): 1 bad of 100 (99.0%), same insns.
 * Class: operand order of one addu. The second entry address (b->f14) is built as
 * "addu v0, t0(0xFD60), v0" in the original; here "addu v0, v0, t0" (the first one,
 * "addu v0, v0, at", matches).
 * What made it: lim through a switch (case 3: case 4: lim = 1; default: lim = 3 - the
 * compare chain 4 then 3 and the 3 reused from the compare); the two position copies with
 * vu0CopyVector (lq/sq $a2) into locals pa / pb, through ONE reassigned entry pointer e
 * (that keeps "ori at, 0xFD60; addu; lw 0x14" unfolded).
 * Tried (8 runs): || test (range-folded to sltiu), ternary lim, by-value QVec prototype,
 * inline returning QVec / QVec *, struct copies (copy order and folding wrong), e declared
 * first, two entry pointers e / f, one of the two copies without e, D_004E5BE0.e[] direct.
 * Batch 123 (1 run, 10 versions): the second address as `b->f14 + D_004E5BE0.e`,
 * `D_004E5BE0.e + b->f14` and two byte-offset sums (0xFD60 + ...): 99.0% / 98.0%, no change.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001F6F20.c --variants nonmatching/tu_001F6F20/func_001F6F20.c --short
 */
//@ func_001F6F20 0x1F6F20
//== best
int func_001F6F20(T1F6U *a, T1F6U *b, u8 *ca, u8 *cb) {
    int fa;
    int fb;
    u16 lim;
    if (!(a->flags & 0x20000) || !(b->flags & 0x20000)) {
        return 0;
    }
    fa = func_00191070(ca);
    fb = func_00191070(cb);
    if (!fa && !fb) {
        return 0;
    }
    switch (a->f7B) {
    case 3:
    case 4:
        lim = 1;
        break;
    default:
        lim = 3;
        break;
    }
    if (func_0018FA80((s8 *)ca, (s8 *)cb, 0) > lim) {
        return 0;
    }
    if (fa != fb) {
        QVec pa;
        QVec pb;
        T1F6E *e;
        e = T1F6_E(a->f14);
        vu0CopyVector(&pa, &e->f14->f90);
        e = T1F6_E(b->f14);
        vu0CopyVector(&pb, &e->f14->f90);
        if (!func_001FC110(&pa, &pb)) {
            return 0;
        }
    }
    return 1;
}
