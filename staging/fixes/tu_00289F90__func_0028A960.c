/* func_0028A960 (tu_00289F90, 0x150) - MATCH, batch 288 Part C (study): the parked best with the ord[1] index loaded into the reused local top before the comparison, top = ord[1]; if (T28A_GAME->pl[j].money < T28A_GAME->pl[top].money * 3 / 2) (tools/regwhatif.py class of func_0028A820: the ord[1] load numbered first). The func_0028A820 form (top = the second money) gives [order] 89.2% here. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00289F90.c --variants staging/fixes/tu_00289F90__func_0028A960.c */
/* func_0028A960 (tu_00289F90, 0x150): PARKED by batch 228 - best 94.0% (the ord[1] load scheduled after the base). A --variants
   file against src/tu_00289F90.c (batch 228 wrote it against staging/tu_00289F90.c).

   Best: "best" 94.0% (6 bad of 83) - the original loads ord[1] (`lw a0, 0x34(sp)`) right after
   j * 3, before the base's addiu, and reuses a0 for the player's money; ours loads it later
   into v1. What made it (81.9% -> 94.0%): the 0 / 1 result as an enum local (T28ABool r; if /
   else), which keeps the branches (`sltiu at; beqz; b; li 1; li 0`); the twins func_0028AAB0
   and func_0028AC00 MATCH with it.
   Tried (2 runs + one pragma_variants run, --set all: nothing above 94.0%): locals for ord[1],
   for player j's money, for the second money and a T28APl pointer (all 94.0%), the operands
   swapped (67.5%). Same residue as func_0028A820. */
//@ func_0028A960 0x28A960
//== fix
int func_0028A960(int j) {
    int ord[4];
    int top;
    T28ABool r;
    
    if (D_005C127A.f0D.b4) {
        return 0;
    }
    if (func_00289970(j, ord) != 0) {
        return 0;
    }
    top = T28A_GAME->pl[ord[0]].money;
    if (top < (int)func_0028AD50() / 2) {
        return 0;
    }
    top = ord[1];
    if (T28A_GAME->pl[j].money < T28A_GAME->pl[top].money * 3 / 2) {
        return 0;
    }
    if (t28a_rand() % 100 < 20) {
        r = T28A_YES;
    } else {
        r = T28A_NO;
    }
    return r;
}
