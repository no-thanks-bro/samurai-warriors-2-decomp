/* What it is: clears the stage work area and sets its cell map (by the stage's record) and its frame time.
 *
 * func_001941E0 (0x1941E0, 0x110, Stage) - MATCH (67/67), study 330 Part G. Was 91.0%.
 *  - the map's base first, then the mode in a `const int` local that is passed to an inline with a plain `int` parameter:
 *    the two types differ, so the mode is numbered before the base (int to int: a1 / a2 swapped, 88.1%; u32 and enum work too);
 *  - the record through a pointer local (without it 91.0%).
 * No edit outside the function (its inline goes in with it), no data range, stays global.
 */
/* the stage index, the two special modes' own stages included */
static inline int stg_cur_mode(int m) {
    int k = stg_cur();
    if (m == 2) {
        k = 0x54;
    } else if (m == 3) {
        k = 0x55;
    }
    return k;
}
//@ func_001941E0 0x1941e0
//== fix
void func_001941E0(void) {
    u8 *base = (u8 *)D_0039C4EC[1] + 4;
    const int m = D_004E2DC0[0];
    u8 *p;
    if (m == 2) {
        p = base + 0x1B0;
    } else {
        Info64 *r = &D_004C7844[0][stg_cur_mode(m)];
        p = base + r->f2 * 16;
    }
    func_00118BC0((void *)0x70000870, 0x330);
    func_00118BC0(D_004CAE20, 0x131A0);
    SPR(u8 *, 0xB50) = p;
    SPR(f32, 0x874) = 60.0f;
    SPR(f32, 0x878) = 1.0f / 60.0f;
}
