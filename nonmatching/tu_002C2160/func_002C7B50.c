/* func_002C7B50 (0x2C7B50, 0x370) -- PARKED, batch 189: best 97.3% (6 bad, 220 insns for 218).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_002C2160.c --variants nonmatching/tu_002C2160/func_002C7B50.c --short
   Diff class: two padding nops (if-join labels) - every other instruction and register exact.
   The item page of StatePostBattle.c's draw: the item the player got (W.lerp[30] slides in:
   func_00316E10, then message 0x20E formatted with j + 1 and h->n unless hidden), the rows of the
   player's record list from pos - row (func_002C3610, the cursor row through W.lerp[29]), the
   two list buttons (func_002C2AA0, D_0036D010) and the scroll bar. W.f38C = "both slides done".
   What decided the shape (8 runs + the pragma sweep, 232 versions):
   - `done = f(...) ? 0 : 1;` gives the original's `sltu; xori`; the second slide as
     `done = f(...) ? 0 : 1; W.f38C = done || W.f38C;` (a variable first operand keeps the
     original's value form of `||`; written in one expression it is branchy);
   - `hide = (r[2] < cur || r[2] == 0) ? 1 : 0;` (the `sltu s0, zero, v1` after the 1 / 0);
   - the record pointer `&l->it[(u32)idx]` (the original keeps l in fp and idx in s1; a plain
     index is strength-reduced into a pointer IV: 83%);
   - the condition `(done || g != 4) && (done || r[2] >= cur) && (!W.f390 || tgt < r[2])`.
   Residual: sel = (i == row) && (g == 3) as the original's value form (`xor; sltiu s2; beqz s2;
   lw g; xori; sltiu s2`). `sel = i == row; if (sel) sel = g == 3;` (best) has exactly these
   instructions and registers but MWCC pads the if's join label (a nop at +0x1C4, and the next
   label moves and is padded too). `eq = (i == row) ? 1 : 0; sel = eq ? ((g == 3) ? 1 : 0) :
   eq;` (version e4, 95.0%) has no padding but swaps y / sel (s2 / s0; 24 declaration orders and
   y as a reused variable do not move it). A plain `sel = i == row && g == 3`, `!(i ^ row) &&`,
   `(i == row ? 1 : 0) &&`, a temp copy (folded back) give the branchy 1 / 0 form (88-92%).
   #pragma opt_returnloopdepthinstatementvalue on (no label pads) changes far more (70.6%).
   Next: the value-form `&&` with a first operand MWCC cannot fold but numbered before y - e.g.
   an inline returning the test, or the u8 row compared through a local of its own. */
//@ func_002C7B50 0x2C7B50
//== best
void func_002C7B50(void *a, CpBuf *b, CpBuf *c, u8 row, u8 pos, u8 f, int g, T2C2A *h, T2C2List *l,
                   u8 j)
{
    s16 r[4];
    u8 fl;
    u8 buf[0x80];
    int done;
    int hide;
    int top;
    int i;
    int sel;
    int idx;
    int y;
    done = func_001B4EF0(&W.lerp[30], r, &fl, 0, 1.0f) ? 0 : 1;
    W.f38C = done;
    if ((done || g != 4) && (done || r[2] >= W.lerp[30].cur[2]) && (!W.f390 || W.lerp[30].tgt[2] < r[2])) {
        hide = (r[2] < W.lerp[30].cur[2] || r[2] == 0) ? 1 : 0;
        func_00316E10(a, b, r[0], r[1], r[2], r[3], 0, &h->e[j], 0, hide);
        if (!hide) {
            func_00120820(buf, D_00388EC0[0x20E], j + 1, h->n);
            func_0030B610(buf, r[0] + 0xD8, r[1] + 6, 0, 0, 6, 16.0f);
        }
    }
    top = pos - row;
    for (i = 0, idx = top, y = 0x4E; i < 4; i++, idx++, y += 0x42) {
        sel = i == row;
        if (sel) {
            sel = g == 3;
        }
        if (i == row) {
            done = (func_001B4EF0(&W.lerp[29], r, &fl, 0, 1.0f) ? 0 : 1);
            W.f38C = done || W.f38C;
            func_002C3610(a, b, c, r[0], y, 0, &l->it[(u32)idx], sel);
        } else {
            func_002C3610(a, b, c, 0xF6, y, 0, &l->it[(u32)idx], sel);
        }
    }
    if (g == 2 || g == 3) {
        func_002C2AA0(c, D_0036D010, 2, f, 0, 1);
    } else if (g == 4) {
        func_002C2AA0(c, D_0036D010, 2, f, 0, 0);
    }
    func_001A8860(0x1E0, 0x4E, 0, 0x10, 0x106, 0x80, 8, 4, top, 0);
}
//== e4
void func_002C7B50(void *a, CpBuf *b, CpBuf *c, u8 row, u8 pos, u8 f, int g, T2C2A *h, T2C2List *l,
                   u8 j)
{
    s16 r[4];
    u8 fl;
    u8 buf[0x80];
    int done;
    int hide;
    int top;
    int i;
    int y;
    int idx;
    int sel;
    int eq;
    done = func_001B4EF0(&W.lerp[30], r, &fl, 0, 1.0f) ? 0 : 1;
    W.f38C = done;
    if ((done || g != 4) && (done || r[2] >= W.lerp[30].cur[2]) && (!W.f390 || W.lerp[30].tgt[2] < r[2])) {
        hide = (r[2] < W.lerp[30].cur[2] || r[2] == 0) ? 1 : 0;
        func_00316E10(a, b, r[0], r[1], r[2], r[3], 0, &h->e[j], 0, hide);
        if (!hide) {
            func_00120820(buf, D_00388EC0[0x20E], j + 1, h->n);
            func_0030B610(buf, r[0] + 0xD8, r[1] + 6, 0, 0, 6, 16.0f);
        }
    }
    top = pos - row;
    for (i = 0, idx = top, y = 0x4E; i < 4; i++, idx++, y += 0x42) {
        eq = (i == row) ? 1 : 0;
        sel = eq ? ((g == 3) ? 1 : 0) : eq;
        if (i == row) {
            done = (func_001B4EF0(&W.lerp[29], r, &fl, 0, 1.0f) ? 0 : 1);
            W.f38C = done || W.f38C;
            func_002C3610(a, b, c, r[0], y, 0, &l->it[(u32)idx], sel);
        } else {
            func_002C3610(a, b, c, 0xF6, y, 0, &l->it[(u32)idx], sel);
        }
    }
    if (g == 2 || g == 3) {
        func_002C2AA0(c, D_0036D010, 2, f, 0, 1);
    } else if (g == 4) {
        func_002C2AA0(c, D_0036D010, 2, f, 0, 0);
    }
    func_001A8860(0x1E0, 0x4E, 0, 0x10, 0x106, 0x80, 8, 4, top, 0);
}
