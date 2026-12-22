/* What it does: sets up character c for a new game - clears the record, copies the eight stats of the constant table,
 * empties the eight items (id 0x7F), then item 0 = the character's own weapon (id c * 4) with its bit in the items-seen array
 * and the four start bonuses of the table (kind < 0x28; bit 7 of the bonus byte stays).
 * MATCH (batch 326 Part C; was 71.5%). Two pointers to one record: g by pointer arithmetic from the symbol (stats and
 * bonuses), h as the member of the game state, taken after it.id = 0x7F (items and the selected item); a member &chara[c] for
 * both is one value (32%). The stats are read as g's words 1..8, so word 0 of the copy is stored through st. The bonus byte is
 * v = value; v |= old & 0x80. No edit outside the function. */
//@ func_001A63F0 0x1A63F0
//== fix
void func_001A63F0(int c) {
    int k;
    GameChara *h;
    GcItem it;
    T1ASt *r = &TBL->cst[c];
    GameChara *g = (GameChara *)&D_004DEAB0 + c;
    u32 *st = (u32 *)g + 1;
    func_00118BC0(st, 0xEC);
    for (k = 0; k < 8; k++) {
        ((u32 *)g)[1 + k] = r->v[k];
    }
    g->f24 = 0;
    g->f28 = 0;
    it.id = 0x7F;
    h = &D_004DEAB0.chara[c];
    for (k = 0; k < 8; k++) {
        h->r[k] = it;
    }
    it.id = c * 4;
    it.f1 = 0;
    for (k = 0; k < 8; k++) {
        it.v[k] = 0xA;
        it.v[8 + k] = 0;
    }
    it.n = 0;
    h->r[0] = it;
    h->fC4 = 0;
    D_004E188E[it.id >> 3] |= (u8)(1 << (it.id % 8));
    for (k = 0; k < 4; k++) {
        if (D_00378680[0x1554 + c * 0x20 + k] < 0x28) {
            u8 v = D_00378680[0x1558 + c * 0x20 + k];
            v |= g->fC5[D_00378680[0x1554 + c * 0x20 + k]] & 0x80;
            g->fC5[D_00378680[0x1554 + c * 0x20 + k]] = v;
        }
    }
}
