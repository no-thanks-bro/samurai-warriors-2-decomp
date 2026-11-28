/* func_002E9140 - A --variants file for the real unit:
 *   tools/dk.sh python3 tools/mwcc_try.py src/ModelSugo6.c --variants nonmatching/ModelSugo6/func_002E9140.c --short
 * Score in the real unit (batch 46): best 5 bad, orig 130 / comp 128, 96.2%. Residual: two selects needing opposite opt_rebuildconditionals settings.
 * Staging notes (batch 41/43):
   PARKED 96.2% (5 bad; batch 43, 7 compare runs + 1 compile error):
   pragma conflict. The square-count ternary `D_005C127F == 1 ? 0x50 : 0x39` comes out with
   the original's padding nops (`b; li 0x50; nop` / `li 0x39; nop`) only under
   `opt_rebuildconditionals off` (as in 0x2E78E0 / 79A0 / 8D30 / 9350), but under that
   pragma the player-colour select (`bnez; nop; b; li a3, 4` / `lbu a3`) also gets a nop
   after each arm, which the original does not have. The pragma state at the END of a function applies to all of it (tried
   in-body on/off pairs). Best form below (no pragma; only the two count nops missing).
   Also learnt: the u8-index form of the record reads (not SG_GAME->pl[k]) keeps MWCC from
   sharing one &D_005BE140 register between the square loop's IV and the colour lookup;
   `k >= 4 ? 4 : ..` (the 4 arm first) gives `slti v0; bnez` to the load arm.
   Data: the byte at 0x2F0A + 6 * i of D_005BE140 = owner of square i (0..3, 4+ = none);
   0x2E73 + 0x30 * k = SgPl.f23, colour of player k's pieces. */
//@ func_002E9140 0x2E9140
//== best
void func_002E9140(int load) {
    SgBlk *const b = &D_005C5C30;
    int t0;
    int t1;
    int next;
    int vram;
    int i, j;
    int k, c;
    if (load) {
        SgTex *t = b->tex;
        SgTexEnt *e = (SgTexEnt *)(t + 1);
        vram = 0x1820;
        for (i = 0; i < 21; i++) {
            func_00107790((u8 *)t + t->f8 * e[D_0038EFF0[i][1]].f0, vram, 0x4000, &next, 0);
            vram = next;
        }
    }
    b->texk = 0x27;
    b->texc = 0xFF;
    for (i = 0; i < 4; i++) {
        func_002E7BC0(i);
    }
    for (i = 0; i < 2; i++) {
        func_002E6370(i, 1);
    }
    for (i = 0; (D_005C127F[0] != 1 ? 0x39 : 0x50) > i; i++) {
        func_002E72F0(i, &t0, &t1);
        k = D_005BE140[0x2F0A + i * 6];
        if (k >= 4) c = 4; else c = D_005BE140[0x2E73 + k * 0x30];
        func_002E7580(i, t0, t1, c);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (i >= 4) c = 4; else c = D_005BE140[0x2E73 + i * 0x30];
            func_002E8050(i, j, 3, c);
        }
    }
    func_002E8420(0, 4);
    func_002E87D0(2, 4);
}
