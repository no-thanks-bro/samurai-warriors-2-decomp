/* func_003283A0 (tu_00327170, 0x2D0) - MATCH, batch 288 Part C (study): the parked best with the second colour store through the reused loop counter k, k = G->ord[1]; GC->pl[k].f2B = 1; (tools/regwhatif.py: the constant 1 r110 after the ord[1] load r111 - the class of func_00327EA0), and the four colour stores through the cast view GC (the 0x2E73 member offset stays in the sb; through G it folds into the base: [referent]). Also matching: t (the swap byte) instead of k, the counter for stores 1-3 or 0-3. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00327170.c --variants staging/fixes/tu_00327170__func_003283A0.c */
/* func_003283A0 (0x3283A0, 0x2D0) -- PARKED, batch 196: best 93.3% (12 bad, 178 insns for 178)
   against the unit (D_005BE140 a struct-typed global, which func_00328670 / 0x327DB0 need; the
   swap through G->ord gives the same 93.3%). An earlier draft of batch 196, with D_005BE140
   declared `u8 []` and a cast view, reached 94.4% (10 bad) - not possible in this unit. (Batch
   211 checked that the score did not fall: this file against the unit before batch 207, and
   batch 196's own copy against its staging file, both give 93.3%; only this line said 94.4%.)
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00327170.c --variants nonmatching/tu_00327170/func_003283A0.c --short
   Phase 4 of the board game scene: the turn order shuffled by one random swap, then the pads:
   0x40 = start (sound 1, hold 0x78 frames then phase 5, the piece colours by turn order,
   func_0017C150) -> 7; 0x10 = back (sound 2, board UI mode 3, panels 3-5) -> 3; 4 while
   panel 5 moves or nothing was pressed.
   Diff class: registers only, in the four colour stores `G->pl[G->ord[k]].f2B = k`: the
   original keeps the constants 1 / 2 / 3 in a3 / a2 / a1 and the index temp in t0, ours puts
   1 in t0 and the temp in a3. The instruction order is the original's.
   What decided the rest: the turn bytes as members of the game block (G->ord, not the
   separate D_005C127A struct: each ord load stays after the store before it, 86.0% -> 87.2%);
   the swap through the incomplete array D_005C127A[] with u32 indices (the %lo(D_005C127A)
   base, 87.6% -> 94.4%).
   Tried (10 runs + the pragma sweep, nothing better): the colours as an unrolled loop over k
   or i, through sugoroku.h's SG_GAME, a local game pointer, a player pointer, u8 * stores; the
   swap through pointers into G->ord (87.1%).
*/
extern u8 D_005C127A[];
//@ func_003283A0 0x3283A0
//== fix
int func_003283A0(void)
{
    u32 m = 0;
    u32 i;
    u32 j;
    u8 t;
    T327Lerp *l;
    int k;

    if (!(func_00102090() & 3)) {
        func_00244890(3, 0, 0x2CDC, 0x2CDC, 0x1000);
    }
    i = t327_rand() & 3;
    j = t327_rand() & 3;
    t = D_005C127A[i];
    D_005C127A[i] = D_005C127A[j];
    D_005C127A[j] = t;
    if (t327_busy(&PS.lerp[5])) {
        return 4;
    }
    for (k = 0; k < 5; k++) {
        m |= padn_trig(k);
    }
    if (m & 0x40) {
        T327_SB.hold = 0x78;
        T327_SB.next = 5;
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        GC->pl[G->ord[0]].f2B = 0;
        k = G->ord[1];
        GC->pl[k].f2B = 1;
        GC->pl[G->ord[2]].f2B = 2;
        GC->pl[G->ord[3]].f2B = 3;
        func_0017C150();
        return 7;
    }
    if (m & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        PS.f588 = PS.f587;
        PS.f587 = 3;
        l = &PS.lerp[3];
        T327_LSET(l, 0)
        l = &PS.lerp[4];
        T327_LSET(l, 0x80)
        l = &PS.lerp[5];
        T327_LSET(l, 0)
        func_00299BF0(3);
        PS.f589 = 0;
        return 3;
    }
    return 4;
}
