/* Score (batch 165, tools/check_parked.sh): best 71.5% today, plain (the 77.6% below is the pragma sweep's treetransformation off). */
/* func_001A63F0 (0x1A63F0, 0x340, tu_001A1EB0) - PARKED, batch 149 (template, 8 runs). 71.5%
 * plain (72 bad, 205 / 207); the pragma sweep's best is `treetransformation off` at 77.6%
 * (`loop_invariants off` 77.1%, 51 bad).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants nonmatching/tu_001A1EB0/func_001A63F0.c
 * Character c's new-game set-up (called by func_001A6900 for c < 0x1A; func_001A6840 is the
 * officers' one): clear GS->chr[c], the eight stats from TBL->cst[c], exp / lv 0, the eight items
 * empty (id 0x7F, a 0x13-byte record copied whole), then item 0 = (id c * 4, the kinds 0xA, values
 * 0), its id's bit set in D_004E188E (GS + 0x2DDE), and the four start bonuses of the table row
 * TBL->crow[c] (kind < 0x28: bon[kind] = (bon[kind] & 0x80) | value).
 * Exact: the prologue and its six saved registers (c, c << 5, c * 0xEC, GS + c * 0xEC, the row,
 * the record) once the bonus loop reads the table as bytes `D_00378680[0x1554 + c * 0x20 + k]`
 * (TBL->crow[c] is CSE'd with the stats row and drops the saved c << 5: 16.6%); the item record,
 * its byte loops, the bit set, the bonus loop.
 * Left: (1) the stats / exp / lv stores - the original stores through the register saved over the
 * call (GS + c * 0xEC, offsets 8 .. 0x28), ours recomputes GS + c * 0xEC after the call; (2) the
 * eight item copies - the original rebuilds GS + c * 0xEC once and adds 0x2C, the direct member
 * `D_004DEAB0.chara[c].r[k]` used here folds 0x2C into %lo (the cast view GS->chr[c].r[k] is
 * CSE'd with the stats stores: 30%); the sel store's base follows.
 * Tried: a GameChara pointer for the stats / bonuses (57%), the copies unrolled by hand. */
//@ func_001A63F0 0x1A63F0
extern u8 D_004E188E[];
//== best
void func_001A63F0(int c) {
    int k;
    GcItem it;
    T1ASt *r = &TBL->cst[c];
    T1AChr *p = &GS->chr[c];
    T1ACRow *w;
    func_00118BC0(p, 0xEC);
    p->st.v[0] = r->v[0];
    for (k = 1; k < 8; k++) {
        GS->chr[c].st.v[k] = r->v[k];
    }
    GS->chr[c].exp = 0;
    GS->chr[c].lv = 0;
    it.id = 0x7F;
    for (k = 0; k < 8; k++) {
        D_004DEAB0.chara[c].r[k] = it;
    }
    it.f1 = 0;
    it.id = c * 4;
    for (k = 0; k < 8; k++) {
        it.v[k] = 0xA;
        it.v[8 + k] = 0;
    }
    it.n = 0;
    D_004DEAB0.chara[c].r[0] = it;
    GS->chr[c].sel = 0;
    D_004E188E[it.id >> 3] |= (u8)(1 << (it.id % 8));
    for (k = 0; k < 4; k++) {
        if (D_00378680[0x1554 + c * 0x20 + k] < 0x28) {
            GS->chr[c].bon[D_00378680[0x1554 + c * 0x20 + k]] = (u8)(GS->chr[c].bon[D_00378680[0x1554 + c * 0x20 + k]] & 0x80) | D_00378680[0x1558 + c * 0x20 + k];
        }
    }
}
