/* Fix file (study 296 Part C): func_001EED10 (StateTreasures, 0x1EED10, 0x6C0) MATCHES.
 * Unit: src/StateTreasures.c; function: func_001EED10 (replaces its INCLUDE_ASM line and the
 * "NON-MATCHING ..." comment above it; nonmatching/StateTreasures/func_001EED10.c goes).
 * Edits outside the function: none (it uses the unit's TR_CAT, TrList and W).
 * What made it match (99.5% -> MATCH): after the func_0034FA70 call, the cursor byte read FIRST
 * (`u8 c = W.f122;`), then the list position pinned in a two-definition local, `int p = W.f124;
 * ... p = l->id[p];`, and the switch on p (TR_CAT's `k3 = 0` now comes after the index load in
 * the code order). Then the pre-allocation scheduler pairs the two luis at the block top
 * (lui c; lui idx; lbu c; lbu idx - the `k3 = 0` no longer fills the slot after c's lui), the
 * two luis interfere and take v1 / v0 (idx's, numbered later, coloured first), and the
 * post-allocation scheduler moves the index chain first - the original's `lui v0; lui v1;
 * lbu v0, f124; lbu a0, f122`. Batch 78's pinned forms read the index BEFORE c (its lui then
 * numbered first: the two lui registers swapped). A volatile u8 read of W.f124 or a volatile
 * int read of l->id[W.f124] after c match too.
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/StateTreasures__func_001EED10.c
 */
//@ func_001EED10 0x1eed10
//== fix
void func_001EED10(void)
{
    int t = pad_trig();
    int r = pad_rep();
    TrList *const l = &W.list[0];

    if (W.f127) {
        int id = l->id[W.f124];
        u8 n;
        if (id < 0x1A) {
            int k;
            TR_CAT(k, id)
            n = D_0039A000[(u8)k][0];
        } else {
            n = D_0039A000[0x18][0];
        }
        if (t & 0x40) {
            if (id == 0x1A) {
                int c = D_0039A000[0x18][1 + W.f122];
                if (D_004E187F[c >> 3] & (u8)(1 << (c % 8))) {
                    func_0017BD10(c);
                    func_0017C170(0x1C);
                } else {
                    func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            } else {
                int k2;
                TR_CAT(k2, *(volatile int *)&l->id[W.f124])
                if (func_0034FA70(k2, W.f122)) {
                    u8 c = W.f122;
                    int p = W.f124;
                    int k3;
                    p = l->id[p];
                    TR_CAT(k3, p)
                    func_0017BD10(D_0039A000[(u8)k3][c + 1]);
                    func_0017C170(0x1C);
                } else {
                    func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
                }
            }
        } else if (t & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            W.f122 = 7;
            W.f127 = 0;
            W.f0F8 = 0;
            func_0034D1E0(9);
            func_0034D1E0(0x18);
            func_0034D1E0(0x13);
            func_0034D1E0(0x1B);
        } else if (r & 0x8000) {
            if (W.f122 > 0) {
                W.f122--;
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        } else if (r & 0x2000) {
            if (W.f122 < n - 1) {
                W.f122++;
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        }
    } else if (t & 0x40) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        W.f122 = 0;
        W.f127 = 1;
        W.f0F8 = 3;
        func_0034D1E0(8);
        func_0034D1E0(0x17);
        func_0034D1E0(0x14);
        func_0034D1E0(0x1A);
    } else if (t & 0x10) {
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_001EE660(0);
    } else {
        func_001EE980(l);
    }
}
