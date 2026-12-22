/* What it is: the box test of the conditions 0x14 / 0x16: a[0] = 0: any member of u's group, 1: u
 * itself, in the box a[2..5].
 * func_00197C10 (tu_00197AB0, 0x140): MATCH (was 97.5%), batch 332 Part F. What made it match: the
 * found member leaves the loop with a goto to the function's end, and the loop's normal end has its
 * own `return r;` (the original's `b` with `ld ra` in the delay slot); case 1 sets r and breaks.
 * It is static (check_fixes.py turns the unit's prototype static): func_00198C20 needs that.
 */
//@ func_00197C10 0x197C10
//== fix
static int func_00197C10(T197Unit *u, u16 *a, int big) {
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
                        goto out;
                    }
                }
            }
            return r;
        }
        break;
    case 1:
        r = func_00197AB0(u, lo, hi, big);
        break;
    }
out:
    return r;
}
