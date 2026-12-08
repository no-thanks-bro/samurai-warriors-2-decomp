/* func_00285670 (0x285670, 0x2D0) -- PARKED, batch 139: best 76.9% (51 bad, orig 180 / comp 182).
   Re-run (against the INCLUDE_ASM line of src/tu_0027C110.c, which has T27Cell / t27_cell, the
   T27ObjA fields f170 / f180 / pos / f1D0, D_005C1815 and func_0027C110's prototype):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_0027C110.c --variants nonmatching/tu_0027C110/func_00285670.c --short
   The board-square event's "look at the square" step: with button 0x40 the camera objects
   a[0] (f170) and a[0] (pos) get the square's position (x, z of the D_0038C9F0 square table
   times 330.0f), f180 cleared, a[0] drawn, a[1] hidden, func_002E8770; 0x800 sets bit 7 of
   D_005C1815; else func_0027C110(1).
   Everything but one stretch matches: the trig inline (t27_trig), the SE calls, the vector
   (v.y = 0.0f / v.w = 1.0f as `sw`), the two vu0CopyVector blocks (the first block's f180
   cleared with `= 0.0f` = `sw zero`, the second through a local `f32 z = 0.0f` = `mtc1 zero;
   swc1` in the original order; a chained `x = y = z = w = 0.0f` stores them backwards), the
   0x800 / default arms. The stretch that does not: the original selects the square record
   twice (`size == 1` ? big : small board, x then z) and computes `base + sq * 14` afresh in all
   four arms. With one inline for both reads (any spelling: if / return, ternary macro, local
   `e` in an if / else, the T27Cell index, a 2D board array, s16 pointer) MWCC keeps sq * 14
   from the first selection for the second (170 insns, 72.8%). Two different inline parameter
   types (`u8` for x, `int` for z: version best, 51 bad; swapped: M1, 76.4%) keep the four
   arms apart (182 insns), but then the block after the SE call is scheduled differently: the
   original loads `size` after j (`lbu v0, %lo(D_005C127F)` late, compare in v0, sq in a1),
   ours loads size first into a0. A `u8 sq` local, or the square expression passed straight
   to the two inlines: 68.9-73.6%. No pragma of the batch 138 sweep changes it (174 versions
   over three spellings: 73.9% at best, `opt_pulloutconstants off`).
   Ideas left: turn / size read through their own labels (`extern u8 D_005C127E[], D_005C127F[]`,
   as ModelSugo6.c does) in this function only; the x / z reads as two inlines that return the
   s16 values, one with an int and one with a u8 parameter.
   8 runs. */
#include "vu0.h"
static inline T27Cell *cU(u8 sq) {
    if (D_005C127A.size == 1) {
        return (T27Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T27Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
//@ func_00285670 0x285670
//== M1
int func_00285670(void) {
    QVec v;
    T27ObjA *p;
    int sq;
    int trig = t27_trig(T27_CUR);
    if (trig & 0x40) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        sq = T27_GAME->pl[T27_CUR].f17;
        v.x = 330.0f * t27_cell(sq)->x;
        v.y = 0.0f;
        v.z = 330.0f * cU(sq)->z;
        v.w = 1.0f;
        p = D_005C5C30.a[0];
        vu0CopyVector(&p->f170, &v);
        p->f180.x = 0.0f;
        p->f180.y = 0.0f;
        p->f180.z = 0.0f;
        p->f180.w = 0.0f;
        p->f1D0 = 0;
        p = D_005C5C30.a[0];
        vu0CopyVector(&p->pos, &v);
        {
            f32 z = 0.0f;
            p->f180.x = z;
            p->f180.y = z;
            p->f180.z = z;
            p->f180.w = z;
        }
        p->f1D0 = 0;
        D_005C5C30.a[0]->f1D4 = 1;
        D_005C5C30.a[1]->f1D4 = 0;
        func_002E8770();
        return 5;
    }
    if (trig & 0x800) {
        D_005C1815[0].b7 = 1;
        func_00244890(5, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 4;
    }
    func_0027C110(1);
    return 3;
}
//== best
int func_00285670(void) {
    QVec v;
    T27ObjA *p;
    int sq;
    int trig = t27_trig(T27_CUR);
    if (trig & 0x40) {
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        sq = T27_GAME->pl[T27_CUR].f17;
        v.x = 330.0f * cU(sq)->x;
        v.y = 0.0f;
        v.z = 330.0f * t27_cell(sq)->z;
        v.w = 1.0f;
        p = D_005C5C30.a[0];
        vu0CopyVector(&p->f170, &v);
        p->f180.x = 0.0f;
        p->f180.y = 0.0f;
        p->f180.z = 0.0f;
        p->f180.w = 0.0f;
        p->f1D0 = 0;
        p = D_005C5C30.a[0];
        vu0CopyVector(&p->pos, &v);
        {
            f32 z = 0.0f;
            p->f180.x = z;
            p->f180.y = z;
            p->f180.z = z;
            p->f180.w = z;
        }
        p->f1D0 = 0;
        D_005C5C30.a[0]->f1D4 = 1;
        D_005C5C30.a[1]->f1D4 = 0;
        func_002E8770();
        return 5;
    }
    if (trig & 0x800) {
        D_005C1815[0].b7 = 1;
        func_00244890(5, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 4;
    }
    func_0027C110(1);
    return 3;
}
