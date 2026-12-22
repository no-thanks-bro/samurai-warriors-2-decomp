/* What it is: the record id for a model id - the side's own record for 1000 to 1002, else the id itself when its kind is loaded, else the side record of the same kind.
 * func_001E4150 (0x1E4150, 0x150, tu_001E2F60) - MATCH 82/82, batch 324 Part H (was 85.4%).
 *
 * No edit outside the function.
 * What matched it: the side's id through a u16 local, the loop's pointer set before the record is read, the record through a
 * pointer local. */
//@ func_001E4150 0x1E4150
//== fix
u16 func_001E4150(u16 id) {
    u8 k;
    Rec6C *g;
    int i;
    UBaseRec *r;
    if (id == 1000) {
        u16 side;
        if (D_0039C5C0 == 0) {
            side = 0x24E;
        } else {
            side = 0x24F;
        }
        return side;
    }
    if (id == 1001) {
        return func_00216B70(D_0058D683[D_0058D685[0]]);
    }
    if (id == 1002) {
        return 0x252;
    }
    g = &D_004E5BE0.grp[4];
    r = &D_004C7850[0][id];
    k = r->f06;
    for (i = 4; i < 0x70; i++, g++) {
        if ((g->flags & 1) && g->u[0]->f79 && k < 0x1C && k == g->u[0]->info->f06) {
            return id;
        }
    }
    if (k == D_004C7850[0][0x24E].f06) {
        return 0x24E;
    }
    if ((D_004E2F70[0] & 2) && k == D_004C7850[0][0x24F].f06) {
        return 0x24F;
    }
    return id;
}
