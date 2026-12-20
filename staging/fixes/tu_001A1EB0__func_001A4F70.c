/* func_001A4F70 (tu_001A1EB0, 0x170) - MATCH, batch 294 Part B (study): the six game-state words
 * of the tail each as its own symbol - D_004E2F80[0], D_004E2FAC[0], D_004E2FB0[0] and the three
 * gauges after them as D_004E2FD4[0] / D_004E2FD6[0] / D_004E2FD9[0] (s16, s16, u8; = GS->f4524 /
 * f4526 / f4529), not through the GS view. A store at an offset of the D_004DEAB0 block is
 * flagged as such in MWCC's PCode and the scheduler after register allocation keeps those in
 * the pre-allocation pairing (lui a0; sw; lui a0; sw ...); stores to separate symbols are paired
 * as in the original (lui a0; lui v1; sw; sw). Batch 148's best was 97.8% (the FB0 lui one
 * store early; batch 284's byte-offset FB0: 98.9%). Any of the six through GS or as a byte
 * offset of D_004DEAB0: 2-4 bad (the sweep of 64 spellings; S_B_S_S_S_S and S_B_S_S_G_S match
 * too, FAC as a byte offset).
 * The three externs below are new (no header or unit declares them; they are labels of
 * asm/data/bss.bss.s): put them into the unit's "---- data ----" block next to D_004E2FCC..FD2.
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants staging/fixes/tu_001A1EB0__func_001A4F70.c -f func_001A4F70
 * then delete nonmatching/tu_001A1EB0/func_001A4F70.c */
extern s16 D_004E2FD4[];            /* = GS->f4524 */
extern s16 D_004E2FD6[];            /* = GS->f4526 */
extern u8 D_004E2FD9[];             /* = GS->f4529 */
//@ func_001A4F70 0x1A4F70
//== fix
void func_001A4F70(void) {
    int i;
    int k;
    if (D_004E2DC0[0] != 3) {
        GS->pl[0].f42 = 0;
        GS->pl[1].f42 = 4;
    }
    for (i = 0; i < 2; i++) {
        GS->pl[i].f04 = 0;
        t1a_set08m(&GS->pl[i], 0);
        GS->pl[i].f0C = 0;
        func_001A4A30(i);
        for (k = 0; k < 5; k++) {
            GS->pl[i].f1C &= ~(1 << k);
            GS->pl[i].f20[k] = 0;
        }
        GS->pl[i].f34 = -1;
        GS->pl[i].f38 = 0;
        GS->pl[i].f3A = 0;
        GS->pl[i].f44.b0 = 0;
        GS->pl[i].f3E = 0;
        GS->mine[i].f4 = 0;
    }
    func_001A2790();
    func_001A27E0();
    D_004E2F80[0] = 0;
    D_004E2FAC[0] = 0;
    D_004E2FB0[0] = 0;
    D_004E2FD4[0] = 0;
    D_004E2FD6[0] = 0;
    D_004E2FD9[0] = 0;
}
