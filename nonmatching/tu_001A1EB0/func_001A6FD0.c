/* func_001A6FD0 (0x1A6FD0, 0x2D0, tu_001A1EB0) - PARKED, batch 149 (template, 6 runs). 28.0%
 * plain (204 bad, 182 / 180: the instructions are mostly right but shifted); the pragma sweep's
 * best is `optimizecontrolflow off`, 65.0% (74 bad, 180 / 180).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants nonmatching/tu_001A1EB0/func_001A6FD0.c
 * Writes the save copy of the board block: the buffer GS + 0x3080 (D_004E1B30 = bd.buf) gets the
 * money / 0x214C words, 0x801 bytes of GS + 0x25AA, 0x11 + 10 + 5 bytes of GS + 0x2DBE ..; then
 * for both players the character (0xEC, a word loop) and the officer (0x2C, lwc1 / swc1) into
 * bd.chr[k] / bd.off[k] with their ids in bd.ch[k] / bd.of[k]; last the first word of the game
 * state into D_004E18F8 (GS + 0x2E48).
 * The unit's view got T1ABd / T1ABuf (bd at 0x2E4C, 0xA60 bytes) for this function.
 * Exact: the three byte loops' bodies (unrolled 8 / 8 / 5) once the buffer pointer is
 * `&GS->bd.buf` (GS-based: loads and stores strictly alternate; a pointer from the symbol
 * D_004E18FC lets MWCC batch three loads before the stores), the money / 0x214C words through
 * their symbols, the player loop's two copies.
 * Left: (1) the loop remainders - the original adds GS + i and keeps 0x25AA in the
 * displacement (loop 1) and folds D_004E186E = GS + 0x2DBE into %lo (loop 2), ours adds 0x25AA /
 * 0x2DBE to i first; (2) the five bytes D_004E1889 .. 188D are loaded in the order 89, 8A, 8C, 8D,
 * 8B; (3) the player loop keeps k (a1) and recomputes D_004E18FC + k for ch[k] / of[k], ours
 * makes it a pointer IV (k as u32 / an enum did not stop it); (4) registers of the head.
 * Tried: the two head words as an 8-byte struct copy (worse), k int / u32 / enum. */
//@ func_001A6FD0 0x1A6FD0
extern T1ABd D_004E18FC;
extern u32 D_004E18F8[];
extern u32 D_004E0BFC[];
typedef enum { T1A_K0 } T1AK;
typedef struct { u32 a; u32 b; } T1AHead;
extern u8 D_004E1889[];
extern u8 D_004E188A[];
extern u8 D_004E188B[];
extern u8 D_004E188C[];
extern u8 D_004E188D[];
//== best
void func_001A6FD0(void) {
    T1ABuf *b = &GS->bd.buf;
    int i;
    int k;
    b->money = D_004E0BF8[0];
    b->f4 = D_004E0BFC[0];

    for (i = 0; i < 0x801; i++) {
        b->a[i] = GS->f25AA[i];
    }
    for (i = 0; i < 0x11; i++) {
        b->b[i] = GS->bits[i];
    }
    for (i = 0; i < 10; i++) {
        b->c[i] = GS->bits[0x11 + i];
    }
    b->d[0] = D_004E1889[0];
    b->d[1] = D_004E188A[0];
    b->d[2] = D_004E188B[0];
    b->d[3] = D_004E188C[0];
    b->d[4] = D_004E188D[0];
    for (k = 0; k < 2; k++) {
        D_004E18FC.ch[k] = GS->pl[k].chara;
        if (D_004E18FC.ch[k] < 0x1A) {
            GS->bd.chr[k] = GS->chr[D_004E18FC.ch[k]];
        }
        D_004E18FC.of[k] = GS->mine[k].f0;
        if (D_004E18FC.of[k] < 0x36) {
            GS->bd.off[k] = GS->off[D_004E18FC.of[k]];
        }
    }
    D_004E18F8[0] = GS->f0000;
}
