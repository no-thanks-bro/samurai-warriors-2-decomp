/* What it does: the new-game reset of both players (as func_001A4F70, plus the character, f10 and the officer
 * taken) and of the battle words, then func_001A4990 for both players.
 * MATCH (batch 326 Part B; was 88.3%). Needs func_001A4990 static (its fix file, same commit: only this function calls
 * it and it never writes v0, so v0 stays live from the func_001A27E0 call to this void function's end - the luis of the
 * tail take v1 / a0 and the first argument is set last). No other edit outside the function. */
extern u8 D_004E2FD8[];             /* = GS->f4528, the battle count */
//@ func_001A50E0 0x1a50e0
//== fix
void func_001A50E0(void) {
    int i;
    int k;
    GS->pl[0].f42 = 0;
    GS->pl[1].f42 = 4;
    D_004E2FC4[0] = 0;
    D_004E2FC8[0] = 0;
    for (i = 0; i < 2; i++) {
        GS->pl[i].chara = 0x1A;
        GS->pl[i].f04 = 0;
        t1a_set08m(&GS->pl[i], 0);
        GS->pl[i].f0C = 0;
        GS->pl[i].f10 = 0;
        for (k = 0; k < 5; k++) {
            GS->pl[i].f1C &= ~(1 << k);
            GS->pl[i].f20[k] = 0;
        }
        GS->pl[i].f34 = -1;
        GS->pl[i].f38 = 0;
        GS->pl[i].f3A = 0;
        GS->pl[i].f3E = 0;
        GS->pl[i].f42 = 0;
        GS->mine[i].f0 = 0x36;
        GS->mine[i].f4 = 0;
    }
    func_001A2790();
    func_001A27E0();
    D_004E2F70[0] = 0;
    D_004E2F74[0] = 0;
    D_004E2F78[0] = 0;
    D_004E2F7C[0] = 0;
    D_004E2F80[0] = 0;
    D_004E2FA8[0] = 0;
    D_004E2FAC[0] = 0;
    D_004E2FB0[0] = 0;
    D_004E2FD8[0] = 0;
    func_001A4990(0);
    func_001A4990(1);
}
