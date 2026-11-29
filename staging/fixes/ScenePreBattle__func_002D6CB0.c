/* Fix file, batch 84 (study: which of two live values gets which register).
   func_002D6CB0 (0x2D6CB0, 0x270) -- MATCH. Replaces the parked attempt
   nonmatching/ScenePreBattle/func_002D6CB0.c (batch 61: 98.7%, 3 bad: in the second
   func_0031DC50 call a.v[2] loaded into a0 and subtracted into a1; the original loads it
   straight into a1, loads b.v[1] into a0, then `addiu a1, a1, -0x10`).
   What made it match (the batch 84 rule): the operand whose register the result keeps is a
   two-definition local defined FIRST (`int ax = a.v[2]; ... ax = ax - 0x10;`), the other
   argument's load is pinned right after it through a volatile pointer, and only then the
   subtraction - so b.v[1] is live while a.v[2] is, and a.v[2] takes the result's register.
   The volatile pin alone, the two-definition local alone, or the pin before ax: 3-7 bad.
   Checked against: src/ScenePreBattle.c (commit da8c929, INCLUDE_ASM line), with the live
   include/ and with batch 84's snapshot of include/:
     tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants staging/fixes/ScenePreBattle__func_002D6CB0.c
     -> fix  MATCH  0 bad  comp 156  100.0%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/ScenePreBattle.c staging/fixes/ScenePreBattle__func_002D6CB0.c fix,
   then delete this file, nonmatching/ScenePreBattle/func_002D6CB0.c and the PARKED comment above
   the INCLUDE_ASM line. */
//@ func_002D6CB0 0x2d6cb0
//== fix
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
    {
        int ax = a.v[2];
        int bx = *(volatile int *)&b.v[1];

        ax = ax - 0x10;
        func_0031DC50(bx, ax, a.v[3] - hB, 0, k, 0x80);
    }
    PB_COL(6)
    PB_CELL(16.0f, 16.0f)
    func_00146630(bufA, x + 0x5C, y + 8 - hA - hB, k, 0);
    PB_COL(6)
    PB_CELL(16.0f, 16.0f)
    func_00146630(bufB, x + 0x5C, y + 0x34 - hB, k, 0);
    PB_CELL(16.0f, 16.0f)
    PB_COL(5)
}
