/* Sends every active unit, and every battle entry, that stands inside the cell rectangle p[0]..p[3] on its way.
 * func_00188660 (sc_ctrl, 0x3C0) - MATCH (batch 314 Part B; parked at 93.7% by batch 221). No
 * rebuildconditionals pragma: w is an enum select (`?:`; an if / else is 22 bad), and the grab
 * partner's test goes through an enum local (the materialised sltu).
 */
typedef enum { SCB_FALSE, SCB_TRUE } ScBool;

//@ func_00188660 0x188660
//== fix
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
        if (e->fB8 & 1) {
            ScBool held = e->f0C != NULL;
            if (!held) {
                func_00191510(&pt, &e->f14->f40);
                c.x = (int)pt.x / 1000;
                c.z = (int)pt.y / 1000;
                if (c.x >= x0 && x1 >= c.x && c.z >= z0 && z1 >= c.z) {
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
