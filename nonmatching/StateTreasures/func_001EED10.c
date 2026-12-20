/* func_001EED10 (0x1EED10, 0x6C0) -- PARKED, batch 78: best 99.5% (3 bad, comp 431 vs orig 431).
   Page 4: the treasures of the selected character (W.list[0].id[W.f124]); n = the count of its
   category in the treasure table D_0039A000 (7-byte rows: [0] = count, [1..] = ids; ids >= 0x1A
   use row 0x18), the cursor W.f122 moves in 0..n-1; X shows the treasure (func_0017BD10) when it is
   owned (bit array D_004E187F for the 0x1A row, func_0034FA70 for the others).
   Re-run (against the INCLUDE_ASM line of src/StateTreasures.c; promoted in batch 81):
     tools/dk.sh python3 tools/mwcc_try.py src/StateTreasures.c --variants nonmatching/StateTreasures/func_001EED10.c --short
   Left (one block, scheduling / colouring only): after the func_0034FA70 call the original issues
   `lui v0, %hi(W.f124); lui v1, %hi(W.f122); lbu v0, W.f124; lbu a0, W.f122; sll v0, v0, 2` (the
   index chain first, the cursor byte c second); ours loads c first (`lui v0; lbu a0, c; lui v0;
   lbu v0, W.f124`). Pinning the index load (`int p = *(volatile u8 *)&W.f124;`, or the
   two-definition form `int p = W.f124; p = l->id[p];`) gives the original ORDER but swaps the two
   lui registers (ours lui v1 for W.f124, v0 for c; 5 bad).
   What made it this close: the category switch as StateShop's SHOP_CAT macro on an `int` (the
   constants are `addiu`) with `(u8)k` at the table index (the `andi 0xFF` at the join; a `u8 k`
   gives `daddiu`); `u8 n` (masked at its use `W.f122 < n - 1`); the cursor read into `u8 c`
   BEFORE the third switch (its `andi` after the join); the second switch's operand read through a
   volatile pointer, `TR_CAT(k2, *(volatile int *)&l->id[W.f124])` - the original keeps the address
   in t1 and loads the word again with nothing in between (a plain read is CSE'd with `id`, 12 bad).
   Tried (14 runs, ~150 versions): id as a local / the expression / through `W.list[0]` (another
   base: the address is not shared), `int n`; the third read as an inline taking (id, c), (c, id) or
   reading c itself, `(D_0039A000[k] + 1)[c]`, c read after the switch (38 bad), the index pinned
   by volatile in its own statement / inside the switch expression / the whole word volatile,
   two-definition forms. Idea left: what makes the original's index chain come first without a
   pinned variable (maybe an inline over (l, pos, cur) whose pos parameter is used twice).
   Uses the unit file's TR_CAT macro, TrList and W (staging/StateTreasures.c).
   no declaration-order sweep (regwhatif: graph differs, batch 292) - split web: r173 one value in
   ours, v0 / a0 in the original. */
//@ func_001EED10 0x1eed10
//== best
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
                    int k3;
                    TR_CAT(k3, l->id[W.f124])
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
