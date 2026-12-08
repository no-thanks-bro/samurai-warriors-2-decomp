/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_001F6F20 (0x1f6f20, tu_001F6F20) -- MATCH. Parked attempt: nonmatching/tu_001F6F20/func_001F6F20.c (variants form, best `best`), plain 99.0% (1 bad).
   The pragma gives the second entry address as `addu v0, t0, v0` (the parked residual: the operand order of one addu). Only this pragma of the 58 tried moved it.
   Versions: `fix` = #pragma opt_optimizecontrolflow off; `plain` = the parked best unchanged.
   Each pragma version is the function between `#pragma push` / `#pragma <name> <value>` /
   `#pragma pop` (the setting only for this function).
   Check (against the unit, in place of its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_001F6F20.c --variants staging/fixes/tu_001F6F20__func_001F6F20.c
     -> fix   MATCH    0 bad  comp 100  100.0%
     -> plain diff     1 bad  comp 100   99.0%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/tu_001F6F20.c staging/fixes/tu_001F6F20__func_001F6F20.c fix
   (keep a comment line above it saying the pragma is what matched it), delete this file and
   the parked file, check with --data. */
//@ func_001F6F20 0x1F6F20
//== fix
#pragma push
#pragma opt_optimizecontrolflow off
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
#pragma pop

//== plain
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
