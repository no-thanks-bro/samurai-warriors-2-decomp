/* func_0022F5D0 (0x22F5D0, 0x4D0) -- PARKED, batch 74: a TRUE MATCH that tools/mwcc_try.py
   reports as "MATCH*  0 bad ... inconsistent: D_00597C20" (an artifact of the harness, not of the C).
   The draw (state table, draw slot): the background (func_002C2FA0), three GS packets, the page's draw function by W.f04 (jtbl_0037C030), the help line by page (jtbl_0037C010), func_002C2810.
   Why MATCH*: the unit's .bss is one struct (D_00597C20, 0x597C20-0x598480). Its members from
   offset 0x3E0 on have %hi 0x5A, the lower ones %hi 0x59. This function holds the address of a
   high member (W.f844 / W.c[] / W.e) while luis of low members are pending, and compare() in
   mwcc_try.py pairs every LO16 with the LAST HI16 of the same symbol in offset order (it iterates
   sorted(rinfo); the ELF reader also sorts the relocations). MWCC writes each HI16 directly
   followed by its LO16 in .rel.text, and GNU ld pairs them in that table order: linking the
   object with mips-linux-gnu-ld (--defsym D_00597C20=0x597C20) gave the original lui values
   (0x59 / 0x5A / 0x59 for func_0022CC80's first three). A copy of mwcc_try.py that iterates the
   relocations in table order (scratch_b74/mwcc_pair.py, docs/notes/batch74.md) says MATCH for it.
   Every other spelling (a separate symbol for the high member: D_00598464 / D_005982EC) changes
   the code (MWCC schedules a second symbol differently), so the C stays as it is.
   Re-run once compare() pairs in table order (then this is a plain MATCH; put it back into the
   staging file / src in place of its placeholder):
     tools/dk.sh python3 tools/mwcc_try.py staging/StatePostBattle.c --variants staging/nonmatching/StatePostBattle/func_0022F5D0.c */
//@ func_0022F5D0 0x22f5d0
//== best
void func_0022F5D0(void)
{
    SpoB *const b = &W.b[W.p];
    u8 *const q = W.f844;
    u64 *pk;

        if (W.f04 >= 5) {
            func_00323100();
            return;
        }
    func_002C2FA0(W.f1C, W.f28, SPOGS->pl[W.p].chara, 0, W.f30);
    pk = func_001051D0();
    pk[2] = 0x32001;
    pk[3] = 0x48;
    func_00105490(pk);
    pk = func_00105510();
    pk[4] = 0x79007000;
    pk[5] = 0x87009000;
    pk[3] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    func_00105670(pk);
    pk = func_001051D0();
    pk[2] = 0x5000D;
    pk[3] = 0x48;
    func_00105490(pk);
    switch (W.f04) {
    case 0:
        if (D_004E2DC0[0] == 2) {
            func_002C5FC0(W.f1C, W.p, &W.e);
        } else {
            func_002C5390(W.f1C, W.p, &W.c[W.p]);
        }
        break;
    case 1:
        func_002C7B50(W.f20, W.f24, W.f1C, W.f847, W.f848, W.f849, W.f00, &W.a[W.p], &W.pl[W.p], W.f846);
        break;
    case 2:
        func_002CD5D0(W.f20, W.f1C, 0, 0, W.p, &W.c[W.p]);
        break;
    case 3:
        func_002C9C80(W.f20, W.f1C, &b->e[q[1] - q[0]], q[0]);
        break;
    case 4:
        if (D_004E2DC0[0] == 2) {
            func_002C7350(W.f20, W.f1C, W.f2C, W.p, &W.d[W.p]);
        } else {
            func_002C69E0(W.f20, W.f1C, W.f2C, W.p, &W.d[W.p]);
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
    switch (W.f04) {
    case 0:
        func_001AD6D0(D_00388EC0[0x12E], 0x80, 0);
        break;
    case 1:
        if (W.f00 == 2) {
            func_001AD6D0(D_00388EC0[0x12F], 0x80, 0);
        } else if (W.f00 == 3) {
            func_001AD6D0(D_00388EC0[0x130], 0x80, 0);
        } else if (W.f00 == 4) {
            func_001AD6D0(D_00388EC0[0x12E], 0x80, 0);
        }
        break;
    case 2:
        func_001AD6D0(D_00388EC0[0x12E], 0x80, 0);
        break;
    case 3:
        func_001AD6D0(D_00388EC0[0x12E], 0x80, 0);
        break;
    case 4:
        func_001AD6D0(D_00388EC0[0x12E], 0x80, 0);
        break;
    case 5:
        break;
    }
    func_002C2810(W.f1C, W.f04, D_004CA8AC[0][4], 0);
}
