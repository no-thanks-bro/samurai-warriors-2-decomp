/* Sends the units and battle entries that stand on the 5000-unit cell (p[0], p[1]) to the cell (p[2], p[3]).
 * func_00188A20 (sc_ctrl, 0x438) - MATCH (batch 314 Part B; parked at 87.0% by batch 227). The twin
 * of func_00188660, with the same two enum locals and no pragma; the cell compared is an int
 * local `key` (u16: no match), and the declarations go e, found, n, u.
 */
typedef enum { SCB_FALSE, SCB_TRUE } ScBool;

//@ func_00188A20 0x188a20
//== fix
void func_00188A20(u16 *p) {
    UnitCell t;
    UnitCell d;
    UnitCell c;
    UnitCell o;
    ScPt8 pt;
    int key;
    ScBe *e;
    int found;
    u32 n;
    Unit88 *u;
    u = &D_004E5BE0.unit[2];
    n = 2;
    t.x = p[0];
    t.z = p[1];
    d.x = p[2];
    d.z = p[3];
    key = t.w;
    for (; n < 0x184; n++, u++) {
        int live = (u->flags & 1) && !(u->flags & 0xC40002);
        if (live) {
            if (u->flags & 0x20000) {
                found = 0;
                for (e = (ScBe *)&D_004E5BE0.e[u->f14]; e != NULL; e = e->f04) {
                    func_00191510(&pt, &e->f14->f90);
                    c.x = (int)pt.x / 5000;
                    c.z = (int)pt.y / 5000;
                    if (key == c.w) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    continue;
                }
            } else if (key != u->f40.w) {
                int hit = 0;
                if (key == *(u16 *)&u->f42) {
                    hit = 1;
                }
                c.x = u->pad48[0] / 5;
                c.z = u->pad48[1] / 5;
                if (key == c.w) {
                    hit = 1;
                }
                c.x = (int)u->f30[0] / 5000;
                c.z = (int)u->f30[1] / 5000;
                if (key == c.w) {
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
        if (e->fB8 & 1) {
            ScBool held = e->f0C != NULL;
            if (!held) {
                func_00191510(&pt, &e->f14->f90);
                c.x = (int)pt.x / 5000;
                c.z = (int)pt.y / 5000;
                if (key == c.w) {
                    if (e->fB8 & 0x60000) {
                        ScBool w = (e->fB8 & 0x20000) ? SCB_FALSE : SCB_TRUE;
                        func_001659F0(e->f14, &D_00484350[w].f40);
                    } else {
                        func_00181A00(e);
                    }
                }
            }
        }
    }
}
