/* Sets the page up: the cursors, the marked kind of the player who chose, the team record, the side
   and the list, then the camera block.
   func_0023FD00 (tu_0023C8C0, 0x23FD00, 0x4F0) -- MATCH, batch 322 Part F (was parked at 99.0%,
   batches 137 / 141 / 296).
   NEEDS ONE EDIT OF THE UNIT FIRST (D_0059AA60 as a struct, all its uses follow; the unit stays
   clean) - in src/tu_0023C8C0.c, from the repo root:
     sed -i 's|^extern int D_0059AA60\[\];.*|typedef struct { int p; u8 pad4[0xE]; u8 mark; u8 pad13; } T23Pick;\nextern T23Pick D_0059AA60;|; s|D_0059AA60\[0\]|D_0059AA60.p|g' src/tu_0023C8C0.c
   (.p = the player who chose, .mark = D_0059AA72). Then: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0023C8C0__func_0023FD00.c
   Before that edit the check gives a compile error. The default mark is stored as a member of the
   object the player is read from, and the player is read inside the loop: the front end then leaves the
   read there and the back end hoists it, after the other loop constants. A cast view of the int
   array (`((T23Pick *)D_0059AA60)->mark`) does not do it (94.0%). */
//@ func_0023FD00 0x23fd00
//== fix
void func_0023FD00(void) {
    SpbCam *const s = &D_005F3BB0;
    int i;

    D_0059AA60.p = 0;
    D_0059AA74[0] = 0;
    D_0059AA74[1] = 0;
    D_0059AA76[0] = 0;
    func_001BF340();
    if (D_004E2F7C[0] != 1) {
        func_00244F10(0);
    }
    for (i = 0; i < 3; i++) {
        if (t23_mark(D_0059AA60.p, i)) {
            D_0059AA60.mark = D_004E18C2[i] & ~0xC0;
            break;
        }
        D_0059AA60.mark = 0x10;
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
