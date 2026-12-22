/* Action type 15's f00: takes the stage table's rows of this stage, the areas into D_005EBD30, the path into D_005EBEB0.
   func_00306150 (tu_00300360, 0x120): MATCH, study 328 Part D (was 94.3%).
   What did it: the count as its own local declared before a and p, and the output pointer set before the two
   zero stores (so that the division comes after the first store and before the gp-relative one).
   No other edit. */
//@ func_00306150 0x306150
//== fix
void func_00306150(u8 *data, u32 size)
{
    u32 n;
    T305Area *a = (T305Area *)data;
    T305Area *p = D_005EBD30;

    D_005EBEB0.n = 0;
    D_0039C7B8 = 0;
    for (n = size / sizeof(T305Area); n != 0; n--, a++) {
        if (a->stage == t302_stage()) {
            if (a->kind == 0) {
                if (D_0039C7B8 >= 4) {
                    return;
                }
                func_00118E30(p, a, sizeof(T305Area));
                p++;
                D_0039C7B8++;
            } else {
                func_00118E30(&D_005EBEB0, a, sizeof(T305Area));
            }
        }
    }
}
