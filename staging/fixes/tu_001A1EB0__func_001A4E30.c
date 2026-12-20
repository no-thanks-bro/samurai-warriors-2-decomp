/* func_001A4E30 (tu_001A1EB0, 0x130) - MATCH, batch 294 Part B (study): two changes from batch
 * 148's version - (1) the player stores in the natural order, player by player (chara, f34, f38,
 * f3A, f3E, f42, then the mine slot's f0), not in the original's scheduled order: MWCC's
 * scheduler makes the original's pairs and its run of single `lui v0` stores out of it;
 * (2) the tail words each as its own symbol (D_004E2F70 / 74 / 78 / 7C / 80, D_004E2FCC / CE /
 * D0 / D2 - all declared in the unit or types.h already), not GS->f44C4 / f44C8 / f451C.. :
 * stores at an offset of the D_004DEAB0 block keep their pre-allocation pairing (see
 * func_001A4F70's fix). Batch 148's best was 90.4%; the tail alone 93.2%; the order alone
 * (every single-statement move of up to five places, 101 orders with the new tail): 89-93.2%,
 * only this order matches. Volatile stores, byte offsets or separate symbols for the player
 * fields changed nothing.
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants staging/fixes/tu_001A1EB0__func_001A4E30.c -f func_001A4E30
 * then delete nonmatching/tu_001A1EB0/func_001A4E30.c */
//@ func_001A4E30 0x1A4E30
//== fix
void func_001A4E30(void) {
    func_00118BC0(&D_004DEAB0, 0x452C);
    func_001A6F70();
    D_004E2DC0[0] = 8;
    GS->pl[0].chara = 0x1A;
    GS->pl[0].f34 = -1;
    GS->pl[0].f38 = 0;
    GS->pl[0].f3A = 0;
    GS->pl[0].f3E = 0;
    GS->pl[0].f42 = 0;
    GS->mine[0].f0 = 0x36;
    GS->pl[1].chara = 0x1A;
    GS->pl[1].f34 = -1;
    GS->pl[1].f38 = 0;
    GS->pl[1].f3A = 0;
    GS->pl[1].f3E = 0;
    GS->pl[1].f42 = 0;
    GS->mine[1].f0 = 0x36;
    func_001A4800(0, 0);
    func_001A4800(1, 0xC);
    func_001A2790();
    func_001A27E0();
    D_004E2F70[0] = 0;
    D_004E2F74[0] = 0;
    D_004E2F78[0] = 0;
    D_004E2F7C[0] = 0;
    D_004E2F80[0] = 0;
    D_004E2FCC[0] = 0;
    D_004E2FCE[0] = 0;
    D_004E2FD0[0] = 0;
    D_004E2FD2[0] = 0;
}
