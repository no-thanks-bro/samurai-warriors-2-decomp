/* func_0028ADB0 (tu_00289F90, 0xC0): PARKED by batch 228 - best 93.8% (the base of the second loop not reloaded). A --variants
   file against src/tu_00289F90.c (batch 228 wrote it against staging/tu_00289F90.c).

   Best: "best" 93.8% (4 bad of 48) - the version below walks a T28APl pointer in the second
   loop, which gives the original's registers but folds 0x2E48 into the pointer (the original
   keeps D_005BE140 itself and the offsets 0x2E64 / 0x2E74 in the loads). The index form
   (`T28A_GAME->pl[k].f1C`, the natural one) gives 77.1%: there MWCC keeps the base of the
   first loop in a1 for the second loop, the original builds it again (lui / addiu) and uses
   the first loop's base register itself as that loop's pointer.
   Tried (5 runs + one pragma_variants run, --set all: nothing above 93.8%): `g <= money` (the
   first loop's `slt at; bnez` - kept), `!f` vs `f == 0` (`sltu; xori` = `!f`), u32 g, two
   loop variables (62.5%), raw byte loads in either loop, SG_GAME for the second loop, an
   inline for the first loop (63.5%), `continue` forms.
   Lead: a form in which the second loop's base is a new expression (not a CSE of the first). */
//@ func_0028ADB0 0x28adb0
//== best
int func_0028ADB0(void) {
    int g = func_0028AD50();
    int k;
    int n;
    int f;
    T28APl *p;
    for (k = 0; k < 4; k++) {
        if (g <= T28A_GAME->pl[k].money) {
            return 1;
        }
    }
    n = 0;
    f = 0;
    p = T28A_GAME->pl;
    for (k = 0; k < 4; k++, p++) {
        if (p->f1C == 1) {
            n++;
        } else if (p->f2C.b1) {
            f = 1;
        }
    }
    if (n >= 3) {
        return 1;
    }
    return !f;
}
