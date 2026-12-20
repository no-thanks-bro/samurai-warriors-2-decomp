/* Fix file (study 296 Part A): func_00298390 (PartsSugo6, 0x298390, 0x1F8) MATCHES.
 * Unit: src/PartsSugo6.c; function: func_00298390 (replaces its INCLUDE_ASM line and the
 * "NON-MATCHING" comment above it; nonmatching/PartsSugo6/func_00298390.c goes).
 * Edits outside the function: none (D_0047C0A4 .. D_0047C0B8, D_00396490 / 94 and the callees
 * are declared in the unit already). No data of its own; the switch on i has no jump table.
 * What made it match (95.2% -> MATCH): the six stores at the loop's end in the order
 * A4, A8, AC, B0, B8, B4 - one of 120 orders of the last five (one //%%perm sweep); the old
 * "certain" order A4, A8, B8, AC, B0, B4 was the original's scheduled order, not its source.
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/PartsSugo6.c --variants staging/fixes/PartsSugo6__func_00298390.c
 */
//@ func_00298390 0x298390
//== fix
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
        D_0047C0AC[0] = 5;
        D_0047C0B0[0] = 5;
        D_0047C0B8[0] = 1;
        D_0047C0B4[0] = 5;
    }
}
