/* func_001A6E30 (0x1A6E30, 0x140, tu_001A1EB0) - PARKED, batch 148. 42.5% with the live
 * types.h; MATCH with a types.h change (needs the real-build side, see docs/notes/batch148.md).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001A1EB0.c --variants staging/nonmatching/tu_001A1EB0/func_001A6E30.c
 * The sound / option defaults: both pads (func_001A6DA0), the bits of the flag bytes
 * 0x4E18F0 / 0x4E18F1, volumes 0xF (func_00245A50 / func_0017C270 / func_00245070 /
 * func_002446F0) and two values from func_00100F60.
 * The original addresses every bitfield store through the symbol (lui per access, no shared
 * address register), so the fields must be members of types.h's `Flags4E18F0 D_004E18F0`, not of
 * the cast view GS->snd. MATCH (batch 148, with a scratch header) when Flags4E18F0 becomes
 *     u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 f3 : 2; u8 f5 : 2; u8 b7 : 1;   (was rest : 3)
 *     u8 g0 : 2; u8 grest : 6;                                         (byte 0x4E18F1)
 *     u8 pad[14];
 * and the body is (store order b0, b1, b2, f3, f5, g0 - other orders 45..51%):
 *     func_001A6DA0(0); func_001A6DA0(1);
 *     D_004E18F0.b0 = 0; D_004E18F0.b1 = 1; D_004E18F0.b2 = 0; D_004E18F0.f3 = 1;
 *     D_004E18F0.f5 = 1; D_004E18F0.g0 = 2;
 *     func_00245A50(2); D_004E18F0.pad[0] = 0xF; func_0017C270(0xF, 0);
 *     D_004E18F0.pad[1] = 0xF; func_00245070(0xF); D_004E18F0.pad[2] = 0xF;
 *     func_002446F0(0xF); func_00100F60(&a, &b); D_004E18F0.pad[3] = a; D_004E18F0.pad[4] = b;
 * (pad[0..4] = 0x4E18F2 .. 0x4E18F6; D_004E18F3 is also a types.h symbol). The version below is
 * the live-header form; the pragma sweep moved nothing. */
//@ func_001A6E30 0x1A6E30
//== best
void func_001A6E30(void) {
    int a;
    int b;
    func_001A6DA0(0);
    func_001A6DA0(1);
    GS->snd.b0 = 0;
    GS->snd.b1 = 1;
    GS->snd.b2 = 0;
    GS->snd.g0 = 2;
    GS->snd.f3 = 1;
    GS->snd.f5 = 1;
    func_00245A50(2);
    GS->snd.f2 = 0xF;
    func_0017C270(0xF, 0);
    GS->snd.f3v = 0xF;
    func_00245070(0xF);
    GS->snd.f4 = 0xF;
    func_002446F0(0xF);
    func_00100F60(&a, &b);
    GS->snd.f5v = a;
    GS->snd.f6 = b;
}
