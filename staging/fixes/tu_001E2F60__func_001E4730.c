/* What it is: gives model k of the side the resource id: stores the id, makes the model (func_001E39D0) and its parts for both part tables, then selects table 0 (1 for id 0x18).
 * func_001E4730 (0x1E4730, 0x1F0, tu_001E2F60) - MATCH 123/123, batch 324 Part G (was 95.9%). Its only caller is func_001E8BE0 of the unit.
 *
 * No edit outside the function (no prototype exists in the unit yet; func_001E8BE0's fix file declares one).
 * What matched it: the third parameter is u16 (func_001E44D0 takes it unmasked); the model stored through a setter inline with
 * its own u16 k (e2_miset), so the scaled index is computed after the call. */
/* model k of the side becomes m */
static inline void e2_miset(u16 k, E2Mi *m) {
    E2_SET->f00[k] = m;
}
//@ func_001E4730 0x1E4730
//== fix
void func_001E4730(u16 k, u16 id, u16 a) {
    u8 j;
    if (id != 0x40 && (D_0051F8A0[id].f4 != 0 || (u32)(id - 0x3D) < 3)) {
        E2_SET->f18[k] = id;
        e2_miset(k, func_001E39D0(k, id));
        for (j = 0; j < 2; j++) {
            E2_SET->f1C[k] = j;
            func_001E44D0(k, e2_tbl(k), a, E2_SET->f00[k], E2_SET->f1C[k]);
        }
        E2_SET->f1C[k] = 0;
        if (id == 0x18) {
            E2_SET->f1C[k] = 1;
        }
    }
}
