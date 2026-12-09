/* func_00254940 (0x254940, 0xD0, tu_00250FD0) - PARKED, batch 166 / 167. 98.0% (2 bad, 49 / 49).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00250FD0.c --variants nonmatching/tu_00250FD0/func_00254940.c
 * Batch 167: the state taken as a member of the HUD block (`&((T250HudSt *)&D_00583100)->st`,
 * or any other pointer derived from D_00583100 / hud from D_005833E8) keeps the store
 * cnt[i] = 0 above the load of buf[i] (one object: MWCC no longer moves the load over the
 * store) - 91.8% -> 98.0%. Left: `sw zero, 0(s4)` (s->n = 0) comes before `daddu s0, zero,
 * zero` (i = 0) here, after it in the original. Tried: i = 0 / s->n = 0 in either order
 * with and without a for-init, `for (i = 0, s->n = 0; ...)`, `s->n = i = 0`, `s->n = i`,
 * do-while forms (79.6%), the store inside the loop (38.5%), the full pragma sweep (none
 * better). Batch 166: everything else tried for the old miss (buf[i] before / after the
 * store, in the for-init, i / j set apart, s / hud without const, cast view / direct member).
 * If the HUD block D_00583100 is one struct with the state at +0x2E8 in the original, the
 * unit's other functions may want that view too. */
//@ func_00254940 0x254940
typedef struct { T250Hud h; T250St st; } T250HudSt;
//== best
void func_00254940(void) {
    T250St *const s = &((T250HudSt *)&D_00583100)->st;
        T250Hud *const hud = &D_00583100;
    int i;
    int j;
    i = 0;
        s->n = 0;
        for (; i < 2; i++) {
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
//== batch166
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
