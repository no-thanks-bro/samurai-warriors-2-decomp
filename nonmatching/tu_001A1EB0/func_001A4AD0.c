/* func_001A4AD0 (0x1A4AD0, 0x360, tu_001A1EB0) - PARKED, batch 152 (8 runs). 62.6% (97 bad,
 * 214 / 214); the pragma sweep: best `repositioncode` off at 65.4 per cent (not kept).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants nonmatching/tu_001A1EB0/func_001A4AD0.c
 * The per-frame item effects of both players (unless D_0039C4A8, D_004E2F70 & 0x2BE0000 or
 * ready_4E5BCE()): func_001A1EB0(p), the side's battle entry reset (scale 1.0, f11 0, fBC bits
 * 27..29 off), then per timer k < 5 with its bit in pl.f1C: count f20[k] down (-1 = for ever),
 * clear the bit at 0, else the level (2 under 300 frames, else 1) into D_00583100 + 0x364 and
 * the effect (k 1 / 2: scale x / y 2.0 + an fBC bit, 3: gauge f88 = f86, 4: f11 = 1 + a bit);
 * mode 9 with D_004E2F70 & 8 clears f88. Then the frame counter D_004E0BFC (u64 sum, stops
 * at 0xCDFE5C4) and D_004E2F70 = (D_004E2F70 & ~D_004E2F78) | D_004E2F74, both cleared.
 * Exact: the head, the outer loop (s1 / s0 IVs), the entry reset with the hoisted &e->g /
 * &e->sc, the gauge clamp MAX((s16)MIN(f86, 0), 0), the tail (not checked in detail: it is
 * after the first difference's register shifts but the same instructions).
 * Left: the timer loop's induction variables. The original keeps three (k in t8, 4k in t7,
 * pl + 4k in t6): the decrement's address is s1 + t7 (+0x4360), the reread for `== 0` / `< 300`
 * goes through t6 and is shared by both tests. Ours: one pointer IV for every access (56.5%),
 * or (this version) the decrement through `&f20[(u32)k]` and the `== 0` read through
 * `f20[(u32)k]` (a per-pass `sll`, no 4k IV; the `< 300` read then reloads through the pointer
 * IV). Tried: the decrement as a pointer local, as an inline on the pointer, as an inline on
 * (p, k); the level as an inline with returns (the original's stray nops after `b` hint at one);
 * one read into a local for both tests; `int` / `u8` level. Next idea: a 4k IV appears when
 * the index expression is a byte offset (`*(u32 *)((u8 *)pl->f20 + o)` with o += 4), or the
 * timers are a second array view of the player record. */
//@ func_001A4AD0 0x1A4AD0
//== best
void func_001A4AD0(void) {
    int p;
    if (D_0039C4A8 == 0 && !(D_004E2F70[0] & 0x2BE0000) && !ready_4E5BCE()) {
        for (p = 0; p < 2; p++) {
            T1ASide s;
            T1ABe *e;
            T1AEnt *g;
            T1ASc *sc;
            int k;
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
                if (GS->pl[p].f1C & bit) {
                    {
                        u32 *t = &GS->pl[p].f20[(u32)k];
                        if (*t != -1) {
                            *t = MAX(*t, 1) - 1;
                        }
                    }
                    if (GS->pl[p].f20[(u32)k] == 0) {
                        GS->pl[p].f1C &= ~bit;
                    } else {
                        int lv = GS->pl[p].f20[k] < 300 ? 2 : 1;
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
            if ((D_004E2F70[0] & 8) && GS->pl[p].f43 == 9) {
                g->f88 = MAX((s16)MIN(g->f86, 0), 0);
            }
        }
    }
    {
        u64 t = D_004E0BFC[0] + 1UL;
        if (t > 0xCDFE5C4) {
            t = 0xCDFE5C4;
        }
        D_004E0BFC[0] = t;
    }
    D_004E2F70[0] = (D_004E2F70[0] & ~D_004E2F78[0]) | D_004E2F74[0];
    D_004E2F78[0] = 0;
    D_004E2F74[0] = 0;
}
