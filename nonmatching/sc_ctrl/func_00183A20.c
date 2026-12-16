/* func_00183A20 - NON-MATCHING (batch 221).
 * best 91.0% (20 bad, 9 runs). Residual: register colouring of the last arm only (the three
 * random digits): the original keeps the store pointer of f450B[j] in t4 = the base it loads and
 * copies the base to a2 for the inner search (t2 = j, t0 = 10, t1 = the LCG factor, a3 = v);
 * ours loads the base into t1, copies it to t3 for the store pointer (t4 = j, a3 = 10, t0 =
 * the factor, a2 = v), and puts sltiu before the pointer's increment.
 * What made the rest match: m as u32 (an int m makes `i < m - 4` a conversion that MWCC hoists
 * into s7; `(u32)m - 4` / `(u32)(m - 4)` do not help), q = &s[i] (an SR pointer, not a second
 * loop pointer t: the guard's delay slot then gets i = 0), the declarations i, m, r, b first,
 * the five fixed cases as an if-chain (a switch gives a beq chain in reverse order).
 * Tried for the residual: a while / do-while outer loop, an empty-body search loop, x == j,
 * `G[x] == v`, the loop as an inline (whole / only the search, with a pointer parameter), a
 * store pointer w (*w++ = v: 2 more insns), v / x / j at function scope in both orders,
 * `#pragma opt_loop_invariants off` (fixes m - 4 but un-hoists the loop's constants).
 * Uses the types / prototypes of src/sc_ctrl.c (ScRec20, ScGsDigits, SC_LIM63F, sc_rand, all
 * above the INCLUDE_ASM line): paste it over the INCLUDE_ASM line there and run
 * tools/dk.sh python3 tools/mwcc_try.py src/sc_ctrl.c -f func_00183A20 --short
 */
//@ func_00183A20 0x183a20
void func_00183A20(int k, u8 *p) {
    u32 i;
    u32 m;
    ScRec20 *r;
    u8 *b;
    ScRec20 *s;
    u32 n;
    int c;
    c = D_004E2DDC[k];
    n = *(u32 *)p;
    r = (ScRec20 *)(p + 0x10);
    if (c < 0x66) {
        b = NULL;
        s = NULL;
        m = 0;
    } else {
        b = func_001026A0(1, c + 0x7EA, 0, 1, 0, 0, D_00377220, 0x3D8);
        m = *(int *)b;
        s = (ScRec20 *)(b + 0x10);
    }
    for (i = 0; i < n; i++, r++) {
        r->f0 = func_0019BD90(r);
        if (m) {
            ScRec20 *q;
            if (i < n - 4) {
                if (i < m - 4) {
                    q = &s[i];
                } else {
                    r->f18 = 1;
                    continue;
                }
            } else {
                q = &s[m - (n - i)];
            }
            r->f2 = MAX(SC_LIM63F(q->f2), 0);
            r->f4 = MAX(SC_LIM63F(q->f4), 0);
            r->fE = q->fE;
        }
    }
    if (b) {
        func_00102E90(b);
    }
    if (D_004E2FC4[0] == 0x13) {
        ((ScGsDigits *)&D_004DEAB0)->f450B[0] = 0;
        ((ScGsDigits *)&D_004DEAB0)->f450B[1] = 2;
        ((ScGsDigits *)&D_004DEAB0)->f450B[2] = 0;
    } else if (D_004E2FC4[0] == 0x1D) {
        ((ScGsDigits *)&D_004DEAB0)->f450B[0] = 0;
        ((ScGsDigits *)&D_004DEAB0)->f450B[1] = 1;
        ((ScGsDigits *)&D_004DEAB0)->f450B[2] = 0;
    } else if (D_004E2FC4[0] == 0x20) {
        ((ScGsDigits *)&D_004DEAB0)->f450B[0] = 0;
        ((ScGsDigits *)&D_004DEAB0)->f450B[1] = 6;
        ((ScGsDigits *)&D_004DEAB0)->f450B[2] = 0;
    } else if (D_004E2FC4[0] == 0x21) {
        ((ScGsDigits *)&D_004DEAB0)->f450B[0] = 0;
        ((ScGsDigits *)&D_004DEAB0)->f450B[1] = 0;
        ((ScGsDigits *)&D_004DEAB0)->f450B[2] = 0;
    } else if (D_004E2FC4[0] == 0x22) {
        ((ScGsDigits *)&D_004DEAB0)->f450B[0] = 1;
        ((ScGsDigits *)&D_004DEAB0)->f450B[1] = 9;
        ((ScGsDigits *)&D_004DEAB0)->f450B[2] = 0;
    } else {
        u8 v;
        u32 x;
        u32 j;
        for (j = 0; j < 3;) {
            v = sc_rand() % 10;
            for (x = 0; x < j; x++) {
                if (v == ((ScGsDigits *)&D_004DEAB0)->f450B[x]) {
                    break;
                }
            }
            if (x >= j) {
                ((ScGsDigits *)&D_004DEAB0)->f450B[j] = v;
                j++;
            }
        }
    }
}
