/* func_0023FD00 (0x23FD00) -- PARKED, best 99.0% (batch 296 Part C); batch 137: 99.0%; batch 141: still 99.0% (4 bad, 315 insns, same count).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0023C8C0.c --variants nonmatching/tu_0023C8C0/func_0023FD00.c --short
   Diff class: scheduling only - in the marks loop's preheader the original hoists
   `lui %hi(D_0059AA72)` before `addiu a1, zero, 1` (the p == 1 constant); ours after it, and
   the reload of D_0059AA60 takes `lui v1` in the original (ours v0, shared with AA72's lui) -
   so in the original AA72's hi is defined before p's load in the allocator's order.
   The rest (315 instructions) is in place.
   The page set-up: clears the cursors, picks D_0059AA72 from the three marked kinds of
   D_004DEAB0.l2E12 (bit 6 for player 1, bit 7 otherwise; 0x10 if none), fills the team record
   D_0059A5E0 / side / list with ScenePreBattle's functions, then the camera block of
   StatePreBattle.c func_002336A0 (the same code, its spb_ddm inline = t23_ddm here).
   Batch 137 (4 runs): the mark test as an inline or a ternary (same), the loop with if / else or
   the inverted test (96.5%), `#pragma opt_loop_invariants off` (93.0%), `#pragma
   opt_dead_assignments off` (same 99.0%).
   Batch 141 (2 runs): the declarations are shared now (types.h: SpbF2 / SpbF12, the stage
   tables, func_0034BED0 / 0x34BE10 / 0x34BB30, D_004E18C2; tu_002BBF00.h: D_005C4D40,
   func_002BC070) and src/tu_0023C8C0.c has the externs and the inlines t23_ddm / t23_mark, so
   this file is the bare function. Tried: i declared in the block (before / after p), p read
   in the loop (hoisted the same), p at function scope, do-while, while, a volatile read of p
   (all 99.0%); the store through a `u8 *` local (92.4%); the pragma sweep (no setting kept the 99.0).
   no declaration-order sweep (regwhatif: graph differs, batch 292) - a lower colour free: r219
   needs v1, v0 comes first in ours.
   Batch 296 Part C (PCode stages; 3 forms, 123 versions, 99.0% at best): LICM puts the hoisted
   0x10 / lui AA72 / 1 into a new preheader block AFTER the block with p's `lui AA60; lw` and
   each block is scheduled alone, so p's lui dies before AA72's lui and both take v0; the
   original's v1 needs p's load in the preheader after the invariants (hoisted by the back end).
   The front end hoists p's read out of the loop whatever the form (codegen_entry): p read in the
   loop, block-local p, a ternary test, the pragma sweep over them, goto loops (98.1%), do-while.
   Lead: a read the front end cannot hoist but the back end can. */
//@ func_0023FD00 0x23fd00
//== best
void func_0023FD00(void) {
    SpbCam *const s = &D_005F3BB0;
    int i;

    D_0059AA60[0] = 0;
    D_0059AA74[0] = 0;
    D_0059AA74[1] = 0;
    D_0059AA76[0] = 0;
    func_001BF340();
    if (D_004E2F7C[0] != 1) {
        func_00244F10(0);
    }
    {
        int p = D_0059AA60[0];
        for (i = 0; i < 3; i++) {
            if (t23_mark(p, i)) {
                D_0059AA72[0] = D_004E18C2[i] & ~0xC0;
                break;
            }
            D_0059AA72[0] = 0x10;
        }
    }
    func_0023C8F0(0);
    func_002CEF70((struct PbTeam *)&D_0059A5E0);
    func_0023C8C0();
    func_002CF4C0((struct PbSide *)D_0059A420);
    func_002CF860((struct PbList *)D_0059AA64);
    D_0059AA7C[0] = 0;
    func_0034BED0();
    {
        f32 y = D_00399EA0[t23_ddm()].y;
        f32 x = D_00399EA0[t23_ddm()].x;
        s->fA0 = x;
        s->fA4 = y;
        s->fB0 = 0;
    }
    {
        f32 y = D_00399EA0[t23_ddm()].y;
        f32 x = D_00399EA0[t23_ddm()].x;
        s->fA8 = x;
        s->fAC = y;
        s->fB4 = 0;
    }
    s->f10 = s->f00 = D_00399B00[t23_ddm()];
    s->f34 = 0;
    s->f38 = 0;
    func_0034BE10(s->f50, &D_00399710[t23_ddm()], D_00399DA0[t23_ddm()].f0);
    func_0034BB30(s->f50, &D_00399710[t23_ddm()], 0, D_00399DA0[t23_ddm()].f0);
    D_0059AA5C[0] = 0;
    func_0030C0C0();
    func_0030C100();
    func_0030C130();
    D_0059AA84[0] = 0;
    D_0059AA84[1] = 0;
    D_0059AA50[0] = 0;
    D_0059AA54[0] = 0;
    D_0059AA58[0] = 0;
    func_002BC070(0);
    D_005C4D40[0] = 1;
    if (D_0039C894.prev == 10) {
        func_001BF590(1, 6, 0x80);
    }
}
