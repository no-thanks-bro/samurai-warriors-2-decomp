/* func_00240230 (0x240230, 0x490, tu_0023C8C0) - PARKED, batch 149 (template, 9 runs). 82.2%
 * (64 bad, 291 / 292); the pragma sweep finds nothing better.
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_0023C8C0.c --variants nonmatching/tu_0023C8C0/func_00240230.c
 * The pre-battle menu's update (func_002406E0 is its draw, not a sibling to stamp: GS packets and
 * two switches on the same page word D_0059AA50). A pending save request (D_0059AA80) is polled
 * first; then the player of the open sub-window (E3090(p).f11F, p = 0 / 1, 5 = none) and its state
 * f120; player 1 in state 4 handles D_0059AA5C; then the sub-state D_0059AA58 (0 -> 1, 2 / 3 / 4
 * wait for func_0023C9A0's window); then the page switch (jump table jtbl_0037C570, cases
 * 0..8; the bodies in the source order 0, 1, 2, 3, 4, 6, 5, 7, 8).
 * The unit has its jump-table range since batch 149 (0x37C530-0x37C5F8), so this C would put its
 * table in place.
 * Exact (after 3 changes): `int p = 5;` as the first declaration (the original sets a0 = 5 in the
 * first delay slot and the call func_00322ED0(5) reuses it); the two 1-or-8 tests as an inline
 * `if (x == 1 || x == 8) return 1; return 0;` (the `return x == 1 || x == 8;` form gives
 * xori / sltiu); types.h ready_4E5BCE() for D_004E5BCE.
 * Left: (1) the save-request switch: the original's default sets v0 = 1 in a branch delay slot
 * and joins the case-0 return (`b; li v0, 1`), ours copies a CSE'd 1 and adds one branch block
 * (also tried: the cases as ifs, 80.1%); (2) the player-1 block: the original keeps s in v1 and
 * the constant 1 in a1, ours s in a1 (s as a ternary: same).
 */
//@ func_00240230 0x240230
extern int D_0059AA80[];
extern u8 D_004E584B[];
int func_00322ED0(int k);
void func_0031FD10(void);
void func_0031FDF0(void);
void func_0031FE60(int k);
void func_0023C9A0(void);
int func_0023D6A0(int p);
static inline int t23_k18(u8 x) {
    if (x == 1 || x == 8) {
        return 1;
    }
    return 0;
}
static inline int t23_ready(u8 x) {
    return x != 0 && x != 0xFF;
}
//== best
int func_00240230(void) {
    int p = 5;
    int s;
    if (D_0059AA80[0]) {
        switch (func_00322ED0(5)) {
        case 0:
            break;
        case 1:
        case 2:
            D_0059AA80[0] = 0;
            func_0031FDF0();
            break;
        default:
            return 1;
        }
        return 1;
    }
    
    if (D_004E5723[0]) {
        p = 0;
    } else if (D_004E584B[0]) {
        p = 1;
    }
    if (p == 5) {
        s = 0;
    } else {
        s = E3090(p).f120;
    }
    if (p == 1) {
        if (s == 4) {
            switch (D_0059AA5C[0]) {
            case 0:
                break;
            case 1:
                func_0031FD10();
                func_0031FE60(1);
                D_0059AA80[0] = 1;
                D_0059AA5C[0] = 0;
                break;
            case 2:
                func_0023C8F0(0xC);
                D_0059AA5C[0] = 0;
                break;
            case 3:
                func_0023C8F0(0xC);
                D_0059AA5C[0] = 0;
                break;
            default:
                return 1;
            }
        }
        return 1;
    }
    if (t23_k18(D_004E5723[0])) {
        return 1;
    }
    if (t23_k18(D_004E584B[0])) {
        return 1;
    }
    switch (D_0059AA58[0]) {
    case 0:
        D_0059AA58[0] = 1;
        return 1;
    case 2:
        if (!D_005C4D40[0]) {
            func_0023C9A0();
        }
        return 1;
    case 3:
        if (!ready_4E5BCE()) {
            D_0059AA58[0] = 0;
            func_0023C9A0();
        }
        return 1;
    case 4:
        if (!ready_4E5BCE()) {
            if (D_004E2F7C[0] == 1) {
                if (!func_0017C020()) {
                    func_0023C9A0();
                    return 0;
                }
            } else {
                func_0023C9A0();
            }
        }
        return 0;
    }
    switch (D_0059AA50[0]) {
    case 0:
        if (D_004E2DC0[0] == 2) {
            func_0023E200(D_0059AA60[0]);
            return 1;
        }
        if (D_004E2F7C[0] == 1) {
            if (!func_0023DDD0(0) && (D_004E2F70[0] & 2)) {
                func_0023DDD0(1);
            }
        } else {
            if (!func_0023D6A0(0) && (D_004E2F70[0] & 2)) {
                func_0023D6A0(1);
            }
        }
        break;
    case 1:
        func_0023E660(D_0059AA60[0]);
        break;
    case 2:
        func_0023EA10(D_0059AA60[0]);
        break;
    case 3:
        func_0023EB00(D_0059AA60[0]);
        break;
    case 4:
        func_0023EF90(D_0059AA60[0]);
        break;
    case 6:
        func_0023F090(D_0059AA60[0]);
        break;
    case 5:
        func_0023F3F0(D_0059AA60[0]);
        break;
    case 7:
        func_0023E790(D_0059AA60[0]);
        break;
    case 8:
        func_0023F910(D_0059AA60[0]);
        break;
    }
    return 1;
}
