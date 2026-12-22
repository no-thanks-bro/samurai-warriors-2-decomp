/* What it is: writes the Field block of the battle save: the f17 bytes set from the f10 pairs, then each record's 16 bytes at +0x10.
 * func_0018D230 (Field, 0x1C0): MATCH (batch 330 Part E; was 36.0%).
 * What made it match: the pair through a pointer local set in the loop, the record through fld_rec (Field.h).
 * No edit outside the function needed. */
//@ func_0018D230 0x18d230
//== fix
/* returns the end of out (a T3524Fn of tu_003524F0; func_0018CCD0 reads the block back) */
u8 *func_0018D230(u8 *out)
{
    StageHdr *h = D_0039C4E8;
    u32 n = h->f55;
    u32 i;
    u32 m;
    for (i = 0; i < n; i++) {
        u8 *e = h->f10[i];      /* record index, byte */
        fld_rec(h, e[0])->f17 = e[1];
    }
    m = h->f54;
    for (i = 0; i < m; i++) {
        func_00118E30(out, &((FldCell *)h->f50)[i].f10, 0x10);
        out += 0x10;
    }
    return out;
}
