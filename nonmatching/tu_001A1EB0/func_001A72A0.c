/* func_001A72A0 (0x1A72A0, 0x2D0, tu_001A1EB0) - PARKED, batch 149 (template, 6 runs). 73.3%
 * (61 bad, 180 / 179) with `#pragma optimizecontrolflow off` around it (plain ~37%).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants nonmatching/tu_001A1EB0/func_001A72A0.c
 * The inverse of func_001A6FD0 (parked too): when the save copy's first word D_004E18F8 equals
 * the game state's first word, the buffer bd.buf goes back into the game state, the two
 * players' characters / officers back into GS->chr[ch[k]] / GS->off[of[k]], then
 * func_001A7570.
 * D_004E18F8 must be declared as an array (a scalar u32 extern is put in .sdata: gp-relative).
 * Left (the same as in func_001A6FD0 - one cause for both, do not try the third spelling):
 * (1) the loop remainders: the original adds GS + i and keeps 0x25AA in the displacement
 * (loop 1), and folds GS + 0x2DBE into %lo(D_004E186E) (loop 2), ours adds the offset to i
 * first - `((u8 *)GS)[0x25AA + i]` and `((u8 *)GS + 0x25AA)[i]` compile the same, D_004E186E[i]
 * as the destination breaks the alternating load / store order; (2) the player loop keeps k and
 * recomputes D_004E18FC + k, ours makes a pointer IV; (3) the head: the original fills the
 * `bne` delay slot with a nop and builds the buffer pointer after it (an if-block form instead of
 * the early return compiled the same). */
extern T1ABd D_004E18FC;
extern u32 D_004E18F8[];
void func_001A7570(void);
extern u32 D_004E0BFC[];
extern u8 D_004E1889[];
extern u8 D_004E188A[];
extern u8 D_004E188B[];
extern u8 D_004E188C[];
extern u8 D_004E188D[];
//@ func_001A72A0 0x1a72a0
//== best_pragma
#pragma push
#pragma opt_optimizecontrolflow off
void func_001A72A0(void) {
    T1ABuf *b = &GS->bd.buf;
    int i;
    int k;
    if (D_004E18F8[0] == GS->f0000) {
    D_004E0BF8[0] = b->money;
    D_004E0BFC[0] = b->f4;
    for (i = 0; i < 0x801; i++) {
        GS->f25AA[i] = b->a[i];
    }
    for (i = 0; i < 0x11; i++) {
        GS->bits[i] = b->b[i];
    }
    for (i = 0; i < 10; i++) {
        GS->bits[0x11 + i] = b->c[i];
    }
    D_004E1889[0] = b->d[0];
    D_004E188A[0] = b->d[1];
    D_004E188B[0] = b->d[2];
    D_004E188C[0] = b->d[3];
    D_004E188D[0] = b->d[4];
    for (k = 0; k < 2; k++) {
        if (D_004E18FC.ch[k] < 0x1A) {
            GS->chr[D_004E18FC.ch[k]] = GS->bd.chr[k];
        }
        if (D_004E18FC.of[k] < 0x36) {
            GS->off[D_004E18FC.of[k]] = GS->bd.off[k];
        }
    }
    func_001A7570();
    }
}
#pragma pop
