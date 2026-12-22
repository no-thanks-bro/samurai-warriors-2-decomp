/* func_001898D0 (sc_ctrl, 0x110): applies a value to an active officer, through the officer's group when p[3] is 0 and it has one, else directly.
 *
 * MATCH, batch 334 (was 90.8%): the first three flag tests are one || condition, the 0x30 test
 * stays an if of its own (all four in one condition: 93.8%; two and two: 85.1%).
 * Static (only func_0018A5A0 calls it): the unit's prototype below becomes static. */
//@ func_001898D0 0x1898d0
//== fix
static void func_001898D0(u16 *p) {
    int i = func_00185E40(p[0]);
    if (!func_00185E20(i)) {
        Unit88 *u = &D_004E5BE0.unit[i];
        if (!(u->flags & 1) || (u->flags & 2) || (u->flags & 4)) {
            return;
        }
        if (u->flags & 0x30) {
            return;
        }
        if (p[3] == 0 && u->f10 < 0x70) {
            func_001DC140(&D_004E5BE0.grp[u->f10], p[1], p[2] == 1);
        } else {
            func_001F42B0(u, p[1], p[2] == 1);
        }
        return;
    }
}
