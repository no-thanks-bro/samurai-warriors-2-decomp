/* func_00197C10 (0x197C10) -- PARKED, batch 134: best 97.5% (2 bad, 79 insns).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00197AB0.c --variants staging/nonmatching/tu_00197AB0/func_00197C10.c --short
   Diff class: delay slot of the loop exit branch.
   Tests unit a[1..5] box (x/z cells, lo = a[2..3], hi = a[4..5]) for the group of u (a[0] == 0,
   up to 13 members, first hit wins) or for u itself (a[0] == 1).
   What decided the rest: case 0 before case 1 in source (MWCC compares in reverse order); case 1
   as `return func_00197AB0(...)` (fixes the default branch's delay slot: 4 bad -> 2 bad).
   Residual (2 bad): the loop exit `b` - the original fills its delay slot with the epilogue's
   `ld ra` and branches to `jr ra`; ours branches to `ld ra` with a nop. Tried without effect:
   `return r` in the loop / after case 0, `return 0` at the end, `r != 0`, `int r;` without
   initializer, explicit `default: break;`. Next: the loop as while / do-while, or the member
   pointer indexed (m[i]) instead of stepped.
   NOTE: its caller (func_00198C20) keep t-registers across the call while it is static C;
   with it as asm they need re-checking. */
//@ func_00197C10 0x197C10
//== best
int func_00197C10(T197Unit *u, u16 *a, int big) {
    u8 lo[2];
    u8 hi[2];
    int r = 0;
    u32 i;
    T197Unit **m;
    lo[0] = a[2];
    lo[1] = a[3];
    hi[0] = a[4];
    hi[1] = a[5];
    switch (a[0]) {
    case 0:
        if (u->f10 < 0x70) {
            m = (T197Unit **)D_004E5BE0.grp[u->f10].u;
            for (i = 0; i < 13; i++, m++) {
                if (*m && t197_ok(*m) && !((*m)->flags & 4) && (*m)->f7A != 3) {
                    r = func_00197AB0(*m, lo, hi, big);
                    if (r) {
                        break;
                    }
                }
            }
        }
        break;
    case 1:
        return func_00197AB0(u, lo, hi, big);
    
    }
    return r;
}
