/* func_00188A20 - NON-MATCHING (batch 227).
 * best 87.0% (41 bad, 6 runs; same length). The cell-match twin of func_00188660 (parked, 93.7%:
 * read its header first): a unit, or a battle entry, standing on the 5000-unit cell t = (p[0],
 * p[1]) is sent to the cell func_001F9970 picks from d = (p[2], p[3]); a unit not on it but with
 * its 1000-unit cell f42, its 5-cell f48 or its point f30 there gets f30 = (f30 or f28) and
 * f84 |= 0x10. Residual: (1) n and the halfword t.w swap registers (original n = s2, t.w = s0;
 * ours n = s0, t.w = s2) - a u16 / u32 local `key = t.w` in five declaration places, the loop
 * start written before the fill of t (u first: 2 bad less) and the 120 orders of the five stack
 * structs: no change; (2) and (3) func_00188660's two residuals in the second loop (the
 * materialised `sltu` of the grab-partner test, the 0 / 1 index w in a0); (4) the f30 / f28
 * ternary: a nop and a branch offset.
 * What helped: the flags read straight from u->flags (a `u32 fl` local: 82.6%), the
 * declarations e, found, u, n in that order (the other three orders 76-84%), t, d, c, o, pt
 * as stack structs in that order (all 120 orders the same), f90 (not f40) of the character.
 * Uses the types / prototypes of src/sc_ctrl.c (ScBe, UnitCell, func_001868B0): paste it over
 * the INCLUDE_ASM line there and run
 * tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c -f func_00188A20 --short
 */
//@ func_00188A20 0x188a20
#pragma push
#pragma opt_rebuildconditionals off
void func_00188A20(u16 *p) {
    UnitCell t;
    UnitCell d;
    UnitCell c;
    UnitCell o;
    ScPt8 pt;
    ScBe *e;
    int found;
    Unit88 *u;
    u32 n;
    u = &D_004E5BE0.unit[2];
    n = 2;
    t.x = p[0];
    t.z = p[1];
    d.x = p[2];
    d.z = p[3];
    for (; n < 0x184; n++, u++) {
        int live = (u->flags & 1) && !(u->flags & 0xC40002);
        if (live) {
            if (u->flags & 0x20000) {
                found = 0;
                for (e = (ScBe *)&D_004E5BE0.e[u->f14]; e != NULL; e = e->f04) {
                    func_00191510(&pt, &e->f14->f90);
                    c.x = (int)pt.x / 5000;
                    c.z = (int)pt.y / 5000;
                    if (t.w == c.w) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    continue;
                }
            } else if (t.w != u->f40.w) {
                int hit = 0;
                if (t.w == *(u16 *)&u->f42) {
                    hit = 1;
                }
                c.x = u->pad48[0] / 5;
                c.z = u->pad48[1] / 5;
                if (t.w == c.w) {
                    hit = 1;
                }
                c.x = (int)u->f30[0] / 5000;
                c.z = (int)u->f30[1] / 5000;
                if (t.w == c.w) {
                    hit = 1;
                }
                if (hit) {
                    *(u64 *)u->f30 = *(u64 *)((u->flags & 0x20000) ? u->f30 : u->f28);
                    u->f84 |= 0x10;
                }
                continue;
            }
            func_001F9970((u8 *)&d, &o);
            pt.x = 500.0f + 1000.0f * (int)o.x;
            pt.y = 500.0f + 1000.0f * (int)o.z;
            func_001868B0(u, &pt, 1, u->f20);
        }
    }
    for (n = 0, e = (ScBe *)&D_004E5BE0.e[0x7A]; n < 15; n++, e++) {
        if ((e->fB8 & 1) && !e->f0C) {
            func_00191510(&pt, &e->f14->f90);
            c.x = (int)pt.x / 5000;
            c.z = (int)pt.y / 5000;
            if (t.w == c.w) {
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
