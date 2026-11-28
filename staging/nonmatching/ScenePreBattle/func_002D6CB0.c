/* func_002D6CB0 (0x2D6CB0, 0x270) -- PARKED, batch 61: best 98.7% (3 bad, comp 156 vs orig 156).
   Re-run (in staging: put the function back into staging/ScenePreBattle.c under its //@ tag; after
   the promotion against the INCLUDE_ASM line of src/ScenePreBattle.c):
     tools/dk.sh python3 tools/mwcc_try.py staging/ScenePreBattle.c --variants staging/nonmatching/ScenePreBattle/func_002D6CB0.c
   Residual: one temp register. In the second func_0031DC50 call the original loads a.v[2] straight
   into a1 (`lw a1, 0x298(sp)` ... `addiu a1, a1, -0x10`, b.v[1] loaded into a0 before the addiu);
   ours loads it into a0 and subtracts into a1 (`lw a0, 0x298(sp)` ... `addiu a1, a0, -0x10`, then
   `lw a0, 0x2A4(sp)`). Everything else is exact: the two message layouts through func_002D6B70
   (hA / hB address-taken at 0x2AC / 0x2A8), the .data / .sdata template copies (PbI4 a at 0x290,
   PbI2 b at 0x2A0, lwc1/swc1 word copies), the window call and the font-state stores.
   Tried (no change, all 3 bad): `a.v[2] + -0x10`, the x / y arguments as block locals (either
   order), b.v[1] as a local, a pointer `int *q = &a.v[2]`, a struct of {x, y} pairs for `a`,
   `if (skip)` / `if (skip == 0) {...}` forms; `long` x local 5 bad; the two copies or the two
   height locals declared in the other order 13-24 bad (stack layout).
   8 runs (cap). */
//@ func_002D6CB0 0x2d6cb0
//== best
void func_002D6CB0(PbSide *s, int x, int y, int z, int w, int h, int k, u8 alpha, int skip)
{
    int hA = 0;
    int hB = 0;
    PbI2 b = *(PbI2 *)D_0039C1A8;
    PbI4 a = *(PbI4 *)D_0036D540;
    u8 bufA[0x100];
    u8 bufB[0x100];
    func_002D6B70(s->f1B0, bufA, 0x14C, &hA, 1);
    func_002D6B70(s->f1B4, bufB, 0x14C, &hB, 1);
    func_0030DBC0(x - 0x10, y - hA - hB, z, w + 0x20, h + hA + hB, alpha, k);
    if (skip != 0) {
        return;
    }
    func_0031DC50(b.v[0], a.v[0] - 0x10, a.v[1] - hA - hB, 0, k, 0x80);
    func_0031DC50(b.v[1], a.v[2] - 0x10, a.v[3] - hB, 0, k, 0x80);
    PB_COL(6)
    PB_CELL(16.0f, 16.0f)
    func_00146630(bufA, x + 0x5C, y + 8 - hA - hB, k, 0);
    PB_COL(6)
    PB_CELL(16.0f, 16.0f)
    func_00146630(bufB, x + 0x5C, y + 0x34 - hB, k, 0);
    PB_CELL(16.0f, 16.0f)
    PB_COL(5)
}
