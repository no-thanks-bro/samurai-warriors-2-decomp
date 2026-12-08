/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_0023B820 (0x23b820, DistantView) -- NOT A MATCH. Parked attempt: nonmatching/DistantView/func_0023B820.c (standalone form, best `standalone`), plain 17.1% (147 bad).
   opt_movepostops off 52.8% (opt_treetransformation off the same), opt_propagation off 46.9%; a second pragma on top changes nothing. The parked text is a far draft: the gain says the original keeps post-increments where MWCC moves them, not that a pragma is the answer.
   Versions: `fix` = #pragma opt_movepostops off; `prop` = #pragma opt_propagation off; `plain` = the parked best unchanged.
   Each pragma version is the function between `#pragma push` / `#pragma <name> <value>` /
   `#pragma pop` (the setting only for this function).
   Check (against the standalone parked file, whose //@-tagged definition each version replaces):
     tools/dk.sh python3 tools/mwcc_try.py nonmatching/DistantView/func_0023B820.c --variants staging/fixes/DistantView__func_0023B820.c
     -> fix   diff    83 bad  comp 142   52.8%
     -> prop  diff    97 bad  comp 143   46.9%
     -> plain diff   147 bad  comp 126   17.1%
   Apply (NOT A MATCH): make `fix` the parked file's `//== best` (or the standalone file's
   definition) with its new score, keep the old best as another version; delete this file. */
//@ func_0023B820 0x23b820
//== fix
#pragma push
#pragma opt_movepostops off
void func_0023B820(int i) {
    u64 *q = SPR(u64 *, 0x158);
    DvPkt2 *pk = &D_005993B0[i][SPR(int, 0x150)];
    u32 r;
    u8 *rgb;

    if (D_004E2F70[0] & 0x100000) {
        D_0039C650 = 2;
    } else {
        D_0039C650 = i;
    }
    W4(0x30000003, (u32)D_00599380, 0x13000000, 0x51000003);
    W4(0x10000002, 0, 0x11000000, 0x50000002);
    D1(((u64)0x10000000 << 32) | 0x8001);
    D1(0xE);
    r = func_00100FB0();
    D1((u64)r | 0x3A000000 | ((u64)1 << 32));
    D1(0x4E);
    rgb = func_002211D0(7, 0);
    W4(0x10000002, 0, 0x11000000, 0x50000002);
    D1(((u64)0x10000000 << 32) | 0x8001);
    D1(0xE);
    D1((u64)rgb[0] | ((u64)rgb[1] << 8) | ((u64)rgb[2] << 16));
    D1(0x3D);
    W4(0x30000025, (u32)pk, 0x13000000, 0x51000025);
    W4(0x10000002, 0, 0x11000000, 0x50000002);
    D1(((u64)0x10000000 << 32) | 0x8001);
    D1(0xE);
    r = func_00100FB0();
    D1((u64)r | 0x3A000000);
    D1(0x4E);
    SPR(u64 *, 0x158) = q;
}
#pragma pop

//== prop
#pragma push
#pragma opt_propagation off
void func_0023B820(int i) {
    u64 *q = SPR(u64 *, 0x158);
    DvPkt2 *pk = &D_005993B0[i][SPR(int, 0x150)];
    u32 r;
    u8 *rgb;

    if (D_004E2F70[0] & 0x100000) {
        D_0039C650 = 2;
    } else {
        D_0039C650 = i;
    }
    W4(0x30000003, (u32)D_00599380, 0x13000000, 0x51000003);
    W4(0x10000002, 0, 0x11000000, 0x50000002);
    D1(((u64)0x10000000 << 32) | 0x8001);
    D1(0xE);
    r = func_00100FB0();
    D1((u64)r | 0x3A000000 | ((u64)1 << 32));
    D1(0x4E);
    rgb = func_002211D0(7, 0);
    W4(0x10000002, 0, 0x11000000, 0x50000002);
    D1(((u64)0x10000000 << 32) | 0x8001);
    D1(0xE);
    D1((u64)rgb[0] | ((u64)rgb[1] << 8) | ((u64)rgb[2] << 16));
    D1(0x3D);
    W4(0x30000025, (u32)pk, 0x13000000, 0x51000025);
    W4(0x10000002, 0, 0x11000000, 0x50000002);
    D1(((u64)0x10000000 << 32) | 0x8001);
    D1(0xE);
    r = func_00100FB0();
    D1((u64)r | 0x3A000000);
    D1(0x4E);
    SPR(u64 *, 0x158) = q;
}
#pragma pop

//== plain
void func_0023B820(int i) {
    u64 *q = SPR(u64 *, 0x158);
    DvPkt2 *pk = &D_005993B0[i][SPR(int, 0x150)];
    u32 r;
    u8 *rgb;

    if (D_004E2F70[0] & 0x100000) {
        D_0039C650 = 2;
    } else {
        D_0039C650 = i;
    }
    W4(0x30000003, (u32)D_00599380, 0x13000000, 0x51000003);
    W4(0x10000002, 0, 0x11000000, 0x50000002);
    D1(((u64)0x10000000 << 32) | 0x8001);
    D1(0xE);
    r = func_00100FB0();
    D1((u64)r | 0x3A000000 | ((u64)1 << 32));
    D1(0x4E);
    rgb = func_002211D0(7, 0);
    W4(0x10000002, 0, 0x11000000, 0x50000002);
    D1(((u64)0x10000000 << 32) | 0x8001);
    D1(0xE);
    D1((u64)rgb[0] | ((u64)rgb[1] << 8) | ((u64)rgb[2] << 16));
    D1(0x3D);
    W4(0x30000025, (u32)pk, 0x13000000, 0x51000025);
    W4(0x10000002, 0, 0x11000000, 0x50000002);
    D1(((u64)0x10000000 << 32) | 0x8001);
    D1(0xE);
    r = func_00100FB0();
    D1((u64)r | 0x3A000000);
    D1(0x4E);
    SPR(u64 *, 0x158) = q;
}
