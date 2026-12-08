/* func_0023FD00 (0x23FD00) -- NOT IN SRC YET, batch 137: best 99.0% (4 bad, 315 insns, same count).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0023C8C0.c --variants nonmatching/tu_0023C8C0/func_0023FD00.c --short
   Diff class: scheduling only - in the marks loop's preheader the original hoists
   `lui %hi(D_0059AA72)` before `addiu a1, zero, 1` (the p == 1 constant); ours after it.
   The rest (315 instructions) is in place.
   The page set-up: clears the cursors, picks D_0059AA72 from the three marked kinds of
   D_004DEAB0.l2E12 (bit 6 for player 1, bit 7 otherwise; 0x10 if none), fills the team record
   D_0059A5E0 / side / list with ScenePreBattle's functions, then the camera block of
   StatePreBattle.c func_002336A0 (the same code, its spb_ddm inline = t23_ddm here).
   Tried (4 runs): the mark test as an inline or a ternary (same), the loop with if / else or
   the inverted test (96.5%), `#pragma opt_loop_invariants off` (93.0%), `#pragma
   opt_dead_assignments off` (same 99.0%).
   BEFORE IT CAN GO INTO SRC: this file declares StatePreBattle.c's SpbF2 / SpbF12, the stage
   tables D_00399EA0 / D_00399B00 / D_00399710 / D_00399DA0 and func_0034BED0 / func_0034BE10 /
   func_0034BB30 a second time - move them from StatePreBattle.c to types.h (owner unknown)
   first; D_005C4D40 is tu_002BBF00.c's (check its header), D_004E18C2 / func_001BF340 /
   func_002BC070 need a home too (grep include/ first). Next: the loop as a while / do-while,
   or i declared inside the block next to p. */
//@ func_0023FD00 0x23fd00
typedef struct { f32 x, y; } SpbF2;
typedef struct { f32 f0; f32 f4; f32 f8; } SpbF12;
extern SpbF2 D_00399EA0[];
extern QVec D_00399B00[];
extern u8 D_00399710[][16];
extern SpbF12 D_00399DA0[];
void func_0034BED0(void);
void func_0034BE10(void *p, void *t, f32 v);
void func_0034BB30(void *p, void *t, int a, f32 v);
void func_001BF340(void);
void func_002BC070(int a);
extern int D_005C4D40[];
extern u8 D_004E18C2[];
extern u8 D_0059A420[];
extern u8 D_0059AA64[];
extern int D_0059AA50[];
extern u8 D_0059AA72[];
static inline int t23_ddm(void) {
    if (D_004DEAB0.f4310 != 2) {
        return D_004E2DDC[0];
    }
    return D_004E2DDC[D_004E2FA8[0] % 5];
}
static inline int t23_mark(int p, int i) {
    if (p == 1) {
        return (D_004DEAB0.l2E12[i] & 0x40) != 0;
    }
    return (D_004DEAB0.l2E12[i] & 0x80) != 0;
}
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
    func_0034BE10(s->f50, D_00399710[t23_ddm()], D_00399DA0[t23_ddm()].f0);
    func_0034BB30(s->f50, D_00399710[t23_ddm()], 0, D_00399DA0[t23_ddm()].f0);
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
