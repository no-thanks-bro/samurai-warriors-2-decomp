/* func_0022CC80 (0x22CC80, 0x320) -- PARKED, batch 74: a TRUE MATCH that tools/mwcc_try.py
   reports as "MATCH*  0 bad ... inconsistent: D_00597C20" (an artifact of the harness, not of the C).
   Result page handler by W.f04 (jump table jtbl_0037BF30 from C): the page set-ups (func_002C2160 / func_002C5EA0 / ...), the save message (sprintf of D_00388EC0[0x80] / [0x7E] into a 0x100 stack buffer).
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
     tools/dk.sh python3 tools/mwcc_try.py staging/StatePostBattle.c --variants staging/nonmatching/StatePostBattle/func_0022CC80.c */
//@ func_0022CC80 0x22cc80
//== best
void func_0022CC80(void)
{
    SpoB *const b = &W.b[W.p];
    SpoD *const d = &W.d[W.p];
    u8 *const q = W.f844;
    u8 buf[0x100];

    switch (W.f04) {
    case 0:
        if (W.c[0].f98 != 0) {
            if (D_004E2DC0[0] == 2) {
                func_002C2160(1);
                func_002C5EA0(&W.e);
            } else {
                func_002C2160(0);
                func_002C5310(&W.c[W.p]);
            }
        } else if (D_004E2DC0[0] == 2) {
            func_002C2160(1);
            func_002C5F30(&W.e);
        }
        W.f00 = 0;
        break;
    case 1:
        W.f846 = 0;
        W.f00 = 2;
        D_005C50DC[0] = 1;
        break;
    case 2:
        W.f00 = 5;
        func_002CC990();
        break;
    case 3:
        q[1] = 0;
        D_005C50BC[0] = W.p;
        if (b->n == 1) {
            q[0] = 1;
            q[1]++;
        } else {
            q[0] = 2;
            q[1] += 2;
        }
        W.f00 = 6;
        func_002C8960();
        break;
    case 4:
        if (W.c[0].f98 != 0) {
            if (D_004E2DC0[0] == 2) {
                func_002C2160(0xD);
                func_002C72D0(d);
            } else {
                W.f00 = 1;
                func_002C2160(0xC);
                func_002C6960(d);
            }
        }
        W.f00 = 1;
        break;
    case 5:
        func_0017C150();
        if (D_004E2DC0[0] == 2 && W.c[0].f98 != 0) {
            W.f10 = 1;
            func_00120820(buf, D_00388EC0[0x80]);
            func_001BF220();
            func_001B5390(1, buf, 1);
            func_001B6640(1);
            W.f00 = 8;
            func_001A6FD0();
        } else {
            func_00352660();
            func_001A6FD0();
            func_00120820(buf, D_00388EC0[0x7E]);
            func_001BF220();
            func_001B5390(1, buf, 1);
            func_001B6640(1);
            W.f14 = 0;
            W.f00 = 7;
        }
        break;
    case 6:
        W.f00 = 9;
        break;
    }
}
