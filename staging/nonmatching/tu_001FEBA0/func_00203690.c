/* func_00203690 (0x203690, 0x2E0) -- PARKED, batch 204: best 96.7% (6 bad of 182, comp 182),
   8 runs (pointer / condition / compare spellings) + the pragma sweep (57 settings, nothing
   better).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001FEBA0.c --variants staging/nonmatching/tu_001FEBA0/func_00203690.c --short
   The score counters D_005834C8 (T1FEScore): with reset, f00 = 60 and the current and the
   base counts = the game-state counts D_004E2F88[0..2] (0 for k >= the number of counts
   D_004E2F84); else the current counts are refreshed and a count that rose by 5% of its base
   sets f00 = 60 and f1C = k + 1 (checked 2, 1, 0; each check stores the count again first).
   What made it rise: the original reloads D_004E2F84 for every count (the plain read is
   CSE'd: 155 instructions, 13.7%); a volatile read gives the reloads (96.7%). The condition
   as `cnt <= k ? 0 : c[k]` (the original's bnez / sltiu-beqz order).
   Left (one class, three places): the three 5% tests compare into a0 (`slt a0, a2, a0;
   bnez a0`), the original `slt at; bnez at`. `>=`, `!(<)`, an if / else with an empty arm,
   an inline returning the test, `(.. >= ..) != 0` all give a0; `pct <= diff` gives `at` but
   evaluates pct first (other registers, 80.8%); `diff > pct - 1` adds an addiu (94.6%).
   Next idea: the volatile is our stand-in for the original's reload: a form that reloads the
   count without volatile (the count read through another object / an inline taking a
   pointer) may also give the `at` compare.
*/
//@ func_00203690 0x203690
#define T1FE_CNTV(k) (*(volatile u32 *)D_004E2F84 <= (k) ? 0 : D_004E2F88[k])
//== best
void func_00203690(int reset) {
    T1FEScore *const s = &D_005834C8;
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
    if (s->cur[2] - s->base[2] >= s->base[2] * 5 / 100) {
        s->f00 = 60;
        s->f1C = 3;
    }
    s->cur[2] = T1FE_CNTV(2);
    if (s->cur[1] - s->base[1] >= s->base[1] * 5 / 100) {
        s->f00 = 60;
        s->f1C = 2;
    }
    s->cur[1] = T1FE_CNTV(1);
    if (s->cur[0] - s->base[0] >= s->base[0] * 5 / 100) {
        s->f00 = 60;
        s->f1C = 1;
    }
    s->cur[0] = T1FE_CNTV(0);
}
