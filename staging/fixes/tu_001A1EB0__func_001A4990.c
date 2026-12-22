/* What it does: looks the officer player p has taken into battle up in the officer table (own = 1 / 2) and keeps its index.
 * MATCH as before; the only change is `static` (batch 326 Part B: func_001A50E0 needs it - its only caller). */
//@ func_001A4990 0x1A4990
//== fix
static void func_001A4990(int p) {
    int want = p == 0 ? 1 : 2;
    int i;
    for (i = 0; i < 0x36; i++) {
        if (want == GS->off[i].own) {
            GS->mine[p].f0 = i;
        }
    }
}
