/* What it does: the officer id c (< 0x54) is beaten on the current stage - marks it (f8 = 4) and moves the stage's
 * progress on: the stage's last id gives state 5, an earlier one only the next index, else the next id opens (f8 = 1) or
 * the stage is complete (state 2); returns 1 when nothing is left to do on the stage, 0 while an id follows.
 * MATCH (batch 326 Part C; was 68.4%). The stage is read through its own symbol D_004E2DC4; the progress record through a
 * view of the game state that starts s words further on (T1ASv, as T1AGv of func_001A36D0); one result variable
 * r = 0 set before the search and one return at the end (early returns: the 0 is set at the end). No edit outside the function. */
/* the game state as seen from stage s's progress record: base + s * 4 */
typedef struct {
    u8 pad[0x254A];
    T1ARec4 r;          /* 0x254A */
} T1ASv;
#define T1A_MIN6(a) ((a) > 6 ? 6 : (a))
/* the index of id c in a stage's row (6 = the last id, -1 = not there) */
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
//@ func_001A4250 0x1A4250
//== fix
int func_001A4250(int c) {
    int s;
    u8 *row;
    T1ASv *g;
    int n;
    int i;
    int ok;
    int r;
    s = D_004E2DC4[0];
    row = TBL->stg[s];
    GS->r2150[c].f8 = 4;
    g = (T1ASv *)((u8 *)GS + s * 4);
    n = g->r.f0;
    ok = 1;
    r = 0;
    i = t1a_find(row, c);
    if (c == row[6]) {
        u8 *p = &g->r.f1;
        if (*p < 5) {
            *p = 5;
        }
        func_001A3FA0();
        func_001A3C40();
        r = 1;
    } else if (i < n) {
        int m = T1A_MIN6(i + 1);
        g->r.f2 = m;
        if (m < 6 && row[m] < 0x54) {
            r = 0;
        } else {
            r = 1;
        }
    } else {
        n = T1A_MIN6(n + 1);
        if (n < 6 && row[n] < 0x54) {
            ok = 0;
        }
        if (ok) {
            u8 *p = &g->r.f1;
            if (*p < 2) {
                *p = 2;
            }
            func_001A3FA0();
            func_001A3C40();
            r = 1;
        } else {
            g->r.f0 = n;
            g->r.f2 = n;
            if (g->r.f0 < 6) {
                c = row[g->r.f0];
                if (c >= 0x54) {
                    c = row[6];
                }
            } else {
                c = row[6];
            }
            GS->r2150[c].f8 = 1;
        }
    }
    return r;
}
