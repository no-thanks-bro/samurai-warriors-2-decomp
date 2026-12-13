/* func_003271F0 (0x3271F0, 0x5E0) -- PARKED, batch 195: best 90.2% (37 bad, 376 insns for 376).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00327170.c --variants nonmatching/tu_00327170/func_003271F0.c --short
   Phase 0 of the board game scene, the player count (lerp[2] busy -> 0): PS.f586.b0 = fewer
   than two pads; up / down (pad 0) move the PartsSugo6 cursor (func_0029BC70 / func_0029BCF0,
   sound 0); confirm: with one pad only rows 0 and 4 are allowed (else sound 4), row 4 = the
   options (mode 0xE) -> 6, else D_0039C7D1 = row + 1 players, their pl[].f2C.b1 set and the
   others' cleared, mode 1, lerps 2-4, player 0's character = the cursor's -> 1; back: mode
   request 1, fade func_001BF590(0, 6, 8) -> 8; else 0.
   Diff class: one reload. The original reloads D_0039C7D1 (`lbu a3`) for the guard of the
   unrolled first loop's remainder part; MWCC here keeps the stored value (`addiu a3, v0, 1`
   ... `andi a3, a3, 0xFF`), which shifts the unrolled body's registers (t0 -> t1) - every other
   instruction matches.
   What decided the rest (12 runs): the pads through types.h's pad_rep() / pad_trig() (the
   %lo(D_0043FA65) loads; padn_*(0) computes the record address: 84.8%), G (struct view) in
   both loops (GC in the first loop stops the unrolling: 67-73%), no explicit return in the
   up arm.
   Tried for the reload (no change): the store as `(u8)(x)`, through a u8 local, through
   `*(u8 *)&`, `D_0039C7D1 = f589; D_0039C7D1++` (88.4%), the bound as `*&D_0039C7D1` or an
   inline, a while loop, a record pointer, the loops as a static inline (with the count read
   inside or passed: 82.4%), GC in the second loop, the pragma sweep (nothing better), the
   byte defined in the file (`u8 D_0039C7D1;` before the function, harness only: no change).
*/
//@ func_003271F0 0x3271F0
//== best
int func_003271F0(void)
{
    int n = func_00327170();
    int i;
    T327Lerp *l;

    if (t327_busy(&PS.lerp[2])) {
        return 0;
    }
    if (n < 2) {
        PS.f586.b0 = 1;
    } else {
        PS.f586.b0 = 0;
    }
    if (pad_rep() & 0x1000) {
        func_0029BC70();
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
        
    } else if (pad_rep() & 0x4000) {
        func_0029BCF0();
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
    } else if ((pad_trig() & 0x800) || (pad_trig() & 0x40)) {
        if (n < 2 && PS.f589 != 0 && PS.f589 != 4) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            return 0;
        }
        if (PS.f589 == 4) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            PS.f588 = PS.f587;
            PS.f587 = 0xE;
            func_00299BF0(0xE);
            return 6;
        }
        D_0039C7D1 = PS.f589 + 1;
        for (i = 0; i < D_0039C7D1; i++) {
            G->pl[i].f2C.b1 = 1;
        }
        for (; i < 4; i++) {
            G->pl[i].f2C.b1 = 0;
        }
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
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
        G->pl[0].f15 = CSW.list[CSW.cur];
        return 1;
    } else if (pad_trig() & 0x10) {
        t327_mode_req(1);
        func_001BF590(0, 6, 8);
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 8;
    }
    return 0;
}
