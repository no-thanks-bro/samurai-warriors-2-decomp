/* func_00298390 - a --variants file for the real unit:
 *   tools/dk.sh python3 tools/mwcc_try.py src/PartsSugo6.c --variants nonmatching/PartsSugo6/func_00298390.c --short
 * Score in the real unit (batch 55): best 10 bad, orig 126 / comp 126, 95.2%. Unchanged from staging.
 * Staging notes (staging/PartsSugo6.c, promoted in batch 55):
   PARKED (batch 51, 6 runs): best 95.2% (126/126 insns, 10 bad) with the
   form below. Certain: `u8 sel`, the GS packet (as im_manager 0x228310), const .rodata string
   pointers hoisted out of the loop, the switch on i (case 0 / 1), the store ORDER A4, A8, B8,
   AC, B0, B4 at the loop end. Residual: lui / constant scheduling of those six stores (ours
   loads 1 and pairs the B0 / B4 luis; the original puts `i++` right after the first store and
   B0 / B4 as plain lui+sw pairs); volatile externs, a struct view, an inline, chained stores,
   other store orders and an explicit `i++` before the stores do not change it.
   no declaration-order sweep (regwhatif: graph differs, batch 292) - split web: r104 one value in
   ours, a1 / a2 in the original. */
//@ func_00298390 0x298390
//== best
void func_00298390(u8 sel) {
    u8 buf[0x100];
    int i;
    u64 *p = func_00105730();
    u64 c = SCE_GS_SET_RGBAQ(0x10, 0x10, 0x10, 0x60, 0x3F800000);
    p[3] = c;
    p[5] = c;
    p[7] = c;
    p[9] = c;
    p[4] = SCE_GS_SET_XYZ(0x7000, 0x7900, 0xFFFE);
    p[6] = SCE_GS_SET_XYZ(0x9000, 0x7900, 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(0x7000, 0x8700, 0xFFFE);
    p[10] = SCE_GS_SET_XYZ(0x9000, 0x8700, 0xFFFE);
    func_001057D0(p, 1);
    for (i = 0; i < 2; i++) {
        if (sel == i) {
            D_0047C0B8[0] = 3;
            D_0047C0B4[0] = 4;
            D_0047C0A4[0] = 5;
            D_0047C0A8[0] = 5;
            D_0047C0AC[0] = 5;
            D_0047C0B0[0] = 5;
        } else {
            D_0047C0B8[0] = 1;
            D_0047C0A4[0] = 0;
            D_0047C0A8[0] = 0;
            D_0047C0AC[0] = 0;
            D_0047C0B0[0] = 0;
        }
        switch (i) {
        case 0:
            func_00120C98(buf, D_00396490);
            break;
        case 1:
            func_00120C98(buf, D_00396494);
            break;
        }
        func_00146630(buf, 0xC8, 0xAC + i * 0x1E, 1, 0);
        D_0047C0A4[0] = 5;
        D_0047C0A8[0] = 5;
        D_0047C0B8[0] = 1;
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
        D_0047C0B4[0] = 5;
    }
}
