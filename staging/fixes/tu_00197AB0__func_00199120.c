/* What it is: condition 0xD: a[0] = 0: script value D_004CA8CD (op a[1]) a[2]; 1: the stage is the
 * one of the player's character and its count (GameState.f2548[k][3]) is 2 or more; 2: the number
 * D_004E2FA8 + 1 lies within [a[1], a[2]] (0 = no bound).
 * func_00199120 (tu_00197AB0, 0x220): MATCH (was 98.5%), batch 332 Part E. What made it match: the
 * character-to-stage switch AND its compare with the current stage as one inline that takes the
 * character first and the stage second (two loads as arguments, in this order, before the switch),
 * with #pragma opt_propagation off around the function (without it the character's load moves down
 * into the switch).
 */
/* the stage of character chara (0x18 = none) is stage */
static inline int T197SameStage(int chara, int stage) {
    int k = 0;
    switch (chara) {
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
    return stage == k;
}

#pragma opt_propagation off
//@ func_00199120 0x199120
//== fix
u8 func_00199120(u16 *a) {
    switch (a[0]) {
    case 0:
        if (func_00198010((s16)a[2], D_004CA8CD[0], (s16)a[1])) {
            return 3;
        }
        break;
    case 1:
        if (D_004E18C5[0] >= 2 && D_004E2DC0[0] == 0) {
            if (T197SameStage(D_004E2DF0[0], D_004E2DC4[0]) && T197_GS->f2548[D_004E2DC4[0]][3] >= 2) {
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
#pragma opt_propagation on
