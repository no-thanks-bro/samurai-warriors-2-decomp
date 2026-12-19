/* func_0028A820 (tu_00289F90, 0x140) - MATCH, batch 288 (study): the parked file's best version with the second money through the reused local top (`top = T28A_GAME->pl[ord[1]].money; if (T28A_GAME->pl[j].money < top * 3 / 2)`): a second definition of top keeps the ord[1] load in its own statement, numbered before player j's money (tools/regwhatif.py: number r61 (ord[1]) before r60 (j's money)). `top = ord[1]` as the index matches too; a new single-definition local k does not (substituted). func_0028A960 has the same residue (batch 228) - the same form is worth one run there. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00289F90.c --variants staging/fixes/tu_00289F90__func_0028A820.c */
/* func_0028A820 (tu_00289F90, 0x140): PARKED by batch 228 - best 93.6% (my money vs the second money: a0 / a1 swapped). A --variants
   file against src/tu_00289F90.c (batch 228 wrote it against staging/tu_00289F90.c).

   Best: "best" 93.6% (5 bad of 78) - registers only: in `pl[j].money < pl[ord[1]].money * 3 /
   2` the original holds ord[1] in a1 and the player's money in a0 (ours the other way round).
   Tried (3 runs + one pragma_variants run, --set all: nothing above 93.6%): a T28APl pointer
   for player j (89.9%), the operands swapped (`> `, 87.2%), `3 * m / 2`, the b1 test through
   the pointer. func_0028A960 has the same residue (the ord[1] load scheduled earlier). */
//@ func_0028A820 0x28A820
//== fix
int func_0028A820(int j, int sq) {
    int ord[4];
    int top;
    if (!T28A_GAME->pl[j].f2C.b1) {
        return 0;
    }
    if (func_00289970(j, ord) != 0) {
        return 0;
    }
    top = T28A_GAME->pl[ord[0]].money;
    if (top <= (int)func_0028AD50() / 2) {
        return 0;
    }
    top = T28A_GAME->pl[ord[1]].money;
    if (T28A_GAME->pl[j].money < top * 3 / 2) {
        return 0;
    }
    func_00288B80();
    return func_00288B30(j, sq) >= 2;
}
