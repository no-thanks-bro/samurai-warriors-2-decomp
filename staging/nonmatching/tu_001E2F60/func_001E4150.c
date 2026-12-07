/* func_001E4150 (0x1E4150, 0x150) -- PARKED, batch 130: best 85.4% (13 bad, comp 82 vs orig 82).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001E2F60.c --variants staging/nonmatching/tu_001E2F60/func_001E4150.c --short
   The unit-record id for a model id: 1000 -> 0x24E / 0x24F by side, 1001 -> the current
   officer's record (func_00216B70), 1002 -> 0x252; else a record whose type f06 matches a
   loaded group (D_004E5BE0.grp[4..0x6F]) is kept, else the two side records by type.
   Decided (2 runs): `Rec6C *g;` declared before `int i;` (the original's i in a3, g in t0);
   u16 return (an int return: 40%).
   Residual: (1) the masked id is v1 in the original, a1 here; (2) the 1000 ternary is not
   masked in the original (`b end; ld ra`), ours masks it (`andi v0, 0xFFFF`) - try the
   ternary in a u16 inline or 42A0's `int r = id` + if / else assignment shape; (3) the record
   index (k * 0x2C) is scheduled differently. */
//@ func_001E4150 0x1E4150
//== best
u16 func_001E4150(u16 id) {
    u8 k;
    Rec6C *g;
    int i;
    if (id == 1000) {
        return D_0039C5C0 == 0 ? 0x24E : 0x24F;
    }
    if (id == 1001) {
        return func_00216B70(D_0058D683[D_0058D685[0]]);
    }
    if (id == 1002) {
        return 0x252;
    }
    k = D_004C7850[0][id].f06;
    g = &D_004E5BE0.grp[4];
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
