/* func_00285670 (0x285670, 0x2D0) -- PARKED, batch 139: 76.9%; batch 147: best 89.0% (20 bad,
   orig 180 / comp 182, version `best` below).
   Re-run (against the INCLUDE_ASM line of src/tu_0027C110.c, which has T27Cell / t27_cell, the
   T27ObjA fields f170 / f180 / pos / f1D0, D_005C1815 and func_0027C110's prototype):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_0027C110.c --variants nonmatching/tu_0027C110/func_00285670.c --short
   The board-square event's "look at the square" step: with button 0x40 the camera objects
   a[0] (f170) and a[0] (pos) get the square's position (x, z of the D_0038C9F0 square table
   times 330.0f), f180 cleared, a[0] drawn, a[1] hidden, func_002E8770; 0x800 sets bit 7 of
   D_005C1815; else func_0027C110(1).
   Batch 147 (1 run, 25 forms; batch 145's answer from func_00280960): the two square
   selections as two inlines with an `int` parameter for x (t27_cell, `size == 1`) and a `u32`
   one for z reading the size through the label D_005C127F (c1lw / c1ul) -> 89.0%: the four
   arms are apart and every block after them matches; left (20 bad, as in 0x280960): the
   original loads the size byte ONCE (late, after ord[turn], into v0) and the second
   selection reuses it; ours loads the label a second time (+2 insns, registers of the first
   arms shifted). Version `same_lvalue`: both inlines read `D_005C127A.size` (int + u32) ->
   180 insns (the load is shared) but 81.7%: the size load is scheduled first (into a0,
   before the turn / ord[turn] loads). Next lead (not run; the queue item allowed one run):
   `same_lvalue` with the turn / ord chain pinned first (guide §6 "Scheduling order of
   independent chains"): `sq = T27_GAME->pl[D_005C127A.ord[*(volatile u8 *)&D_005C127A.turn]].f17;`
   or the volatile on the ord[turn] byte.
   Batch 139's notes (8 runs): everything but the selection stretch matched: the trig inline
   (t27_trig), the SE calls, the vector (v.y = 0.0f / v.w = 1.0f as `sw`), the two
   vu0CopyVector blocks (the first block's f180 cleared with `= 0.0f` = `sw zero`, the second
   through a local `f32 z = 0.0f` = `mtc1 zero; swc1` in the original order; a chained
   `x = y = z = w = 0.0f` stores them backwards), the 0x800 / default arms. One inline for
   both reads (any spelling) keeps sq * 14 from the first selection (170 insns, 72.8%); u8 +
   int parameters 76.9%. No pragma of the batch 138 sweep helped.
   Batch 152 (3 runs): the lead of 0x284FB0 (x through c1lw = u32 and `1 == D_005C127F[0]`, z
   through a new c1il = int and `D_005C127F[0] == 1`) shares the load (180 insns) but gives
   81.7%, as `same_lvalue`: the size load is scheduled before the ord[turn] load. The two
   inlines swapped, batch 147's volatile turn (and a volatile ord byte too), a player
   pointer, the turn in a local, cell pointer locals, the size byte in a u8 local passed to the
   inlines (74.0%; read volatile 81.7%): none above 81.7%. */
#include "vu0.h"
extern u8 D_005C127F[];
static inline T27Cell *c1i(int sq) {
    if (1 == D_005C127A.size) {
        return (T27Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T27Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
static inline T27Cell *c1lw(u32 sq) {
    if (1 == D_005C127F[0]) {
        return (T27Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T27Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
static inline T27Cell *c1uw(u32 sq) {
    if (D_005C127A.size == 1) {
        return (T27Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T27Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
static inline T27Cell *c1ul(u32 sq) {
    if (D_005C127F[0] == 1) {
        return (T27Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T27Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
//@ func_00285670 0x285670
//== best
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
        v.z = 330.0f * c1lw(sq)->z;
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
//== same_lvalue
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
        v.z = 330.0f * c1uw(sq)->z;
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
