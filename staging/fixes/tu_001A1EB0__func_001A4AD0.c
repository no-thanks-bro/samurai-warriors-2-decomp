/* What it does: the item effects of both players, once per frame - per player the battle entry's scale and effect bits are
 * reset, then each of the five timers that runs is counted down (-1 = for ever) and gives its effect (scale x / y, gauge,
 * f11) with the level 2 in its last 300 frames, else 1; then the frame counter and the pending bits of D_004E2F70.
 * MATCH (batch 326 Part C; was 62.6%). The player through T1AGv (func_001A36D0's view, already in the unit); the timer
 * that is counted down through a second view whose address is the byte offset k * 4 plus the base (the order of the sum gives
 * the original's own k * 4 counter); the level is an enum local set in if / else (an int or ?: loses two padding nops);
 * the pending bits in two steps. No edit outside the function. */
/* the game state as seen from one timer of a player: a T1AGv + k * 4 */
typedef struct {
    u8 pad[0x4360];
    u32 t;              /* 0x4360 = T1APl.f20[k] */
} T1AGt;
/* the level of a running item effect */
typedef enum { T1A_LV0, T1A_LV1, T1A_LV2 } T1ALv;
//@ func_001A4AD0 0x1A4AD0
//== fix
void func_001A4AD0(void) {
    int p;
    if (D_0039C4A8 == 0 && !(D_004E2F70[0] & 0x2BE0000) && !ready_4E5BCE()) {
        for (p = 0; p < 2; p++) {
            T1ASide s;
            T1ABe *e;
            T1AEnt *g;
            T1ASc *sc;
            int k;
            T1AGv *v = (T1AGv *)((u8 *)GS + p * 0x48);
            func_001A1EB0(p);
            s = p == 0 ? T1A_S0 : T1A_S1;
            e = T1A_BE(s);
            g = &e->g;
            sc = &e->sc;
            e->sc.x = 1.0f;
            e->sc.y = 1.0f;
            e->sc.f11 = 0;
            e->fBC &= 0xC7FFFFFF;
            for (k = 0; k < 5; k++) {
                u32 bit = 1 << k;
                if (bit & v->pl.f1C) {
                    u32 *t = &((T1AGt *)((u8 *)(k * 4) + (u32)v))->t;
                    if (*t != -1) {
                        *t = MAX(*t, 1) - 1;
                    }
                    if (v->pl.f20[k] == 0) {
                        v->pl.f1C &= ~bit;
                    } else {
                        T1ALv lv;
                        if (v->pl.f20[k] < 300) {
                            lv = T1A_LV2;
                        } else {
                            lv = T1A_LV1;
                        }
                        if (k == 1) {
                            D_00583100.r[p].b0 = lv;
                            sc->x = 2.0f;
                            e->fBC |= 0x8000000;
                        } else if (k == 2) {
                            D_00583100.r[p].b1 = lv;
                            sc->y = 2.0f;
                            e->fBC |= 0x10000000;
                        } else if (k == 3) {
                            D_00583100.r[p].b3 = lv;
                            g->f88 = g->f86;
                        } else if (k == 4) {
                            D_00583100.r[p].b2 = lv;
                            sc->f11 = 1;
                            e->fBC |= 0x20000000;
                        }
                    }
                }
            }
            if ((D_004E2F70[0] & 8) && v->pl.f43 == 9) {
                g->f88 = MAX((s16)MIN(g->f86, 0), 0);
            }
        }
    }
    {
        u64 n = D_004E0BFC[0] + 1UL;
        if (n > 0xCDFE5C4) {
            n = 0xCDFE5C4;
        }
        D_004E0BFC[0] = n;
    }
    D_004E2F70[0] &= ~D_004E2F78[0];
    D_004E2F70[0] |= D_004E2F74[0];
    D_004E2F78[0] = 0;
    D_004E2F74[0] = 0;
}
