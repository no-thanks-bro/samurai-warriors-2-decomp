/* Fix file (study 296 Part B): func_0019D730 (tu_0019D020, 0x19D730, 0x320) MATCHES.
 * Unit: src/tu_0019D020.c; function: func_0019D730 (replaces its INCLUDE_ASM line and the
 * "NON-MATCHING ..." comment above it; nonmatching/tu_0019D020/func_0019D730.c goes).
 * Edits outside the function:
 *  - the typedef T19DRate below goes into the unit next to T19DBool (line 27); nothing else.
 * What made it match (98.0% -> MATCH): the base rate declared with an ENUM type
 * (`T19DRate rate = 100;`) instead of `int`. MWCC's front end propagates an int constant held in
 * a local into its later uses (`(f32)rate` became the literal 100.0f: `lui 0x42C8; mtc1`), but not
 * an enum-typed one: the value stays in s0 and is converted where it is used (`mtc1 s0, f0;
 * cvt.s.w f1, f0`), as in the original. Any enum type does it (T19DBool too); the rest is batch
 * 294 Part C's version b294c unchanged (the switch on `(u32)(u8)b`).
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0019D020__func_0019D730.c
 */
typedef enum { T19D_RATE_BASE = 100 } T19DRate;   /* the money / points rate in percent */
//@ func_0019D730 0x19d730
//== fix
int func_0019D730(int pl, int amt)
{
    T19DRate rate = 100; /* enum: the front end does not fold it into (f32)rate */
    int lv;
    int ch = ((GameState *)&D_004DEAB0)->pl[pl].chara;
    int b;
    T19DBool ok;
    if (D_004E2F70[0] & 0x10) {
        return D_004E0BF8[0];
    }
    b = ((GameChara *)&D_004DEAB0)[ch].fC5[0x25];
    lv = 6;
    if (b == 0) {
        ok = 0;
    } else {
        ok = (b & 0x80) == 0;
    }
    if (ok) {
        b &= ~0x80;
        rate = rate + 10.0f * (f32)(u32)((u8)b * D_0037A347[0]);
        switch ((u32)(u8)b) {
        case 1:
            lv = 1;
            break;
        case 2:
            lv = 3;
            break;
        case 3:
            lv = 4;
            break;
        case 4:
            lv = 5;
            break;
        }
    }
    switch (amt) {
    case 5:
        func_002513E0((u8)pl, 0x10, lv);
        break;
    case 25:
        func_002513E0((u8)pl, 0x11, lv);
        break;
    case 50:
        func_002513E0((u8)pl, 0x12, lv);
        break;
    case 100:
        func_002513E0((u8)pl, 0x13, lv);
        break;
    case 200:
        func_002513E0((u8)pl, 0x14, lv);
        break;
    case 500:
        func_002513E0((u8)pl, 0x15, lv);
        break;
    case 2000:
        func_002513E0((u8)pl, 0x16, lv);
        break;
    }
    if (D_004E2DC0[0] == 2) {
        int v = amt * rate / 100;
        u64 s = (u64)v + D_004E2FC8[0];
        if (s > 9999999) {
            s = 9999999;
        }
        return D_004E2FC8[0] = s;
    } else {
        int v = amt * rate / 100;
        u64 s = D_004E0BF8[0] + (u64)(u32)v;
        if (s > 9999999) {
            s = 9999999;
        }
        return D_004E0BF8[0] = s;
    }
}
