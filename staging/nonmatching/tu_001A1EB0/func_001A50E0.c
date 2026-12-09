/* func_001A50E0 (0x1A50E0, 0x180, tu_001A1EB0) - PARKED, batch 148. 86.2% (20 bad, 94 / 94; 88.3% with the batch's header copy).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001A1EB0.c --variants staging/nonmatching/tu_001A1EB0/func_001A50E0.c
 * The new-game reset of both players (as 0x1A4F70 plus chara 0x1A, f10, the own item 0x36),
 * the words D_004E2F70 .. FB0 and FD8, then func_001A4990 for both players.
 * Exact: the loop (the 0x1A4F70 lessons). Left: the tail. The original pairs v1 / a0 for the
 * lui of each word and sets a0 = 0 for the first func_001A4990 call last; MWCC hoists
 * `daddu a0, zero, zero` to the top of the block and pairs v0 / v1. Tried: D_004E2F70[1] / [2]
 * for F74 / F78, D_004E2FA8[1] / [2], D_004E2F70[3] / [4], the two calls as a loop (47%);
 * the pragma sweep moved nothing. */
//@ func_001A50E0 0x1A50E0
static inline void t1a_set08m(T1APl *q, u32 v) {
    q->f08 = v;
    if (q->f0C < q->f08) {
        q->f0C = q->f08;
    }
}
//== best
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
    GS->f44C4 = 0;
    GS->f44C8 = 0;
    D_004E2F7C[0] = 0;
    D_004E2F80[0] = 0;
    D_004E2FA8[0] = 0;
    D_004E2FAC[0] = 0;
    D_004E2FB0[0] = 0;
    GS->f4528 = 0;
    func_001A4990(0);
    func_001A4990(1);
}
