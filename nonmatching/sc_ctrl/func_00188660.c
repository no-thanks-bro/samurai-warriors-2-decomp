/* func_00188660 - NON-MATCHING (batch 221).
 * best 93.7% (19 bad, 7 runs; same length). Residual, both in the second loop (the 15 entries
 * at D_004FB4C0 = D_004E5BE0.e[0x7A]): (1) the original tests the grab partner with a
 * materialised `lw v1, 0xC; sltu v1, zero, v1; bnez v1` - ours `bnez v1` on the pointer (`!e->f0C`,
 * `== NULL`, `!(... != NULL)`, `(... != NULL) == 0`, `(u8)(... != NULL)` as a continue, a busy
 * local: same or 2 insns more); (2) the player index w (0 / 1) of D_00484350[w] lives in a0 in
 * the original, in v1 in ours with a nop at the join and e->f14 loaded earlier (an if / else, a
 * ternary or `!(fl & 0x20000)` in the index, a QVec / Chara pointer local: no change).
 * What made the rest match: the rebuildconditionals pragma (the value form of live, as in
 * func_001876E0), u32 bounds (sltu), (int) casts before the float products (a u8 cell is
 * converted as unsigned without them), the first loop's range test written `x0 <= c.x && c.x
 * <= x1 && ...` and the second's `c.x >= x0 && x1 >= c.x && ...` (the compare in a GPR), d
 * declared before c (the stack slots).
 * Uses the types / prototypes of src/sc_ctrl.c (ScBe with fB8, func_00181A00): paste it over
 * the INCLUDE_ASM line there and run
 * tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c -f func_00188660 --short
 */
#pragma push
#pragma opt_rebuildconditionals off
//@ func_00188660 0x188660
void func_00188660(u16 *p) {
    ScPt8 pt;
    UnitCell d;
    UnitCell c;
    u32 x0;
    u32 z0;
    u32 x1;
    u32 z1;
    ScBe *e;
    Unit88 *u;
    u32 n;
    x0 = p[0];
    z0 = p[1];
    x1 = p[2];
    z1 = p[3];
    for (n = 2, u = &D_004E5BE0.unit[2]; n < 0x184; n++, u++) {
        int live = (u->flags & 1) && !(u->flags & 0xC40002);
        if (live && (u->flags & 0x20000)) {
            int found = 0;
            for (e = (ScBe *)&D_004E5BE0.e[u->f14]; e != NULL; e = e->f04) {
                func_00191510(&pt, &e->f14->f40);
                c.x = (int)pt.x / 1000;
                c.z = (int)pt.y / 1000;
                if (x0 <= c.x && c.x <= x1 && z0 <= c.z && c.z <= z1) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                d.x = c.x / 5;
                d.z = c.z / 5;
                func_001F9970((u8 *)&d, &c);
                pt.x = 500.0f + 1000.0f * (int)c.x;
                pt.y = 500.0f + 1000.0f * (int)c.z;
                func_001868B0(u, &pt, 1, u->f20);
            }
        }
    }
    for (n = 0, e = (ScBe *)&D_004E5BE0.e[0x7A]; n < 15; n++, e++) {
        if ((e->fB8 & 1) && !e->f0C) {
            func_00191510(&pt, &e->f14->f40);
            c.x = (int)pt.x / 1000;
            c.z = (int)pt.y / 1000;
            if (c.x >= x0 && x1 >= c.x && c.z >= z0 && z1 >= c.z) {
                if (e->fB8 & 0x60000) {
                    int w;
                    if (e->fB8 & 0x20000) {
                        w = 0;
                    } else {
                        w = 1;
                    }
                    func_001659F0(e->f14, &D_00484350[w].f40);
                } else {
                    func_00181A00(e);
                }
            }
        }
    }
}
#pragma pop
