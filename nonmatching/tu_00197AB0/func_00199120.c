/* func_00199120 (0x199120) -- PARKED, batch 134: best 98.5% (3 bad, 134 insns).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00197AB0.c --variants staging/nonmatching/tu_00197AB0/func_00199120.c --short
   Diff class: load order (scheduling).
   Condition 0xD: a[0] == 0 -> func_00198010 on script value; 1 -> the stage (D_004E2DF0
   mapped through a 26-way switch) equals D_004E2DC4 and that stage's f2548[..][3] >= 2;
   2 -> D_004E2FA8 + 1 within [a[1], a[2]] (0 = no bound).
   What decided the rest (about 10 runs): the range test written `lo <= n && n <= hi` with the
   bound on the left of the lower test (`n >= lo` gives a materialized slt v0: 5 bad -> 3 bad).
   Residual (3 bad, scheduling only): before the switch the original does `lui v0; lui v1;
   lw v0, D_004E2DF0; lw a0, D_004E2DC4` (stage first, two address registers); ours loads
   D_004E2DC4 first and reuses v0. Tried without effect: the stage in a local declared first,
   T197_GS->pl[0].chara / D_004DEAB0.pl[0].chara for the switch, D_004E2DC0[1] and
   (&T197_GS->f4310)[1] for D_004E2DC4, the compare written k == c, the global read twice.
   no declaration-order sweep (regwhatif: graph differs, batch 292) - split web: r57 one value in
   ours, v0 / a0 in the original.
   study 302 Part D (1 run, 4 forms of the 296 pin): stage read into s, then c, then k = 0, switch
   (s) - 98.5%; c volatile or with two definitions 98.5%; the stage read volatile 96.3%. Ours still
   reads D_004E2DC4 first.
   Study 314 Part E (69 versions and the pragma sweep, no gain): member / array / cast view for either
   load, the switch in an inline, comma forms, the stage kept in k, u32 / long / register locals. Why:
   the stage value has one use, so its load moves down into the switch. `#pragma opt_propagation
   off` or both loads volatile loads it first, but into v1 for v0 (7 bad, 96.3%). Next step:
   regwhatif.py on the version with propagation off (untried). */
//@ func_00199120 0x199120
//== best
u8 func_00199120(u16 *a) {
    switch (a[0]) {
    case 0:
        if (func_00198010((s16)a[2], D_004CA8CD[0], (s16)a[1])) {
            return 3;
        }
        break;
    case 1:
        if (D_004E18C5[0] >= 2 && D_004E2DC0[0] == 0) {
            int k = 0;
            int c = D_004E2DC4[0];
            switch (D_004E2DF0[0]) {
            case 0: k = 0; break;
            case 1: k = 1; break;
            case 2: k = 2; break;
            case 3: k = 3; break;
            case 4: k = 4; break;
            case 5: k = 5; break;
            case 6: k = 24; break;
            case 7: k = 6; break;
            case 8: k = 7; break;
            case 9: k = 8; break;
            case 10: k = 9; break;
            case 11: k = 10; break;
            case 12: k = 24; break;
            case 13: k = 11; break;
            case 14: k = 12; break;
            case 15: k = 13; break;
            case 16: k = 14; break;
            case 17: k = 15; break;
            case 18: k = 16; break;
            case 19: k = 17; break;
            case 20: k = 18; break;
            case 21: k = 19; break;
            case 22: k = 20; break;
            case 23: k = 21; break;
            case 24: k = 22; break;
            case 25: k = 23; break;
            }
            if (c == k && T197_GS->f2548[c][3] >= 2) {
                return 3;
            }
        }
        break;
    case 2:
        if (D_004E2F70[0] & 4) {
            int n = D_004E2FA8[0] + 1;
            if (((s16)a[1] == 0 || (s16)a[1] <= n) && ((s16)a[2] == 0 || n <= (s16)a[2])) {
                return 3;
            }
        }
        break;
    }
    return 0;
}
