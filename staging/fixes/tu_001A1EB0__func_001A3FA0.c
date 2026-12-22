/* What it does: opens the stages - for each stage whose condition holds (played, for six stages also another
 * stage's result) the state becomes at least 3, the last id of its row is marked, and the index of that id in the
 * row (-1 = none) is kept in f0 / f2; returns the last stage's condition.
 * MATCH (batch 326 Part B; was 95.3%, the table base and row in each other's registers). The search is written in
 * the loop body, not as an inline: its result r is a real local declared before row, and q = (u8 *)row is a second
 * name of row that stays a copy because of the cast (without the cast: 95.3%), so row stays a real local too (else
 * it is folded into a temporary numbered after the base). The found arms stay `r = i; goto done;` and the bytes are
 * read as q[i] (row[i] steps a pointer).
 * No edit outside the function. The jump table at 0x377C00 comes from C now (inside the unit's .rodata range). */
/* stage s may be opened */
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
//@ func_001A3FA0 0x1a3fa0
//== fix
int func_001A3FA0(void) {
    T1AStg s;
    int r;
    u8 *row;
    u8 *q;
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
            q = (u8 *)row;
            for (i = 0; i < 6; i++) {
                if (q[i] >= 0x54) {
                    break;
                }
                if (c == q[i]) {
                    r = i;
                    goto done;
                }
            }
            if ((u8)c == c) {
                r = i;
                goto done;
            }
            r = -1;
        done:
            GS->r254A[s].f0 = r;
            GS->r254A[s].f2 = r;
        }
    }
    return ok;
}
