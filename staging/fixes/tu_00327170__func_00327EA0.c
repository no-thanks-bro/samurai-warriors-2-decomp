/* func_00327EA0 (tu_00327170, 0x500) - MATCH, batch 288 (study): the parked file's best version with the back path's index reloaded into the reused counter i for the first store only (`i = T327_SB.cur; GC->pl[i].f04 = 5; GC->pl[T327_SB.cur].f15 = ...;`): i's later web puts the index load before the constant 5 (tools/regwhatif.py: r211 after r212). Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00327170.c --variants staging/fixes/tu_00327170__func_00327EA0.c */
/* func_00327EA0 (0x327EA0, 0x500) -- PARKED, batch 195: best 98.4% (5 bad, 319 insns for 319).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00327170.c --variants nonmatching/tu_00327170/func_00327EA0.c --short
   Phase 3 of the board game scene, the set-up panel (lerp[4] busy -> 3): up / down move the
   row PS.f589 (mod 3), left / right change the board size G->size (0..1) or the option
   G->f3140 (0..3), confirm on row 2 starts the game (sound 1, mode 4, lerps 4 / 5) -> 4, back
   undoes the last character pick (D_0039C7D2--, the player's f04 = 5, f15 = the cursor's
   character) -> 1; else 3.
   Diff class: registers only, in the back path: the constant 5 and the reloaded index
   D_0039C7D2 in t3 / t2, the original t2 / t3 (5 lower = numbered later).
   What decided the rest (12 runs): the pads as `rep |= padn_rep(i); trig |= padn_trig(i);`
   (u32, rep declared first); the decrement `old - MIN(old, 1)`; the increments as `(old + 1 >
   K) ? K : old + 1` (the K arm coalesced with the case constant 1: MIN / an if gave other
   registers or the other branch sense, 90-94%); NO explicit `return 3` in the up / down arms
   (the first arm's `b epilogue; li v0, 3` is the delay-slot filler's, an explicit return gave
   it to the second arm too: 97.8%).
   Tried for the 5 / index pair (no change): the two stores swapped (87.8%), a record pointer, an
   index local (block or function scope, declared first or last), the list byte first, the 5 as
   a reused variable (`i = 5`), two inlines (the 5 as a parameter), the pragma sweep.
*/
//@ func_00327EA0 0x327EA0
//== fix
void func_00292D50(void);
extern u8 D_005C1CD6[];
extern u8 D_005C1CDC[];


int func_00327EA0(void)
{
    u32 rep = 0;
    u32 trig = 0;
    int i;
    T327Lerp *l;

    if (t327_busy(&PS.lerp[4])) {
        return 3;
    }
    for (i = 0; i < 5; i++) {
        rep |= padn_rep(i);
        trig |= padn_trig(i);
    }
    if (rep & 0x1000) {
        int old = PS.f589;
        int n = (old + 2) % 3;

        PS.f589 = n;
        if (old != n) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    } else if (rep & 0x4000) {
        int old = PS.f589;
        int n = (old + 1) % 3;

        PS.f589 = n;
        if (old != n) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    } else if (rep & 0x8000) {
        switch (PS.f589) {
        case 0: {
            int old = G->size;
            int n = old - MIN(old, 1);

            G->size = n;
            if (old != n) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            break;
        }
        case 1: {
            int old = G->f3140;
            int n = old - MIN(old, 1);

            G->f3140 = n;
            if (old != n) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            break;
        }
        }
    } else if (rep & 0x2000) {
        switch (PS.f589) {
        case 0: {
            int old = G->size;
            int n = (old + 1 > 1) ? 1 : old + 1;
            G->size = n;
            if (old != n) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            break;
        }
        case 1: {
            int old = G->f3140;
            int n = (old + 1 > 3) ? 3 : old + 1;
            G->f3140 = n;
            if (old != n) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            break;
        }
        }
    } else if (trig & 0x840) {
        if (PS.f589 != 2) {
            PS.f589 = 2;
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        } else {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            PS.f588 = PS.f587;
            PS.f587 = 4;
            l = &PS.lerp[4];
            T327_LSET(l, 0)
            l = &PS.lerp[5];
            T327_LSET(l, 0x80)
            func_00299BF0(4);
            func_00292D50();
            return 4;
        }
    } else if (trig & 0x10) {
        PS.f588 = PS.f587;
        PS.f587 = 1;
        l = &PS.lerp[2];
        T327_LSET(l, 0)
        l = &PS.lerp[3];
        T327_LSET(l, 0)
        l = &PS.lerp[4];
        T327_LSET(l, 0)
        func_00299BF0(1);
        func_002ADEE0(6);
        T327_SB.cur--;
        i = T327_SB.cur;
        GC->pl[i].f04 = 5;
        GC->pl[T327_SB.cur].f15 = D_005C1CDC[D_005C1CD6[0]];
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 1;
    }
    return 3;
}
