/* func_00199510 (0x199510) -- PARKED, batch 134: best 55.6% (16 bad, 36 insns).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00197AB0.c --variants staging/nonmatching/tu_00197AB0/func_00199510.c --short
   Diff class: operand order / registers.
   Condition 0x9: player a[0]'s word 4 minus script value a[1], compared (op a[3]) with a[2];
   result 1 / 2 for player 0 / 1.
   What decided the rest (about 6 runs): `int v = pl.f04; v -= blk;` as a separate statement
   (26 bad -> 16 bad): only that makes MWCC read a[0] first like the original.
   Residual (16 bad): the original reads a[0], a[3], a[1], a[2] (pl first, then the call's first
   argument, then the table) with the table base in a1 and the game state in v0; ours reads
   a[1] before a[3] and swaps the two base registers. Tried without effect (all 26 bad): the
   difference in the call argument in every operand form (cast / direct members, negated,
   pointer locals, int locals for the indices, (int) / (u32) index casts, a T197Pl pointer
   local), v as a local used in the argument, an op local for a[3]. Next: GsPlayer.f04 read
   through a 2-D int view of the game state, or an inline helper around func_00198010. */
//@ func_00199510 0x199510
//== best
u8 func_00199510(u16 *a) {
    u8 r = 0;
    int v = ((T197Pl *)&T197_GS->pl[a[0]])->f04;
    v -= T197_BLK->f1BA8[a[1]];
    if (func_00198010(a[3], v, a[2])) {
        r = (u8)(a[0] == 0 ? 1 : 2);
    }
    return r;
}
