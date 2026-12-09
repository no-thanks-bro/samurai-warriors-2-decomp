/* func_00254940 (0x254940, 0xD0, tu_00250FD0) - PARKED, batch 166. 91.8% (7 bad, 49 / 49).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00250FD0.c --variants staging/nonmatching/tu_00250FD0/func_00254940.c
 * Everything but the order in the loop head: the original stores cnt[i] = 0, sets j = 0
 * and then loads buf[i]; here the load comes first. Tried: buf[i] before / after the
 * store, in the for-init, i / j set apart, s / hud without const, the store through a
 * cast view or the direct member (82.4%).
 * The pragma sweep (tools/pragma_variants.py): see docs/notes/batch166.md. */
//@ func_00254940 0x254940
//== best
void func_00254940(void) {
    T250St *const s = &D_005833E8;
    T250Hud *const hud = &D_00583100;
    int i;
    int j;
    s->n = 0;
    for (i = 0; i < 2; i++) {
        T250Buf *b;
        T250Hdr *h;
        s->cnt[i] = 0;
        b = hud->buf[i];
        for (j = 0; j < 61; j++) {
            func_00254790(&b->bar[j]);
        }
        h = &b->end;
        func_00105190(h->tag);
        h->sc = T250_SC_ALL;
        h->reg = 0x41;
    }
}
