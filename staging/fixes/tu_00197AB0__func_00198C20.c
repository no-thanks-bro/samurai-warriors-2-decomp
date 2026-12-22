/* What it is: conditions 0x14 / 0x16: unit a[1] (or the players) in the box a[2..5], wanted value a[6]
 * (big = 1: cells of 5000, 0: cells of 1000).
 * func_00198C20 (tu_00197AB0, 0x1F0): MATCH (was 71.4%), batch 332 Part F. The parked text as it was;
 * it matches once func_00197C10 is static C in the unit, so it goes in TOGETHER WITH
 * staging/fixes/tu_00197AB0__func_00197C10.c (alone: 71.4%).
 */
//@ func_00198C20 0x198C20
//== fix
static u8 func_00198C20(u16 *a, int big) {
    u32 id;
    int i;
    u8 r;
    T197Unit *u;
    id = func_00185E40(a[1]);
    if (func_00185E20(id)) {
        if (a[6] == 1) {
            r = 0;
            for (i = 0; i < 2; i++) {
                if (D_004DEAB0.pl[i].active && func_00197C10(T197_U((u32)i), a, big)) {
                    r |= (u8)(i == 0 ? 1 : 2);
                }
            }
        } else {
            r = 3;
            for (i = 0; i < 2; i++) {
                if (D_004DEAB0.pl[i].active && func_00197C10(T197_U((u32)i), a, big)) {
                    r = 0;
                    break;
                }
            }
        }
    } else {
        r = 0;
        u = T197_U(id);
        if (t197_ok(u) && !(u->flags & 4)) {
            int c = func_00197C10(u, a, big);
            if (T197_IS(c, a[6])) {
                r = 3;
            }
        }
    }
    return r;
}
