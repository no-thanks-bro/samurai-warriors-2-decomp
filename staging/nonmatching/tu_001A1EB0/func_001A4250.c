/* func_001A4250 (0x1A4250, 0x210, tu_001A1EB0) - PARKED, batch 148 (template, 3 runs). 68.4%
 * (49 bad, 132 / 133); the pragma sweep's best is opt_returnloopdepthinstatementvalue, 70.5%.
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001A1EB0.c --variants staging/nonmatching/tu_001A1EB0/func_001A4250.c
 * Id c (< 0x54) is cleared on stage s = GS->f4314 (record 0x2150 + 0xC * c, f8 = 4); the stage
 * row TBL->stg[s] (0x1400 + 0xE * s: ids [0..5], the last one [6]) and its progress record
 * r254A[s] (f0 = reached, f1 = state, f2 = next) are updated: the last id -> state 5 and
 * func_001A3FA0 / func_001A3C40, return 1; an earlier id -> f2 = MIN(i + 1, 6), return 0 while
 * an id follows; else the next id is opened (f8 = 1) or the stage is complete (state 2).
 * Exact: the search loop as an inline returning i / -1 (the original's two exits: `b found;
 * lbu row[6]` and the `i = -1` arm), MIN as `a > 6 ? 6 : a` (slti 7). Left: (1) the original
 * reads s through its own symbol (lui hi(D_004E2DC4), apart from GS's lui), but `D_004E2DC4[0]`
 * makes MWCC rebuild GS + 4 * s at every use (151 insns, 37.7%); (2) the flag `ok` lives in t1
 * and v0 = 0 is set before the loop (a result variable?), ours keeps ok in v0; (3) the last id
 * is picked with a materialised `slti v1, a0, 0x54; bnez v1` (an inline returning the id?). */
//@ func_001A4250 0x1A4250
#define T1A_MIN6(a) ((a) > 6 ? 6 : (a))
static inline int t1a_find(u8 *row, int c) {
    int i;
    for (i = 0; i < 6; i++) {
        if (row[i] >= 0x54) {
            break;
        }
        if (c == row[i]) {
            return i;
        }
    }
    if (row[6] == c) {
        return i;
    }
    return -1;
}
//== best
int func_001A4250(int c) {
    int s = GS->f4314;
    u8 *row = TBL->stg[s];
    int n;
    int i;
    int ok = 1;
    GS->r2150[c].f8 = 4;
    n = GS->r254A[s].f0;
    i = t1a_find(row, c);
    if (c == row[6]) {
        if (GS->r254A[s].f1 < 5) {
            GS->r254A[s].f1 = 5;
        }
        func_001A3FA0();
        func_001A3C40();
        return 1;
    }
    if (i < n) {
        int m = T1A_MIN6(i + 1);
        GS->r254A[s].f2 = m;
        if (m < 6 && row[m] < 0x54) {
            return 0;
        }
        return 1;
    }
    n = T1A_MIN6(n + 1);
    if (n < 6 && row[n] < 0x54) {
        ok = 0;
    }
    if (ok) {
        if (GS->r254A[s].f1 < 2) {
            GS->r254A[s].f1 = 2;
        }
        func_001A3FA0();
        func_001A3C40();
        return 1;
    }
    GS->r254A[s].f0 = n;
    GS->r254A[s].f2 = n;
    if (GS->r254A[s].f0 < 6 && row[GS->r254A[s].f0] < 0x54) {
        c = row[GS->r254A[s].f0];
    } else {
        c = row[6];
    }
    GS->r2150[c].f8 = 1;
    return 0;
}
