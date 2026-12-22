/* Sets character c back to its start values: the eight stats of the constant table, experience and
   level 0, the bonus bytes 0, then the four start bonuses of the table (kind < 0x28).
   func_001A6730 (0x1A6730, 0x110, tu_001A1EB0) - MATCH 66/66, batch 326 Part D (was 7.6%). No edit outside
   the function. What made it match: every access spelled out from the global (GS->chr[c].x,
   TBL->cst[c].v[k], the table bytes through the symbol as in func_001A63F0), no pointer local. */
//@ func_001A6730 0x1A6730
//== fix
void func_001A6730(int c) {
    int k;
    for (k = 0; k < 8; k++) {
        GS->chr[c].st.v[k] = TBL->cst[c].v[k];
    }
    GS->chr[c].exp = 0;
    GS->chr[c].lv = 0;
    for (k = 0; k < 0x28; k++) {
        GS->chr[c].bon[k] = 0;
    }
    GS->chr[c].fE9 = 0;
    for (k = 0; k < 4; k++) {
        if (D_00378680[0x1554 + c * 0x20 + k] < 0x28) {
            u8 v = D_00378680[0x1558 + c * 0x20 + k];
            v |= GS->chr[c].bon[D_00378680[0x1554 + c * 0x20 + k]] & 0x80;
            GS->chr[c].bon[D_00378680[0x1554 + c * 0x20 + k]] = v;
        }
    }
}
