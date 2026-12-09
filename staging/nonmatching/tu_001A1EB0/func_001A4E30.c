/* func_001A4E30 (0x1A4E30, 0x130, tu_001A1EB0) - PARKED, batch 148. 90.4% (12 bad, 73 / 73; 93.2% with the batch's header copy).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001A1EB0.c --variants staging/nonmatching/tu_001A1EB0/func_001A4E30.c
 * Resets the game state: clears D_004DEAB0 (0x452C), func_001A6F70, mode 8, both players
 * (chara 0x1A, f34 -1, the counters, pad index f42), the carried officers 0 and 0xC
 * (func_001A4800), the drops / pick-ups (func_001A2790 / 27E0) and the words after them.
 * Left: the original gives every store its own lui in v0, strictly in source order from
 * pl[0].f42 on; MWCC here pairs two lui registers and moves pl[1].f3E above pl[1].f38
 * (the stores at 0x4382 / 0x4388 / 0x43C6). Tried: direct GameState members for the player
 * fields (with a scratch header that has f34 / f38 / f3A / f3E in GsPlayer; 93.2%),
 * per-player order, a loop over the players (67%), types.h symbols (D_004E2E38, D_004E2F70[1]);
 * the pragma sweep moved nothing. 0x1A4F70 / 0x1A50E0 have the same kind of tail miss. */
//@ func_001A4E30 0x1A4E30
//== best
void func_001A4E30(void) {
    func_00118BC0(&D_004DEAB0, 0x452C);
    func_001A6F70();
    D_004E2DC0[0] = 8;
    GS->pl[0].chara = 0x1A;
    GS->pl[0].f34 = -1;
    GS->mine[0].f0 = 0x36;
    GS->pl[0].f38 = 0;
    GS->pl[1].f3A = 0;
    GS->pl[0].f3A = 0;
    GS->pl[1].f42 = 0;
    GS->pl[0].f3E = 0;
    GS->pl[0].f42 = 0;
    GS->pl[1].chara = 0x1A;
    GS->pl[1].f34 = -1;
    GS->pl[1].f38 = 0;
    GS->pl[1].f3E = 0;
    GS->mine[1].f0 = 0x36;
    func_001A4800(0, 0);
    func_001A4800(1, 0xC);
    func_001A2790();
    func_001A27E0();
    D_004E2F70[0] = 0;
    GS->f44C4 = 0;
    GS->f44C8 = 0;
    D_004E2F7C[0] = 0;
    D_004E2F80[0] = 0;
    GS->f451C = 0;
    GS->f451E = 0;
    GS->f4520 = 0;
    GS->f4522 = 0;
}
