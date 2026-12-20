/* func_001A4F70 (0x1A4F70, 0x170, tu_001A1EB0) - PARKED, batch 148. 97.8% (3 bad, 91 / 91; 98.9% with the batch's header copy).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants nonmatching/tu_001A1EB0/func_001A4F70.c
 * The battle reset of both players (pad indices unless mode 3, counters, the f20[] slots and
 * their bits in f1C, f34 / f38 / f3A / f3E, bit 0 of f44, the own item's f4), then
 * func_001A2790 / 27E0 and the words D_004E2F80 / FAC / FB0 / FD4 / FD6 / FD9.
 * Exact: everything but one lui. What matched on the way: no local player pointer
 * (GS->pl[i].x, MWCC makes the IV itself), the f08 / f0C helper reading f08 back
 * (`if (q->f0C < q->f08) q->f0C = q->f08;` keeps the original's v1 = 0 compare and the stray
 * nop; with the parameter it is folded away), the k-loop of bit clears as written.
 * Left: `lui a0, %hi(D_004E2FB0)` comes one store early. Tried: D_004E2FA8[1] / [2] for
 * FAC / FB0; the pragma sweep moved nothing.
 * no declaration-order sweep (regwhatif: graph differs, batch 292) - two need one colour: r74 and
 * r75 both need a0, live together in ours. */
//@ func_001A4F70 0x1A4F70
/* t1a_set08m: in src/tu_001A1EB0.c since batch 152 */
//== best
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
    GS->f4524 = 0;
    GS->f4526 = 0;
    GS->f4529 = 0;
}
