/* func_001A3FA0 (0x1A3FA0, 0x2B0, tu_001A1EB0) - PARKED, batch 149 (template, 8 runs). 95.3%
 * Batch 288 (tools/regwhatif.py: renumber - row's value r48 after find3's result r38 and before
 * the TBL base la r46, or the base after row; 3 forms, 32 versions, none better): the
 * single-definition row is copy-propagated into its codegen temp, which the base's la always
 * precedes; tried a dead first definition of row, the second use as TBL->stg[s] (CSE: 57-71%),
 * nine spellings of the row address (same or [order]), the row statement after / inside the
 * open_r test or through a block-local copy (78-95%).
 * (8 bad, 172 / 172); the pragma sweep moved nothing.
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001A1EB0.c --variants nonmatching/tu_001A1EB0/func_001A3FA0.c
 * Opens the stages: for each stage s < 0x18 whose condition holds (a switch on s: the stage's
 * own state r254A[s].f1 >= 2, for six stages also another stage's state through the GameState
 * member D_004DEAB0.f2548[k][3]), state f1 = MAX(f1, 3), the last id row[6] marked (f8 = 1)
 * and f0 / f2 = the index of that id in the row (or -1).
 * Exact: everything but two registers. What matched on the way: the counter as an enum (the
 * constant-init guard), the condition as an inline `int r = 0; switch .. r = 1; return r;`,
 * the other stages' states as **direct members** of D_004DEAB0 (a lui per member, hoisted), the
 * search inline with a third `u8 last` parameter called `(row, c, c)` (the original's `andi t2,
 * v1, 0xFF; bne t2, v1` after the loop - no reload of row[6]), and **an int return of the flag**
 * (`return ok;`: the original keeps the flag in v0 - void functions of this unit never use v0;
 * the unit's prototype is `int func_001A3FA0(void)` now).
 * Left: the TBL base (D_00378680) and row = TBL->stg[s] are swapped: the original t1 / t2, ours
 * t2 / t1, so row is numbered before the hoisted base in the original. Tried without a change:
 * a `T1ATbl *t` local before / after row, row as `(u8 *)TBL + 0x1400 + s * 0xE`, `&D_00378680[..]`,
 * the body as an inline taking row, declaration orders; TBL->stg[s] at each use moves the row
 * computation below the switch (70.9%). */
//@ func_001A3FA0 0x1A3FA0
/* T1AStg: in src/tu_001A1EB0.c since batch 152 */
static inline int t1a_find3(u8 *row, int c, u8 last) {
    int i;
    for (i = 0; i < 6; i++) {
        if (row[i] >= 0x54) {
            break;
        }
        if (c == row[i]) {
            return i;
        }
    }
    if (last == c) {
        return i;
    }
    return -1;
}
static inline int t1a_open_r(T1AStg s) {
    int r = 0;
    switch (s) {
    case 0: case 1: case 2: case 3:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14:
    case 16: case 17:
    case 19: case 20: case 21: case 22: case 23:
        if (GS->r254A[s].f1 >= 2) {
            r = 1;
        }
        break;
    case 4:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[7][3] >= 5) {
            r = 1;
        }
        break;
    case 5:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[9][3] >= 5) {
            r = 1;
        }
        break;
    case 6:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[8][3] >= 2) {
            r = 1;
        }
        break;
    case 7:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[4][3] >= 2) {
            r = 1;
        }
        break;
    case 15:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[0x14][3] >= 2 && D_004DEAB0.f2548[0][3] >= 2) {
            r = 1;
        }
        break;
    case 18:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[0][3] >= 5) {
            r = 1;
        }
        break;
    }
    return r;
}
static inline int t1a_open_x(T1AStg s) {
    switch (s) {
    case 0: case 1: case 2: case 3:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14:
    case 16: case 17:
    case 19: case 20: case 21: case 22: case 23:
        if (GS->r254A[s].f1 >= 2) {
            return 1;
        }
        break;
    case 4:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[7][3] >= 5) {
            return 1;
        }
        break;
    case 5:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[9][3] >= 5) {
            return 1;
        }
        break;
    case 6:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[8][3] >= 2) {
            return 1;
        }
        break;
    case 7:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[4][3] >= 2) {
            return 1;
        }
        break;
    case 15:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[0x14][3] >= 2 && D_004DEAB0.f2548[0][3] >= 2) {
            return 1;
        }
        break;
    case 18:
        if (GS->r254A[s].f1 >= 2 && D_004DEAB0.f2548[0][3] >= 5) {
            return 1;
        }
        break;
    }
    return 0;
}
static inline void t1a_set3(T1AStg s, u8 *row) {
    u8 *p = &GS->r254A[s].f1;
    int c;
    int i;
    if (*p < 3) {
        *p = 3;
    }
    c = row[6];
    GS->r2150[c].f8 = 1;
    i = t1a_find3(row, c, c);
    GS->r254A[s].f0 = i;
    GS->r254A[s].f2 = i;
}
//== best
int func_001A3FA0(void) {
    T1AStg s;
    u8 *row;
    u8 *p;
    int c;
    int i;
    int ok;
    for (s = 0; s < 0x18; s++) {
        row = TBL->stg[s];
        ok = t1a_open_r(s);
        if (ok) {
            p = &GS->r254A[s].f1;
            if (*p < 3) {
                *p = 3;
            }
            c = row[6];
            GS->r2150[c].f8 = 1;
            i = t1a_find3(row, c, c);
            GS->r254A[s].f0 = i;
            GS->r254A[s].f2 = i;
        }
    }
    return ok;
}
