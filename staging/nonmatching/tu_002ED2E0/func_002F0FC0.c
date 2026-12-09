/* func_002F0FC0 (0x2F0FC0, 0x4B0, tu_002ED2E0) - PARKED, batch 172. 98.7% (4 bad, 298 / 300).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_002ED2E0.c --variants staging/nonmatching/tu_002ED2E0/func_002F0FC0.c
 * Exact apart from one spot: the bar limit `lim = min(j + 5, 9)` of the second loop. The
 * original computes lim = j + 5, then `slti at, lim, 10; bnez at` over `lim = 9` (an if
 * without else); the ternary here gives `beqz at` / `b` (2 insns more). The if forms
 * (`lim >= 10`, `10 <= lim`, `lim > 9`, `!(lim < 10)`, if / else) give that branch with $v0
 * and swap the registers of the u8 copy i and the func_0019D340 result (85.6%).
 * Needed for the rest (all exact here): id an int parameter, its u8 copy i declared first
 * and assigned after func_0030DBC0 (int i / i declared later: the registers of i and c
 * swap, 91%), the kind read through D_00379F10[(u8)id] (with i the id * 12 is CSE'd over
 * the call), func_003109D0 declared with an int id (it gets the raw id; it masks it
 * itself), T2EDI2 copied from `int D_0039C210[2]` by a pointer cast (a T2EDI2 extern gives
 * ld / sd), s[128]. The pragma sweep changed nothing. */
//@ func_002F0FC0 0x2F0FC0
//== best
void func_002F0FC0(void *b, CpBuf *c, int x, int y, int w, int h, int id, int k, int m) {
    u8 i;
    T2EDI2 t = *(T2EDI2 *)D_0039C210;
    char s[128];
    int kind = D_00379F10[(u8)id].f0;
    int j;
    int q;
    int col;
    int lim;
    func_0030DBC0(x, y, 0, w, h, 0x80, k);
    i = id;
    if (T2ED_DEF->r[i].f1 >= 5) {
        func_001B03C0(func_0019D340(i), func_0019D310(i), x + 0x10, y + 0xC, k, k, 0x17, 0x16,
                      0x80, 20.0f, 20.0f);
    } else {
        func_001B0250(func_0019D340(i), func_0019D310(i), x + 0x10, y + 0xC, k, k, 6, 0x80,
                      20.0f, 20.0f);
    }
    func_00315170(b, x + 0x10, y + 0x2C, -1, -1, k, i);
    D_0047C0A4[0] = 6;
    D_0047C0A8[0] = 6;
    D_0047C0AC[0] = 6;
    D_0047C0B0[0] = 6;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    func_00146630(D_00381F40[(u8)kind], x + 0x26, y + 0x30, k, 0);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    func_001B1890(c, i, x + 0x96, y + 0x20, 0, 0x3C, 0x44, 0x80, k, 0);
    for (j = 0; j < 2; j++) {
        func_0031DC50(t.v[j], x + 0x10, y + 0x42 + j * 0x12, 0, k, 0x80);
        q = 9 - j;
        col = func_00311CD0(i, q) ? 1 : 6;
        func_00120820((u8 *)s, D_0038F570, func_003109D0(id, q));
        func_0030B420(s, x + 0x46, y + 0x42 + j * 0x12, k, 0, col, 16.0f);
    }
    func_001ADFA0(x + 0x46, y + 0x66, 0, 4, 0, 0x50, k, func_00311710(i, 8), 0.0f, 1.0f);
    for (j = 0; j < 8; j++) {
        func_0031DC50(j, x + 0x10, y + 0x76 + j * 0x12, 0, k, 0x80);
        lim = j + 5;
        lim = (lim < 10) ? lim : 9;
        func_001ADFA0(x + 0x46, y + 0x7A + j * 0x12, 0, lim, 0, 0x50, k, func_00311710(i, j), 0.0f,
                      1.0f);
        col = func_00311CD0(i, j) ? 1 : 6;
        func_00120820((u8 *)s, D_0038F570, func_003109D0(id, j));
        func_0030B610(s, x + 0xC9, y + 0x78 + j * 0x12, k, 0, col, 14.0f);
    }
    if (m) {
        func_001B1890(b, 0x29, x + 0xA0, y - 8, 0, -1, -1, 0x80, k, 0);
    }
}
