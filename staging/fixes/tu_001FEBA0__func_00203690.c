/* What it does: the score counters D_005834C8: with reset, f00 = 60 and the current and the base
   counts = the game-state counts D_004E2F88[0..2]; else the current counts are refreshed and a
   count that rose by 5% of its base sets f00 = 60 and f1C = k + 1 (checked 2, 1, 0; each check
   stores the count again).
   MATCH (batch 332; was 96.7%). The rise in one local set before each test (three definitions, so
   it is not propagated) and the bound first, `base * 5 / 100 <= d`: gives `slt at; bnez at` with
   the rise still computed first (`d >= pct` gives `slt a0`; a local per block gives pct first).
   No edit outside the function (T1FE_CNTV is in the unit). */
//@ func_00203690 0x203690
//== fix
void func_00203690(int reset) {
    T1FEScore *const s = &D_005834C8;
    int d;
    if (reset) {
        s->f00 = 60;
        s->f1C = 0;
        s->cur[0] = T1FE_CNTV(0);
        s->cur[1] = T1FE_CNTV(1);
        s->cur[2] = T1FE_CNTV(2);
        s->base[0] = T1FE_CNTV(0);
        s->base[1] = T1FE_CNTV(1);
        s->base[2] = T1FE_CNTV(2);
        return;
    }
    s->cur[0] = T1FE_CNTV(0);
    s->cur[1] = T1FE_CNTV(1);
    s->cur[2] = T1FE_CNTV(2);
    d = s->cur[2] - s->base[2];
    if (s->base[2] * 5 / 100 <= d) {
        s->f00 = 60;
        s->f1C = 3;
    }
    s->cur[2] = T1FE_CNTV(2);
    d = s->cur[1] - s->base[1];
    if (s->base[1] * 5 / 100 <= d) {
        s->f00 = 60;
        s->f1C = 2;
    }
    s->cur[1] = T1FE_CNTV(1);
    d = s->cur[0] - s->base[0];
    if (s->base[0] * 5 / 100 <= d) {
        s->f00 = 60;
        s->f1C = 1;
    }
    s->cur[0] = T1FE_CNTV(0);
}
