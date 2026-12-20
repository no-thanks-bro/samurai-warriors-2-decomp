/* func_001894D0 - NON-MATCHING (batch 36).
 * 2 bad (95.7%, 8 runs). Residual: register colouring - the original keeps t (p[2] == 1)
 * in t0 and copies it to a3 for case 0 (daddu a3, t0) while k (p[0]) lives in a3; with an int
 * 4th parameter of func_001909B0 ours puts t in a3 and k in t0 (12 bad), with a u8 4th
 * parameter (below) k gets a3 but t is passed through andi a3, a1, 0xFF.
 * func_00190B60's third parameter is u8 (fixed the lbu a2 position).
 * Tried: declaration / statement order, u8 / u32 t, `!(p[2] != 1)`, inline == 1, switch on
 * p[0], if-chain, ternary / inline clamp.
 * Uses the types / prototypes of src/sc_ctrl.c plus the two prototypes below: paste it over
 * the INCLUDE_ASM line there and run
 * tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c -f func_001894D0 --short
 * no declaration-order sweep (regwhatif: graph differs, batch 292) - a lower colour free: r47 needs
 * t0, a1 comes first in ours.
 */
void func_001909B0(u8 *a, u8 *b, int c, u8 d);
void func_00190B60(u8 *a, u8 *b, u8 c, int d);
//@ func_001894D0 0x1894d0
void func_001894D0(u16 *p) {
    u8 a[2];
    u8 b[2];
    int t;
    int k;
    a[0] = p[3];
    a[1] = p[4];
    b[0] = p[5];
    b[1] = p[6];
    t = p[2] == 1;
    k = p[0];
    switch (k) {
    case 0:
        func_001909B0(a, b, 0x8000, t);
        break;
    case 1:
    case 2:
    case 3: {
        u8 c = p[1];
        if (k < 0 || k >= 8) {
            k = 8;
        }
        func_00190B60(a, b, c, 1 << k);
        break;
    }
    }
}
