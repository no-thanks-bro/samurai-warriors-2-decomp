/* The end test of the board game: a player has the money goal, three are out, or no human player is still in.
   func_0028ADB0 (tu_00289F90, 0xC0) - MATCH, batch 326 Part J (study; was 93.8%). What made it match: the second loop reads
   through a pointer of the block's type at D_005BE140 + k * 0x30, its members through pl[0] (the whole offset stays in the
   loads and the base is formed again); the size as an int literal (sizeof, unsigned: 69.2%). The first loop is the plain index form. No edit outside the function.
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_00289F90__func_0028ADB0.c */
//@ func_0028ADB0 0x28adb0
//== fix
int func_0028ADB0(void) {
    int g = func_0028AD50();
    int k;
    int n;
    int f;
    T28AGame *q;
    for (k = 0; k < 4; k++) {
        if (g <= T28A_GAME->pl[k].money) {
            return 1;
        }
    }
    n = 0;
    f = 0;
    for (k = 0; k < 4; k++) {
        q = (T28AGame *)(D_005BE140 + k * 0x30);
        if (q->pl[0].f1C == 1) {
            n++;
        } else if (q->pl[0].f2C.b1) {
            f = 1;
        }
    }
    if (n >= 3) {
        return 1;
    }
    return !f;
}
