/* func_001A52A0 (0x1A52A0, 0x2D0, tu_001A1EB0) - PARKED, batch 149 (template, 8 runs). 77.5%
 * (57 bad, 178 / 178); the pragma sweep moved nothing.
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants nonmatching/tu_001A1EB0/func_001A52A0.c
 * Loads the game state from a save buffer (func_00118E30(&D_004DEAB0, src, 0x452C)) but keeps
 * the options: the two pad set-ups (0x24 bytes at D_004E18CC = GS + 0x2E1C), the bits of
 * D_004E18F0 / F1 and the bytes D_004E18F2 .. F6 are saved before and written back after.
 * Exact: the frame and the whole restore half. What matched on the way: the pads and the bits
 * in ONE local record (`struct { T1APads pads; T1ASndB b; }`: the bits at 0x84 right after the
 * pads at 0x60; two locals put the bits at 0x8C), the pads copied through
 * `*(T1APads *)&D_004DEAB0.pad2E16[6]` (the address folds into %lo(D_004E18CC) at both copies;
 * the cast view GS->pad keeps it in s5 over the call), the save order b0, b1, b2, g0, f3, f5,
 * the bytes F2 .. F6 through their own symbols (F5 / F6 `s8`: the original's `lb`).
 * Left: the save half's schedule - the original issues each global load (D_004E18F1, F2, F3,
 * F4) only after the previous store into the local record, ours hoists them to the top. Tried:
 * every order of the save statements (24), the bits through an inline with a pointer
 * parameter, a block pointer local, D_004E18F1 as a symbol of its own. The harness's
 * "inconsistent: D_004E18F0 ..." note comes with the hoisted loads. */
//@ func_001A52A0 0x1A52A0
//== best
typedef struct { T1APad p[2]; } T1APads;
typedef struct {
    u8 b0 : 1, b1 : 1, b2 : 1, f3 : 2, f5 : 2, b7 : 1;
    u8 g0 : 2, grest : 6;
    
} T1ASndB;
extern T1APads D_004E18CC;
typedef struct { T1APads pads; T1ASndB b; } T1ASave2;


extern u8 D_004E18F2[];
extern u8 D_004E18F4[];
extern s8 D_004E18F5[];
extern s8 D_004E18F6[];
static inline void t1a_getb(T1ASndB *q) {
    q->b0 = D_004E18F0.b0;
    q->b1 = D_004E18F0.b1;
    q->b2 = D_004E18F0.b2;
    q->g0 = D_004E18F0.g0;
    q->f3 = D_004E18F0.f3;
    q->f5 = D_004E18F0.f5;
}
typedef struct { u8 g0 : 2, grest : 6; } T1AG;
extern T1AG D_004E18F1;

void func_001A52A0(u8 *src) {
    T1ASave2 sv;
    u8 v0;
    u8 v1;
    u8 v2;
    s8 v3;
    s8 v4;
    sv.pads = *(T1APads *)&D_004DEAB0.pad2E16[6];
    t1a_getb(&sv.b);
    v0 = D_004E18F2[0];
    v1 = D_004E18F3[0];
    v2 = D_004E18F4[0];
    v3 = D_004E18F5[0];
    v4 = D_004E18F6[0];
    func_00118E30(&D_004DEAB0, src, 0x452C);
    *(T1APads *)&D_004DEAB0.pad2E16[6] = sv.pads;
    D_004E18F0.b0 = sv.b.b0;
    D_004E18F0.b1 = sv.b.b1;
    D_004E18F0.b2 = sv.b.b2;
    D_004E18F0.f3 = sv.b.f3;
    D_004E18F0.f5 = sv.b.f5;
    D_004E18F0.g0 = sv.b.g0;
    D_004E18F2[0] = v0;
    D_004E18F3[0] = v1;
    D_004E18F4[0] = v2;
    D_004E18F5[0] = v3;
    D_004E18F6[0] = v4;
}
