/* func_002AF680 (0x2AF680, 0x190) -- PARKED, batch 70: best 97.0% (3 bad, comp 99 vs orig 100).
   The draw dispatcher of SceneCharaSel (StateShop.c calls it).
   Re-run (batch 73: promoted; against the INCLUDE_ASM line of src/SceneCharaSel.c). Batch 73
   measured 95.0% (7 bad): besides the addu below, the func_002ABF20 call now loads a2 (the
   f1D8 byte) before a0 (&r) - the same in staging before the promotion, so a header change
   between batches 70 and 72 moved it (not investigated):
     tools/dk.sh python3 tools/mwcc_try.py src/SceneCharaSel.c --variants nonmatching/SceneCharaSel/func_002AF680.c --short
   Everything is exact except ONE instruction: the original tests the game mode word with
   `lw v1, D_004E2DC0; addu v1, v1, $zero; sltiu at, v1, 2; beqz at` (a range test 0..1 that
   keeps a "subtract 0" as `addu rd, rs, $zero`); every form below gives the same code without
   the addu (`lw; sltiu at, v1, 2`). The same shape for the phase tests 2..3 / 4..5 / 0x10..0x12
   (`addiu v0, v1, -2; sltiu at, v0, 2`) matches as `w->phase == 2 || w->phase == 3`. The
   `addu x, x, $zero` occurs nowhere else in the game's asm (one hit in all of asm/).
   Tried (8 runs): `== 0 || == 1` (both orders), `(u32)D < 2`, `(u32)(D - 0) < 2` / `<= 1`,
   `D >= 0 && D <= 1` (and `< 2`, `0 <= D`; gives `bltz; slti`), a switch `case 0: case 1:`
   (compare chain; with a `case 2:` a jump table), inline helpers `(u32)(v - lo) < n` /
   `v >= lo && v <= hi` / `v == a || v == b` called with 0, int / long / u32 / u16 locals,
   `(long)` / `(u64)` casts, a u32 lvalue `*(u32 *)D_004E2DC0`. Ideas left: another symbol or
   member for the word (`D_004DEAB0.f4310`), a macro that subtracts a variable known to be 0,
   a different compiler build. */
//@ func_002AF680 0x2af680
//== best
void func_002AF680(void)
{
    CsWork *const w = &W;
    u8 a;
    s16 r[4];

    if (D_004E2DC0[0] != 3) {
        func_002A6F90();
    }
    if (w->phase == 2 || w->phase == 3) {
        func_002AC370();
    } else if (w->phase == 4 || w->phase == 5) {
        func_002AC540();
    } else {
        func_002A9CB0();
        if (w->phase >= 7) {
            func_002AC6E0();
        }
        func_002ABD00();
        if (w->phase == 0xF) {
            func_001B4EF0(&w->lerp[19], r, &a, 0, 1.0f);
            func_002ABF20(r, a, w->f1D8, 3);
        }
        if (D_004E2DC0[0] == 0 || D_004E2DC0[0] == 1) {
            func_002AA470();
        }
        if (D_004E2DC0[0] == 3 && (w->phase == 0x10 || w->phase == 0x11 || w->phase == 0x12)) {
            int n;

            func_002916A0(0x22, 0xAE, 3);
            n = func_003271E0();
            if (func_003271D0() < n) {
                r[0] = 0x10;
                r[1] = 0x30;
                r[2] = -1;
                r[3] = -1;
                func_002A7550(func_003271D0() + 0x53, r, 0x80, 0, 3);
            }
        }
    }
}
