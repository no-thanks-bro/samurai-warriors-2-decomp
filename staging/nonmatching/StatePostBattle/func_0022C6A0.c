/* func_0022C6A0 (0x22C6A0, 0x5E0) -- PARKED, batch 74: a TRUE MATCH that tools/mwcc_try.py
   reports as "MATCH*  0 bad ... inconsistent: D_00597C20" (an artifact of the harness, not of the C).
   Result page 5 / 6 / 7 step (W.f04 = W.f08): the stage-clear bonus (func_0017C2F0 / func_0017BD10 by the character table D_00378680 + 0x1400), then the mode request by game mode, or the mode step.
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
     tools/dk.sh python3 tools/mwcc_try.py staging/StatePostBattle.c --variants staging/nonmatching/StatePostBattle/func_0022C6A0.c */
//@ func_0022C6A0 0x22c6a0
//== best
void func_0022C6A0(void)
{
    int p = W.p;
    SpoC *c = &W.c[p];

    W.f04 = W.f08;
    W.f854 = 1;
    D_005C50E0[0] = 0;
    if (p == 0 && W.f04 == 0) {
        W.p = 1;
        D_005C5418[0] = 1;
        return;
    }
    if (W.f04 == 5) {
        if (func_001A4460()) {
            int k = 0;
            SpoTR *t;
            switch (D_004E2DF0[0]) {
            case 0: k = 0; break;
            case 1: k = 1; break;
            case 2: k = 2; break;
            case 3: k = 3; break;
            case 4: k = 4; break;
            case 5: k = 5; break;
            case 6: k = 0x18; break;
            case 7: k = 6; break;
            case 8: k = 7; break;
            case 9: k = 8; break;
            case 10: k = 9; break;
            case 11: k = 0xA; break;
            case 12: k = 0x18; break;
            case 13: k = 0xB; break;
            case 14: k = 0xC; break;
            case 15: k = 0xD; break;
            case 16: k = 0xE; break;
            case 17: k = 0xF; break;
            case 18: k = 0x10; break;
            case 19: k = 0x11; break;
            case 20: k = 0x12; break;
            case 21: k = 0x13; break;
            case 22: k = 0x14; break;
            case 23: k = 0x15; break;
            case 24: k = 0x16; break;
            case 25: k = 0x17; break;
            }
            t = &((SpoTbl *)D_00378680)->r[k];
                        {
                            int a = D_004E2DC4[0];
                            func_0017C2F0(3, a, stg_cur());
                        }
            if (t->f6 == stg_cur()) {
                func_0017BD10(0x4C);
            } else {
                func_0017BD10(0x4B);
            }
            if (SPOGS->f2548[D_004E2DC4[0]].f3 < 2) {
                SPOGS->f2548[D_004E2DC4[0]].f3 = 2;
            }
            mode_req(1);
        } else {
            func_002E60D0(0);
            if (D_004E2F70[0] & 2) {
                func_002E60D0(1);
            }
            if (D_004E2DC0[0] == 0) {
                if (D_004E2F80[0] == 0) {
                                        {
                                            int a = D_004E2DC4[0];
                                            func_0017C2F0(2, a, stg_cur());
                                        }
                }
                mode_req(3);
            } else if (D_004E2DC0[0] == 1) {
                mode_req(4);
            } else if (D_004E2DC0[0] == 2) {
                if (c->f98 == 0) {
                    mode_req(1);
                } else if (D_004E2FA8[0] - 1 == 99) {
                    func_0017BD10(0x4C);
                }
            } else {
                mode_req(1);
            }
        }
    } else if (W.f04 == 6) {
        mode_step();
    } else if (W.f04 == 7) {
        mode_req(1);
        mode_step();
    }
}
